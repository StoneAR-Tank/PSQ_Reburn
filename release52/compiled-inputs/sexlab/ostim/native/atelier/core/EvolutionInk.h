#pragma once
#include "Sample.h"

namespace psq::ritual::ink {
// Region order follows the live InkPulse flow tracks, not biped slot indices.
enum Region : size_t { Body, Hands, Face, Regions };
using Assets=std::array<int,Regions>;
inline constexpr int evolutionMark=20;
constexpr Assets forRank(int rank){
    if(rank<1||rank>10)return {};
    return {rank,rank<2?0:rank<4?2:4,rank<3?0:rank<5?3:rank};
}

// 'owned' is a fresh observation from the actor's current graph. A zero
// denotes an unavailable, foreign, deactivated or unconfirmed texture.
// This layer never acquires a RaceMenu overlay or changes an existing one.
struct Equipped {
    int selection{},rank{};
    bool enabled{},compatible{};
    Assets owned{};
    constexpr Mask mask()const{
        if(!enabled||!compatible||selection!=evolutionMark)return 0;
        const auto expected=forRank(rank);
        Mask result=0;
        for(size_t i=0;i<Regions;++i)
            if(expected[i]&&expected[i]==owned[i])result|=Mask(1u<<i);
        return result;
    }
};

struct Accent {
    Mask regions{};
    float intensity{};
    constexpr float at(size_t i)const{
        return i<Regions&&(regions&(1u<<i))?intensity:0.f;
    }
};

// This is an absolute, temporary illumination pass. It is not the phase or
// the amplitude of the player's usual energy-driven moving light.
inline Accent accent(const Frame& frame,const Equipped& equipped){
    if(frame.direction!=Direction::Enter || !(frame.time>0&&frame.time<sheet::duration))return {};
    auto mask=equipped.mask();
    if(!mask)return {};
    float begin=Span{0,.18f}.smooth(frame.time);
    float end=Span{sheet::duration-.24f,sheet::duration}.smooth(frame.time);
    float gain=begin*(1-end);
    return gain>0?Accent{mask,gain}:Accent{};
}

// Daily light is read-only and supplied by the existing satiety paint pass.
// The caller can refresh it while an animation is paused or in progress.
struct Daily {
    float flowWeight{},seconds{};
    bool enabled{};
};
struct Layers {
    float pigment{},accent{},flow{},phase{};
};
inline Layers layers(const Frame& f,const Equipped& selected,size_t region,Daily daily){
    if(region>=Regions||!(selected.mask()&(1u<<region)))return {};
    const float base=std::isfinite(f.morph)?std::clamp(f.morph,0.f,1.f):0.f;
    const float gain=accent(f,selected).at(region);
    const float flow=daily.enabled&&std::isfinite(daily.flowWeight)
        ?std::clamp(daily.flowWeight,0.f,1.f):0.f;
    const float clock=std::isfinite(daily.seconds)?daily.seconds:0.f;
    const float phase=clock*(18.f/50.f);
    return {base,gain,base*flow,phase-std::floor(phase)};
}
}
