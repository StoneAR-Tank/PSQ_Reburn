#pragma once
#include <algorithm>
#include <bit>
#include <array>
#include <cstdint>
#include <cmath>
#include <utility>
#include "atelier/core/CueSheet.h"
#include <unordered_map>

namespace psq::coronation {
constexpr unsigned all=63;
enum Group : unsigned { crown=0,wing=1,chest=2,wrist=3,belt=4,boots=5,none=6 };
namespace score52=psq::ritual::sheet;
inline constexpr float land=score52::seal.start,release=score52::seal.end,finish=score52::duration,returnEnd=score52::restoreDuration;
inline constexpr auto strike=[](){std::array<float,6> v{};for(unsigned k=0;k<6;++k)v[k]=score52::beats[k].strike;return v;}();
inline constexpr auto burst=[](){std::array<float,6> v{};for(unsigned k=0;k<6;++k)v[k]=score52::beats[k].shatter;return v;}();
static_assert(unsigned(psq::ritual::Slot::Boots)==boots&&psq::ritual::count==none);
inline constexpr Group pieceToGroup[]{chest,boots,wrist,crown,belt,wing};
inline constexpr std::array dissolve{1.19f,1.13f,1.09f,1.03f,.97f,.89f};
struct Cue {float start;unsigned form,required;const char* name;float gain=1.f;};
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
    static constexpr Key keys[]={{1.25f,174},{1.75f,164},{1.96f,149},{2.36f,121},{2.76f,112},{3.16f,102},{3.56f,85},{4.00f,32},{4.20f,-6.6f},{4.55f,-7.78f}};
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
// The seal travels continuously. The flight clock is fixed from the actor's
// pose before the first emission, never from a VM completion or a mesh attach.
// The two channels share a clock, not a success flag. A ray never authorizes
// an equip, a binding sound, an impact or a release of ownership.
struct Wave {
    unsigned mask{},fracture{};
    bool calibrated{},fitted{};
    std::array<float,6> cross=strike;
    std::array<float,6> layers{149.f,121.f,112.f,102.f,85.f,32.f};
    static constexpr float approach=score52::flight,flight=approach;
    static constexpr float riseBegin=score52::returnStrip.start,riseEnd=score52::returnStrip.end;
    static constexpr float riseRate=(land-score52::descent.start)/(riseEnd-riseBegin);
    static constexpr float up(float t){return land-(t-riseBegin)*riseRate;}
    static constexpr float back(float cue){return riseBegin+(land-cue)/riseRate;}
    static float height(float t,bool backtrack){
        return ringHeight(backtrack?(std::clamp)(up(t),1.66f,land):t);
    }
    float begin(unsigned k)const{return cross[k]-approach;}
    float reverseAt(unsigned k)const{return back(cross[k]);}
    float reverseLaunch(unsigned k)const{
        // In reverse the seal covers nearly twice the distance per second.
        // Do not draw a waist filament while the seal is still at the knee.
        return reverseAt(k)-(k>=belt?.034f:approach);
    }
    // The crown, shoulder, rib, forearm, waist and shin corridors cannot
    // exchange order when the hands are clasped or a bound is stale. The
    // continuously sampled position, not the corridor centre, is the endpoint.
    void anchor(unsigned k,float z){
        if(calibrated||k>=none||!std::isfinite(z)||z<1.f||z>190.f)return;
        float a=strike[k]-.104f,b=strike[k]+.104f;
        for(int i=0;i<11;++i){
            auto mid=.5f*(a+b);
            if(ringHeight(mid)>z)a=mid;else b=mid;
        }
        // At the lowest sole target, leave time for the tail to detach
        // before the floor ripple. Delayed geometry never restarts this ray.
        cross[k]=(std::min)((a+b)*.5f,land-(flight-approach)-.116f);
    }
    // Keep the cadence, but actually pass through the measured sockets.
    // The old +/-104 ms window alone left a 29u gap at prayer-height wrists.
    // Adjacent targets may be inverted (hands held above a corset) so solve
    // a weighted monotone profile, giving equipped groups precedence over
    // missing ones. No adjustment to actor time, speed, or equipped items.
    void calibrate(const std::array<float,6>& pose){
        if(calibrated)return;
        struct Block {unsigned first,last;float sum,weight;};
        std::array<Block,6> blocks{};
        unsigned used=0;
        constexpr float separation=.72f;
        constexpr std::array low{127.f,90.f,86.f,72.f,56.f,12.f};
        constexpr std::array high{162.f,143.f,137.f,135.f,116.f,64.f};
        for(unsigned k=0;k<none;++k){
            const float z=std::isfinite(pose[k])&&pose[k]>=low[k]&&pose[k]<=high[k]?pose[k]:layers[k];
            // Measured heights steer the seal. They cannot move the authored beat.
            cross[k]=strike[k];
            const float weight=mask&(1u<<k)?1.f:.025f;
            blocks[used++]={k,k,weight*(z+k*separation),weight};
            while(used>1){
                auto& a=blocks[used-2];const auto& b=blocks[used-1];
                if(a.sum*b.weight>=b.sum*a.weight)break;
                a.sum+=b.sum;a.weight+=b.weight;a.last=b.last;--used;
            }
        }
        for(unsigned i=0;i<used;++i){
            const auto& b=blocks[i];
            for(unsigned k=b.first;k<=b.last;++k)layers[k]=b.sum/b.weight-k*separation;
        }
        fitted=calibrated=true;
    }
    float level(float t,bool reversing,float floor=0.f)const{
        if(!fitted)return reversing?height(t,true):ringHeight(t)+(floor+8.16f)*ramp(3.95f,land,t);
        const float sample=reversing?(std::clamp)(up(t),1.66f,land):t;
        if(sample<=1.25f)return 174.f;
        if(sample>=release)return floor+.38f;
        const float times[]{1.25f,1.66f,cross[0],cross[1],cross[2],cross[3],cross[4],cross[5],land,release};
        const float z[]{174.f,167.f,layers[0],layers[1],layers[2],layers[3],layers[4],layers[5],floor+1.56f,floor+.38f};
        unsigned right=1;
        while(right+1<std::size(times)&&sample>times[right])++right;
        const auto slope=[&](unsigned i){
            if(!i||i+1==std::size(times))return 0.f;
            const float a=(z[i]-z[i-1])/(times[i]-times[i-1]);
            const float b=(z[i+1]-z[i])/(times[i+1]-times[i]);
            return a*b>0.f?2.f*a*b/(a+b):0.f;
        };
        const auto left=right-1;
        const float h=times[right]-times[left],s=unit((sample-times[left])/h),r=1.f-s;
        return lerp(z[left],z[right],s*s*(3.f-2.f*s))+h*s*r*(r*slope(left)-s*slope(right));
    }
};
struct Mark {unsigned frame;const char* name;};
inline constexpr Mark marks[]={
#include "MotionMarks.inl"
};
static_assert(std::size(marks)==10);
// Markers exported as HKX annotations need not be forwarded by a
// replacement behavior. Project their original frame positions on the same
// pose-corrected clock, keeping graph and projected evidence disjoint.
struct CueTrack {
    unsigned graph{},projected{};
    unsigned cross(float clock,unsigned accepted,bool reverse){
        if(reverse||!std::isfinite(clock)||clock<0)return 0;
        const unsigned old=graph|projected;
        for(unsigned i=0;i<std::size(marks);++i){
            const auto bit=1u<<i;
            if((old&bit)||clock<float(marks[i].frame)/30.f)continue;
            if(accepted&bit)graph|=bit;
            else projected|=bit;
        }
        return (graph|projected)&~old;
    }
};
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
// Independent of graph annotations. The two 0.80 shoulder-width crossings
// were measured on the live female rig from both published 30 Hz clips.
// A missing, replaced or implausible pose cannot schedule or hold an item.
struct PoseSync {
    float t{-1.f},gap{-1.f},rise{},pending{},peak{};
    unsigned seen{},ignored{};
    static bool window(float time,bool reverse) {
        return reverse?((time>.59f&&time<1.27f)||(time>1.77f&&time<2.40f)):
            ((time>.04f&&time<.72f)||(time>4.51f&&time<5.19f));
    }
    float adjust(float now,float dt,bool reverse,float width,float z,bool graph){
        if(graph||!std::isfinite(now)||!std::isfinite(dt)||dt<=0.f||dt>.20f){
            t=-1.f;pending=0.f;return dt;
        }
        const bool measured=window(now,reverse)&&std::isfinite(width)&&std::isfinite(z)&&
            width>.04f&&width<4.9f&&z> -1.75f&&z<.3f;
        if(measured&&t>=0.f&&now>t&&now-t<=.20f){
            const bool away=gap<.8f&&width>=.8f;
            const unsigned bit=away?2u:1u;
            const float reference=reverse?(away?2.103051f:.951675f):(away?4.853009f:.380782f);
            if(!(seen&bit)&&(away||(gap>.8f&&width<=.8f))){
                const float u=(.8f-gap)/(width-gap);
                const float delta=reference-lerp(t,now,u);
                const float h=lerp(rise,z,u);
                const float speed=std::abs((width-gap)/(now-t));
                if(std::abs(delta)<=.184f&&h>=-.82f&&h<=-.10f&&speed>=1.45f&&speed<=16.f){
                    seen|=bit;
                    pending=(std::clamp)(delta,-.088f,.088f);
                    peak=(std::max)(peak,std::abs(delta));
                }else ++ignored;
            }
        }
        t=measured?now:-1.f;gap=width;rise=z;
        // Never seek a clip. One bounded correction is paid over several
        // presentation frames. A genuine graph marker supersedes it instantly.
        const float change=(std::clamp)(pending,-.16f*dt,.16f*dt);
        pending-=change;
        return dt+change;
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
// Actor-space time stamps. No timing decision here is an inventory receipt.
// A contact needs a real, eligible geometry. Missing targets do not reserve
// time, and reattaching an SMP branch never creates a second contact.
struct Director {
    std::array<float,6> contact{},launch{},firstLight{},shatter=burst;
    unsigned assigned{},expired{},present{},lit{},spell{};
    // Sound has its own evidence. A live, selected ARMO on the biped can
    // acknowledge a contact even if all of its shaders are already occupied.
    // Neither a predicted ray nor a queued equip counts as a receipt.
    unsigned mounted{},outbound{};
    std::array<float,6> mountedAt{};
    void observeMounts(float t,unsigned now,unsigned leaving){
        outbound|=leaving&all;
        for(unsigned bits=(now&all)&~mounted;bits;bits&=bits-1)
            mountedAt[std::countr_zero(bits)]=t;
        mounted=now&all;
    }
    // A travelling ray is not an equipment receipt. Keep it separate from
    // both the request to the engine and the first renderable clothing leaf.
    Wave wave;
    unsigned guided{},sent{},outgoing{};
    static constexpr float ribbon=.39f;
    float next{},last{},lag{},observed{};
    unsigned reflow{};
    bool reverse{};
    static constexpr float lead=.208f,limit=5.46f;
    static constexpr unsigned order[6]{boots,belt,chest,wrist,crown,wing};
    void finishAt(float t,unsigned k,float hit){
        if(wave.mask&&hit<=strike[k]+.060f)return; // normal dispatch jitter must not push the six reveals
        const float hold=lerp(.655f,.285f,ramp(4.24f,5.03f,hit));
        const float settle=(std::max)(burst[boots],hit+hold);
        if(t<shatter[boots]-.09f&&settle>shatter[boots]){
            const float start=(std::min)(settle,5.59f);
            lag=start-burst[boots];
            const float span=(std::min)(.15f,(6.01f-start)/5);
            for(unsigned j=0;j<6;++j)shatter[order[j]]=start+j*span;
        }
        shatter[k]=(std::max)(shatter[k],hit+.26f);
    }
    // A single stalled present can cross several contact times. Keep the
    // earliest, give remaining untouched pieces room, never refire a cue.
    void catchFrame(float t){
        unsigned rest=assigned&~(lit|expired|guided)&(present|spell);
        if(std::popcount(rest)<2)return;
        float cursor=t;bool shifted=false;
        while(rest){
            unsigned k=std::countr_zero(rest);
            for(unsigned i=k+1;i<6;++i)if((rest&(1u<<i))&&contact[i]<contact[k])k=i;
            rest&=~(1u<<k);
            if(contact[k]+.0001f<cursor){
                if(cursor>limit||cursor>shatter[k]-.16f){expired|=1u<<k;continue;}
                launch[k]=(std::max)(launch[k],cursor-lead);
                contact[k]=cursor;finishAt(t,k,cursor);shifted=true;
            }
            cursor=contact[k]+.132f;
        }
        if(shifted){++reflow;last=(std::max)(last,cursor-.132f);next=(std::max)(next,cursor);}
    }
    void update(float t,unsigned ready,unsigned glowing){
        if(reverse||!std::isfinite(t)||t<0||t>=finish)return;
        present=ready&all;lit|=glowing&assigned;
        if(!wave.mask&&t-observed>.110f)catchFrame(t);
        observed=t;
        // The six contacts are independent. A late group cannot steal a
        // neighbour's hit or make an already-scheduled ray change direction.
        for(unsigned k=0;k<6;++k){
            const auto bit=1u<<k;
            if(!((present|spell)&bit)||((assigned|expired|guided)&bit)||t+.0001f<(wave.mask?wave.cross[k]:strike[k])-lead)continue;
            const float duration=lead; // advance for legacy, uncalibrated requests only
            const auto hit=wave.mask?(std::max)(wave.cross[k],t):(std::max)({next,strike[k],t+duration});
            if(hit>(wave.mask?lastMount:limit)){expired|=bit;continue;}
            assigned|=bit;contact[k]=hit;launch[k]=wave.mask?wave.begin(k):hit-duration;
            // Compress only the gaps when the graph arrives late. Never
            // launch multiple settled pieces on a single frame.
            const auto waiting=std::popcount((present|spell)&~(assigned|expired|guided));
            const float gap=(std::clamp)((4.19f-hit)/float((std::max)(1,waiting)),.132f,.245f);
            next=hit+gap;
            last=hit;
            finishAt(t,k,hit);
        }
    }
    bool has(unsigned k)const{return k<none&&((assigned&~expired)&(1u<<k));}
    void guide(unsigned k,float due){
        if(k>=none||!std::isfinite(due))return;
        const unsigned bit=1u<<k;
        if((assigned|expired|guided)&bit)return;
        guided|=bit; launch[k]=due-lead; contact[k]=due;
    }
    bool inbound(unsigned k,float t)const{
        return k<none&&(guided&~(assigned|expired)&(1u<<k))&&t>=launch[k]&&t<contact[k]+ribbon&&t<=limit;
    }
    // The ring alone eases over a mounting slot, while rotation, prayer,
    // equipment and release stay on the original 6.2 s clock. Integrate
    // a bounded slowdown, then catch up continuously. Never seek backwards
    // to a slot we have already passed (e.g. a late body-change provider).
    float descent(float t)const{
        if(wave.mask)return t;
        float shift=0.f;
        for(unsigned k=0;k<none;++k){
            if(!(guided&(1u<<k)))continue;
            const float target=launch[k]+lead;
            if(target>strike[k]+.045f||t<=target)continue;
            const float x=t-target;
            const float end=has(k)?(std::max)(0.f,contact[k]-target):.26f;
            const float dwell=(std::min)({x,end,.26f});
            const float ease=dwell<.04f?dwell*dwell/.08f:dwell-.02f;
            shift=(std::max)(shift,.87f*ease*(1.f-ramp(dwell,dwell+.265f,x)));
        }
        return t-shift;
    }
    static constexpr float lastMount=finish-.395f;
    void receive(float t,unsigned ready){
        if(!guided||reverse||!std::isfinite(t))return;
        const unsigned waiting=guided&sent&~(assigned|expired);
        present=(present&~guided)|(ready&guided&sent);
        if(t>(wave.mask?lastMount:limit)){expired|=waiting;return;}
        for(unsigned k=0;k<none;++k){
            const auto bit=1u<<k;
            if(!(waiting&ready&bit)||t<contact[k])continue;
            // Do not introduce a second 208 ms windup on a delayed biped.
            contact[k]=t; assigned|=bit; last=(std::max)(last,t);
            finishAt(t,k,t);
        }
    }
    float at(const Cue& cue)const {
        if(!cue.required)return cue.start;
        unsigned k=0;
        while(k<6&&!(cue.required&(1u<<k)))++k;
        if(!has(k))return finish+1.f;
        if(cue.form>=0x803&&cue.form<=0x808){
            // On a live fitted seal the impact belongs to the renderer. A
            // predicted ray or a stale biped cannot acknowledge a contact.
            if(wave.fitted)return ((lit|spell)&(1u<<k))?(std::max)(contact[k],firstLight[k]):finish+1.f;
            return (guided&(1u<<k))?contact[k]:launch[k];
        }
        if(cue.form==0x810)return (std::max)(cue.start,contact[wing]+.025f);
        return shatter[k]-.046f;
    }
    float soundAt(const Cue& cue)const{
        if(!cue.required||!(mounted&cue.required))return at(cue);
        const auto k=std::countr_zero(cue.required);
        const auto hit=(std::max)(mountedAt[k],wave.mask?wave.cross[k]:strike[k]);
        if(cue.form==0x810)return (std::max)(cue.start,hit+.025f);
        if(cue.form>=0x80a)return (std::max)(shatter[k]-.046f,hit+.21f);
        // Keep the authored renderer sync when available. A missed contact
        // cannot delay the sound until the entire suit has finished lighting.
        return (lit&cue.required)&&has(k)?at(cue):hit;
    }
};
// Lifetime = one manual performance. No retained actor, model or coroutine
// pointers. A physical ARMO is indivisible, even if it spans several slots.
struct Dressing {
    struct Ticket {
        unsigned form{},slots{},group{};
        bool headOnly{};
        float due{},issued=-1.f,attached=-1.f;
        bool lit{};
    };
    std::array<Ticket,32> rows{};
    unsigned count{},cursor{};
    int job{};
    float earliest{};
    static constexpr float spacing=.145f;
    bool pending()const{return cursor<count;}
    bool pending(unsigned slots)const{
        for(unsigned i=cursor;i<count;++i)if(rows[i].slots&slots)return true;
        return false;
    }
    // A successful queued equip is not visible to a second inventory
    // snapshot in the same tick. Only join across that one dispatch edge.
    bool readyToConfirm(unsigned slots,unsigned submittedThisTick)const{
        return !(slots&submittedThisTick)&&!pending(slots);
    }
    Ticket* find(unsigned form,unsigned group){
        for(unsigned i=0;i<cursor;++i)
            if(rows[i].form==form&&rows[i].group==group&&rows[i].issued>=0.f)return &rows[i];
        return nullptr;
    }
    void declined(Director& d){
        if(!cursor)return;
        auto& r=rows[cursor-1];
        r.issued=-1.f;
        // No future receipt can be assumed. A rejected piece does not
        // hold up the others. Preserve another sibling's real contact.
        const unsigned bit=1u<<r.group;
        if(d.assigned&bit)return;
        for(unsigned i=0;i+1<cursor;++i)if(rows[i].group==r.group&&rows[i].issued>=0.f)return;
        d.sent&=~bit;
        d.guided&=~bit;
        for(unsigned i=cursor;i<count;++i)if(rows[i].group==r.group){d.guide(r.group,d.wave.mask?(std::max)(rows[i].due,d.wave.cross[r.group]):rows[i].due);break;}
    }
    bool add(int id,unsigned form,unsigned slots,unsigned k,bool headOnly){
        if(!id||!form||!slots||k>=none||count>=rows.size()||(job&&id!=job))return false;
        for(unsigned i=0;i<count;++i)if(rows[i].form==form)return false;
        job=id;
        unsigned i=count++;
        while(i>cursor&&rows[i-1].group>k){rows[i]=rows[i-1];--i;}
        rows[i]={form,slots,k,headOnly,0.f};
        return true;
    }
    void arm(Director& d,float now){
        float at=earliest;
        for(unsigned i=cursor;i<count;++i){
            auto& r=rows[i];
            // Replanning after the body change cannot move an in-flight ray.
            if(!r.due){
                // Submit on the rising edge of the *local* beam. This leaves
                // the engine almost a full flight to attach the biped. Do not
                // buffer another 208 ms if the body provider was already late.
                const auto k=r.group;
                r.due=d.wave.mask?(std::max)({d.wave.begin(k),at,now}):
                                   (std::max)({strike[k],at,now+Director::lead});
            }
            if(r.due>Director::limit){count=i;break;}
            d.guide(r.group,d.wave.mask?(std::max)(r.due,d.wave.cross[r.group]):r.due);
            if(d.wave.mask)d.launch[r.group]=d.wave.begin(r.group);
            at=r.due+spacing;
        }
    }
    // Planning can precede pose capture. Rebase only pending pieces once;
    // submitted items, order, and the real minimum issue spacing are immutable.
    void alignPending(Director& d,float now){
        if(!pending()||!d.wave.mask||!d.wave.fitted||!std::isfinite(now))return;
        float at=(std::max)(earliest,now);
        unsigned aligned=0;
        for(unsigned i=cursor;i<count;++i){
            auto& r=rows[i];
            const auto k=r.group,bit=1u<<k;
            r.due=(std::max)(at,d.wave.begin(k));
            if(!((aligned|d.sent|d.assigned|d.expired)&bit)){
                d.launch[k]=d.wave.begin(k);d.contact[k]=(std::max)(r.due,d.wave.cross[k]);
                aligned|=bit;
            }
            at=r.due+spacing;
        }
    }
    Ticket take(Director& d,float now){
        if(!pending()||!std::isfinite(now))return {};
        if(now>Director::limit){
            // A long frame forfeits optional visual work, never the final
            // inventory pass. Do not empty the queue in a burst.
            d.expired|=d.guided&~d.assigned;count=cursor;return {};
        }
        if(now<earliest||now<rows[cursor].due)return {};
        if(d.wave.mask&&now<d.wave.begin(rows[cursor].group))return {};
        // For distinct, validated non-overlapping pieces one issue per
        // spacing is sufficient. The previous limb may be rebuilding in SMP.
        const bool independentPair=cursor&&d.wave.mask&&rows[cursor].group==crown&&
            rows[cursor-1].group==crown&&rows[cursor].headOnly&&rows[cursor-1].headOnly&&
            !(rows[cursor-1].slots&rows[cursor].slots);
        if(cursor&&!independentPair&&(!d.wave.mask||rows[cursor-1].group==rows[cursor].group)){
            const auto& prev=rows[cursor-1];
            // An unusually quick next part must not overtake the preceding
            // ray while it is still landing. A missing mesh cannot hold a
            // performance open beyond its short visual cue.
            if(now<(prev.attached<0.f?prev.issued+Director::ribbon:prev.attached+.105f))return {};
        }
        auto& r=rows[cursor++];
        r.issued=now;
        earliest=now+spacing;
        if(!((d.sent|d.assigned)&(1u<<r.group)))d.contact[r.group]=d.wave.mask?(std::max)(now,d.wave.cross[r.group]):now;
        d.sent|=1u<<r.group;
        return r;
    }
};
// An item is never split by ARMA partition. Stage at most one actual
// detach per rendered frame. Overslept or refused work belongs to ExitRestore.
struct Unweave {
    struct Item{
        unsigned form{},slots{},k{};
        template<class Forms,class Counts,class T>
        bool tracked(const Forms& items,const Counts& before,const Counts& added,T* a)const{
            if(!a||before.size()!=items.size()||added.size()!=items.size())return false;
            const auto it=std::find(items.begin(),items.end(),a);
            if(it==items.end()||std::find(it+1,items.end(),a)!=items.end())return false;
            const auto i=size_t(it-items.begin());
            return before[i]>=0&&added[i]>=0&&added[i]<=1&&(before[i]>0||added[i]==1);
        }
    };
    int job{};
    unsigned count{},cursor{};
    std::array<Item,32> list{};
    bool add(unsigned form,unsigned slots,unsigned k){
        if(!form||!slots||(slots&(1u<<22))||k>=none||count==list.size())return false;
        for(unsigned i=0;i<count;++i)if(list[i].form==form)return false;
        auto i=count++;
        while(i&&list[i-1].k<k){list[i]=list[i-1];--i;}
        list[i]={form,slots,k};return true;
    }
    Item take(const Wave& wave,float t){
        if(!job||cursor>=count||!std::isfinite(t)||t>1.57f||t<wave.reverseAt(list[cursor].k))return {};
        return list[cursor++];
    }
};
// Cover the small gap from the actual spell event to the quest's own
// reservation. No wait, retry or replay. A missing script cannot retain
// priority, and an existing writer or load recovery is never displaced.
constexpr bool castPriority(std::int64_t elapsedUs,bool queued,bool maintenance){
    return !maintenance&&elapsedUs>=0&&elapsedUs<(queued?1500000:300000);
}
// The final undress still owns the body, head, slot 52 and every uncertain
// item. Only lend time already occupied by the bottom-up dissolve.
struct ShedWindow {
    int job{};
    std::array<unsigned,3> tried{};
    unsigned count{};
    float last=-1.f;
    bool open(float t)const{
        return job>0&&count<tried.size()&&t>=.86f&&t<1.088f&&t-last>=.045f;
    }
    bool pending(unsigned form)const{
        return form&&std::find(tried.begin(),tried.end(),form)==tried.end();
    }
    void mark(unsigned form,float t){
        if(open(t)&&pending(form)){tried[count++]=form;last=t;}
    }
    static bool allowed(unsigned bits){
        constexpr unsigned held=(1u<<0)|(1u<<1)|(1u<<2)|(1u<<11)|(1u<<12)|(1u<<22);
        return bits&&!(bits&held);
    }
};
// The owner, race and outfit family are validated by CurrentPlan31. Never
// reuse provider reads across a menu, change of slot 52, or legacy plan.
inline bool sameStripInputs(std::uint64_t menu,std::uint64_t currentMenu,int revision,int currentRevision,
                            unsigned worn,unsigned currentWorn,bool enabled,bool currentEnabled){
    return menu&&menu==currentMenu&&revision>=0&&revision==currentRevision&&
           worn==currentWorn&&enabled==currentEnabled;
}
struct Session {
    Key key{};
    unsigned mask{},delivered{},muted{},done{},events{},sheds{};
    unsigned caughtUp{},expiredSound{},mountSound{};
    float t{};
    bool active{},paused{};
    void restart(Key id,unsigned candidates){
        *this={};key=id;mask=candidates&all;active=true;
    }
    bool owns(Key id)const{return active&&key==id;}
    bool stop(Key id){if(!owns(id))return false;active=false;paused=false;return true;}
    // A single biped rebuild can span 300-400 ms. Recover one overdue
    // accent per update. Never replay a multi-second backlog after a hitch.
    bool due(unsigned bit,float at,float step,bool& recovered,float end){
        const float late=t-at;
        if(late<-.00001f)return false;
        if(late>.107f){
            if(step>.60f||late>.52f){
                done|=bit;muted|=bit;expiredSound|=bit;return false;
            }
            if(recovered&&t<end)return false;
            recovered=true;caughtUp|=bit;
        }
        done|=bit;delivered|=bit;
        return true;
    }
    template<class Audio>
    void withdraw(Key id,float now,const Director& d,Audio&& fire){
        if(!owns(id)||!d.reverse||paused||!std::isfinite(now)||now<t)return;
        const auto step=now-t;
        bool recovered=false;
        t=(std::min)(returnEnd,now);
        for(unsigned i=0;i<std::size(cues);++i){
            const unsigned flag=1u<<i;
            if(done&flag)continue;
            auto c=cues[i];
            // The quiet return keeps one floor pulse and a hand-back cue.
            // Material transients follow confirmed outgoing pieces, even
            // when another effect prevents changing their shader.
            if(c.form==0x801)c.start=.04f;
            else if(c.form==0x809){c.start=.035f;c.gain=.47f;}
            else if(c.form==0x811)c.start=(std::max)(1.58f,d.wave.reverseAt(crown)+.08f);
            else if(c.form>=0x80a&&c.form<=0x80f){
                unsigned group=c.form-0x80a;
                if(!(mask&(d.outgoing|d.outbound)&(1u<<group)))continue;
                c.start=d.wave.reverseAt(group)-.046f;c.gain=.38f;
            }else continue;
            if(due(flag,c.start,step,recovered,returnEnd))fire(i,c);
        }
    }
    template<class Audio,class Event>
    void advance(Key id,float seconds,bool pause,Audio&& fire,Event&& event,const Director* d=nullptr){
        if(!owns(id))return;
        paused=pause;
        if(pause||!std::isfinite(seconds)||seconds<0.f)return;
        t=(std::min)(finish,t+seconds);
        bool recovered=false;
        for(unsigned i=0;i<std::size(cues);i++){
            const Cue& c=cues[i];auto bit=1u<<i;
            if(done&bit)continue;
            const float at=d?d->soundAt(c):c.start;
            if(t+.00001f<at){
                if(t>=finish){done|=bit;muted|=bit;}
                continue;
            }
            if(c.required&&!(mask&c.required)){done|=bit;muted|=bit;continue;}
            const unsigned evidence=d?(d->spell|(c.form>=0x80a?d->lit:d->present)):all;
            const bool byMount=d&&c.required&&!(c.required&evidence);
            if(byMount&&!(d->mounted&c.required)){
                if(t>=finish){done|=bit;muted|=bit;}
                continue;
            }
            if(!due(bit,at,seconds,recovered,finish))continue;
            if(byMount)mountSound|=bit;
            fire(i,c);
        }
        for(unsigned i=0;i<6;i++){
            unsigned bit=1u<<i;
            if(!(mask&bit)||(d&&!d->has(i)))continue;
            if(!(events&bit)&&t>=(d?d->contact[i]:strike[i])&&(!d||((d->lit|d->spell)&bit))){events|=bit;event(i,false);}
            if(!(sheds&bit)&&t>=(d?d->shatter[i]:burst[i])&&(!d||((d->lit|d->spell)&bit))){sheds|=bit;event(i,true);}
        }
    }
};
struct Layer {float fill{},edge{};bool hide{};};
inline Layer costume(float t,unsigned k,bool before,bool gentle){
    if(k>=6||t<0.f||t>=finish)return {};
    float a=before?ramp(.30f,.63f,t):1-ramp(burst[k]-.015f,burst[k]+.070f,t);
    float e=before?ramp(.26f,.45f,t):1-ramp(burst[k]+.005f,burst[k]+.124f,t);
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
