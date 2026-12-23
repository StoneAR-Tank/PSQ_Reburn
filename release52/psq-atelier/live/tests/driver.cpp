#ifndef ATELIER_DRIVER_REX
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <d3d11.h>
#pragma comment(lib,"d3d11.lib")
#define ATELIER_SDK_TEST
#endif
#include "atelier/Gpu.h"
#include <iostream>
#include <cassert>
#include <chrono>
#include <thread>

using namespace psq::atelier;
// Allocate only an off-screen device. No SKSE process or injection involved.
int main(){
    gpu::Pipe pipe;
    unsigned flags=0;
    D3D_FEATURE_LEVEL level{};
    const auto open=[&](D3D_DRIVER_TYPE backend){
        return ::D3D11CreateDevice(nullptr,backend,nullptr,flags,nullptr,0,
                7,&pipe.dev,&level,&pipe.ctx)>=0;
    };
    bool hardware=open(D3D_DRIVER_TYPE_HARDWARE);
    if(!hardware&&!open(D3D_DRIVER_TYPE_WARP))return 2;
    std::cout<<"D3D11 "<<(hardware?"hardware":"WARP")<<" feature "<<std::hex<<level<<std::dec<<std::endl;
    size_t bytes=0,rounds=0;
    for(unsigned i=0;i<PageBudget::total;++i){
        auto page=PageBudget::limits(i);
        ID3D11Buffer* v{};ID3D11Buffer* k{};
        assert(pipe.create(v,64,false)&&pipe.create(k,12,true));
        auto oldV=v,oldI=k;
        gpu::Channel channel;
        for(int cycle=0;cycle<3;++cycle){
            assert(channel.attach(pipe,v,k,page));
            assert(oldV!=v&&oldI!=k&&gpu::size(v)==32*page.v&&gpu::size(k)==6*page.t);
            Stream pageData{};
            for(unsigned n=0;n<page.v;++n)pageData.vertices.emplace_back(Vec{float(n),float(i),float(cycle)},.3f,.7f,0xbbeeffaa);
            for(unsigned n=0;n<page.t;++n)pageData.tri(n%page.v,(n+1)%page.v,(n+2)%page.v);
            for(int r=0;r<4;++r){
                pageData.vertices[0].color+=1u;
                assert(channel.send(pipe,pageData));
                bytes+=32*page.v+6*page.t;++rounds;
            }
            gpu::Snapshot sv,si;
            assert(!sv.poll(pipe,v,page.v*32)&&!si.poll(pipe,k,page.t*6));
            pipe.ctx->Flush(); // Test fixture only. The plugin never calls Flush.
            const uint8_t *gotV{},*gotI{};
            for(int step=0;step<2000&&(!gotV||!gotI);++step){
                gotV=sv.poll(pipe,v,page.v*32);
                gotI=si.poll(pipe,k,page.t*6);
                if(!gotV||!gotI)std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            assert(gotV&&gotI&&!std::memcmp(gotV,pageData.vertices.data(),page.v*32)&&
                !std::memcmp(gotI,pageData.indices.data(),page.t*6));
            pageData.tri(0,1,2);assert(!channel.send(pipe,pageData));
            channel.detach(v,k);assert(v==oldV&&k==oldI);
        }
        oldV->Release();oldI->Release();
    }
    pipe.ctx->ClearState();pipe.ctx->Release();pipe.dev->Release();
    std::cout<<"verified "<<rounds<<" updates, "<<bytes<<" bytes, "<<PageBudget::total*3<<" full roundtrips, pointer restore, capacity rejects\n";
}
