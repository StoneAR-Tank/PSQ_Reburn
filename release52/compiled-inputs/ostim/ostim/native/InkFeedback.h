#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace psq::feedback {
enum class Kind { none, receive, evolve, reveal };
struct Source {
    std::uint32_t actor{}; int epoch{},rank{},pattern{};
    float ratio{}; bool transformed{};
    Kind sample(const Source& s) {
        const auto old=*this;
        *this=s;
        if(!s.actor || old.actor!=s.actor || old.epoch!=s.epoch ||
           !std::isfinite(s.ratio) || !std::isfinite(old.ratio))return Kind::none;
        if(old.pattern==0 && s.pattern==0 && s.rank>old.rank)return Kind::evolve;
        if(!old.transformed && s.transformed)return Kind::reveal;
        if(s.ratio>old.ratio+.0001f)return Kind::receive;
        return Kind::none;
    }
};
inline float duration(Kind k){return k==Kind::evolve?.84f:k==Kind::reveal?.55f:.38f;}
inline float pulse(float base,float elapsed,Kind k){
    if(k==Kind::none||!std::isfinite(base)||base<=0||base>=4||!std::isfinite(elapsed)||
       elapsed<=0||elapsed>=duration(k))return base;
    const float u=elapsed/duration(k);
    const float x=u<.26f?u/.26f:(1.f-u)/.74f;
    const float gain=k==Kind::evolve?.78f:k==Kind::reveal?.48f:.31f;
    return (std::min)(4.f,base*(1.f+gain*x*x*(3.f-2.f*x)));
}
inline bool owns(float current,float last) {
    return std::isfinite(current)&&current==last;
}
}
