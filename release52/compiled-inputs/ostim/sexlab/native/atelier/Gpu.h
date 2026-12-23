#pragma once
#include "Capacity.h"
#include "Fabric.h"
// The isolated D3D test uses the Windows SDK. The plugin uses the exact
// matching COM interfaces and enumerators supplied by CommonLib.
namespace psq::atelier {
namespace gpu {
#ifndef ATELIER_SDK_TEST
using namespace REX::W32;
#endif
inline unsigned size(ID3D11Buffer* b){
    if(!b)return 0;
    D3D11_BUFFER_DESC desc{};b->GetDesc(&desc);
#ifdef ATELIER_SDK_TEST
    return desc.ByteWidth;
#else
    return desc.byteWidth;
#endif
}
inline void* target(const D3D11_MAPPED_SUBRESOURCE& mapped){
#ifdef ATELIER_SDK_TEST
    return mapped.pData;
#else
    return mapped.data;
#endif
}
struct Pipe {
    ID3D11Device* dev{};
    ID3D11DeviceContext* ctx{};
    explicit operator bool()const{return dev&&ctx;}
    bool create(ID3D11Buffer*& out,std::uint32_t bytes,bool index)const{
        if(!dev||!bytes||out)return false;
        D3D11_BUFFER_DESC desc{bytes,D3D11_USAGE_DYNAMIC,
            uint32_t(index?D3D11_BIND_INDEX_BUFFER:D3D11_BIND_VERTEX_BUFFER),D3D11_CPU_ACCESS_WRITE,0,0};
        return dev->CreateBuffer(&desc,nullptr,&out)>=0 && out;
    }
    bool write(ID3D11Buffer* buffer,const void* src,size_t bytes)const{
        if(!ctx||!buffer||!bytes)return false;
        D3D11_MAPPED_SUBRESOURCE mapped{};
        if(ctx->Map(buffer,0,D3D11_MAP_WRITE_DISCARD,0,&mapped)<0)return false;
        if(auto* dst=target(mapped))std::memcpy(dst,src,bytes);
        ctx->Unmap(buffer,0);return target(mapped)!=nullptr;
    }
};
// Exactly one pair is owned here. While attached the old handles are held
// in reserve. No AddRef/Release on any borrowed buffer, shader or mesh.
class Channel {
    ID3D11Buffer *newV{},*newI{},*priorV{},*priorI{};
    PageBudget::Limits capacity{};
public:
    Channel()=default;Channel(const Channel&)=delete;Channel& operator=(const Channel&)=delete;
    bool attach(const Pipe& pipe,ID3D11Buffer*& v,ID3D11Buffer*& i,PageBudget::Limits limit){
        if(newV||newI)return newV&&newI&&newV==v&&newI==i;
        if(!pipe||!v||!i||!limit.v||!limit.t||limit.v>65535||limit.t>65535)return false;
        if(!pipe.create(newV,limit.v*32,false)||!pipe.create(newI,limit.t*6,true)){
            if(newV)newV->Release();
            if(newI)newI->Release();
            newV=newI=nullptr;return false;
        }
        priorV=v;priorI=i;v=newV;i=newI;capacity=limit;
        return true;
    }
    bool send(const Pipe& pipe,const Stream& s)const{
        return newV&&newI&&!s.indices.empty()&&s.indices.size()%3==0&&s.vertices.size()<=capacity.v&&
            s.indices.size()<=capacity.t*3u&&pipe.write(newV,s.vertices.data(),s.vertices.size()*sizeof(Packed))&&
            pipe.write(newI,s.indices.data(),s.indices.size()*sizeof(uint16_t));
    }
    void detach(ID3D11Buffer*& v,ID3D11Buffer*& i){
        if(!newV&&!newI)return;
        if(newV&&v==newV){v=priorV;newV->Release();}
        if(newI&&i==newI){i=priorI;newI->Release();}
        priorV=priorI=newV=newI=nullptr;capacity={};
    }
};
// Rare GPU-only rigid/skin data. Snapshot once, map on a later task.
// Never Flush, wait on the driver or copy a whole texture.
class Snapshot {
    ID3D11Buffer* copy{};
    const ID3D11Buffer* source{};
    unsigned copied{};
    std::vector<uint8_t> data;
public:
    Snapshot()=default;Snapshot(const Snapshot&)=delete;Snapshot& operator=(const Snapshot&)=delete;
    ~Snapshot(){if(copy)copy->Release();}
    const uint8_t* poll(const Pipe& pipe,ID3D11Buffer* b,unsigned bytes){
        if(!b||!bytes||!pipe)return nullptr;
        if(source==b&&data.size()>=bytes)return data.data();
        if(copy&&(source!=b||bytes>copied)){copy->Release();copy=nullptr;}
        if(!copy){
            auto sizeInBytes=size(b);
            if(bytes>sizeInBytes||sizeInBytes>8u*1024*1024)return nullptr;
            D3D11_BUFFER_DESC desc{sizeInBytes,D3D11_USAGE_STAGING,0,D3D11_CPU_ACCESS_READ,0,0};
            if(pipe.dev->CreateBuffer(&desc,nullptr,&copy)<0||!copy)return nullptr;
            source=b;copied=sizeInBytes;data.clear();
            pipe.ctx->CopyResource(copy,b);
            return nullptr;
        }
        if(size_t(bytes)>data.capacity())data.reserve(bytes);
        D3D11_MAPPED_SUBRESOURCE mapped{};
        if(pipe.ctx->Map(copy,0,D3D11_MAP_READ,D3D11_MAP_FLAG_DO_NOT_WAIT,&mapped)<0)return nullptr;
        if(target(mapped)){
            data.resize(bytes);std::memcpy(data.data(),target(mapped),bytes);
        }
        pipe.ctx->Unmap(copy,0);copy->Release();copy=nullptr;
        return data.empty()?nullptr:data.data();
    }
};
} // gpu
} // psq::atelier
