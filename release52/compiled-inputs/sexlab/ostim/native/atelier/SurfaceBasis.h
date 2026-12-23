#pragma once
#include "SurfaceData.h"
namespace psq::atelier {
// The private SE pages carry full vertex attributes. The tangent frame of a
// cropped surface is derived once in bind space. Each exposed frame then needs
// just the same pose matrices as the corresponding missing vertices.
struct SurfaceBasis {
    struct Axis {Vec n{},t{},b{};};
    std::vector<Axis> axes;
    static Vec normalize(Vec a,Vec fallback){
        auto l=dot(a,a);
        return std::isfinite(l)&&l>1.e-11f?a/std::sqrt(l):fallback;
    }
    static Vec perpendicular(Vec n){
        return normalize(cross(n,std::abs(n.z)<.87f?axisZ:Vec{0,1,0}),Vec{1,0,0});
    }
    bool prepare(const std::vector<Bind>& points,const std::vector<uint16_t>& indices){
        axes.clear();
        if(points.empty()||indices.empty()||indices.size()%3)return false;
        axes.resize(points.size());
        for(size_t i=0;i<indices.size();i+=3){
            unsigned a=indices[i],b=indices[i+1],c=indices[i+2];
            if((std::max)({a,b,c})>=points.size()){axes.clear();return false;}
            const auto& v=points[a];
            auto p=points[b].p-v.p,q=points[c].p-v.p;
            auto n=cross(p,q);
            float x=points[b].u-v.u,y=points[b].v-v.v,z=points[c].u-v.u,w=points[c].v-v.v;
            float det=x*w-y*z;
            if(!std::isfinite(dot(n,n)+det)){axes.clear();return false;}
            Vec t{},s{};
            if(std::abs(det)>1.e-10f){
                t=(p*w-q*y)/det;
                s=(q*x-p*z)/det;
            }
            for(auto k:{a,b,c}){axes[k].n+=n;axes[k].t+=t;axes[k].b+=s;}
        }
        for(auto& a:axes){
            a.n=normalize(a.n,axisZ);
            a.t=normalize(a.t-a.n*dot(a.n,a.t),perpendicular(a.n));
            a.b=cross(a.n,a.t)*(dot(cross(a.n,a.t),a.b)<0?-1.f:1.f);
        }
        return true;
    }
    static uint32_t pack(Vec a,float last){
        return rgba(a.x*.5f+.5f,a.y*.5f+.5f,a.z*.5f+.5f,last*.5f+.5f);
    }
    // Skyrim stores the bitangent in position.w / normal.w / tangent.w.
    static Packed vertex(Vec pos,const Bind& v,const Axis& in,const Transform* rig){
        Vec n{},t{};
        for(int i=0;i<4;++i)if(v.weight[i]>0.f){
            auto& m=rig[v.joint[i]];
            auto rotate=[&](Vec a){return Vec{dot(m.x,a),dot(m.y,a),dot(m.z,a)}*v.weight[i];};
            n+=rotate(in.n);t+=rotate(in.t);
        }
        n=normalize(n,in.n);t=normalize(t-n*dot(n,t),perpendicular(n));
        auto b=cross(n,t)*(dot(cross(in.n,in.t),in.b)<0?-1.f:1.f);
        Packed dst(pos,v.u,v.v,0xffffffffu);
        dst.bitangent=b.x;dst.normal=pack(n,b.y);dst.tangent=pack(t,b.z);
        return dst;
    }
};
}
