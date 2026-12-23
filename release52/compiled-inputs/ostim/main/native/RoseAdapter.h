#pragma once
#include "Rosette.h"
#include <algorithm>
#include <array>
#include <string_view>
#include <cstdint>
#include <initializer_list>

// No ESP, EditorID, language, armor set, race or body preset required.
// The inventory plan owns gameplay. These rules can only issue visual leases.
namespace psq::coronation::adapter {
using Text=std::string_view;
constexpr char fold(char c) {
    if(c=='/')return '\\';
    return (c>='A'&&c<='Z')?char(c-'A'+'a'):c;
}
inline bool has(Text s,Text key){
    return std::search(s.begin(),s.end(),key.begin(),key.end(),[](char a,char b){
        return fold(a)==fold(b);
    })!=s.end();
}
inline bool any(Text s,std::initializer_list<Text> keys){
    for(auto token:keys)if(has(s,token))return true;
    return false;
}
inline bool prefix(Text s,Text key){return s.size()>=key.size()&&has(s.substr(0,key.size()),key);}
inline bool plain(Text s,Text key){
    if(!prefix(s,key))return false;
    for(char c:s.substr(key.size()))if(!(c==' '||c=='_'||c=='.'||c==':'||c=='-'||(c>='0'&&c<='9')))return false;
    return true;
}
inline bool protectedShape(Text n,Text d){
    // No texture also covers virtual ground, SMP colliders and unresolved
    // NiOverride nodes. Never infer "garment" from a missing diffuse.
    if(d.empty()||any(n,{"facegen","femalehead","femalebody","femalefeet","femalehands",
        "body [","body_base","body_feet","3ba body","3bbb body","ube body","nude","skinbody",
        "skeleton","overlay","vagina","genital","anus","schlong","teeth","tongue","mouth",
        "pubic","eyebrow","eyelash","hairline","collider","collision","eyes","barefoot",
        "barefeet","virtualground","virtualbody","virtualhead","[ovl","sos_","_col:","triaxial"}))return true;
    if(n.size()>=4 && has(n.substr(n.size()-4),"_col"))return true;
    for(auto word:{"body","skin","feet","hands","3ba","3bbb","cbbe","bhunp","ube","basebody","naked","bodyst","hair","brow","lash"})
        if(plain(n,word))return true;
    return any(d,{"femalebody","femalehands","femalefeet","femalehead","malebody","malehands",
        "malefeet","malehead","argonianfemale","khajiitfemale","race\\skin","\\skin\\","\\skins\\",
        "\\overlays\\","\\slavetats\\","\\eyes\\","\\tintmasks\\","\\bodypaints\\","\\facegen",
        "\\genital","\\schlong","\\trx\\","\\sos\\","\\pubic","\\tattoo","\\hair\\","\\hairline",
        "dragonfleshbodyeffect","\\body.dds","\\body_1.dds","\\hands_1.dds","\\feet_1.dds"});
}
constexpr bool skipSlot(unsigned i){return i>=32||i==22;} // Equipment slot 52 is entirely outside the pass.
// Some equipped meshes *are* the missing surface. A cuirass may only have
// partial skin, and hands/feet may have no other renderable model at all.
// Use the live biped slot, ARMO and ARMA together. Name / impact zone is
// cosmetic (e.g. "Skirt" may be a child of a slot-32 torso).
inline constexpr auto bodyParts=nth(2)|nth(3)|nth(4)|nth(7)|nth(8); // 32,33,34,37,38
constexpr bool carriesBody(unsigned i,std::uint32_t armor,std::uint32_t addon){
    return !skipSlot(i)&&((nth(i)|armor|addon)&bodyParts)!=0;
}
// Slot numbers alone are insufficient on modular clothing. Never pre-cull
// the three outfit fields, even with nonstandard ARMA masks. Dynamic Clipping
// Fix can also cut the skin beneath any custom layer. Only independently
// selected horns, wings and tails keep their decorative hide/reveal in that
// case; an actual body slot always wins, regardless of its name.
constexpr bool retainCover(unsigned i,std::uint32_t armor,std::uint32_t addon,
                           unsigned group,bool explicitPiece,bool dynamicCover){
    if(skipSlot(i)||group>=none)return false;
    if(carriesBody(i,armor,addon))return true;
    if(explicitPiece)return group==chest||group==wrist||group==boots;
    return dynamicCover;
}
constexpr Group bySlot(unsigned index){
    // 30..61. Accessory slots are only a fallback, never grounds for unequipping.
    constexpr Group table[]={
        crown,crown,chest,wrist,wrist,chest,wrist,boots,boots,chest,
        belt,crown,crown,crown,crown,chest,chest,wing,belt,belt,
        crown,chest,none,belt,belt,chest,chest,wing,wrist,wrist,belt,belt
    };
    return skipSlot(index)?none:table[index];
}
constexpr Group primary(std::uint32_t slots,Group fallback){
    for(unsigned i:{2u,7u,3u,0u,1u,12u,10u,17u,4u,8u,9u,5u,6u,11u,13u,14u,15u,16u,
                    18u,19u,20u,21u,23u,24u,25u,26u,27u,28u,29u,30u,31u})
        if(slots&nth(i))return bySlot(i);
    return fallback;
}
inline Group byLeaf(Text name,Group suggested){
    // A whole cuirass can contain boots, sleeves, a belt and body skin.
    // Do not split triangles, skin weights, partitions, SMP links or node parents.
    if(any(name,{"wings","wing_","membrane","wing ","cape","cloak","羽翼","翅膀"}))return wing;
    if(any(name,{"horn","crown","circlet","helmet","headdress","headpiece","veil","hood","头冠","角饰"}))return crown;
    if(any(name,{"boot","footwear","shoe","heel","stocking","greave","sabaton","shin","sock","靴","鞋"}))return boots;
    if(any(name,{"glove","bracer","gauntlet","vambrace","wrist","elbow","ellbow","sleeve","cuff","手套","护腕"}))return wrist;
    if(any(name,{"belt","girdle","cuiss","skirt","thigh","tail_","waist","trouser","pants","panty","thong","navel","腰","裙"} )||plain(name,"tail"))return belt;
    if(any(name,{"cuirass","corset","bustier","necklace","gorget","breastplate","choker","胸甲"}))return chest;
    return suggested;
}
struct Plan {
    std::uint32_t replacing{};
    bool hideAccessories{};
    constexpr bool outgoing(bool recorded,bool strip,bool accessory,bool gallery,bool selected,std::uint32_t slots)const{
        return selected||strip||(recorded&&((replacing&slots)!=0||(hideAccessories&&accessory)))||(!recorded&&gallery);
    }
};
// Stable small offsets within each body zone. Identical left/right leaves of
// the same form remain paired. Rebinding after a node swap never rewinds time.
constexpr float stagger(std::uint32_t form,unsigned zone){
    return float(((form & 0xFFFu)*17u+zone*5u)%7u)*.007f;
}
// Smooth only sustained changes. The authored breathing arc (<1u) and the
// opening of the arms must not change the seal diameter. Never derive a new
// scale from a missing or still-uninitialised skeleton during a mesh reload.
struct Fit {
    float floor{},fit{1.f},stamp{};
    bool measured{};
    void sample(float t,float head,float span,float ground,bool reverse=false){
        if(t<(reverse?0.f:.77f)||t>(reverse?returnEnd:land)||!std::isfinite(head+ground+span+t))return;
        if(head-ground<85.f||head-ground>215.f||span<5.f||span>100.f)return;
        const float g=(std::clamp)(ground,-25.f,12.f);
        const float f=readScale(head-g,span);
        if(!measured){
            measured=true;fit=f;floor=g;
        }else{
            const float dt=(std::clamp)(t-stamp,0.f,.1f);
            const float blend=1.f-std::exp(-dt*18.f);
            if(std::abs(g-floor)>.1f)floor=lerp(floor,g,blend);
            if(std::abs(f-fit)>.012f)fit=lerp(fit,f,blend);
        }
        stamp=t;
    }
};
// A valid compact world bound helps an unnamed buckle, greave or layered
// accessory follow the bottom-up wipe. Reject zero/stale SMP simulation bounds.
// Large skinned shapes keep the group timing and are never sliced or unskinned.
inline float wipe(unsigned group,float height,float radius,float offset){
    if(group>=none)return 0.f;
    const float base=dissolve[group]-offset;
    if(!std::isfinite(height+radius)||height<1.f||height>171.f||radius<=.01f||radius>49.f)return base;
    constexpr float mid[]{148.f,115.f,111.f,108.f,90.f,32.f};
    if(std::abs(height-mid[group])>52.f)return base;
    const float cue=.85f+.35f*unit((height+18.f)/181.f);
    if(std::abs(cue-base)>.21f)return base;
    return (std::clamp)(lerp(base,cue,.74f),.86f,1.21f);
}
// Geometry rows never move a handoff backwards, even across a same-size rebuild.
// Bounds outside the calibrated body leave the group stamp unchanged.
inline float seam(unsigned k,float height,float radius){
    constexpr float mid[]{148.f,115.f,111.f,108.f,90.f,32.f};
    if(k>=none||!std::isfinite(height+radius)||height<0.f||height>188.f||radius<.05f||
       radius>60.f||std::abs(height-mid[k])>46.f)return 0.f;
    return .056f*unit(.44f+(mid[k]-height)/58.f);
}
struct Clock {
    float local{};
    float advance(float dt,bool reverse){
        if(!std::isfinite(dt)||dt<=0.f)return 0.f;
        float before=local;
        local=(std::min)(reverse?returnEnd:finish,before+dt);
        return local-before;
    }
};
// Only the independent projected light field is animated. Do not change the
// garment's material/UVs, skin partitions or NiAlphaProperty.
struct Sweep { float scale=.48f,v{},flash{},diameter=160.f; };
inline Sweep sweep(float elapsed,float releaseIn,float span){
    const float fill=ramp(0.f,.165f,elapsed);
    const float out=1-ramp(-.11f,.045f,releaseIn);
    return {.48f,lerp(-.40f,1.04f,fill)-out*1.22f,
       .23f*bell(elapsed,.025f,.07f)+.19f*bell(releaseIn,.00f,.058f),
       (std::clamp)(span,14.f,240.f)};
}
// No writable garment opacity in this contract. A unique BSShaderProperty
// does not imply a unique material. Two cuffs or both horn halves can share it.
struct Surface { float fill{},edge{};bool hide{}; float elapsed{},releaseIn{9.f}; };
inline constexpr float latestArrival=finish-.375f;
inline float releaseDelay(unsigned k,float stagger,float arrived){
    return (std::max)(stagger,arrived+.218f-burst[k]);
}
// Keep the clothing's authored alpha, vertex alpha and cutouts. Overbright
// linear colours are local to the overlay, not to the mesh or its texture.
struct Radiance {float r,g,b,rr,rg,rb,power;};
inline constexpr Radiance radiance(bool soft){
    if(soft)return {1.34f,1.16f,1.24f,1.84f,.055f,.50f,1.82f};
    return {3.60f,3.13f,3.35f,5.20f,.024f,.85f,1.40f};
}
// Convert the director's invisible interval to a non-destructive light cue.
// A stationary texture prevents a second sweep. No material or alpha edit.
// The actual swap is left to the equipment pipeline, even on very late frames.
inline Surface bodyLight(const Surface& cue,bool old,bool gentle,bool reverse,float t){
    if(!cue.hide)return cue;
    if(!old){
        // A dim edge until this part's own contact. An unassigned group
        // has no lead-in yet and must not be counted as a hit by the director.
        const float lead=cue.elapsed<0.f?ramp(-.075f,0.f,cue.elapsed):0.f;
        return {(gentle?.055f:.08f)+.075f*lead,(gentle?.12f:.20f)+.15f*lead,false,.25f,9.f};
    }
    // releaseIn is negative after the outgoing sweep. Let the flash settle
    // while the visible biped is still in use. At the end the layer fades
    // out even when the incoming item is missing or the actor hasn't rebuilt.
    const float settle=ramp(0.f,.33f,-cue.releaseIn);
    const float end=reverse?returnEnd:finish;
    const float tail=1.f-ramp(end-.24f,end,t);
    return {tail*lerp(cue.fill,gentle?.21f:.28f,settle),
            tail*lerp(cue.edge,gentle?.31f:.46f,settle),false,.25f,9.f};
}
inline Surface surface(float t,unsigned k,bool old,bool gentle,float delay,float arrived=0.f,const Director* d=nullptr){
    if(k>=none||t<0.f||t>=finish)return {};
    if(d&&d->reverse){
        if(t>=returnEnd)return {};
        if(old){
            const float stop=d->wave.reverseAt(k);
            // Raise the flash progressively from the heels. Even if a
            // multi-slot piece requires the terminal ledger pass, its torso
            // cover always remains visible until the engine detaches it.
            const float lead=(std::max)(0.f,stop-.245f);
            const float rim=.18f*ramp(.06f,.31f,t);
            return {(gentle?.70f:1.f)*ramp(lead,lead+.19f,t),
                    (gentle?.53f:1.f)*lerp(rim,1.f,ramp(lead,lead+.115f,t)),t>=stop,t-lead,stop-t};
        }
        if(arrived>returnEnd-.29f)return {};
        const float on=(std::max)(arrived,1.29f+.050f*(5-k));
        const float off=(std::min)(returnEnd-.145f,(std::max)(on+.166f,1.975f+.062f*(5-k)));
        return {(gentle?.68f:.90f)*(1-ramp(off-.03f,off+.118f,t)),
                (gentle?.52f:1.f)*(1-ramp(off,off+.143f,t)),t<on,t-on,off-t};
    }
    if(old){
        const float stop=dissolve[k]-delay;
        const float fade=bell(t,stop-.03f,.09f);
        const float hot=gentle?.76f:1.f;
        return {hot*ramp(.294f,.588f,t)*(1.f+(gentle?.04f:.19f)*fade),
                (gentle?.59f:1.f)*ramp(.23f,.46f,t),t>=stop,t-.30f,stop-t};
    }
    if(d&&(d->expired&nth(k)))return {};
    if(d&&!d->has(k))return {0,0,true};
    if(arrived>latestArrival)return {};
    const float on=d&&(d->guided&nth(k))?(std::max)(arrived,d->contact[k]):
        (d?d->contact[k]:strike[k]-.012f)+delay*.66f;
    const float off=d?d->shatter[k]+delay*.32f:burst[k]+releaseDelay(k,delay,arrived);
    const float fill=1.f-ramp(off-.015f,off+.070f,t);
    const float edge=1.f-ramp(off+.005f,off+.124f,t);
    return {fill*(gentle?.74f:1.f),edge*(gentle?.56f:1.f),t<on,t-on,off-t};
}
// Use the live skeleton as the main source. A small, plausible surface
// near the target may refine its landing. Never move a skinned vertex or
// let a skirt's stale world bound tow the effect across the character.
struct Contacts {
    Targets filtered{},sum{};
    float weight[6][2]{};
    float previous{};
    unsigned seen{};
    void begin(){
        sum={};
        for(auto& zone:weight)zone[0]=zone[1]=0.f;
    }
    void offer(const Targets& pose,unsigned k,P center,float radius){
        if(k>=none||!std::isfinite(center.x+center.y+center.z+radius)||radius<.15f||radius>42.f)return;
        constexpr float cap[]{5.f,7.f,3.5f,3.2f,3.5f,5.f};
        for(int j=0;j<2;++j){
            const P socket=pose[k][j];
            // Compact one-sided gauntlets/shoes must not magnetise the other hand/foot.
            if((k==wrist||k==boots)&&std::abs(socket.x)>1.f&&socket.x*center.x<0&&std::abs(center.x)>2.f)continue;
            const P d=center-socket;
            const float length=d.length();
            if(!std::isfinite(length)||length>radius+11.f||length<.001f)continue;
            float w=1.f/(1.f+.095f*length+.05f*radius);
            if(k==chest||k==belt)w*=.72f;
            const float coverage=1.f-unit(radius/60.f);
            const float shift=(std::min)(length*.6f,cap[k])*coverage;
            const auto offset=d*(shift/length);
            // Never aim through a paired contact into the opposite side.
            if(std::abs(socket.x)>1.f && socket.x*(socket.x+offset.x)<=0)continue;
            sum[k][j]=sum[k][j]+offset*w;weight[k][j]+=w;
            seen|=nth(k);
        }
    }
    void resolve(Targets& pose,float t){
        const float dt=(std::clamp)(t-previous,0.f,.12f);
        previous=t;
        const float blend=1.f-std::exp(-dt*26.f);
        for(unsigned k=0;k<6;k++)for(int j=0;j<2;++j){
            auto& d=filtered[k][j];
            const float w=weight[k][j];
            auto want=w>0?sum[k][j]*(1.f/w):P{};
            d=d+(want-d)*blend;
            pose[k][j]=pose[k][j]+d;
        }
    }
};
}
