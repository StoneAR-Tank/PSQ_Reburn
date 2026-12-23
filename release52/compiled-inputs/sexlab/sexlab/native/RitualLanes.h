#pragma once
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace psq::coronation::lanes {
using Mask = std::uint32_t;
inline constexpr Mask slot52 = 1u<<22;
inline constexpr Mask independentHead=(1u<<0)|(1u<<12)|(1u<<13)|(1u<<14)|(1u<<18)|(1u<<20);
// Only validated PSQ head proxies may extend the early head corridor.
inline constexpr Mask adornmentSlots=(1u<<13)|(1u<<24)|(1u<<25)|(1u<<29);
enum class Lane { afterStrip, afterBody, finalCheck };
struct Part { Mask slots{}; bool crown{}, deferred{}, adornment{}; };
// Treat a multi-slot bridge as a dependency, including bridges on the *old*
// outfit. Never take a 52 item off early by replacing another one of its slots.
inline Mask closure(Mask blocked,std::span<const Part> rows,std::span<const Mask> worn){
    for(auto p:rows)if(p.deferred)blocked|=p.slots;
    for(;;){
        auto prior=blocked;
        for(auto p:rows)if(blocked&p.slots)blocked|=p.slots;
        for(auto bits:worn)if(blocked&bits)blocked|=bits;
        if(prior==blocked)return blocked;
    }
}
inline Lane classify(Part p,Mask danger,bool isolated){
    if(!p.slots||p.deferred||(p.slots&danger))return Lane::finalCheck;
    if(isolated&&p.adornment&&!(p.slots&~adornmentSlots))return Lane::afterStrip;
    if(isolated&&p.crown&&!(p.slots&~independentHead))return Lane::afterStrip;
    return Lane::afterBody;
}
struct Entry52 {
    bool read{}, had{}, save{}, clear{}, apply{};
    static constexpr Entry52 plan(bool ok,int has,int keep,bool want,bool provenEmpty){
        if(!ok)return {};
        const bool had=has==1;
        return {true,had,keep!=int(had),!provenEmpty,want||had};
    }
};
}
