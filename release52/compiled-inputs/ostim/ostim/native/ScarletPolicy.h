#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstddef>
#include <cmath>
#include <type_traits>
#include <optional>
#include <string_view>
namespace psq::scarlet {
using I=std::int32_t;
constexpr I version=2;
constexpr I lastMark=18;
constexpr I removedMark=19; // A retired save ID, never renumbered or clamped to rank ten.
constexpr I inkV5=20; // 19 remains retired. The classic catalogue and thrall IDs stay unchanged.
constexpr bool validMark(I mark){return (mark>=0 && mark<=lastMark)||mark==inkV5;}
constexpr int inkMaskV5(int rank){return (rank>=2?2:0)|(rank>=3?8:0);}
constexpr int inkPartV5(int area,int rank){
    rank=std::clamp(rank,1,10);
    if(area==1 && rank>=2)return rank<4?2:4;
    if(area==3 && rank>=3)return rank<5?3:rank;
    return 0;
}
template<class Job>bool retireOldMark(Job& job){
    if(job.integer("SuccubusTattooSelection")!=removedMark)return false;
    // Disable before returning to the automatic index so no rank texture is painted.
    job.field("EnableDragonbornSuccubusTattoo").SetBool(false);
    job.field("SuccubusTattooSelection").SetSInt(0);
    return true;
}
constexpr I headBase=31000, slotBase=32000, clearBase=34000, undoBase=35000;
constexpr I slotCode(int column, int index){return slotBase+column*100+index;}
constexpr I headCode(int column,int index){return headBase+column*100+index;}
constexpr int wlIndex[]={5,6,7,-1};
constexpr int headSourceSlot[]={42,43,44,55};
constexpr int headSlot[]={54,43,59,55}; // only private ARMA for 54/59, real ear & blindfold slots
struct Head {
    I proxy{}; // reserved 11/12 when a custom combination is in use
    std::array<I,4> piece{}; // stable file key << 16 | local ID, no load index
    bool empty() const {return std::all_of(piece.begin(),piece.end(),[](int v){return v==0;});}
    auto operator<=>(const Head&) const=default;
};
constexpr int pieceKey(int file, int id){return (file<<16)|id;}
constexpr bool conflicts(int column,int other,int choice,int otherChoice){
    return choice && otherChoice && ((column==0 && other==14 && otherChoice==0x87c) ||
           (column==14 && choice==0x87c && other==0));
}
// Runtime-only undo for a single group. A changed race, source or selected piece invalidates it.
struct WardrobeSelection {
    I family=-1,source=-1;
    std::uint32_t race{};
    std::array<I,15> ids{};
    auto operator<=>(const WardrobeSelection&) const=default;
    bool usable()const{return race && (family==0||family==1)&&((source>=0&&source<=8)||source==100||source==101);}
};
struct WardrobeHistory {
    WardrobeSelection before{},after{};
    void remember(const WardrobeSelection& was,const WardrobeSelection& now){
        if(was!=now){
            before=was;after=now;
            if(was.race!=now.race || was.family!=now.family)*this={};
        }
    }
    bool available(const WardrobeSelection& now)const{return before.usable()&&after.usable()&&after==now;}
};

struct Ink {
    // Derived defaults until the player edits this area's style. Values are integer percentages.
    I active{},mode{},tint=0xffffff,opacity=100,glow=0xff689c,intensity=150;
    I colorByEnergy{},alphaByEnergy{},shineByEnergy{},powerByEnergy{};
    I high=0xff5784,low=0x61143f,shineHigh=0xffabcd,shineLow=0xb02461;
    auto operator<=>(const Ink&) const=default;
    bool valid()const {
        for(I i:{active,colorByEnergy,alphaByEnergy,shineByEnergy,powerByEnergy})if(i<0 || i>1)return false;
        for(I i:{tint,glow,high,low,shineHigh,shineLow})if(i<0 || i>0xffffff)return false;
        return mode>=0 && mode<=2 && opacity>=0 && opacity<=100 && intensity>=0 && intensity<=300;
    }
};
struct Display { I color;float alpha;I glow;float intensity; };
inline I interpolate(I a,I b,float t){
    int rgb=0;
    for(int n:{0,8,16})rgb|=int(std::lround(std::lerp(float((a>>n)&255),float((b>>n)&255),t)))<<n;
    return rgb;
}
inline Display sample(const Ink& ink,float ratio){
    float t=std::isfinite(ratio)?std::clamp(ratio,0.f,1.f):0.f;
    I color=ink.colorByEnergy?interpolate(ink.low,ink.high,t):ink.tint;
    float opacity=ink.opacity*.01f;
    if(ink.alphaByEnergy)opacity=(std::max)(.15f,t*opacity);
    I glow=!ink.mode?0:ink.mode==1?color:ink.shineByEnergy?interpolate(ink.shineLow,ink.shineHigh,t):ink.glow;
    return {color,opacity,glow,ink.mode?ink.intensity*.01f*(ink.powerByEnergy?t:1.f):0.f};
}
struct State {
    Head head{};
    I regionMask=-1; // -1 follows existing HenshinTattoo, bit order matches the old receipt table
    I manualMark{}; // previous static choice when rank following is on
    std::array<Ink,5> ink{}; // belly, body, face, hands, feet
    I audio=1,hover=1,volume=100,effects=1,tips=1,step=5,glints=1,reverse=0;
    I wheel=0;
    I validMask(bool legacy)const{return !legacy?0:regionMask<=0?15:regionMask;}
    bool valid()const{
        if(head.proxy && head.proxy!=11 && head.proxy!=12)return false;
        if(head.empty()!=(head.proxy==0))return false;
        for(auto id:head.piece)if(id<0 || id>=0x40000)return false;
        if(regionMask < -1 || regionMask>15 || !validMark(manualMark))return false;
        for(auto v:{audio,hover,effects,tips,glints,reverse})if(v<0 || v>1)return false;
        return wheel>=0 && wheel<=2 && volume>=0 && volume<=100 && (step==1||step==5||step==10) &&
            std::all_of(ink.begin(),ink.end(),[](const auto& i){return i.valid();});
    }
    bool validOnLoad(){
        // Older SG50 records can remember the removed choice even while following levels.
        if(manualMark==removedMark)manualMark=0;
        return valid();
    }
    auto operator<=>(const State&) const=default;
};
static_assert(std::is_trivially_copyable_v<State> && sizeof(State)==86*4 && offsetof(State,wheel)==85*4);
// Undo only tattoo fields. Never restore a previous outfit, audio level or UI preference.
struct InkSnapshot {
    std::array<Ink,5> inks{};
    int mask=-1,manual{},mark{};
    bool legacy{},active{};
    InkSnapshot()=default;
    InkSnapshot(const State& s,int m,bool l,bool a):inks(s.ink),mask(s.regionMask),manual(s.manualMark),mark(validMark(m)?m:0),legacy(l),active(a && validMark(m)){}
    void apply(State& s)const{s.ink=inks;s.regionMask=mask;s.manualMark=manual;}
    auto operator<=>(const InkSnapshot&) const=default;
};
struct InkHistory {
    InkSnapshot before{},after{};
    int area=-1,section=0;
    bool available(const InkSnapshot& live,int i,int pg)const{return area>=0 && area==i && section==pg && live==after && validMark(before.mark) && validMark(before.manual);}
    void remember(const InkSnapshot& was,const InkSnapshot& current,int i,int pg){
        if(was!=current){before=was;after=current;area=i;section=pg;}
    }
};

constexpr std::array<int,5> maskByRegion{0,1,8,2,4};
constexpr std::array<int,4> receiptToRegion{1,3,4,2};
inline int nextPercent(int value,int delta,int step=5,bool fine=false,bool coarse=false){
    return std::clamp(value+std::clamp(delta,-64,64)*(fine?1:coarse?10:step),25,300);
}
}
