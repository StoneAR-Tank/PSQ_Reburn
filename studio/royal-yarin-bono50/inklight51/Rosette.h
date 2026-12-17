#pragma once
#include "Coronation.h"
#include <string_view>
namespace psq::coronation {
inline constexpr const char* nodeNames[]{
#include "RosetteNodes.inl"
};
inline constexpr unsigned count=unsigned(std::size(nodeNames));
static_assert(count==105 && std::string_view(nodeNames[19])=="RCGlyph00" && std::string_view(nodeNames[103])=="RCMantle");
inline constexpr float pi=3.14159265359f;
struct P {
    float x{},y{},z{};
    constexpr P operator+(P b)const{return {x+b.x,y+b.y,z+b.z};}
    constexpr P operator-(P b)const{return {x-b.x,y-b.y,z-b.z};}
    constexpr P operator*(float f)const{return {x*f,y*f,z*f};}
    P cross(P b)const{return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
    float length()const{return std::sqrt(x*x+y*y+z*z);}
    P norm()const{float d=length();return *this*(1/(std::max)(d,.0001f));}
};
inline P polar(float a,float r,float z){return {r*std::cos(a),r*std::sin(a),z};}
inline P curve(P a,P b,P c,P d,float u){
    auto v=1-u;return a*(v*v*v)+b*(3*v*v*u)+c*(3*v*u*u)+d*(u*u*u);
}
struct Draw {
    P offset{},x{1,0,0},y{0,1,0},z{0,0,1};
    float s{},alpha{};
    bool enabled()const{return s>.002f&&alpha>.003f;}
    P apply(P v)const{return offset+(x*v.x+y*v.y+z*v.z)*s;}
    void place(P p,float size,float gain,float az=0.f,float lean=0.f){
        offset=p;s=size;alpha=gain;
        x=polar(az,1,0);y=polar(az+pi*.5f,std::cos(lean),std::sin(lean));z=x.cross(y);
    }
    void chord(P a,P b,float gain){
        P v=b-a;float length=v.length();if(length<.04f)return;
        offset=a;x=v.norm();y=(std::abs(x.z)<.94f?P{0,0,1}:P{0,1,0}).cross(x).norm();
        z=x.cross(y);s=length;alpha=gain;
    }
};
using Frame=std::array<Draw,count>;
using Targets=std::array<std::array<P,2>,6>;
inline Targets fallback(){
    Targets target{};
    for (int j=0;j<2;j++){
        float d=j?1.f:-1.f;
        target[crown][j]={d*5.42f,7.4f,148.f};target[wing][j]={d*6.5f,-6.f,115.f};
        target[chest][j]={d*5.3f,12.8f,111.f};target[wrist][j]={d*4.6f,15.f,116.f};
        target[belt][j]={d*11.5f,1.4f,90.f};target[boots][j]={d*6.5f,1.66f,32.f};
    }
    return target;
}
inline float bell(float t,float mid,float duration){float u=(t-mid)/duration;return std::exp(-1.61f*u*u);}
inline void sample(Frame& nodes,float t,unsigned mask,const Targets& sockets,float footFloor,float strength,unsigned rank,unsigned visible=all){
    nodes={};
    if(t>=finish)return;
    strength=unit(strength)*(.88f+.012f*(std::clamp)(rank,1u,10u));
    // Negative times are the preparation preview. Only two small wrist
    // seals may be drawn. No directional rays, equipment or sounds yet.
    if(t<.34f){
        float a=ramp(-.6f,-.48f,t)*(1-ramp(.05f,.34f,t));
        for(int j=0;j<2;j++){
            float s=j?1.f:-1.f,twist=.17f*std::sin(t*3.2f);
            P at=sockets[wrist][j]+P{s*1.7f,2.1f,.7f};
            unsigned start=19+7*(2*wrist+j);
            nodes[start].place(at,.74f+.13f*a,.74f*strength*a,s*twist,.21f);
            nodes[start+1].place(at,.41f+.14f*a,strength*a*.46f,s*(1.3f+t),.14f);
        }
    }
    if(t<=0)return;
    auto env=[&](float a,float b,float c,float d){return ramp(a,b,t)*(1-ramp(c,d,t));};
    auto forming=ramp(1.20f,1.59f,t), flat=ramp(3.8f,4.13f,t);
    auto z=ringHeight(t)+(footFloor+8.16f)*ramp(3.48f,3.9f,t);
    float show=env(1.195f,1.47f,5.04f,5.595f);
    const float phi=.57f*t+.14f*std::sin(2.25f*t);
    const float angle=(1-flat)*.043f*std::sin(t*1.73f);
    const float size=forming*(1+.07f*bell(t,1.56f,.142f)+.21f*flat);
    const float eyeLine=env(1.63f,1.94f,2.26f,2.59f);
    const float b=show*strength*(.67f-.24f*eyeLine-.26f*flat);
    if(show>0){
        auto s=P{0,0,z};
        nodes[0].place(s,size,b,-.41f*t+.21f*std::cos(1.64f*t),angle);
        nodes[1].place(s,size,b,phi,angle*.86f);
        nodes[2].place(s,size,.79f*b*(1-flat),phi,angle*.83f);
        for(int j:{3,4})nodes[j].place(s+P{0,0,.63f*std::sin(3*t)},size,b*(1-flat),.26f-.70f*phi,angle);
        nodes[5].place(s,size,b*(.72f+.19f*std::cos(4*t)),.48f*phi,angle*.88f);
    }
    if(t>=3.8f&&t<4.42f){
        auto q=unit((t-3.8f)/.62f);
        nodes[6].place({0,0,footFloor+.38f},(.38f+1.23f*q),strength*std::sin(pi*q));
    }
    for(int i=0;i<8;i++){
        const float a=.48f+i*.075f,birth=1.28f+.045f*i;
        float lift=ramp(a,birth,t);
        float start=9.f+14*i;
        nodes[7+i].place({0,0,lerp(start,152,lift)},.73f+1.1f*lift,
            strength*env(a,a+.16f,birth-.19f,birth),i*.85f+(i%2?1:-1)*(lift*2.21f+.3f*t));
    }
    for(int i=0;i<2;i++){
        auto lift=ramp(.45f,1.52f,t);
        nodes[15+i].place({0,0,7+88*lift},.97f+.25f*lift,
            strength*env(.49f,.76f,1.07f,1.6f),i*pi+2.2f*t);
        nodes[17+i].place({0,0,10+14*std::sin(t+i*3.f)},1.06f+.14f*i,
            strength*env(.15f,.94f,4.89f,5.55f),.39f*t*(i?1:-1));
    }
    for(unsigned k=0;k<6;k++){
        if(!(mask&(1u<<k)))continue;
        float on=strike[k],off=burst[k],launch=on-.208f;
        for(unsigned j=0;j<2;j++){
            auto base=19+7*(2*k+j);float side=j?1.f:-1.f;
            P aim=sockets[k][j];
            if(t>=launch&&t<on+.22f){
                float u=unit((t-launch)/.208f),a=(j?0.f:pi)+side*(k==wing?-.46f:.26f);
                P p0=polar(a,51.5f,ringHeight(launch)+.6f);
                P p1=polar(a+.33f*side,45,lerp(p0.z,aim.z,.45f)+23);
                P p2=polar(a+.58f*side,26,aim.z+(k%2?-6.f:8.f));
                auto path=[&](float v){return curve(p0,p1,p2,aim,ramp(0,1,v));};
                float beam=strength*env(launch,launch+.046f,on,on+.092f);
                if(t<on)nodes[base].place(path(u),1.21f+.33f*u,beam,.44f*side*(1-u),.22f);
                for(unsigned l=0;l<4;l++){
                    const float v=u*l*.25f;
                    nodes[base+3+l].chord(path(v),path(v+.25f*u),beam*(.62f+.12f*l));
                }
            }
            // Late or inseparable mesh. Keep a temporary, actor-space garment sigil
            // until the real part is ready. Never spawn or equip a proxy armor.
            if(!(visible&nth(k))&&t>=on&&t<off){
                float lace=env(on,on+.075f,off-.18f,off);
                auto pos=aim+P{side*(k==wing?3.f:1.35f),k==wing?-3.f:2.8f,1.25f*std::sin(t*4.f+float(k))};
                nodes[base].place(pos,1.f+.17f*std::cos(t*5.f),strength*.75f*lace,.16f*side*std::cos(t*2.f));
            }
            float impact=bell(t,on+.012f,.096f),shard=bell(t,off+.032f,.092f);
            if(t<on-.08f)impact=0;
            if(t<off-.064f)shard=0;
            if(k==wing&&t>off-.08f)aim=aim+P{side*14,-5,4};
            nodes[base+1].place(aim,.73f+.21f*impact+.77f*shard,
                 strength*(impact+shard),t*1.85f,.81f*t);
            auto u=unit((t-off)/.69f);
            nodes[base+2].place(aim+P{side*22*u,-9*u,25*u-34*u*u},
                 (.071f+1.07f*(2-u)*u)*(k==wing?1.58f:1.f),strength*env(off,off+.042f,off+.13f,off+.69f),side*(t+1.2f*u),.3f*t);
        }
    }
    if(mask&nth(wing)){
        float e=ramp(4.26f,5.07f,t);
        auto pulse=env(4.28f,4.78f,4.97f,5.24f);
        if(!(visible&nth(wing)))pulse=(std::max)(pulse,.52f*env(strike[wing],strike[wing]+.12f,4.56f,4.89f));
        nodes[103].place((sockets[wing][0]+sockets[wing][1])*.5f,.45f+.84f*e,.74f*strength*pulse);
    }
    auto center=(sockets[wrist][0]+sockets[wrist][1])*.5f;
    nodes[104].place(center+P{0,4,4},.78f+.12f*std::cos(18.3f*t),strength*env(.09f,.49f,.68f,1.14f),t*.98f,1.14f);
}
}
