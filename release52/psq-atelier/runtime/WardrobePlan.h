#pragma once
#include "core/CueSheet.h"
#include <array>
#include <span>

namespace psq::ritual::run {
using Items=std::uint64_t;
constexpr size_t capacity=64;
enum class Side { Current, Destination };
struct Garment {
    std::uint64_t instance;        // Host token for this exact worn instance, never just its base form.
    std::uint32_t biped;
    Mask sections;
    Side side;
    bool keep{},protectedItem{};
};
struct Plan {
    std::array<Garment,capacity> entries{};
    size_t size{};
    Mask visuals{};
    Items remove{},install{};
    Items arrived(Mask complete) const noexcept {
        Items result=0;
        for(size_t i=0;i<size;i++){
            if((install&(Items(1)<<i)) && (entries[i].sections&complete))
                result|=Items(1)<<i;
        }
        return result;
    }
};
// The owner's verified selection is authoritative. A protected overlap on any
// occupied biped slot keeps the entire object, including multi-slot outfits.
inline bool plan(std::span<const Garment> input,Mask optionalFx,Plan& result) noexcept {
    result={};
    if(input.size()>capacity || (optionalFx&~all))return false;
    std::uint32_t reserved=0;
    for(size_t i=0;i<input.size();++i){
        const auto& e=input[i];
        if(!e.instance || !e.sections || (e.sections&~all))return false;
        if(e.side!=Side::Current&&e.side!=Side::Destination)return false;
        for(size_t j=0;j<i;++j)if(input[j].instance==e.instance)return false;
        if(e.keep||e.protectedItem)reserved|=e.biped;
    }
    // A skipped composite can reserve additional slots. Close this set first
    // so the result never depends on the enumeration order.
    for(size_t pass=0;pass<input.size();++pass){
        auto before=reserved;
        for(const auto& e:input)if(e.biped&reserved)reserved|=e.biped;
        if(before==reserved)break;
    }
    Plan out{};
    out.visuals=optionalFx;
    for(const auto& e:input){
        if(e.keep||e.protectedItem||(e.biped&reserved))continue;
        Items id=Items(1)<<out.size;
        out.entries[out.size++]=e;
        if(e.side==Side::Current)out.remove|=id;
        else out.install|=id;
        // The caller selects the clip direction and the corresponding visual
        // side after building the inventory plan.
    }
    result=out;return true;
}
inline Mask effectMask(const Plan& p,Direction d) noexcept {
    Mask mask=p.visuals;
    for(size_t i=0;i<p.size;++i)
        if((d==Direction::Enter)==(p.entries[i].side==Side::Destination))mask|=p.entries[i].sections;
    return mask;
}
}
