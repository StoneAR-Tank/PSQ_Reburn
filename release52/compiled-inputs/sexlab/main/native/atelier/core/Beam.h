#pragma once
#include "Space.h"
#include "Sample.h"
namespace psq::ritual {
struct Beam {
    Vec source, target, arch;
    float head, gain, impact;
    bool on;
    Vec point(float u)const{
        // Force exact attachment even on math libraries where sin(pi) != 0.
        if(u<=0)return source;
        if(u>=1)return target;
        return mix(source,target,u)+arch*std::sin(u*pi);
    }
};
inline Beam beam(const Frame& frame,Slot slot,int side,Vec source,Vec target,float scale){
    const auto& layer=frame.layer[size_t(slot)];
    const float a=layer.age;
    const float glow=Span{-sheet::flight,-.086f}.smooth(a)*(1-Span{.04f,.18f}.smooth(a));
    const bool on=frame.direction==Direction::Enter && layer.flight>0 && a<.18f;
    const float impact=layer.active?1-Span{.02f,.28f}.smooth(a):0;
    const float z=slot==Slot::Sleeves?6:slot==Slot::Boots?4.8f:7.7f;
    return {source,target,Vec{float(side)*.72f,4.8f,z}*scale,layer.flight,
            on?glow:0.f,on?impact:0.f,on};
}
}
