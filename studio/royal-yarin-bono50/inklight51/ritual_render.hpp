#pragma once
#include "world55.hpp"
#include "garden.hpp"
#include <d3d11.h>
#include <dxgi1_2.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
struct Camera{
    float az=-90.f,alt=14.f,zoom=1,pan=0,follow=0,slide=0;
    bool fixed=false,clay=false,grid=true,directed=false;
    int view=0;
    void orient(int j){view=j;az=j==0?69.f:j==1?90.f:j==2?2.f:-90.f;alt=j==3?7.5f:3.5f;zoom=1;pan=0;}
    void turn(float x,float y){
        az+=x;alt=clamp(alt+y,-5.f,66.f);
        view=-1;
    }
};
#include "fire.hpp"
#include "nif_play.hpp"
#include "shape_clock.hpp"
#include "ink_channel.hpp"
struct GPU {
    InkChannel ink;
    ComPtr<ID3D11Buffer> patio;
    ComPtr<ID3D11InputLayout> tiles;
    ComPtr<ID3D11VertexShader> stoneVS;
    ComPtr<ID3D11PixelShader> stonePS;
    UINT total;
    struct Model {Rows pos[M];Rows normal[M];};
    struct Scene {F4 eye,look,right,up,stage,spot[4],amb,ritual,flags,morph,inkFrame;};
    bloom::Dial dial;
    float clock=0;
    struct Material{u32 kind;float other[3];};
    struct Draw {
        ComPtr<ID3D11Buffer>vb,ib,info;
        ID3D11ShaderResourceView* tex;
        int n;
    };
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDXGISwapChain> swap;
    ComPtr<IWICImagingFactory> wic;
    ComPtr<ID2D1Factory> canvas;
    ComPtr<IDWriteFactory> text;
    ComPtr<ID2D1RenderTarget> overlay;
    ComPtr<ID3D11Buffer> palette,scene;
    ComPtr<ID3D11VertexShader> bodyVS,shadeVS,backVS;
    ComPtr<ID3D11PixelShader> bodyPS,shadePS,backPS;
    ComPtr<ID3D11RasterizerState> raster;
    ComPtr<ID3D11BlendState> blendAA;
    ComPtr<ID3D11SamplerState> sampler,linear;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11Texture2D> colour,resolve,depth,readback,light;
    ComPtr<ID3D11RenderTargetView> target,shadow;
    ComPtr<ID3D11ShaderResourceView> lightview;
    ComPtr<ID3D11DepthStencilView> zbuf;
    vector<ComPtr<ID3D11ShaderResourceView>> views;
    vector<Draw> draws;size_t inkBegin=0;
    int w=0,h=0,ms=1;
    bool warp=false;
    const DXGI_FORMAT fmt=DXGI_FORMAT_B8G8R8A8_UNORM;
    wstring adapter;
    #include "pipeline.inc"
    #include "wings.inc"
    GPU(const Bank& b,HWND window=nullptr,bool software=false){
        hr(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)),"Imaging");
        hr(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,canvas.GetAddressOf()),"2D");
        hr(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),reinterpret_cast<IUnknown**>(text.GetAddressOf())),"Text");
        D3D_FEATURE_LEVEL level=D3D_FEATURE_LEVEL_11_0;
        auto init=[&](D3D_DRIVER_TYPE type){
            return D3D11CreateDevice(nullptr,type,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT,&level,1,D3D11_SDK_VERSION,&dev,nullptr,&ctx);
        };
        if(software||FAILED(init(D3D_DRIVER_TYPE_HARDWARE))){hr(init(D3D_DRIVER_TYPE_WARP),"Direct3D 11");warp=true;}
        ComPtr<IDXGIDevice> dx;hr(dev.As(&dx));
        ComPtr<IDXGIAdapter> a;hr(dx->GetAdapter(&a));DXGI_ADAPTER_DESC desc{};a->GetDesc(&desc);adapter=desc.Description;
        if(window){
            ComPtr<IDXGIFactory> factory;hr(a->GetParent(IID_PPV_ARGS(&factory)));
            DXGI_SWAP_CHAIN_DESC sc{};
            sc.BufferDesc.Format=fmt;sc.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;
            sc.SampleDesc.Count=1;sc.BufferCount=2;sc.OutputWindow=window;sc.Windowed=TRUE;
            sc.SwapEffect=DXGI_SWAP_EFFECT_FLIP_DISCARD;
            if(FAILED(factory->CreateSwapChain(dev.Get(),&sc,&swap))){
                sc.SwapEffect=DXGI_SWAP_EFFECT_DISCARD;hr(factory->CreateSwapChain(dev.Get(),&sc,&swap),"Swap chain");
            }
            factory->MakeWindowAssociation(window,DXGI_MWA_NO_ALT_ENTER);
        }
        D3D11_RASTERIZER_DESC rs{};
        rs.FillMode=D3D11_FILL_SOLID;rs.CullMode=D3D11_CULL_NONE;rs.DepthClipEnable=TRUE;rs.MultisampleEnable=TRUE;
        hr(dev->CreateRasterizerState(&rs,&raster));ctx->RSSetState(raster.Get());
        D3D11_BLEND_DESC aa{};aa.AlphaToCoverageEnable=TRUE;
        aa.RenderTarget[0].RenderTargetWriteMask=D3D11_COLOR_WRITE_ENABLE_ALL;
        hr(dev->CreateBlendState(&aa,&blendAA));
        D3D11_SAMPLER_DESC sm{};
        sm.Filter=D3D11_FILTER_ANISOTROPIC;sm.AddressU=sm.AddressV=sm.AddressW=D3D11_TEXTURE_ADDRESS_WRAP;
        sm.MaxAnisotropy=8;sm.MaxLOD=D3D11_FLOAT32_MAX;sm.ComparisonFunc=D3D11_COMPARISON_NEVER;
        hr(dev->CreateSamplerState(&sm,&sampler));
        sm.AddressU=sm.AddressV=sm.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;
        sm.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;hr(dev->CreateSamplerState(&sm,&linear));
        for(auto& [p,n]:b.png)views.push_back(texture(p,n));
        wchar_t ws[8]{};GetEnvironmentVariableW(L"WING",ws,8);style=_wtoi(ws);for(auto& s:b.meshes){
            Draw d{};d.tex=views[s.tex].Get();d.n=s.idx;
            d.vb=buffer(s.n*216,D3D11_BIND_VERTEX_BUFFER,s.vertices);
            d.ib=buffer(s.idx*2,D3D11_BIND_INDEX_BUFFER,s.indices);
            Material m{s.kind,{float(draws.size()),0,0}};d.info=buffer(sizeof(m),D3D11_BIND_CONSTANT_BUFFER,&m);
            if(s.kind==11&&style)d.n=0;draws.push_back(d);
        }
        wchar_t food[16]{};
        if(GetEnvironmentVariableW(L"INK_SATIETY",food,16)) ink.satiety=.01f*_wtoi(food);
        if(style)wings();        inkBegin=draws.size();wchar_t cfg[12]{};unsigned enabled=GetEnvironmentVariableW(L"PSQ_INK_MASK",cfg,12)?unsigned(_wtoi(cfg)):31;for(int i=0;i<5;i++){if(!(enabled&(1u<<i)))continue;
            Reader r(230+i);
            views.push_back(texture(r.p,UINT(r.size())));
            Draw d=draws[array<int,5>{0,0,10,18,16}[i]];
            Material m{u32(50+i),{0,0,0}};
            d.info=buffer(sizeof(m),D3D11_BIND_CONSTANT_BUFFER,&m);
            d.tex=views.back().Get();
            draws.push_back(d);
        }
        palette=buffer(sizeof(Model),D3D11_BIND_CONSTANT_BUFFER);
        scene=buffer(sizeof(Scene),D3D11_BIND_CONSTANT_BUFFER);
        auto vs=[&](int j,auto& ptr){Reader r(j);hr(dev->CreateVertexShader(r.p,r.size(),nullptr,&ptr),"Vertex shader");};
        auto ps=[&](int j,auto& ptr){Reader r(j);hr(dev->CreatePixelShader(r.p,r.size(),nullptr,&ptr),"Pixel shader");};
        vs(103,bodyVS);ps(104,bodyPS);vs(105,shadeVS);ps(106,shadePS);vs(107,backVS);ps(108,backPS);
        D3D11_INPUT_ELEMENT_DESC el[]={
            {"BLENDWEIGHT",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"BLENDWEIGHT",1,DXGI_FORMAT_R32G32B32A32_FLOAT,0,16,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"BLENDWEIGHT",2,DXGI_FORMAT_R32G32B32A32_FLOAT,0,32,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"BLENDWEIGHT",3,DXGI_FORMAT_R32G32B32A32_FLOAT,0,48,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"BLENDINDICES",0,DXGI_FORMAT_R8G8B8A8_UINT,0,64,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"NORMAL",0,DXGI_FORMAT_R32G32B32_FLOAT,0,68,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",0,DXGI_FORMAT_R32G32_FLOAT,0,80,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",1,DXGI_FORMAT_R32_FLOAT,0,88,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",2,DXGI_FORMAT_R32G32B32A32_FLOAT,0,92,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",3,DXGI_FORMAT_R32G32B32_FLOAT,0,108,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",4,DXGI_FORMAT_R32G32B32_FLOAT,0,120,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",5,DXGI_FORMAT_R32G32B32_FLOAT,0,132,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",6,DXGI_FORMAT_R32G32B32_FLOAT,0,144,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",7,DXGI_FORMAT_R32G32B32_FLOAT,0,156,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",8,DXGI_FORMAT_R32G32B32_FLOAT,0,168,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",9,DXGI_FORMAT_R32G32B32_FLOAT,0,180,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",10,DXGI_FORMAT_R32G32B32_FLOAT,0,192,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"TEXCOORD",11,DXGI_FORMAT_R32G32B32_FLOAT,0,204,D3D11_INPUT_PER_VERTEX_DATA,0}};
        onStartup();vs(109,stoneVS);ps(110,stonePS);
        D3D11_INPUT_ELEMENT_DESC e[]={
          {"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
          {"NORMAL",0,DXGI_FORMAT_R32G32B32_FLOAT,0,12,D3D11_INPUT_PER_VERTEX_DATA,0},
          {"COLOR",0,DXGI_FORMAT_R32G32B32_FLOAT,0,24,D3D11_INPUT_PER_VERTEX_DATA,0},
          {"TEXCOORD",0,DXGI_FORMAT_R32_FLOAT,0,36,D3D11_INPUT_PER_VERTEX_DATA,0},
          {"TEXCOORD",1,DXGI_FORMAT_R32G32B32_FLOAT,0,40,D3D11_INPUT_PER_VERTEX_DATA,0}};
        Reader pat(109);hr(dev->CreateInputLayout(e,5,pat.p,pat.size(),&tiles));
        Garden yard;total=UINT(yard.data.size());patio=buffer(total*sizeof(Garden::Vertex),D3D11_BIND_VERTEX_BUFFER,yard.data.data());
        Reader code(103);
        hr(dev->CreateInputLayout(el,UINT(size(el)),code.p,code.size(),&layout),"Rig layout");
        light=surface(768,768,DXGI_FORMAT_R8_UNORM,D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE,1);
        hr(dev->CreateRenderTargetView(light.Get(),nullptr,&shadow));
        hr(dev->CreateShaderResourceView(light.Get(),nullptr,&lightview));
    }
    ComPtr<ID3D11Buffer> buffer(UINT size,UINT bind,const void* data=nullptr){
        D3D11_BUFFER_DESC d{};d.ByteWidth=size;d.BindFlags=bind;d.Usage=data?D3D11_USAGE_IMMUTABLE:D3D11_USAGE_DEFAULT;
        D3D11_SUBRESOURCE_DATA init{data,0,0};ComPtr<ID3D11Buffer> out;
        hr(dev->CreateBuffer(&d,data?&init:nullptr,&out));return out;
    }
    ComPtr<ID3D11Texture2D> surface(int width,int height,DXGI_FORMAT format,UINT bind,int samples,bool mips=false){
        D3D11_TEXTURE2D_DESC d{};d.Width=width;d.Height=height;d.MipLevels=mips?0:1;d.ArraySize=1;
        d.Format=format;d.SampleDesc.Count=samples;d.BindFlags=bind;
        if(!bind){d.Usage=D3D11_USAGE_STAGING;d.CPUAccessFlags=D3D11_CPU_ACCESS_READ;}
        if(mips)d.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;
        ComPtr<ID3D11Texture2D> t;hr(dev->CreateTexture2D(&d,nullptr,&t),"Surface");return t;
    }
    ComPtr<ID3D11ShaderResourceView> texture(const void* ptr,u32 bytes){
        ComPtr<IWICStream> stream;hr(wic->CreateStream(&stream));
        hr(stream->InitializeFromMemory((BYTE*)ptr,bytes));
        ComPtr<IWICBitmapDecoder> decoder;hr(wic->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnLoad,&decoder));
        ComPtr<IWICBitmapFrameDecode> frame;hr(decoder->GetFrame(0,&frame));
        ComPtr<IWICFormatConverter> converter;hr(wic->CreateFormatConverter(&converter));
        hr(converter->Initialize(frame.Get(),GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom));
        UINT x,y;hr(converter->GetSize(&x,&y));vector<BYTE> data(size_t(x)*y*4);
        hr(converter->CopyPixels(nullptr,x*4,UINT(data.size()),data.data()));
        auto t=surface(x,y,DXGI_FORMAT_R8G8B8A8_UNORM_SRGB,D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET,1,true);
        ctx->UpdateSubresource(t.Get(),0,nullptr,data.data(),x*4,0);
        ComPtr<ID3D11ShaderResourceView> srv;hr(dev->CreateShaderResourceView(t.Get(),nullptr,&srv));
        ctx->GenerateMips(srv.Get());return srv;
    }
    void resize(int width,int height){
        if((width==w&&height==h)||!width||!height)return;
        w=width;h=height;
        UINT cap=0,zc=0;
        dev->CheckMultisampleQualityLevels(halfFmt,4,&cap);
        dev->CheckMultisampleQualityLevels(DXGI_FORMAT_D24_UNORM_S8_UINT,4,&zc);
        ms=(cap&&zc&&!warp&&w*h<=5100000)?4:1;
        ctx->OMSetRenderTargets(0,nullptr,nullptr);
        overlay.Reset();target.Reset();zbuf.Reset();
        readback.Reset();resolve.Reset();colour.Reset();depth.Reset();
        if(swap)hr(swap->ResizeBuffers(0,w,h,DXGI_FORMAT_UNKNOWN,0),"Window resize");
        resolve=surface(w,h,fmt,D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE,1);
        onShape();
        depth=surface(w,h,DXGI_FORMAT_D24_UNORM_S8_UINT,D3D11_BIND_DEPTH_STENCIL,ms);
        hr(dev->CreateRenderTargetView(colour.Get(),nullptr,&target));
        hr(dev->CreateDepthStencilView(depth.Get(),nullptr,&zbuf));
        ComPtr<IDXGISurface> dx;hr(resolve.As(&dx));
        auto props=D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,D2D1::PixelFormat(fmt,D2D1_ALPHA_MODE_IGNORE),96,96);
        hr(canvas->CreateDxgiSurfaceRenderTarget(dx.Get(),&props,&overlay),"Overlay");
        overlay->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    }
    void mesh(bool cast){
        ctx->IASetInputLayout(layout.Get());
        ctx->VSSetShader(cast?shadeVS.Get():bodyVS.Get(),nullptr,0);
        ctx->PSSetShader(cast?shadePS.Get():bodyPS.Get(),nullptr,0);
        UINT stride=216,offset=0;
        for(auto& d:draws){
            // Royal is the reference donor only. Both shots draw the same body.
            if(&d==&draws[20] || (cast && &d>=&draws[0]+inkBegin))continue;
            ctx->IASetVertexBuffers(0,1,d.vb.GetAddressOf(),&stride,&offset);
            ctx->IASetIndexBuffer(d.ib.Get(),DXGI_FORMAT_R16_UINT,0);
            ctx->VSSetConstantBuffers(2,1,d.info.GetAddressOf());ctx->PSSetConstantBuffers(2,1,d.info.GetAddressOf());
            ctx->PSSetShaderResources(0,1,&d.tex);
            ctx->DrawIndexed(d.n,0,0);
        }
    }
    void picture(const Bank& b,const Stage& world,const Camera& cam,int l,int x,int width,int layout=0,int column=0){
        const auto& a=world.lane[l];Scene s{};Model m{};
        float z=a.camHeight-a.viewDrop;
        float aspect=float(width)/h;
        float az=(cam.az+(cam.fixed?0:cam.follow))*rad;float el=cam.alt*rad;
        float dist=368.f*max(1.f,.693f/aspect)/cam.zoom;
        float center=84.5f+cam.pan+min(27.f,max(0.f,cam.zoom-1.48f)*21.f);
        V targetPos={0,0,z+center};
        V e=targetPos+V{cosf(az)*cosf(el),sinf(az)*cosf(el),sinf(el)}*dist;
        float low=ground+height(e.x+a.pos.x,e.y+a.pos.y);
        e.z=max(e.z,low+2);
        V f=unit(targetPos-e),r=unit(cross(f,{0,0,1})),u=cross(r,f);
        e=e+r*cam.slide;
        float sy=3.45f;
        s.eye={e,0};s.look={f,0};s.right={r,sy/aspect};s.up={u,sy};
        s.stage={a.pos.x,a.pos.y,1.f,clock};
        for(int j=0;j<4;j++)s.spot[j]={a.foot(b,j/2,j%2)-V{a.pos.x,a.pos.y,0},0};
        const bool still=layout>=4;
        s.amb={.01f*dial.weight,still?(layout==4&&dial.trace?2.f:1.f):0.f,cam.grid?1.f:0.f,cam.clay?1.f:0.f};
        s.stage.w=still?1.8f:clock+.6f;
        const auto d=dial.pane(layout,column);
        if(still)s.amb.z=dial.pane(layout,1).at(clock,false).shape;
        auto p=d.at(clock,d.step);
        // Scale about the sole plane, never the camera or the pelvis. The
        // airborne foot trajectory is retained and there is no drift at touchdown.
        float pivot=ground+max(0.f,min({s.spot[0].z,s.spot[1].z,s.spot[2].z,s.spot[3].z})-ground);
        s.morph={p.raw,p.height,.01f*d.body,pivot};
        for(auto& f:s.spot){f.x*=p.height;f.y*=p.height;f.z=pivot+(f.z-pivot)*p.height;}
        float seal=Fire::level(time);
        s.inkFrame=ink.sample(clock);
        s.ritual={still?0.f:time,seal+(seal-pivot)*(p.height-1.f)*smooth(0.f,50.f,seal),still?0.f:amount,fx&&!still?1.f:0.f};
        s.flags={float(parts),dial.yarin7?1.f:0.f,float(inspection),regalia.arrival()};
        b.skin(a.abs,{{0,0,a.pos.z},spun(a.heading)},m.pos,m.normal);
        ctx->UpdateSubresource(scene.Get(),0,nullptr,&s,0,0);
        ctx->UpdateSubresource(palette.Get(),0,nullptr,&m,0,0);
        ctx->VSSetConstantBuffers(0,1,scene.GetAddressOf());ctx->VSSetConstantBuffers(1,1,palette.GetAddressOf());
        ctx->PSSetConstantBuffers(0,1,scene.GetAddressOf());
        ctx->PSSetSamplers(0,1,sampler.GetAddressOf());ctx->PSSetSamplers(1,1,linear.GetAddressOf());
        ID3D11ShaderResourceView* nil=nullptr;ctx->PSSetShaderResources(1,1,&nil);
        D3D11_VIEWPORT vp{0,0,768,768,0,1};
        ctx->RSSetViewports(1,&vp);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->OMSetRenderTargets(1,shadow.GetAddressOf(),nullptr);
        ctx->OMSetBlendState(nullptr,nullptr,~0u);
        const float black[4]={};ctx->ClearRenderTargetView(shadow.Get(),black);mesh(true);
        vp={float(x),0,float(width),float(h),0,1};ctx->RSSetViewports(1,&vp);
        ctx->OMSetRenderTargets(1,target.GetAddressOf(),zbuf.Get());
        ctx->IASetInputLayout(nullptr);
        ctx->PSSetShaderResources(1,1,lightview.GetAddressOf());
        ctx->VSSetShader(backVS.Get(),nullptr,0);ctx->PSSetShader(backPS.Get(),nullptr,0);
        ctx->Draw(3,0);
        if(!still){
            ctx->IASetInputLayout(tiles.Get());UINT bytes=sizeof(Garden::Vertex),start=0;
            ctx->IASetVertexBuffers(0,1,patio.GetAddressOf(),&bytes,&start);
            ctx->VSSetShader(stoneVS.Get(),nullptr,0);ctx->PSSetShader(stonePS.Get(),nullptr,0);ctx->Draw(total,0);
        }
        if(ms>1)ctx->OMSetBlendState(blendAA.Get(),nullptr,~0u);
        mesh(false);
        if(fx&&!still)paintMagic(a,e,r,u);
    }
    void present(){
        if(!swap)return;
        ComPtr<ID3D11Texture2D> t;
        hr(swap->GetBuffer(0,IID_PPV_ARGS(&t)));
        ctx->CopyResource(t.Get(),resolve.Get());hr(swap->Present(1,0),"Display");
    }
    void save(const fs::path& file){
        if(!readback)readback=surface(w,h,fmt,0,1);
        ctx->CopyResource(readback.Get(),resolve.Get());
        D3D11_MAPPED_SUBRESOURCE data;
        hr(ctx->Map(readback.Get(),0,D3D11_MAP_READ,0,&data));
        const bool jpg=file.extension()==L".jpg";
        int bpp=3;vector<BYTE> pixels(size_t(w)*h*bpp);auto ptr=pixels.data();
        for(int y=0;y<h;y++){
            auto row=static_cast<BYTE*>(data.pData)+data.RowPitch*y;
            for(int x=0;x<w;x++,row+=4){*ptr++=row[0];*ptr++=row[1];*ptr++=row[2];}
        }
        ctx->Unmap(readback.Get(),0);
        ComPtr<IWICStream> stream;hr(wic->CreateStream(&stream));
        hr(stream->InitializeFromFilename(file.c_str(),GENERIC_WRITE),"Capture path");
        ComPtr<IWICBitmapEncoder> enc;hr(wic->CreateEncoder(jpg?GUID_ContainerFormatJpeg:GUID_ContainerFormatPng,nullptr,&enc));
        hr(enc->Initialize(stream.Get(),WICBitmapEncoderNoCache));ComPtr<IWICBitmapFrameEncode> frame;
        ComPtr<IPropertyBag2> param;hr(enc->CreateNewFrame(&frame,&param));
        if(jpg){
            PROPBAG2 pb{};pb.pstrName=const_cast<WCHAR*>(L"ImageQuality");VARIANT v{};v.vt=VT_R4;v.fltVal=.957f;param->Write(1,&pb,&v);
        }
        hr(frame->Initialize(param.Get()));hr(frame->SetSize(w,h));
        WICPixelFormatGUID p=GUID_WICPixelFormat24bppBGR;hr(frame->SetPixelFormat(&p));
        hr(frame->WritePixels(h,w*bpp,UINT(pixels.size()),pixels.data()));hr(frame->Commit());hr(enc->Commit());
    }
};

