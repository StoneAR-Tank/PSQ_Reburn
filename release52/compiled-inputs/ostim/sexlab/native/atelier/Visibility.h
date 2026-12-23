#pragma once
#include "core/Sample.h"
#include "core/Space.h"
namespace psq::ritual::run {
struct Bounds {
    float sole, crown, scale;
    PerSlot<std::array<Vec,2>> focus;
};
// Signed coverage for private, pre-skinned copies. Authored coordinates keep
// the noise fixed to the fabric. World coordinates drive the moving edge.
struct Visibility {
    const Frame& frame;
    const Bounds& bounds;
    static float fract(float v){return v-std::floor(v);}
    static float hash(float x,float y){
        Vec p{fract(x*.1031f),fract(y*.103f),fract(x*.0973f)};
        float r=dot(p,Vec{p.y+33.33f,p.z+33.33f,p.x+33.33f});
        return fract((p.x+p.y+2*r)*(p.z+r));
    }
    static float noise(Vec p,float size){
        float x=(p.x+.71f*p.y+2)*size,y=(p.z+.71f*p.y+4)*size;
        float a=std::floor(x),b=std::floor(y);
        float u=Span{0,1}.smooth(x-a),v=Span{0,1}.smooth(y-b);
        return mix(mix(hash(a,b),hash(a+1,b),u),mix(hash(a,b+1),hash(a+1,b+1),u),v);
    }
    float at(int group,Vec w,Vec rest)const{
        if(!(bounds.crown>bounds.sole&&bounds.scale>.001f&&bounds.scale<100)
           ||group< -1||group>=int(count))return -1;
        bool enter=frame.direction==Direction::Enter;
        float wave=(noise(rest,.38f)-.5f)*3.2f+(noise(rest,1.35f)-.5f)*1.6f+(noise(rest,.115f)-.5f)*4;
        if(group<0){
            float strip=enter?frame.strip:1-frame.redress;
            if(strip==0)return 1;
            if(strip==1)return -1;
            float z=mix(bounds.sole-9,bounds.crown+9,strip);
            return w.z-z+wave+.94f*std::sin(w.x*.24f+w.z*.20f);
        }
        const auto& layer=frame.layer[group];
        if(!layer.active)return -1;
        if(!enter)return w.z-mix(bounds.sole-22,bounds.crown+22,frame.strip)+wave;
        constexpr PerSlot<float> reach{11,46,36,33,18,56};
        auto& ends=bounds.focus[group];
        float radial=(std::min)(length(w-ends[0]),length(w-ends[1]))/(reach[group]*bounds.scale);
        float delay=std::clamp(radial+wave*.025f*Span{0,.21f}.smooth(radial),.001f,.97f);
        return layer.weave-delay;
    }
};
}
