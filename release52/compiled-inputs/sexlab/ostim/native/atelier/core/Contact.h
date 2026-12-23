#pragma once
#include "Space.h"
#include "CueSheet.h"
#include <span>
#include <optional>
namespace psq::ritual {
struct Pin {
    Vec rest;
    std::uint8_t indices[4];
    float weights[4];
    std::optional<Vec> resolve(std::span<const Matrix> palette,Vec deformed)const{
        Vec result{};
        float total=0;
        for(int j=0;j<4;++j){
            float w=weights[j];
            if(w==0)continue;
            if(!(w>0 && w<=1.001f) || indices[j]>=palette.size())return {};
            result+=palette[indices[j]](deformed)*w;
            total+=w;
        }
        if(!(total>.995f&&total<1.005f)||!std::isfinite(dot(result,result)))return {};
        return result/total;
    }
};
static_assert(sizeof(Pin)==32);
using Pins=PerSlot<std::array<Pin,2>>;
}
