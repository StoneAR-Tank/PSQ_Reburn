#pragma once
// Studio source time excludes the 0.6s preroll. Cursor is the file/transport clock.
// Angular motion and contacts come from the SE HKX files, not from the camera.
namespace bloom {
constexpr float startBack=7.4f, landBack=startBack+2.5f, length=12.f, pre=.6f;
// Independent retiming reference for the approved Atelier sequence.
constexpr float enterStart=1.24f,enterEnd=1.76f, riseStart=1.24f,riseEnd=1.76f;
constexpr float shrinkStart=1.445f,shrinkEnd=1.795f, backStart=1.445f,backEnd=1.795f;
constexpr float studioStart=.74f,studioEnd=5.26f,studioBack=6.74f,studioRest=11.26f;
inline float unit(float x){return (std::clamp)(x,0.f,1.f);}
inline float ramp(float a,float b,float x){return unit((x-a)/(b-a));}
inline float ease(float x){
    // Quintic evaluated symmetrically to keep the right-end slope monotone.
    float t=x<=.5f?x:1.f-x;
    float u=t*t*t*(10.f+t*(-15.f+6.f*t));
    return x<=.5f?u:1.f-u;
}
struct Progress{
    float raw,shape,height;
};
struct Dial {
    int target=108; // stage example only. Fixed-pose comparison is always 1:1.
    int body=100;
    bool step=false;
    int profile=1; // compress the time interval around the same central beat
    bool yarin7=false;
    int weight=100;
    float pose=5.38f;
    int held=-1;
    bool comparison=false;
    bool trace=true;
    // A column only changes its own copy. Evaluating a split view must never
    // alter the user's values or the transport time for the next column.
    Dial pane(int layout,int column) const {
        Dial q=*this;
        if(layout==2)q.step=column==0;
        if(layout>=4){
            q.step=false;q.target=100;q.body=100;q.comparison=true;
            if(layout==4&&column!=1)q.held=column==0?0:1;
        }
        if(layout==3){
            q.step=false;
            if(column==0)q.target=100;
            if(column==1)q.body=0;
        }
        return q;
    }
    float range(float a,float b,float x) const {
        const float half=(b-a)*.5f*(profile==1?1.f:profile==0?.66f:1.17f);
        return ramp((a+b)*.5f-half,(a+b)*.5f+half,x);
    }
    Progress at(float t,bool jump)const {
        if(comparison){
            const float cursor=t+pre;
            const float u=held!=-1?float(held):cursor<6.f?range(studioStart,studioEnd,cursor):1-range(studioBack,studioRest,cursor);
            return {u,ease(u),1.f};
        }
        float back=t-startBack;
        float bodyPhase=back<0?range(enterStart,enterEnd,t):1-range(backStart,backEnd,back);
        float heightPhase=back<0?range(riseStart,riseEnd,t):1-range(shrinkStart,shrinkEnd,back);
        if(jump)heightPhase=bodyPhase=bodyPhase>=.5f?1.f:0.f;
        return {bodyPhase,ease(bodyPhase)*(body/100.f),1.f+(target-100)*.01f*ease(heightPhase)};
    }
};
struct Knot{float t,v;};
template<size_t n> inline float mapTime(float x,const Knot (&k)[n]) {
    if(x<=k[0].t)return k[0].v;
    auto slope=[&](int i){return (k[i+1].v-k[i].v)/(k[i+1].t-k[i].t);};
    auto speed=[&](int i){
        if(i==0||i==n-1)return 0.f;
        float a=slope(i-1),b=slope(i);
        return a*b<=0.f?0.f:2*a*b/(a+b);
    };
    for(int i=1;i<n;++i){
        if(x<=k[i].t){
            float h=k[i].t-k[i-1].t,u=(x-k[i-1].t)/h,r=1-u;
            return k[i-1].v+(k[i].v-k[i-1].v)*u*u*(3-2*u)+h*u*r*(r*speed(i-1)-u*speed(i));
        }
    }
    return k[n-1].v;
}
// Correlate the 0.5 task's six seal crossings, burst order and floor contact
// with the stylized studio particle authoring clock. The HKX stays at 1x.
inline float fxTime(float t) {
    constexpr Knot evolve[]={{-.6f,-.6f},{0,0},{.35f,.395f},{1.214f,1.17f},{1.75f,1.60f},
        {1.96f,1.80f},{2.36f,2.18f},{2.76f,2.31f},{3.16f,2.46f},{3.56f,2.69f},{4.f,3.50f},
        {4.20f,3.90f},{4.55f,4.1f},{4.63f,4.30f},{4.78f,4.43f},{4.93f,4.57f},{5.08f,4.70f},
        {5.23f,4.84f},{5.38f,4.98f},{5.93f,5.34f},{6.2f,5.64f},{startBack,5.92f}};
    if(t<=startBack)return mapTime(t,evolve);
    // Exit follows the v0.5 reverse wave, ground to head. Give the last
    // pieces a short recovery as the hands release. Do not run the HKX backwards.
    float back=t-startBack;
    constexpr Knot recover[]={{0,5.92f},{.10f,5.47f},{.28f,4.67f},{.42f,4.03f},
        {.52f,3.5f},{.72f,2.69f},{.89f,2.46f},{1.07f,2.31f},{1.26f,2.18f},
        {1.47f,1.80f},{1.61f,1.53f},{1.78f,1.21f},{2.23f,.48f},{2.5f,0.f},{3.22f,-.60f}};
    return mapTime(back,recover);
}
}
