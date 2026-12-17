#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
#include <utility>

namespace psq::coronation {
constexpr unsigned all=63;
enum Group : unsigned { crown=0,wing=1,chest=2,wrist=3,belt=4,boots=5,none=6 };
inline constexpr float land=3.90f,release=4.10f,finish=5.60f;
inline constexpr std::array strike{1.80f,2.18f,2.31f,2.46f,2.69f,3.50f};
inline constexpr std::array burst{4.84f,4.98f,4.57f,4.70f,4.43f,4.30f};
inline constexpr Group pieceToGroup[]{chest,boots,wrist,crown,belt,wing};
inline constexpr std::array dissolve{1.18f,1.00f,.99f,.94f,.82f,.70f};
struct Cue {float start;unsigned form,required;const char* name;};
inline constexpr Cue cues[]={
#include "Cues.inl"
};
static_assert(std::size(cues)==18);
inline float unit(float f){return (std::clamp)(f,0.f,1.f);}
inline float lerp(float a,float b,float t){return a+(b-a)*t;}
inline float ramp(float a,float b,float t){
    auto u=unit((t-a)/(b-a));return u*u*(3-2*u);
}
inline float ringHeight(float t){
    struct Key{float t,z;};
    static constexpr Key keys[]={{1.28f,169},{1.60f,163},{1.80f,150},{2.18f,118},{2.31f,112},{2.46f,104},{2.69f,90},{3.5f,32},{3.90f,-6.6f},{4.1f,-7.78f}};
    if(t<=keys[0].t)return keys[0].z;
    for(int i=1;i<int(std::size(keys));++i){
        auto [a,z]=keys[i-1];auto [b,y]=keys[i];
        if(t<=b){
            auto slope=[](int j){
                if(j==0||j==int(std::size(keys))-1)return 0.f;
                float left=(keys[j].z-keys[j-1].z)/(keys[j].t-keys[j-1].t);
                float right=(keys[j+1].z-keys[j].z)/(keys[j+1].t-keys[j].t);
                return left*right>0?2*left*right/(left+right):0.f;
            };
            float s=unit((t-a)/(b-a)),r=1-s;
            return lerp(z,y,s*s*(3-2*s))+(b-a)*s*r*(r*slope(i-1)-s*slope(i));
        }
    }
    return -7.78f;
}
struct Mark {unsigned frame;const char* name;};
inline constexpr Mark marks[]={
#include "MotionMarks.inl"
};
static_assert(std::size(marks)==10);
struct Alignment {
    unsigned accepted{},rejected{},last{};
    float residual{},maxDiff{};
    // Graph notifications are optional. Correct small offsets gradually, never
    // seek the engine clip, wait for an event, or consume the same event twice.
    float correct(float t,float dt,unsigned incoming){
        if(dt<=0.f||!std::isfinite(dt))return dt;
        for(unsigned i=0;i<std::size(marks);i++){
            const auto bit=1u<<i;
            if(!(incoming&bit) || ((accepted|rejected)&bit))continue;
            const float d=float(marks[i].frame)/30.f-(t+dt);
            if(i+1<=last||std::abs(d)>.235f){rejected|=bit;continue;}
            accepted|=bit;last=i+1;
            residual=d;
            maxDiff=(std::max)(std::abs(d),maxDiff);
        }
        const float change=(std::clamp)(residual,-dt*.32f,dt*.32f);
        residual-=change;return dt+change;
    }
};
inline float readScale(float relativeHead,float shoulderSpan){
    if(!std::isfinite(relativeHead)||relativeHead<85||relativeHead>215)return 1.f;
    const float byHead=relativeHead/140.1f;
    const float bySpan=std::isfinite(shoulderSpan)?shoulderSpan/27.4f:byHead;
    return (std::clamp)(byHead+.13f*((std::clamp)(bySpan,byHead-.1f,byHead+.16f)-byHead),.74f,1.38f);
}
struct Key {
    int owner{},epoch{};
    constexpr bool operator==(const Key&)const=default;
};
struct Admission {
    bool optedIn{},manual{},third{},gameReady{},idle{},resources{},inCombat{},airborne{},scene{},blocked{};
    bool canStart() const { return optedIn&&manual&&third&&gameReady&&idle&&resources&&!inCombat&&!airborne&&!scene&&!blocked; }
};
// A cosmetic session cannot charge, commit a ledger, grant an item or unlock the actor.
struct Session {
    Key key{};
    unsigned mask{},delivered{},muted{},done{},events{},sheds{};
    float t{};
    bool active{},paused{};
    void restart(Key id,unsigned candidates){
        *this={};key=id;mask=candidates&all;active=true;
    }
    bool owns(Key id)const{return active&&key==id;}
    bool stop(Key id){if(!owns(id))return false;active=false;paused=false;return true;}
    template<class Audio,class Event>
    void advance(Key id,float seconds,bool pause,Audio&& fire,Event&& event){
        if(!owns(id))return;
        paused=pause;
        if(pause||!std::isfinite(seconds)||seconds<0.f)return;
        t=(std::min)(finish,t+seconds);
        for(unsigned i=0;i<std::size(cues);i++){
            const Cue& c=cues[i];auto bit=1u<<i;
            if(t+.00001f<c.start||done&bit)continue;
            done|=bit;
            // Drop expired audio instead of discharging several beats on a long frame.
            if((c.required && !(mask&c.required)) || t-c.start>.107f){muted|=bit;continue;}
            delivered|=bit;fire(i,c);
        }
        for(unsigned i=0;i<6;i++){
            unsigned bit=1u<<i;
            if(!(mask&bit))continue;
            if(!(events&bit)&&t>=strike[i]){events|=bit;event(i,false);}
            if(!(sheds&bit)&&t>=burst[i]){sheds|=bit;event(i,true);}
        }
    }
};
struct Layer {float fill{},edge{};bool hide{};};
inline Layer costume(float t,unsigned k,bool before,bool gentle){
    if(k>=6||t<0.f||t>=finish)return {};
    float a=before?ramp(.02f,.37f,t):1-ramp(burst[k]-.015f,burst[k]+.070f,t);
    float e=before?ramp(.0f,.21f,t):1-ramp(burst[k]+.005f,burst[k]+.124f,t);
    bool hide=before?t>=dissolve[k]:t<strike[k]-.012f;
    return {a*(gentle?.74f:1.f),e*(gentle?.56f:1.f),hide};
}
inline bool skipEmptySlot(bool player,bool same,bool requested,bool knownEmpty,bool unowned,int had,int keep){
    return player&&same&&!requested&&knownEmpty&&unowned&&had==0&&keep==0;
}
inline int storageMode(int raw){return raw<0||raw>2?0:raw;}
inline bool allowHead(int policy, bool legacyPreserve){
    return policy<0 ? !legacyPreserve : policy==0;
}
struct Policy {
    bool current{},body{},isHead{},protectedPart{},eligible{},otherFx{},ownerHidden{},userHidden{};
    bool canMask()const{return current&&eligible&&!isHead&&!protectedPart&&!body&&!otherFx&&!ownerHidden&&!userHidden;}
};
constexpr unsigned nth(unsigned i){return 1u<<i;}
}
