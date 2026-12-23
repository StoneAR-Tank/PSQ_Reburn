#pragma once
#include "core/Space.h"
#include "core/Sample.h"
#include "SurfaceCut.h"
#include "Visibility.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <limits>
#include <vector>
#include <span>

namespace psq::atelier {
using namespace psq::ritual;
namespace cue=psq::ritual::sheet;
inline bool usable(Vec a){return std::isfinite(dot(a,a))&&dot(a,a)<4.e6f;}
inline constexpr float saturate(float x){return (std::clamp)(x,0.f,1.f);}
inline float sq(float x){return x*x;}
inline float bell(float x){return 1.f/sq(1.f+x*x);}
inline float ease(float a,float b,float t){return Span{a,b}.smooth(t);}
inline float unpackHalf(std::uint16_t a){
    unsigned exponent=(a>>10)&31, m=a&1023;
    if(exponent==31)return std::numeric_limits<float>::quiet_NaN();
    const float v=exponent?std::bit_cast<float>(((exponent+112)<<23)|(m<<13)):m*(1.f/16777216.f);
    return a&32768?-v:v;
}
inline std::uint16_t packHalf(float f){
    auto b=std::bit_cast<uint32_t>(f);
    auto sign=(b>>16)&0x8000u;
    b&=0x7fffffffu;
    if(b>=0x477fe000)return static_cast<uint16_t>(sign|0x7bff);
    if(b<0x38800000)return static_cast<uint16_t>(sign|unsigned(std::abs(f)*16777216.f+.5f));
    return static_cast<uint16_t>(sign|((b-0x38000000+0x1000)>>13));
}
inline std::uint32_t rgba(float r,float g,float b,float a){
    auto val=[](float x){return uint32_t(255.f*saturate(x)+.5f);};
    return val(r)|(val(g)<<8)|(val(b)<<16)|(val(a)<<24);
}
struct Packed {
    Vec pos;
    float bitangent=-1;
    uint16_t u{},v{};
    uint32_t normal=0x80ff8080,tangent=0x8080ff80,color=0xffffffff;
    Packed()=default;
    Packed(Vec p,float s,float t,uint32_t c):pos(p),u(packHalf(s)),v(packHalf(t)),color(c){}
};
static_assert(sizeof(Packed)==32 && offsetof(Packed,color)==28);
struct Stream {
    std::vector<Packed> vertices;
    std::vector<uint16_t> indices;
    void clear(){vertices.clear();indices.clear();}
    bool room(size_t nv,size_t nt)const{
        return vertices.size()+nv<=65000 && indices.size()+3*nt<=3*65000;
    }
    void tri(unsigned a,unsigned b,unsigned c){
        indices.push_back(uint16_t(a));indices.push_back(uint16_t(b));indices.push_back(uint16_t(c));
    }
    void quad(Vec a,Vec b,Vec c,Vec d,uint32_t x,uint32_t y){
        if(!room(4,2))return;
        unsigned i=static_cast<unsigned>(vertices.size());
        vertices.emplace_back(a,0.f,0.f,x);vertices.emplace_back(b,1.f,0.f,x);
        vertices.emplace_back(c,1.f,1.f,y);vertices.emplace_back(d,0.f,1.f,y);
        tri(i,i+1,i+2);tri(i,i+2,i+3);
    }
    void diamond(Vec p,Vec u,Vec v,uint32_t c){
        quad(p+u,p+v,p-u,p-v,c,c);
    }
    void line(Vec p,Vec q,float width,uint32_t a,uint32_t b){
        auto x=q-p;
        if(dot(x,x)<.0001f)return;
        Vec n=unit(x);
        Vec y=unit(cross(n,std::abs(n.z)<.87f?Vec{0,0,1}:Vec{0,1,0}))*width;
        Vec z=cross(n,y);
        quad(p-y,p+y,q+y,q-y,a,b);
        quad(p-z,p+z,q+z,q-z,a,b);
    }
};
struct Bind {
    Vec p;
    float u{},v{};
    std::array<uint16_t,4> joint{};
    std::array<float,4> weight{};
    float grain{};
    float alpha=1;
};
struct Raw {
    const std::uint8_t* data{};
    unsigned n{},stride{},uv{},skin{},color{};
    bool valid()const{
        return data && n && n<=65536 && stride>=20 && stride<=80 &&
            uv>=16 && uv<=stride-4 && (!color||(color>=uv+4&&color<=stride-4)) &&
            (!skin||(skin>=uv+4&&skin<=stride-12&&(!color||color+4<=skin)));
    }
    template<class T>static T read(const uint8_t* p){T a;std::memcpy(&a,p,sizeof(T));return a;}
    bool decode(Bind& a,uint32_t i,std::span<const uint16_t> palette,unsigned joints)const{
        if(!valid()||i>=n)return false;
        auto* p=data+stride*i;
        a.p=read<Vec>(p);
        a.u=unpackHalf(read<uint16_t>(p+uv));a.v=unpackHalf(read<uint16_t>(p+uv+2));
        if(!usable(a.p)||!std::isfinite(a.u+a.v))return false;
        a.alpha=color?float(p[color+3])/255.f:1.f;
        a.weight={};a.joint={};
        if(skin){
            float sum=0;
            for(int j=0;j<4;++j){
                float w=unpackHalf(read<uint16_t>(p+skin+2*j));
                if(!(w>=0.f&&w<=1.005f))return false;
                if(w<1.e-6f)continue;
                unsigned idx=p[skin+8+j];
                if(idx>=palette.size()||palette[idx]>=joints)return false;
                a.joint[j]=palette[idx];a.weight[j]=w;sum+=w;
            }
            if(!(sum>.86f&&sum<1.14f))return false;
            for(float& w:a.weight)w/=sum;
        }else a.weight[0]=1;
        using V=run::Visibility;
        a.grain=(V::noise(a.p,.38f)-.5f)*3.2f+(V::noise(a.p,1.35f)-.5f)*1.6f+(V::noise(a.p,.115f)-.5f)*4.f;
        return true;
    }
};
// Only referenced vertices enter a part. Skin indices belong to this
// partition's palette even if two partitions use the same vertex store.
struct Mesh {
    std::vector<Bind> points;
    std::vector<std::uint32_t> tri;
    std::vector<unsigned> remap;
    bool append(const Raw& raw,std::span<const uint16_t> indices,std::span<const uint16_t> palette,
                unsigned joints,std::span<const uint16_t> vmap={}){
        if(!joints||!raw.valid()||indices.size()%3||indices.empty()||tri.size()+indices.size()>3*180000)return false;
        remap.assign(raw.n,UINT32_MAX);
        const auto start=points.size(),base=tri.size();
        auto fail=[&](){points.resize(start);tri.resize(base);return false;};
        for(uint32_t original:indices){
            if(!vmap.empty()){
                if(original>=vmap.size())return fail();
                original=vmap[original];
            }
            if(original>=raw.n)return fail();
            auto& dst=remap[original];
            if(dst==UINT32_MAX){
                if(points.size()>=130000)return fail();
                dst=uint32_t(points.size());
                if(!raw.decode(points.emplace_back(),original,palette,joints))return fail();
            }
            tri.push_back(dst);
        }
        return true;
    }
};
struct Transform {
    Vec x{1,0,0},y{0,1,0},z{0,0,1},p{};
    Vec operator()(Vec v)const{return {dot(v,x)+p.x,dot(v,y)+p.y,dot(v,z)+p.z};}
    bool valid()const{return usable(x)&&usable(y)&&usable(z)&&usable(p);}
};
inline Vec pose(const Bind& v,const Transform* transform){
    Vec w=transform[v.joint[0]](v.p)*v.weight[0];
    for(int i=1;i<4;++i)if(v.weight[i]>0)w+=transform[v.joint[i]](v.p)*v.weight[i];
    return w;
}
}
