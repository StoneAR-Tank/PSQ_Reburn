#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstddef>

namespace psq::ritual {
enum class Slot : std::uint8_t { Horns, Wings, Bodice, Sleeves, Waist, Boots, Count };
constexpr size_t count = size_t(Slot::Count);
using Mask = std::uint8_t;
constexpr Mask bit(Slot s) { return Mask(1u << unsigned(s)); }
constexpr Mask all = (1u << count) - 1;
template<class T> using PerSlot = std::array<T, count>;

struct Span {
    float start, end;
    constexpr float linear(float t) const noexcept {
        return std::clamp((t-start)/(end-start),0.f,1.f);
    }
    constexpr float smooth(float t) const noexcept {
        float x=linear(t);
        return x*x*(3-2*x);
    }
    constexpr bool contains(float t) const noexcept {return t>=start && t<end;}
};
enum class Direction { Enter, Restore };
struct Contact {
    float strike;       // tip reaches a live target
    float weave;        // local construction, beginning at strike
    float shatter;      // shell lifts to reveal the materials
    float crackTime;
};
namespace sheet {
// Seconds relative to the corresponding HKX. No camera offsets here.
inline constexpr float duration=6.2f, restoreDuration=2.5f;
inline constexpr Span ignition{.025f,.575f};
inline constexpr Span strip{.595f,1.235f};
inline constexpr Span transition{1.24f,1.76f};
inline constexpr Span descent{1.76f,4.2f};
inline constexpr float flight=.194f;
inline constexpr PerSlot<Contact> beats{{
    {1.96f,.225f,5.23f,.130f}, {2.36f,.305f,5.38f,.170f},
    {2.76f,.340f,4.93f,.145f}, {3.16f,.265f,5.08f,.120f},
    {3.56f,.295f,4.78f,.125f}, {4.00f,.315f,4.63f,.125f}
}};
inline constexpr Span seal{4.2f,4.55f};
inline constexpr Span unfold{5.25f,5.91f};
inline constexpr Span landing{5.68f,6.2f};
inline constexpr Span returnLight{.005f,.43f};
inline constexpr Span returnStrip{.45f,1.43f};
inline constexpr Span revert{1.445f,1.795f};
inline constexpr Span redress{1.815f,2.275f};
inline constexpr Span cooldown{2.275f,2.5f};
inline constexpr float length(Direction d){return d==Direction::Enter?duration:restoreDuration;}
inline constexpr Span change(Direction d){return d==Direction::Enter?transition:revert;}
}
constexpr bool valid() {
    using namespace sheet;
    float previous=descent.start;
    for(auto c:beats) {
        if(c.strike<=previous || c.strike>descent.end || c.strike-flight<transition.end ||
           c.weave<=0 || c.crackTime<=0 ||
           c.strike+c.weave>seal.end || c.shatter<seal.end || c.shatter+c.crackTime>landing.start)
            return false;
        previous=c.strike;
    }
    return strip.end<=transition.start && transition.end<=descent.start &&
           descent.end<=seal.start && returnStrip.end<=revert.start &&
           revert.end<=redress.start && redress.end<=cooldown.start;
}
static_assert(valid());
}
