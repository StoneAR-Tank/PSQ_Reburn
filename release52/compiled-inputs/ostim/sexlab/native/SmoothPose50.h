#pragma once
#include "SmoothMorph50.h"

namespace psq::morph50 {
// NiOverride owns the real key and applies it to both camera rigs. Animate
// the third-person presentation only. Every sample is absolute relative to
// the entry pose. A skeleton pointer is used for identity, never dereferenced
// in a later frame. No SetScale, scale accumulation or actor reset.
// Cache only an evaluated local value. Always resolve the live pointer first.
struct ScaleSample {
    std::uintptr_t host{},bone{};
    float phase{},live{},goal{},segment{},anchor{};
    bool repeat(std::uintptr_t root,std::uintptr_t node,float at,float value,float to,float offset,float start)const{
        return root && node && root==host && bone==node && phase==at && value==live &&
            goal==to && segment==offset && anchor==start;
    }
};
struct Scale {
    std::uintptr_t root{},bone{};
    float from=1.f, to=1.f, underlying=1.f, written=1.f;
    float desired=1.f, old=1.f;
    float segment{},anchor=1.f,progress{};
    bool ready{}, bound{}, sampled{}, started{}, acknowledged{}, read{};
    unsigned samples{};
    void start(float live,float intended,float before) {
        if(!positive(live)||!positive(intended)||!positive(before))return;
        from=underlying=written=live;old=before;desired=intended;
        to=live*(desired/old);
        ready=positive(to);
    }
    void baseline(float v){
        if(!ready||read||started||acknowledged||!positive(v))return;
        const float goal=from*(desired/v);
        if(!positive(goal))return;
        // A late observation of the real NiOverride key can change the
        // endpoint. Anchor the remainder at our visible pose, never restart
        // from the unmodified skeleton or multiply a provisional scale.
        if(goal!=to&&sampled&&progress>0.f&&progress<1.f){
            segment=progress;anchor=written;
        }
        old=v;to=goal;read=true;
    }
    void observe(std::uintptr_t graph,std::uintptr_t node,float live){
        if(!ready||!graph||!node||!positive(live))return;
        const bool changed=!bound||graph!=root||node!=bone;
        if(!changed && (sampled ? live==written : live==underlying))return;
        if(changed && sampled && live==written){
            // A newly cloned skeleton may inherit the very scale we drew.
            // Adopting it as the next origin would compound the live pose.
            root=graph;bone=node;
            return;
        }
        {
            // The graph may have been replaced by a skin/armor change, or
            // RaceMenu may have just applied the real key on a new root.
            // Don't feed our own interpolant back into the next frame.
            underlying=live;
            if(started && live!=from)to=live;
            else if(!started && live!=from){
                const float target=live*(desired/old);
                if(positive(target)){from=live;to=target;segment=0.f;}
            }
            root=graph;bone=node;bound=true;sampled=false;
        }
    }
    void commitBegin(){started=true;}
    void commitEnd(){acknowledged=true;}
    std::optional<float> draw(std::uintptr_t graph,std::uintptr_t node,float live,float p) {
        if(!ready||!graph||!node||!positive(live)||!std::isfinite(p))return {};
        observe(graph,node,live);
        if(desired==old&&from==to&&!segment)return {};
        progress=std::clamp(p,0.f,1.f);
        const float next=segment>0.f?blend(anchor,to,(progress-segment)/(1.f-segment)):
            blend(from,to,progress);
        if(!positive(next)||next==live)return {};
        written=next;sampled=true;++samples;
        return next;
    }
    std::optional<float> release(std::uintptr_t graph,std::uintptr_t node,float live)const{
        if(!ready||!bound||!sampled||!graph||!node||root!=graph||bone!=node||
            live!=written||!positive(underlying))return {};
        // If NiOverride was already at exactly our last sample its native
        // update may have made no observable write. Use the verified target.
        const float endpoint=acknowledged && underlying==from ? to : underlying;
        if(live==endpoint)return {};
        return endpoint;
    }
};

// The torso, not an arbitrary ornament, defines the available shape window.
// Do not keep growing the wearer under an arriving skirt or shrink inside
// a departing cuirass. Never delay an equip, rewind the actor clock or add
// a timer. A late detach shortens the free interval, with a bounded fall back
// to the original shape deadline if slot 32 did not actually change.
struct FitWindow {
    Window motion{};
    std::uint32_t source{};
    bool enabled{},reverse{},opened{},fallback{};
    float eligible{},latest{};
    float releaseAt=-1.f;
    void start(bool back,std::uint32_t initial,bool worn){
        enabled=true;reverse=back;source=initial;
        const auto limits=timing(back).shape;
        eligible=limits.begin;
        latest=limits.end-(back?.18f:.27f);
        opened=!worn;fallback=false;releaseAt=opened?0.f:-1.f;
        motion=limits;
    }
    void observe(float time,std::uint32_t item,bool attached,bool armor){
        if(!enabled||opened||!std::isfinite(time))return;
        // Skin ownership can precede the skin clone by a render pass.
        // Start the shared curve on that receipt, but defer geometry until it exists.
        // A NULL form with no clone on its own is only a transient vacancy.
        const bool left=armor?(attached&&item&&item!=source):(item!=0||attached);
        if(!left&&time<latest)return;
        opened=true;fallback=!left;releaseAt=time;
        motion.begin=(std::max)(eligible,(std::min)(latest,time));
        if(fallback&&armor&&item==source&&attached)motion.end=timing(reverse).shape.end;
    }
    float phase(float time)const {return opened?motion.at(time):0.f;}
};

// One independent completion gate for the provider. It must never borrow
// the ritual's gear/clock continuation, which may already be waiting for a horn.
struct Admission {
    bool active{}, reverse{}, offered{}, submitted{}, accepted{}, failed{}, suspended{};
    FitWindow transit;
    float deadline()const{return transit.enabled?transit.motion.end:timing(reverse).shape.end;}
    float phase(float t)const{return transit.enabled?transit.phase(t):timing(reverse).shape.at(t);}
    bool matches(bool apply,std::string_view expected,std::string_view actual)const{
        return canDraw() && !submitted && reverse!=apply &&
            (reverse || (!expected.empty() && expected==actual));
    }
    bool hold(float local) const {
        return canDraw() && !submitted && !suspended && local<deadline();
    }
    bool awaitingEndpoint(bool interrupted,float u)const {
        return canDraw() && offered && !interrupted && u==1.f;
    }
    void dispatch(){submitted=true;}
    void reject(){failed=true;}
    void success(){accepted=true;}
    bool canDraw()const {return active&&!failed&&!accepted;}
};

template<std::size_t N>
struct Attachments {
    using Ids=std::array<std::uintptr_t,N>;
    Ids previous{};
    bool known{};
    bool changed(const Ids& current){
        const bool result=!known || current!=previous;
        known=true;previous=current;return result;
    }
    void invalidate(){known=false;}
};
}
