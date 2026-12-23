#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <span>
namespace psq::atelier {
// A complete open/close of character creation may happen between two ticks.
constexpr bool sameFaceEdit(std::uint64_t captured,std::uint64_t current){
    return !(captured&1u)&&captured==current;
}
// Match neutral FaceGen input only. No posed data or chargen values.
struct FaceKey {
    std::uint32_t base{},race{},part{},count{};
    int sex{};
    float weight{};
    bool valid()const{
        return base&&race&&part&&count>=3&&count<=65535&&
            (sex==0||sex==1)&&std::isfinite(weight)&&weight>=0.f&&weight<=100.f;
    }
    bool operator==(const FaceKey&)const=default;
};
enum class FaceDiff { Unknown, Same, Changed };
template<class Point>
inline FaceDiff compareFace(FaceKey original,FaceKey current,std::span<const Point> before,
                            std::span<const Point> after){
    if(!original.valid()||original!=current||before.size()!=original.count||after.size()!=original.count)
        return FaceDiff::Unknown;
    auto plausible=[](auto a){
        return std::abs(a.x)<512.f&&std::abs(a.y)<512.f&&std::abs(a.z)<512.f;
    };
    bool mismatch=false;
    for(size_t i=0;i<before.size();++i){
        auto a=before[i],b=after[i];
        if(!plausible(a)||!plausible(b))return FaceDiff::Unknown;
        mismatch|=std::abs(b.x-a.x)>.00025f||std::abs(b.y-a.y)>.00025f||std::abs(b.z-a.z)>.00025f;
    }
    return mismatch?FaceDiff::Changed:FaceDiff::Same;
}
}
