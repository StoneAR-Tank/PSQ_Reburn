#pragma once
#include <algorithm>
#include <cmath>
namespace psq::aura51 {
inline float ramp(float t,float a,float b){
    float u=std::clamp((t-a)/(b-a),0.f,1.f);
    return u*u*(3-2*u);
}
inline float beat(float t,float center){
    float x=(t-center)*13.f;
    return std::exp(-x*x);
}
inline float ink(float t,bool out,int part){
    if(t<0)return 0;
    float on=part==0?0.f:part==1?.27f:.79f;
    float off=part==0?2.50f:part==1?2.22f:1.95f;
    float e=out?ramp(t,0,.09f)*(1-ramp(t,off-.26f,off)):
        ramp(t,on,on+(part==2?.54f:.14f))*(1-ramp(t,6.02f,6.2f));
    float flash=out?beat(t,.99f)+beat(t,1.66f):beat(t,.51f)+beat(t,1.29f)+beat(t,5.91f);
    return e*(.84f+.16f*flash+.022f*std::sin(t*6));
}
inline float wing(float t,bool out){
    float u=t-(out?0.f:4.58f);
    return ramp(u,0,.19f)*(1-ramp(u,out?.77f:.99f,out?1.12f:1.58f));
}
inline float travel(float t,bool out){return out?1-ramp(t,.04f,.91f):ramp(t,4.64f,5.54f);}
inline float daily(float strength,float ratio,float t){
    float wave=.78f+.15f*std::sin(t*2.4f)+.07f*std::sin(t*4.3f+.6f);
    return (std::clamp(strength,0.f,3.f)*1.5f/(1.5f+std::clamp(strength,0.f,3.f)))*(.075f+.23f*std::clamp(ratio,0.f,1.f))*wave;
}
}
