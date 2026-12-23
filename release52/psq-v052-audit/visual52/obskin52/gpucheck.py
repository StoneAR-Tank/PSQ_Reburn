from pathlib import Path
s=Path('vram.cpp').read_text()
add=r'''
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
'''
Path('sample.cpp').write_text('#include <d3dcompiler.h>\n'.join(s.split('#include <wrl/client.h>')).replace('#include <d3dcompiler.h>','#include <d3dcompiler.h>\n#include <wrl/client.h>').replace(' views.clear();',add+' views.clear();'))
exec(Path('vram.py').read_text().replace('vram.cpp','sample.cpp').replace("'dxgi.lib'","'d3dcompiler.lib','dxgi.lib'"))
