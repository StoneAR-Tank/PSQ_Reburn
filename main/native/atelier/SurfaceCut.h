#pragma once
#include "core/Space.h"
#include <span>
#include <type_traits>
#include <cstddef>
#include <array>
#include <vector>
#include <cstdint>
#include <cmath>
namespace psq::ritual::run {
// Alternative for hosts that cannot apply the fragment program to Skyrim's
// lighting material. The input is a deformed copy. No engine material is edited.
struct Vertex {
    Vec p,n;
    float u,v;
    float field;
    float alpha=1;
};
struct Slice {
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
    void clear(){vertices.clear();indices.clear();}
};
class Cutter {
    std::vector<std::uint32_t> map;
    static Vertex crossing(const Vertex& a,const Vertex& b){
        const float t=a.field/(a.field-b.field);
        return {mix(a.p,b.p,t),unit(mix(a.n,b.n,t)),mix(a.u,b.u,t),mix(a.v,b.v,t),0,mix(a.alpha,b.alpha,t)};
    }
    static bool valid(const Vertex& v){
        return std::isfinite(dot(v.p,v.p))&&std::isfinite(dot(v.n,v.n))&&
            std::isfinite(v.u)&&std::isfinite(v.v)&&std::isfinite(v.alpha)&&std::abs(v.field)<1.e20f;
    }
public:
    // Keep field >= 0. Work remains bounded by the input triangle count.
    template<class Edge=std::nullptr_t>
    bool cut(std::span<const Vertex> vertices,std::span<const std::uint32_t> tri,Slice& out,Edge emit=nullptr){
        using Index=std::uint32_t;
        out.clear();
        if(tri.size()%3 || tri.size()>3*1024*1024 || vertices.size()>1024*1024)return false;
        if(!std::all_of(vertices.begin(),vertices.end(),valid))return false;
        if(!std::all_of(tri.begin(),tri.end(),[&](Index v){return v<vertices.size();}))return false;
        map.assign(vertices.size(),UINT32_MAX);
        out.vertices.reserve(vertices.size());
        out.indices.reserve(tri.size());
        auto keep=[&](Index n){
            if(map[n]==UINT32_MAX){
                map[n]=Index(out.vertices.size());
                out.vertices.push_back(vertices[n]);
            }
            return map[n];
        };
        for(size_t i=0;i<tri.size();i+=3){
            // Strict inequalities keep exact boundary hits on the original edge path.
            const auto a0=tri[i],a1=tri[i+1],a2=tri[i+2];
            const auto f0=vertices[a0].field,f1=vertices[a1].field,f2=vertices[a2].field;
            if(f0<0 && f1<0 && f2<0)continue;
            if(f0>0 && f1>0 && f2>0){
                out.indices.push_back(keep(a0));
                out.indices.push_back(keep(a1));
                out.indices.push_back(keep(a2));
                continue;
            }
            Index face[4]{};
            size_t used=0;
            for(size_t j=0;j<3;++j){
                const Index ia=tri[i+j],ib=tri[i+(j+1)%3];
                const auto& a=vertices[ia];const auto& b=vertices[ib];
                if(a.field>=0)face[used++]=keep(ia);
                if((a.field<0&&b.field>0)||(a.field>0&&b.field<0)){
                    face[used++]=Index(out.vertices.size());
                    out.vertices.push_back(crossing(a,b));
                }
            }
            if constexpr(!std::is_same_v<Edge,std::nullptr_t>){
                if(used>=3){
                    Index first=UINT32_MAX;
                    for(size_t j=0;j<used;++j)if(out.vertices[face[j]].field==0){
                        if(first==UINT32_MAX)first=face[j];
                        else{emit(out.vertices[first].p,out.vertices[face[j]].p);break;}
                    }
                }
            }
            for(size_t j=2;j<used;++j){
                out.indices.push_back(face[0]);out.indices.push_back(face[j-1]);out.indices.push_back(face[j]);
            }
        }
        return true;
    }
};
}
