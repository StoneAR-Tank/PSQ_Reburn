#pragma once
#include "SurfaceData.h"
namespace psq::atelier {
// Split a single torso only for drawing. There is still one armor form,
// one matching ticket, one equip and one restoration. Nothing is fabricated.
struct Panels {
    std::array<Mesh,2> pieces;
    unsigned revision{};
    bool ready{};
    static constexpr float waist=82.70f;
    bool build(const Mesh& source,unsigned current,float z=waist){
        if(revision==current)return ready;
        revision=current;ready=false;
        const size_t n=source.points.size();
        if(n<60||source.tri.size()<300||source.tri.size()%3)return false;
        float low=500,high=-500;
        for(auto& b:source.points){
            low=(std::min)(low,b.p.z);high=(std::max)(high,b.p.z);
        }
        if(low>=z-4.6f||high<=z+5.5f||low<-45.f||high>195.f)return false;
        for(auto& piece:pieces){
            piece.tri.clear();piece.points.clear();piece.remap.assign(n,UINT32_MAX);
        }
        for(size_t i=0;i<source.tri.size();i+=3){
            auto* face=&source.tri[i];
            const float average=(source.points[face[0]].p.z+source.points[face[1]].p.z+source.points[face[2]].p.z)/3;
            auto& target=pieces[average<z];
            for(int k=0;k<3;++k){
                auto x=face[k];
                auto& id=target.remap[x];
                if(id==UINT32_MAX){
                    id=unsigned(target.points.size());target.points.push_back(source.points[x]);
                }
                target.tri.push_back(id);
            }
        }
        auto smallest=(std::min)(pieces[0].tri.size(),pieces[1].tri.size());
        ready=smallest>48&&smallest>source.tri.size()/30;
        return ready;
    }
};
}
