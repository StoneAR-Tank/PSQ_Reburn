#define NOMINMAX
#include <d3d11.h>
#include <dxgi1_4.h>
#include <d3dcompiler.h>
#include <wrl/client.h>

#include <vector>
#include <filesystem>
#include <chrono>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <format>
#include <cassert>
using namespace std;
using Microsoft::WRL::ComPtr;
#define OK(c) do{HRESULT hr=(c);if(FAILED(hr)){cerr<<#c<<" "<<hex<<hr;return 1;}}while(0)
using Clock=chrono::steady_clock;
double ms(Clock::time_point t){return chrono::duration<double,milli>(Clock::now()-t).count();}
void stats(vector<double> v){
 double sum=0;for(double x:v)sum+=x;sort(v.begin(),v.end());cout<<format("sum {:.2f} mean {:.3f} p95 {:.3f} max {:.3f} ms ",sum,sum/v.size(),v[(v.size()*95-1)/100],v.back());
}
int wmain(int argc,wchar_t** argv){
 ComPtr<IDXGIFactory1> f;OK(CreateDXGIFactory1(IID_PPV_ARGS(&f)));
 ComPtr<IDXGIAdapter1> a;DXGI_ADAPTER_DESC1 info{};
 for(UINT i=0;;i++){OK(f->EnumAdapters1(i,a.ReleaseAndGetAddressOf()));a->GetDesc1(&info);if(info.VendorId==0x10DE)break;}
 ComPtr<IDXGIAdapter3> gpu;OK(a.As(&gpu));
 ComPtr<ID3D11Device> d;ComPtr<ID3D11DeviceContext> ctx;
 OK(D3D11CreateDevice(a.Get(),D3D_DRIVER_TYPE_UNKNOWN,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&d,nullptr,&ctx));
 auto mem=[&](){DXGI_QUERY_VIDEO_MEMORY_INFO x{};assert(SUCCEEDED(gpu->QueryVideoMemoryInfo(0,DXGI_MEMORY_SEGMENT_GROUP_LOCAL,&x)));return double(x.CurrentUsage)/1048576;};
 ComPtr<ID3D11Query> event;D3D11_QUERY_DESC desc{D3D11_QUERY_EVENT,0};OK(d->CreateQuery(&desc,&event));
 auto sync=[&](){ctx->End(event.Get());ctx->Flush();while(ctx->GetData(event.Get(),nullptr,0,0)==S_FALSE)Sleep(1);};
 sync();auto start=mem();cout<<"Initial MiB "<<start<<endl;
 vector<ComPtr<ID3D11ShaderResourceView>> views;
 vector<char> buf(1048576);
 for(int j=1;j<argc;j++){
 vector<double> io,create,total;size_t bytes=0;auto before=mem();auto begin=Clock::now();
 for(int i=0;i<50;i++){
 auto tick=Clock::now();
 for(auto id:{"Rank10","Hand04","Face10"}){
 auto t=Clock::now();auto file=filesystem::path(argv[j])/id/format("{:02}.dds",i);
 unsigned h[32];ifstream is(file,ios::binary);is.read((char*)h,128);assert(is&&h[21]==0x35545844&&h[7]<=1&&h[4]*h[3]<=buf.size());
 is.read(buf.data(),h[4]*h[3]);assert(is);is.close();bytes+=h[4]*h[3];io.push_back(ms(t));t=Clock::now();
 D3D11_TEXTURE2D_DESC td{h[4],h[3],1,1,DXGI_FORMAT_BC3_UNORM,{1,0},D3D11_USAGE_IMMUTABLE,D3D11_BIND_SHADER_RESOURCE,0,0};
 D3D11_SUBRESOURCE_DATA sd{buf.data(),4*h[4],0};ComPtr<ID3D11Texture2D> tex;
 OK(d->CreateTexture2D(&td,&sd,&tex));views.emplace_back();OK(d->CreateShaderResourceView(tex.Get(),nullptr,&views.back()));create.push_back(ms(t));}
 total.push_back(ms(tick));
 }
 sync();auto elapsed=ms(begin);
 cout<<"run "<<j<<" payload "<<bytes/1048576.<<" localDelta "<<mem()-before<<" localTotal "<<mem()<<" sync elapsed "<<elapsed<<endl;
 cout<<"read ";stats(io);cout<<"create ";stats(create);cout<<"triplet ";stats(total);cout<<endl;

 const char* source=R"(
 Texture2D tex:register(t0);SamplerState smp:register(s0);
 float4 vert(uint id:SV_VertexID,out float2 uv:TEXCOORD0):SV_POSITION{
 uv=float2((id<<1)&2,id&2);return float4(uv*float2(2,-2)+float2(-1,1),0,1);}
 float4 pix(float4 pos:SV_POSITION,float2 uv:TEXCOORD0):SV_TARGET{
 return float4(1,.56,.72,.64*tex.Sample(smp,uv).a);}
 )";
 ComPtr<ID3DBlob> vs,ps;
 OK(D3DCompile(source,strlen(source),0,0,0,"vert","vs_5_0",0,0,&vs,0));
 OK(D3DCompile(source,strlen(source),0,0,0,"pix","ps_5_0",0,0,&ps,0));
 ComPtr<ID3D11VertexShader> vsh;ComPtr<ID3D11PixelShader> psh;
 OK(d->CreateVertexShader(vs->GetBufferPointer(),vs->GetBufferSize(),nullptr,&vsh));
 OK(d->CreatePixelShader(ps->GetBufferPointer(),ps->GetBufferSize(),nullptr,&psh));
 D3D11_TEXTURE2D_DESC outdesc{512,1024,1,1,DXGI_FORMAT_R8G8B8A8_UNORM,{1,0},D3D11_USAGE_DEFAULT,D3D11_BIND_RENDER_TARGET,0,0};
 ComPtr<ID3D11Texture2D> rt;ComPtr<ID3D11RenderTargetView> rv;
 OK(d->CreateTexture2D(&outdesc,nullptr,&rt));OK(d->CreateRenderTargetView(rt.Get(),nullptr,&rv));
 D3D11_SAMPLER_DESC samp{};samp.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;samp.AddressU=samp.AddressV=samp.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;
 samp.ComparisonFunc=D3D11_COMPARISON_NEVER;samp.MaxLOD=1;
 ComPtr<ID3D11SamplerState> sampler;OK(d->CreateSamplerState(&samp,&sampler));
 D3D11_BLEND_DESC bd{};bd.RenderTarget[0]={TRUE,D3D11_BLEND_SRC_ALPHA,D3D11_BLEND_ONE,D3D11_BLEND_OP_ADD,D3D11_BLEND_ONE,D3D11_BLEND_ZERO,D3D11_BLEND_OP_ADD,15};
 ComPtr<ID3D11BlendState> blend;OK(d->CreateBlendState(&bd,&blend));
 ctx->OMSetBlendState(blend.Get(),nullptr,~0u);
 ctx->OMSetRenderTargets(1,rv.GetAddressOf(),nullptr);ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
 ctx->VSSetShader(vsh.Get(),nullptr,0);ctx->PSSetShader(psh.Get(),nullptr,0);ctx->PSSetSamplers(0,1,sampler.GetAddressOf());
 ComPtr<ID3D11Query> freq,beg,endq;D3D11_QUERY_DESC ts{D3D11_QUERY_TIMESTAMP_DISJOINT,0};
 OK(d->CreateQuery(&ts,&freq));ts.Query=D3D11_QUERY_TIMESTAMP;OK(d->CreateQuery(&ts,&beg));OK(d->CreateQuery(&ts,&endq));
 vector<double> samples;
 for(int pass=0;pass<12;pass++){
 ctx->Begin(freq.Get());ctx->End(beg.Get());
 for(int i=0;i<150;i++){
 D3D11_VIEWPORT vp{0,0,i%3?256.f:512.f,i%3?256.f:1024.f,0,1};
 ctx->RSSetViewports(1,&vp);ctx->PSSetShaderResources(0,1,views[i].GetAddressOf());ctx->Draw(3,0);}
 ctx->End(endq.Get());ctx->End(freq.Get());sync();
 D3D11_QUERY_DATA_TIMESTAMP_DISJOINT q{};UINT64 lo=0,hi=0;
 OK(ctx->GetData(freq.Get(),&q,sizeof q,0));OK(ctx->GetData(beg.Get(),&lo,sizeof lo,0));OK(ctx->GetData(endq.Get(),&hi,sizeof hi,0));
 if(pass&&!q.Disjoint&&q.Frequency)samples.push_back(1000.*(hi-lo)/q.Frequency/50.);
 }
 assert(samples.size());cout<<"GPU 3 draws ";stats(samples);cout<<endl;
 views.clear();ctx->ClearState();sync();Sleep(150);cout<<"released "<<mem()<<endl;
 }
}
