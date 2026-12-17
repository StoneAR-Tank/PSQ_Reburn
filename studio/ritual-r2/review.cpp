// Clothing timing review. The only engine shared code is the portable director.
// No game, SKSE host, 3D refresh or post-FX plug-in is loaded by this program.
#define NOMINMAX
#include <windows.h>
#include <gdiplus.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <DDSTextureLoader.h>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include <format>
#include <cstdio>
#include "RoseAdapter.h"
using namespace Microsoft::WRL;
namespace rc=psq::coronation;
using namespace Gdiplus;
using std::clamp;
using U=unsigned;
constexpr U W=1200,H=1080,F=1920;
static void ok(bool b,const char* what){if(!b)throw std::runtime_error(what);}
static void check(HRESULT hr,int line){if(FAILED(hr))throw std::runtime_error(std::format("D3D code {:08x}, line {}",unsigned(hr),line));}
#define DX(a) check((a),__LINE__)
static void take(std::istream& in,void* p,size_t n){ok(!!in.read((char*)p,n),"Unexpected end of input");}
struct Snapshot{
    float m[116][3][4];rc::P joints[12];float t;
    U present,assigned,lit,visible,expired;
    float contact[6],launch[6],shatter[6],opacity[6],edge[6],hidden[6];
    rc::Director score()const{
        rc::Director d{};
        d.present=present;d.assigned=assigned;d.lit=lit;d.expired=expired;
        std::copy_n(contact,6,d.contact.begin());std::copy_n(launch,6,d.launch.begin());
        std::copy_n(shatter,6,d.shatter.begin());
        return d;
    }
    rc::Targets places()const{
        auto p=rc::fallback();
        for(int j=0;j<2;++j){
            float a=j?1.f:-1.f;
            p[0][j]=joints[0]+rc::P{a*5.44f,3.45f,7.8f};
            p[1][j]=joints[1]+rc::P{a*6.5f,-6,5};
            p[2][j]=joints[2]+rc::P{a*5.32f,12.8f,1.8f};
            p[3][j]=joints[3+j]+rc::P{1.15f*a,1,-.7f};
            p[4][j]=joints[5]+rc::P{11.5f*a,1.4f,7.8f};
            p[5][j]=joints[6+j]*.57f+joints[8+j]*.43f+rc::P{1.64f*a,1.66f,0};
        }
        return p;
    }
};
static_assert(sizeof(Snapshot)==5880);
struct V4{float x{},y{},z{},w{};};
struct Params{V4 v[3],light,look,cfg;};
using Buffer=ComPtr<ID3D11Buffer>;
using VS=ComPtr<ID3D11VertexShader>;
using PS=ComPtr<ID3D11PixelShader>;
using Texture=ComPtr<ID3D11Texture2D>;
using View=ComPtr<ID3D11ShaderResourceView>;
struct Part{
    struct Info{int group,old,fx,cut;float alpha;U vertices,indices,bytes;} h;
    Buffer vb,ib;
    View map;
};
struct Area{U w,h;Texture tex;ComPtr<ID3D11RenderTargetView> rt;View srv;};
class Studio{
    bool returning{};
    std::vector<Part> parts;
    std::vector<Snapshot> shot;
    float guide[6][2]{};
    std::vector<unsigned char> card=std::vector<unsigned char>(F*H*4);
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11DepthStencilView> depth;
    ComPtr<ID3D11DepthStencilState> opaque,read;
    ComPtr<ID3D11BlendState> add,soft;
    Area stage,down,up,output;
    Texture back;
    VS actor,screen;
    PS sky,blur,surface,finish;
    View transfer;
    Buffer palette,state;
    std::map<std::string,View> loaded;
    View image(const std::string& file){
        if(loaded.contains(file))return loaded.at(file);
        int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,file.c_str(),-1,nullptr,0);
        ok(n>0,"Bad texture filename");std::wstring path(n,0);
        MultiByteToWideChar(CP_UTF8,0,file.c_str(),-1,path.data(),n);
        View v;
        HRESULT hr=DirectX::CreateDDSTextureFromFile(dev.Get(),path.c_str(),nullptr,&v);
        if(FAILED(hr))fprintf(stderr,"Cannot open %s\n",file.c_str());
        DX(hr);return loaded[file]=v;
    }
    Buffer buffer(U kind,U bytes,const void* input=nullptr){
        D3D11_BUFFER_DESC b{};b.ByteWidth=bytes;b.BindFlags=kind;
        D3D11_SUBRESOURCE_DATA src{input,0,0};Buffer p;
        DX(dev->CreateBuffer(&b,input?&src:nullptr,&p));return p;
    }
    ComPtr<ID3DBlob> compile(const char* name,const char* profile){
        ComPtr<ID3DBlob> b,e;
        auto hr=D3DCompileFromFile(L"review.hlsl",nullptr,nullptr,name,profile,D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&b,&e);
        if(e)fprintf(stderr,"%s\n",(char*)e->GetBufferPointer());
        DX(hr);return b;
    }
    PS pixel(const char* entry){
        auto p=compile(entry,"ps_5_0");PS s;DX(dev->CreatePixelShader(p->GetBufferPointer(),p->GetBufferSize(),nullptr,&s));return s;
    }
    Texture frame(U w,U h,DXGI_FORMAT fmt,U flags){
        D3D11_TEXTURE2D_DESC t{};t.Width=w;t.Height=h;t.MipLevels=1;t.ArraySize=1;
        t.Format=fmt;t.SampleDesc.Count=1;t.BindFlags=flags;
        if(!flags){t.Usage=D3D11_USAGE_STAGING;t.CPUAccessFlags=D3D11_CPU_ACCESS_READ;}
        Texture p;DX(dev->CreateTexture2D(&t,nullptr,&p));return p;
    }
    Area area(U w,U h,DXGI_FORMAT fmt=DXGI_FORMAT_R16G16B16A16_FLOAT){
        Area a{w,h};a.tex=frame(w,h,fmt,D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE);
        DX(dev->CreateRenderTargetView(a.tex.Get(),nullptr,&a.rt));
        DX(dev->CreateShaderResourceView(a.tex.Get(),nullptr,&a.srv));return a;
    }
    void boot(){
        auto make=[&](auto mode){return D3D11CreateDevice(nullptr,mode,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&dev,nullptr,&ctx);};
        if(FAILED(make(D3D_DRIVER_TYPE_HARDWARE)))DX(make(D3D_DRIVER_TYPE_WARP));
        D3D11_INPUT_ELEMENT_DESC el[]{
            {"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0},
            {"NORMAL",0,DXGI_FORMAT_R32G32B32_FLOAT,0,12},
            {"TEXCOORD",0,DXGI_FORMAT_R32G32_FLOAT,0,24},
            {"BLENDINDICES",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,32},
            {"BLENDWEIGHT",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,48}};
        auto a=compile("actor","vs_5_0"),s=compile("screen","vs_5_0");
        DX(dev->CreateInputLayout(el,5,a->GetBufferPointer(),a->GetBufferSize(),&layout));
        DX(dev->CreateVertexShader(a->GetBufferPointer(),a->GetBufferSize(),nullptr,&actor));
        DX(dev->CreateVertexShader(s->GetBufferPointer(),s->GetBufferSize(),nullptr,&screen));
        sky=pixel("sky");blur=pixel("blur");surface=pixel("surface");finish=pixel("finishFrame");
        stage=area(W*2,H*2);down=area(W/2,H/2);up=area(W/2,H/2);
        output=area(W,H,DXGI_FORMAT_B8G8R8A8_UNORM);back=frame(W,H,DXGI_FORMAT_B8G8R8A8_UNORM,0);
        auto z=frame(stage.w,stage.h,DXGI_FORMAT_D32_FLOAT,D3D11_BIND_DEPTH_STENCIL);
        DX(dev->CreateDepthStencilView(z.Get(),nullptr,&depth));
        D3D11_DEPTH_STENCIL_DESC dd{};dd.DepthEnable=true;dd.DepthFunc=D3D11_COMPARISON_LESS_EQUAL;
        dd.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ALL;DX(dev->CreateDepthStencilState(&dd,&opaque));
        dd.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ZERO;DX(dev->CreateDepthStencilState(&dd,&read));
        D3D11_RASTERIZER_DESC rst{};rst.FillMode=D3D11_FILL_SOLID;rst.CullMode=D3D11_CULL_NONE;rst.DepthClipEnable=true;
        ComPtr<ID3D11RasterizerState> rs;DX(dev->CreateRasterizerState(&rst,&rs));ctx->RSSetState(rs.Get());
        D3D11_BLEND_DESC bd{};auto& b=bd.RenderTarget[0];b.BlendEnable=true;b.RenderTargetWriteMask=15;
        b.SrcBlend=D3D11_BLEND_SRC_ALPHA;b.DestBlend=D3D11_BLEND_ONE;b.BlendOp=D3D11_BLEND_OP_ADD;
        b.SrcBlendAlpha=D3D11_BLEND_ONE;b.DestBlendAlpha=D3D11_BLEND_ZERO;b.BlendOpAlpha=D3D11_BLEND_OP_ADD;
        DX(dev->CreateBlendState(&bd,&add));b.DestBlend=D3D11_BLEND_INV_SRC_ALPHA;DX(dev->CreateBlendState(&bd,&soft));
        for(U i=0;i<2;i++){
            D3D11_SAMPLER_DESC sd{};sd.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;
            sd.AddressU=sd.AddressV=sd.AddressW=i?D3D11_TEXTURE_ADDRESS_CLAMP:D3D11_TEXTURE_ADDRESS_WRAP;
            sd.MaxLOD=D3D11_FLOAT32_MAX;sd.ComparisonFunc=D3D11_COMPARISON_ALWAYS;
            ComPtr<ID3D11SamplerState> sam;DX(dev->CreateSamplerState(&sd,&sam));ctx->PSSetSamplers(i,1,sam.GetAddressOf());
        }
        palette=buffer(D3D11_BIND_CONSTANT_BUFFER,sizeof(Snapshot::m));
        state=buffer(D3D11_BIND_CONSTANT_BUFFER,sizeof(Params));
        ID3D11Buffer* bufs[]={palette.Get(),state.Get()};
        ctx->VSSetConstantBuffers(0,2,bufs);ctx->PSSetConstantBuffers(0,2,bufs);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    }
    void assets(){
        std::ifstream timing(returning?"validation/review/reverse.bin":"validation/review/play.bin",std::ios::binary);
        if(returning){
            for(int k=0;k<6;k++){guide[k][0]=k<2?0.f:.10f;guide[k][1]=.57f+.048f*k;}
        }else take(timing,guide,sizeof(guide));
        shot.resize(returning?154:373);take(timing,shot.data(),shot.size()*sizeof(Snapshot));
        ok(timing.peek()==EOF&&std::abs(shot.back().t-(returning?2.55f:6.2f))<.001f,"Timing mismatch");
        std::ifstream file("validation/review/mesh.bin",std::ios::binary);
        U n{};take(file,&n,sizeof(n));ok(n==121,"Geometry count");
        parts.resize(n);
        for(auto& p:parts){
            take(file,&p.h,sizeof(p.h));
            ok(p.h.bytes<4096&&p.h.bytes>0&&p.h.vertices<500000&&p.h.indices<2000000,"Geometry header");
            std::string name(p.h.bytes,0);take(file,name.data(),name.size());p.map=image(name);
        }
        for(auto& p:parts){
            auto stream=[&](U flag,U bytes){std::vector<char>x(bytes);take(file,x.data(),bytes);return buffer(flag,bytes,x.data());};
            p.vb=stream(D3D11_BIND_VERTEX_BUFFER,p.h.vertices*64);
            p.ib=stream(D3D11_BIND_INDEX_BUFFER,p.h.indices*4);
        }
        ok(file.peek()==EOF,"Geometry stream size");
        transfer=image("Data/textures/PSQ/Coronation/Afterglow.dds");
        std::stable_sort(parts.begin(),parts.end(),[](auto& a,auto& b){
            auto rank=[](auto& g){return g.h.fx>=0?2:g.h.alpha<.99f?1:0;};return rank(a)<rank(b);});
    }
    void aim(Area& a,bool z=false){
        ctx->OMSetRenderTargets(1,a.rt.GetAddressOf(),z?depth.Get():nullptr);
        D3D11_VIEWPORT vp{0,0,float(a.w),float(a.h),0,1};ctx->RSSetViewports(1,&vp);
    }
    void post(Area& target,PS& ps,Params arg,Area* src=nullptr,Area* bloom=nullptr){
        aim(target);ctx->IASetInputLayout(nullptr);ctx->VSSetShader(screen.Get(),nullptr,0);
        ctx->OMSetDepthStencilState(nullptr,0);ctx->OMSetBlendState(nullptr,nullptr,~0u);
        ctx->UpdateSubresource(state.Get(),0,nullptr,&arg,0,0);
        ctx->PSSetShader(ps.Get(),nullptr,0);
        ID3D11ShaderResourceView* sr[]={src?src->srv.Get():nullptr,nullptr,bloom?bloom->srv.Get():nullptr};
        ctx->PSSetShaderResources(0,3,sr);ctx->Draw(3,0);
        ID3D11ShaderResourceView* nil[3]{};ctx->PSSetShaderResources(0,3,nil);
    }
    void stageShot(const Snapshot& f,float t){
        Params a{};
        float yaw=.56f-.38f*rc::ramp(-.6f,1.4f,t)-1.02f*rc::ramp(1.32f,4.9f,t)+.88f*rc::ramp(4.94f,8.33f,t);
        if(returning)yaw=-.65f+1.16f*rc::ramp(-.6f,2.7f,t);
        a.look={sinf(yaw),cosf(yaw),t,0};
        post(stage,sky,a);
        aim(stage,true);ctx->ClearDepthStencilView(depth.Get(),D3D11_CLEAR_DEPTH,1.f,0);
        ctx->UpdateSubresource(palette.Get(),0,nullptr,f.m,0,0);
        ctx->IASetInputLayout(layout.Get());ctx->VSSetShader(actor.Get(),nullptr,0);
        ctx->PSSetShader(surface.Get(),nullptr,0);ctx->PSSetShaderResources(1,1,transfer.GetAddressOf());
        auto d=f.score();rc::Frame fx{};
        if(returning){d.reverse=true;rc::sampleReturn(fx,t,0x3du,f.places(),1.f,7u);}
        else if(t<rc::finish)rc::sample(fx,t,0x3du,f.places(),0.f,1.f,7u,f.visible,&d);
        for(auto& p:parts){
            int k=p.h.group;
            bool isFx=p.h.fx>=0;
            if(isFx){
                const auto& x=fx.at(p.h.fx);
                if(!x.enabled())continue;
                a.v[0]={x.x.x*x.s,x.y.x*x.s,x.z.x*x.s,x.offset.x};
                a.v[1]={x.x.y*x.s,x.y.y*x.s,x.z.y*x.s,x.offset.y};
                a.v[2]={x.x.z*x.s,x.y.z*x.s,x.z.z*x.s,x.offset.z};
                a.light={1,x.alpha,0,0};
            }else{
                rc::adapter::Surface surf;
                if(returning){
                    if(p.h.old&&t<1.20f)continue;
                    if(!p.h.old&&t>.83f)continue;
                    surf=rc::adapter::surface(t,k,!p.h.old,false,0.f,p.h.old?1.20f:0.f,&d);
                    if(surf.hide)continue;
                }else if(p.h.old){
                    surf=rc::adapter::surface(t,k,true,false,0);
                    if(t>=1.225f||surf.hide)continue;
                }else{
                    if(t+.003f<guide[k][0]||t<rc::finish&&(!(f.lit&rc::nth(k))||f.hidden[k]>.5f))continue;
                    surf={f.opacity[k],f.edge[k],false,t-f.contact[k],f.shatter[k]-t};
                }
                constexpr float heights[]={16,90,42,55,68,74};
                const float center[]={f.joints[0].z+7,110,f.joints[2].z-5,
                    (f.joints[3].z+f.joints[10].z)*.5f,f.joints[5].z-9,f.joints[6].z+26};
                float span=p.h.old?104.f:heights[k];
                const auto sweep=rc::adapter::sweep(surf.elapsed,surf.releaseIn,span);
                a.light={0,p.h.alpha,surf.fill,surf.edge};
                a.look.w=sweep.v-.26f;
                a.cfg={span,p.h.old?69.f:center[k],float(p.h.cut),float(surf.elapsed<.17f||surf.releaseIn<.046f)};
            }
            ctx->OMSetBlendState(isFx?add.Get():p.h.alpha<.99f?soft.Get():nullptr,nullptr,~0u);
            ctx->OMSetDepthStencilState(isFx?read.Get():opaque.Get(),0);
            U stride=64,off=0;ctx->IASetVertexBuffers(0,1,p.vb.GetAddressOf(),&stride,&off);
            ctx->IASetIndexBuffer(p.ib.Get(),DXGI_FORMAT_R32_UINT,0);
            ctx->PSSetShaderResources(0,1,p.map.GetAddressOf());
            ctx->UpdateSubresource(state.Get(),0,nullptr,&a,0,0);
            ctx->DrawIndexed(p.h.indices,0,0);
        }
        a.light={1.f/down.w,0,0,0};post(down,blur,a,&stage);
        a.light={0,1.f/down.h,1,0};post(up,blur,a,&down);post(output,finish,a,&stage,&up);
        ctx->OMSetRenderTargets(0,nullptr,nullptr);ctx->CopyResource(back.Get(),output.tex.Get());
        D3D11_MAPPED_SUBRESOURCE mapped{};DX(ctx->Map(back.Get(),0,D3D11_MAP_READ,0,&mapped));
        for(U y=0;y<H;y++)memcpy(card.data()+y*F*4,(unsigned char*)mapped.pData+y*mapped.RowPitch,W*4);
        ctx->Unmap(back.Get(),0);
    }
    void caption(Bitmap& bmp,float time,const Snapshot& snap){
        Graphics g(&bmp);g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        auto paint=[&](U col){return Color(255,(col>>16)&255,(col>>8)&255,col&255);};
        auto line=[&](float x,float y,float x2,float y2,float weight,U col){
            Pen pen(paint(col),weight);g.DrawLine(&pen,x,y,x2,y2);};
        auto text=[&](std::wstring s,float x,float y,float size,U col,const wchar_t* face=L"Microsoft YaHei UI",bool bold=false){
            Font font(face,size,bold?FontStyleBold:FontStyleRegular,UnitPixel);SolidBrush b(paint(col));
            ok(g.DrawString(s.c_str(),int(s.size()),&font,PointF{x,y},&b)==Ok,"HUD label");
        };
        auto jewel=[&](float x,float y,float r,U col){
            SolidBrush b(paint(col));PointF v[]={{x-r,y},{x,y-r},{x+r,y},{x,y+r}};g.FillPolygon(&b,v,4);};
        constexpr U gold=0xe9b996,rose=0xff94b3,flame=0xffbed0,white=0xffeee6,dim=0xc8abb8,muted=0x9a8197;
        auto sans=L"Segoe UI",mono=L"Consolas";
        LinearGradientBrush panel(PointF{1200,0},PointF{1920,1080},paint(0x261324),paint(0x120e1a));
        g.FillRectangle(&panel,1200,0,720,1080);
        line(1200,0,1200,1080,2,0x653449);
        const float span=returning?rc::returnEnd:rc::finish;
        const float t=clamp(time,0.f,span);
        jewel(1281,77,8,gold);line(1302,77,1342,77,1,gold);
        text(L"PSQ   /   ROSE CORONATION",1358,61,22,gold,sans,true);
        text(L"R2",1802,57,26,rose,mono,true);
        text(L"绯夜加冕",1264,104,62,white,L"SimSun",true);
        text(returning?L"手动解除   /   服装与光效离线回放":L"第二次变身   /   服装与光效离线回放",1268,196,27,dim);
        line(1274,262,1846,262,1,0x674052);
        const wchar_t* stateName=time<0?L"起势":time<.85?L"原装亮起":time<1.25?L"原装消散":time<1.78?L"法阵展开":time<guide[0][0]-.003f?L"引光":time<3.416?L"祈祷 · 法阵下行":time<4.26?L"逐件附着":time<4.65?L"蓄光 · 保持祈祷":time<4.845?L"展臂":time<5.58?L"逐件释光":time<6.2?L"落地":L"变身完成";
        if(returning)stateName=time<0?L"解除前":time<.57?L"收束光芒":time<.83?L"逐件消散":time<1.34?L"光线回收":time<1.78?L"原装显现":time<2.55?L"法阵收拢":L"解除完成";
        text(stateName,1268,296,34,white,L"Microsoft YaHei UI",true);
        text(std::format(L"{:4.2f}",t),1625,295,40,flame,mono,true);
        text(returning?L"/ 2.55 s":L"/ 6.20 s",1731,305,24,dim,mono);
        const float x0=1387,x1=1838;
        auto at=[&](float v){return x0+(x1-x0)*(v/span);};
        for(int i=0;i<=(returning?5:6);++i){
            float x=at(returning?i*.5f:float(i));line(x,418,x,740,1,0x432935);
            text(returning?std::format(L"{:.1f}",i*.5f):std::to_wstring(i),x-(returning?18:9),385,19,muted,mono);
        }
        text(L"秒",1269,380,22,muted);
        constexpr const wchar_t* labels[]={L"角饰",L"",L"胸甲",L"臂饰",L"尾饰",L"长靴"};
        float y=448;
        for(int k:{0,2,3,4,5}){
            float begin=guide[k][0],end=guide[k][1];
            bool seen=time>=0.f&&t+.003f>=begin,glowing=seen&&t+.003f<end;
            text(labels[k],1267,y-20,26,glowing?white:seen?gold:dim);
            line(x0,y,x1,y,2,0x503645);
            line(at(begin),y,at(end),y,9,0x72344d);
            if(seen)line(at(begin),y,at((std::min)(t,end)),y,9,glowing?rose:0xc08888);
            jewel(at(begin),y,8,seen?white:0xad677a);jewel(at(end),y,7,seen&&!glowing?gold:0x98516a);
            if(glowing){float r=5+.8f*sinf(t*7);jewel(at(t),y,r,0xffffff);}
            y+=66;
        }
        if(time>=0&&time<=span){line(at(t),421,at(t),740,1.6f,0xe5baa9);jewel(at(t),417,5,gold);}
        jewel(1281,779,6,white);text(L"首次高亮",1292,762,21,dim);
        line(1452,779,1490,779,7,rose);text(L"维持光效",1501,762,21,dim);
        jewel(1667,779,6,gold);text(returning?L"衣物消散":L"开始释光",1679,762,21,dim);
        line(1274,837,1846,837,1,0x674052);
        text(returning?L"模拟条件":L"复现输入",1269,868,22,gold);
        text(returning?L"原装在 1.20 秒完成挂载":L"TRX  延迟 10.312 秒",1416,866,24,white);
        text(returning?L"沿用解除动作，最后半秒收光。":L"装备分批提交，服装不等 TRX 回执。",1269,922,26,dim);
        text(L"模拟挂载与着色   ·   原速    /    60 FPS",1269,998,21,muted);
    }
public:
    explicit Studio(bool back):returning(back){boot();assets();}
    void render(int n){
        ok(n>=0&&n<(returning?270:540),"Frame index");
        float t=(n-36)/60.f;
        auto& f=shot[clamp(n-36,0,int(shot.size())-1)];stageShot(f,t);
        Bitmap pic(F,H,F*4,PixelFormat32bppRGB,card.data());
        caption(pic,t,f);
        static const CLSID jpg={0x557cf401,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
        EncoderParameters options{};ULONG q=95;
        options.Count=1;options.Parameter[0]={EncoderQuality,1,EncoderParameterValueTypeLong,&q};
        auto path=std::format(L"validation/review/{}/{:04d}.jpg",returning?L"return-frames":L"frames",n);
        ok(pic.Save(path.c_str(),&jpg,&options)==Ok,"Frame export");
        if(n%60==0){printf("frame %03d\n",n);fflush(stdout);}
    }
};
int main(int argc,char** argv){
    ULONG_PTR gdiplusSession=0;GdiplusStartupInput init;
    if(GdiplusStartup(&gdiplusSession,&init,nullptr)!=Ok)return 2;
    int result=0;
    try{
        const bool back=argc>1&&std::string_view(argv[1])=="--return";
        Studio s(back);
        int first=back?2:1;
        if(argc>first)for(int i=first;i<argc;i++)s.render(atoi(argv[i]));
        else for(int i=0;i<(back?270:540);i++)s.render(i);
    }catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());result=1;}
    GdiplusShutdown(gdiplusSession);return result;
}
