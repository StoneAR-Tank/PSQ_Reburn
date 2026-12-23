#define NOMINMAX
#include <d3d11.h>
#include <dxgi1_4.h>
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
 views.clear();ctx->ClearState();sync();Sleep(150);cout<<"released "<<mem()<<endl;
 }
}
