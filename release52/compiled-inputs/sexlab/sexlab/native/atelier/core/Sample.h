#pragma once
#include "CueSheet.h"
namespace psq::ritual {
struct Layer {
    float flight{}, age{}, weave{}, reveal{};
    bool active{};
};
struct Frame {
    Direction direction;
    float time{}, ignition{}, strip{}, morph{}, ring{}, spread{}, redress{};
    PerSlot<Layer> layer{};
};
inline Frame sample(Direction d,float t,Mask enabled=all){
    using namespace sheet;
    Frame f{d,std::clamp(t,0.f,length(d))};
    t=f.time;
    bool enter=d==Direction::Enter;
    if(enter){
        f.ignition=ignition.smooth(t);
        f.strip=strip.linear(t);
        f.morph=transition.smooth(t);
        f.ring=descent.linear(t);
        f.spread=unfold.smooth(t);
    }else{
        f.ignition=1-cooldown.smooth(t);
        f.strip=returnStrip.linear(t);
        f.morph=1-revert.smooth(t);
        f.ring=1-f.strip;
        f.spread=1-Span{.035f,.72f}.smooth(t);
        f.redress=redress.linear(t);
    }
    for(size_t i=0;i<count;++i){
        if(!(enabled&(1u<<i))) continue;
        Layer &l=f.layer[i];
        if(enter){
            const Contact c=beats[i];
            l.age=t-c.strike;
            l.flight=Span{c.strike-flight,c.strike}.linear(t);
            l.active=t>=c.strike;
            l.weave=Span{0,c.weave}.linear(l.age);
            l.reveal=Span{0,c.crackTime}.linear(t-c.shatter);
        }else{
            l.active=t<returnStrip.end;
            l.weave=1;
            l.reveal=1-returnLight.smooth(t);
        }
    }
    return f;
}
// Ring height remains monotonic. Bolts independently target moving wrists etc.
// u is normalized against the live sole-to-crown height and may exceed one.
inline float ringHeight(const Frame& f){
    if(f.direction==Direction::Restore) return (1-f.ring)*1.15f-.055f;
    constexpr auto p=[]{
        std::array<float,count+2> times{};
        times.front()=sheet::descent.start; times.back()=sheet::descent.end;
        for(size_t i=0;i<count;++i)times[i+1]=sheet::beats[i].strike;
        return times;
    }();
    constexpr float z[]{1.10f,.976f,.833f,.715f,.624f,.453f,.134f,-.043f};
    static_assert(sizeof(z)/sizeof(*z)==p.size());
    auto t=std::clamp(f.time,p.front(),p.back());
    for(int k=0;k<7;++k)if(t<=p[k+1]){
        const int a=k?k-1:0,b=k<6?k+2:7;
        const float dt=p[k+1]-p[k],u=(t-p[k])/dt;
        const float d0=dt*(z[k+1]-z[a])/(p[k+1]-p[a]);
        const float d1=dt*(z[b]-z[k])/(p[b]-p[k]);
        return z[k]+(z[k+1]-z[k])*(3-2*u)*u*u+u*(1-u)*((1-u)*d0-u*d1);
    }
    return z[7];
}
}
