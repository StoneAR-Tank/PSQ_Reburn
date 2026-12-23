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
    bool enabled()const{return s>.002f&&alpha>.003f&&std::isfinite(s+alpha+offset.x+offset.y+offset.z);}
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
// Reuse the paired 22-facet petal clusters before any incoming shatter.
// A one-piece gown gets secondary hem and side seams even if it only owns
// slot 32. Keep the fragments local to audible, actually lit garments.
inline void fracture(Frame& nodes,float t,unsigned old,const Targets& sockets,float strength,bool gather=false){
    if(!old||t<.58f||t>1.73f)return;
    for(unsigned k=0;k<none;++k){
        const bool dress=old&nth(chest);
        if(!(old&nth(k))&&!dress)continue;
        for(unsigned j=0;j<2;++j){
            const float side=j?1.f:-1.f;
            const auto base=19+7*(2*k+j);
            P p=sockets[k][j];
            const bool secondary=!(old&nth(k));
            if(secondary){
                if(k==crown)p=sockets[chest][j]+P{side*5.f,-4.f,5.f};
                else if(k==boots)p=sockets[belt][j]*.42f+sockets[boots][j]*.58f;
                else if(k==wrist)p=(sockets[chest][j]+sockets[belt][j])*.5f+P{side*5.f,0,0};
            }
            const float stop=(secondary?1.11f+(int(k)-2)*.031f:dissolve[k])+.021f*float(j);
            const float elapsed=t-stop;
            if(elapsed<-.128f||elapsed>.52f)continue;
            const float u=unit((elapsed+.071f)/.555f);
            const float launch=1.f-(1.f-u)*(1.f-u);
            const float theta=(j?0.f:pi)+side*(.37f*k-1.05f+.84f*u);
            const float twist=side*(.52f*k+u*2.16f);
            const P destination=p+polar(theta,(16.f+3.4f*(k%3))*launch,4.f*launch+u*u*26.f);
            const float gain=strength*ramp(-.108f,.005f,elapsed)*(1.f-ramp(.112f,.498f,elapsed));
            if(!gather&&elapsed<.118f)
                nodes[base+1].place(p,.82f+.25f*launch,.92f*gain*bell(elapsed,.0f,.075f),twist,.33f);
            nodes[base+2].place(destination,(.14f+.95f*launch)*(1.f-.12f*u),gain*1.16f,twist,.46f+u*1.56f);
        }
    }
}
// The ring-side knot only follows the seal while the head is in flight.
// Once severed the tail chases the head, never dragging a dormant line up
// from the floor when the equipment job completes seconds later.
inline void filament(Frame& nodes,unsigned k,unsigned j,float age,float z,float size,
                     P aim,float strength,bool reverse,bool landed=false){
    constexpr float duration=Wave::flight;
    if(age<=0.f||age>=duration+.118f)return;
    const float side=j?1.f:-1.f;
    const unsigned base=19+7*(2*k+j);
    const float a=(j?0.f:pi)+side*((k==wing?-.46f:.26f)+.18f*k+.16f*std::sin(age*5.2f+k));
    const P ring=polar(a,51.5f*size,z+.52f);
    const P upper=polar(a+.37f*side,43.4f*size,lerp(ring.z,aim.z,.4f)+(reverse?-3.1f:4.3f));
    const P inner=polar(a+.59f*side,21.f,aim.z+(k%2?-4.3f:4.9f));
    auto path=[&](float v){return curve(ring,upper,inner,aim,reverse?1.f-v:v);};
    // Reach the forward socket at the calibrated crossing. Leave the
    // taper in flight behind it; a lit garment already owns the tip.
    float u=landed&&!reverse?1.f:ramp(0.f,reverse?duration:Wave::approach,age);
    float tail=ramp(duration-.055f,duration+.105f,age);
    float power=strength*ramp(0.f,.033f,age)*(1.f-ramp(duration,duration+.117f,age));
    if(reverse||(!landed&&age<Wave::approach))
        nodes[base].place(path(u),1.13f+.3f*std::sin(u*pi),power,side*(u-.46f),.25f);
    for(unsigned i=0;i<4;++i)
        nodes[base+3+i].chord(path(lerp(tail,u,.25f*i)),path(lerp(tail,u,.25f*(i+1))),power*(.67f+.133f*i));
}
inline void sample(Frame& nodes,float t,unsigned mask,const Targets& sockets,float footFloor,float strength,unsigned rank,unsigned visible=all,const Director* score=nullptr){
    nodes={};
    if(!std::isfinite(t)||t>=finish)return;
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
    const float sweep=score?score->descent(t):t;
    auto forming=ramp(1.25f,1.72f,t), flat=ramp(4.04f,4.50f,sweep);
    const Wave fallbackWave{};
    const Wave& wave=score?score->wave:fallbackWave;
    auto z=wave.level(sweep,false,footFloor);
    float show=env(1.245f,1.61f,5.49f,6.18f);
    const float phi=.57f*t+.14f*std::sin(2.25f*t);
    const float angle=(1-flat)*.043f*std::sin(t*1.73f);
    const float size=forming*(1+.07f*bell(t,1.70f,.142f)+.21f*flat);
    const float eyeLine=env(1.82f,2.0f,2.37f,2.68f);
    // Phase feedback on the existing cipher and ground layers. A delayed
    // equip can light the seal once but never launches a second beam.
    float response=0.f;
    if(score)for(unsigned k=0;k<none;++k){
        if(!score->has(k)||!((score->lit|score->spell)&nth(k))||t<score->contact[k])continue;
        const float age=t-score->contact[k];
        if(age<.24f)response=(std::max)(response,bell(age,.052f,.078f)*ramp(0.f,.044f,age));
    }
    const float b=show*strength*(.67f-.24f*eyeLine-.26f*flat);
    if(show>0){
        auto s=P{0,0,z};
        nodes[0].place(s,size,b,-.41f*t+.21f*std::cos(1.64f*t),angle);
        nodes[1].place(s,size*(1.f+.018f*response),b*(1.f+.20f*response),phi,angle*.86f);
        nodes[2].place(s,size,.79f*b*(1-flat),phi,angle*.83f);
        for(int j:{3,4})nodes[j].place(s+P{0,0,.63f*std::sin(3*t)},size,b*(1-flat),.26f-.70f*phi,angle);
        nodes[5].place(s,size,b*(.72f+.19f*std::cos(4*t)+.14f*response),.48f*phi,angle*.88f);
    }
    if(sweep>=4.10f&&sweep<4.72f){
        auto q=unit((sweep-4.10f)/.62f);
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
            strength*env(.15f,.94f,5.36f,6.12f),.39f*t*(i?1:-1));
    }
    if(score)fracture(nodes,t,score->wave.fracture,sockets,strength);
    for(unsigned k=0;k<none;k++){
        if(!(mask&nth(k)))continue;
        // Even a late-discovered group and a missing mesh use one height
        // clock. Only an actual attachment can play the light and impact.
        const float age=t-wave.begin(k);
        for(unsigned j=0;j<2;++j){
            const auto base=19+7*(2*k+j);
            auto aim=sockets[k][j];
            const bool lit=score&&score->has(k)&&((score->lit|score->spell)&nth(k))&&t>=score->contact[k];
            if(sweep<land)filament(nodes,k,j,age,z,size,aim,strength,false,lit);
            if(score&&!score->has(k)&&age>=Wave::approach&&t<land+.48f){
                const float pulse=.46f+.09f*std::cos(age*9.f);
                nodes[base].place(aim,.96f,pulse*strength*(1.f-ramp(land+.12f,land+.48f,t)),age*.54f,.18f);
            }
        }
        if(score&&(!score->has(k)||!((score->present|score->spell|score->lit)&nth(k))))continue;
        const float on=score?score->contact[k]:strike[k],off=score?score->shatter[k]:burst[k];
        if(score&&t>=off-.064f&&!((score->lit|score->spell)&nth(k)))continue;
        for(unsigned j=0;j<2;j++){
            auto base=19+7*(2*k+j);float side=j?1.f:-1.f;
            P aim=sockets[k][j];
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
            if(t<1.735f)continue;
            if(k==wing&&t>off-.08f)aim=aim+P{side*14,-5,4};
            nodes[base+1].place(aim,.73f+.21f*impact+.77f*shard,
                 strength*(impact+shard),t*1.85f,.81f*t);
            auto u=unit((t-off)/.69f);
            nodes[base+2].place(aim+P{side*22*u,-9*u,25*u-34*u*u},
                 (.071f+1.07f*(2-u)*u)*(k==wing?1.58f:1.f),strength*env(off,off+.042f,off+.13f,off+.69f),side*(t+1.2f*u),.3f*t);
        }
    }
    if((mask&nth(wing))&&(!score||((score->lit|score->present|score->spell)&nth(wing)))){
        float e=ramp(4.58f,5.41f,t);
        auto pulse=env(4.59f,5.1f,5.39f,5.73f);
        if(!(visible&nth(wing)))pulse=(std::max)(pulse,.52f*env(strike[wing],strike[wing]+.12f,4.89f,5.35f));
        nodes[103].place((sockets[wing][0]+sockets[wing][1])*.5f,.45f+.84f*e,.74f*strength*pulse);
    }
    auto center=(sockets[wrist][0]+sockets[wrist][1])*.5f;
    nodes[104].place(center+P{0,4,4},.78f+.12f*std::cos(18.3f*t),strength*env(.09f,.49f,.68f,1.14f),t*.98f,1.14f);
}
// Return reuses the descending curve in reverse, at the speed of IdleDisHenshin.
// First the suit lights from the heels up and flies back to the moving seal,
// then the original clothes condense from the same shards in reverse order.
inline void sampleReturn(Frame& nodes,float t,unsigned mask,const Targets& sockets,float gain,unsigned rank,
                         const Wave* captured=nullptr,unsigned human=0){
    nodes={};
    if(!std::isfinite(t)||t<0||t>=returnEnd)return;
    const Wave fallbackWave{};
    const Wave& wave=captured?*captured:fallbackWave;
    auto env=[&](float a,float b,float c,float d){return ramp(a,b,t)*(1-ramp(c,d,t));};
    gain=unit(gain)*(.86f+.012f*(std::clamp)(rank,1u,10u));
    const float r=ramp(.12f,1.61f,t),z=wave.level(t,true);
    const float diameter=.97f+.17f*(1-r)-.93f*ramp(1.57f,2.29f,t);
    for(unsigned k=0;k<none;++k){
        nodes[k].place({0,0,z},diameter,gain*.56f*env(.015f,.19f,1.61f,2.25f),
            (k%2?-1:1)*(.22f*k-.57f*t),.021f*std::sin(3.f*t));
        if(!(mask&nth(k)))continue;
        const float at=wave.reverseAt(k);
        for(unsigned j=0;j<2;++j){
            auto base=19+7*(2*k+j);
            auto aim=sockets[k][j];
            const float side=j?1.f:-1.f;
            filament(nodes,k,j,t-wave.reverseLaunch(k),z,diameter,aim,gain,true);
            if(t>at-.12f&&t<at+.19f){
                nodes[base+1].place(aim,1.06f,gain*bell(t,at,.086f),-t,.42f);
                const float q=ramp(at-.10f,at+.19f,t);
                nodes[base+2].place(aim+P{side*8.f*q,3.f*q,13.f*q},.61f+.27f*q,
                    gain*env(at-.10f,at,at+.008f,at+.185f),q*side,.78f);
            }
        }
    }
    if(t>1.28f)fracture(nodes,3.075f-t,human,sockets,gain,true);
    auto center=(sockets[wrist][0]+sockets[wrist][1])*.5f;
    nodes[104].place(center+P{0,4,4},.78f,gain*.77f*env(1.28f,1.62f,1.9f,2.44f),-t,1.1f);
    nodes[6].place({0,0,.64f},lerp(1.15f,.14f,ramp(1.4f,2.50f,t)),gain*.55f*env(.1f,.21f,1.53f,2.51f));
}
}
