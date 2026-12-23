#pragma once
#include "Radiance.h"
#include <unordered_map>
namespace psq::atelier {
// BodySlide commonly deletes body vertices which were covered in the NIF.
// Derive only the missing triangles from that actor's race skin, fit the
// boundary to untouched UVs and extend the local displacement into the gap.
struct SkinPatch {
    std::vector<Bind> points;
    std::vector<uint16_t> compact;
    static uint32_t key(const Bind& v){return packHalf(v.u)|(uint32_t(packHalf(v.v))<<16);}
    bool fit(const Mesh& full,const Mesh* partial){
        points.clear();compact.clear();
        if(full.points.empty()||full.points.size()>65535||full.tri.empty())return false;
        if(partial&&partial->points.size()>=full.points.size()*.985f&&
           partial->tri.size()>=full.tri.size()*.985f)return true;
        const size_t n=full.points.size();
        std::vector<Vec> delta(n);
        std::vector<uint8_t> direct(n);
        size_t anchors=0;
        if(partial&&!partial->points.empty()){
            std::unordered_multimap<uint32_t,const Bind*> uv;
            uv.reserve(partial->points.size());
            for(auto& p:partial->points)uv.emplace(key(p),&p);
            for(size_t i=0;i<n;++i){
                auto& a=full.points[i];
                auto [it,last]=uv.equal_range(key(a));
                float closest=12*12;
                for(;it!=last;++it){
                    auto diff=it->second->p-a.p;
                    float d=dot(diff,diff);
                    if(d<closest){closest=d;delta[i]=diff;direct[i]=1;}
                }
                anchors+=direct[i];
            }
            if(anchors>=n*.995f)return true;
        }
        // Never stitch an unrelated UV layout to the body. With no compatible
        // surface, use only the actor race skin with its natural lighting.
        if(anchors<n/25){std::fill(direct.begin(),direct.end(),uint8_t(0));std::fill(delta.begin(),delta.end(),Vec{});anchors=0;}
        if(anchors){
            // Multi-source diffusion along actual surface connectivity prevents
            // a breast/forearm or thigh/hand pulling an unrelated patch.
            std::vector<uint8_t> valid=direct;
            std::vector<Vec> sums(n);
            std::vector<unsigned> count52(n);
            std::vector<unsigned> replace;
            for(unsigned pass=0;pass<18;++pass){
                replace.clear();
                auto give=[&](unsigned a,unsigned b){
                    if(!valid[a]&&valid[b]){
                        if(!count52[a])replace.push_back(a);
                        sums[a]+=delta[b];++count52[a];
                    }
                };
                for(size_t i=0;i<full.tri.size();i+=3){
                    unsigned a=full.tri[i],b=full.tri[i+1],c=full.tri[i+2];
                    give(a,b);give(a,c);give(b,a);give(b,c);give(c,a);give(c,b);
                }
                if(replace.empty())break;
                for(auto i:replace){delta[i]=sums[i]/float(count52[i]);valid[i]=1;}
            }
        }
        std::vector<uint32_t> remap(n,UINT32_MAX);
        for(size_t i=0;i<full.tri.size();i+=3){
            auto* face=&full.tri[i];
            if(direct[face[0]]&&direct[face[1]]&&direct[face[2]])continue;
            for(int j=0;j<3;++j){
                unsigned v=face[j];auto& index=remap[v];
                if(index==UINT32_MAX){
                    index=unsigned(points.size());
                    auto next=full.points[v];next.p+=delta[v];points.push_back(next);
                }
                compact.push_back(uint16_t(index));
            }
        }
        return true;
    }
};
}
