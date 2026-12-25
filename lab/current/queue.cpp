namespace dsr52{inline bool editing=false;void menu(bool open){editing=open;}}
#include "InkABI.h"
#include "InkRepair.h"
#include <algorithm>
#include <atomic>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <functional>
#include <map>
#include <mutex>
#include <string>

// Drive the production pump using explicit game events and stubbed engine reads.
namespace RE {
struct RaceSexMenu {static constexpr auto MENU_NAME="RaceSex Menu";};struct MenuOpenCloseEvent {std::string menuName;bool opening;};using FormID=unsigned;
struct StaticFunctionTag {};
struct TESForm {
    template<class T> static T* LookupByID(FormID id){return id==42?T::instance():nullptr;}
};
struct TESQuest : TESForm {
    static TESQuest* instance(){static TESQuest quest;return &quest;}
    FormID GetFormID(){return 42;}
};
struct PlayerCharacter {
    bool loaded=false;
    bool Is3DLoaded(){return loaded;}
    static PlayerCharacter* GetSingleton(){static PlayerCharacter p;return &p;}
};
template<class T> struct BSTEventSource {};
enum class BSEventNotifyControl{kContinue};
template<class T> struct BSTEventSink {virtual BSEventNotifyControl ProcessEvent(const T*,BSTEventSource<T>*)=0;};
}
namespace SKSE {
struct ModCallbackEvent {std::string eventName;RE::TESForm* sender;};
struct Scheduler {
    std::deque<std::function<void()>> events;
    void AddTask(std::function<void()> f){events.push_back(f);}
    void runOne(){assert(events.size()==1);auto f=events.front();events.pop_front();f();assert(events.empty());}
};
Scheduler* GetTaskInterface(){static Scheduler scheduler;return &scheduler;}
namespace log {void info(const char*,const char*){}void warn(const char*,const char*){}}
}
namespace weilong {template<class T>T* form(int){return T::instance();}}
namespace external33 {bool HasNiOverride(void*){return true;}}
namespace tattooVisibility42 {bool transformOnly=false;}
namespace runtime34 {template<class T>float EnergyRatio(T&){return 0.4f;}}
namespace inkPulse {void reset(){}}
std::atomic_bool inkV5Armed{};
namespace appearance22 {
psq::tattoo::EditCycle inkCycle;void resetPlayerReceipt(){}
namespace inkNative {using V2=psq::ink_abi::IOverrideInterfaceV2;
struct Data : V2::GetVariant,V2::SetVariant {
    Type kind=Type::None;
    int color{};float amount{};std::string path;
    Type GetType() override{return kind;}
    int Int() override{return color;}
    float Float() override{return amount;}
    const char* String() override{return path.c_str();}
    void Int(int i) override{kind=Type::Int;color=i;}
    void Float(float f) override{kind=Type::Float;amount=f;}
    void String(const char* p) override{if(p){kind=Type::String;path=p;}}
    void Bool(bool) override{}
    void TextureSet(const RE::BGSTextureSet*) override{}
    bool matches(const Data& x) const{
        if(kind!=x.kind)return false;
        if(kind==Type::String)return psq::tattoo::sameTexture(path,x.path);
        if(kind==Type::Int)return color==x.color;
        return kind==Type::Float && std::abs(amount-x.amount)<0.00001f;
    }
};
struct Entry {
    float energy{};
    bool female{};
    std::string node;
    std::array<Data,5> before{},expected{};
    std::array<bool,5> present{};
    Entry(bool f,std::string n):female(f),node(std::move(n)){
        before[0].String(psq::tattoo::configuredBlank().c_str());
        before[1].Int(-1);before[2].Float(0);before[3].Int(0);before[4].Float(0);
    }
};
template<class A> bool detach(A& a,const Entry& e){
    if(a.hasSet() || !psq::tattoo::availableTexture(e.before[0].path,psq::tattoo::configuredBlank()))return false;
    auto live=a.read(0,true);
    if(!live.matches(e.expected[0]) && !(live.kind==Data::Type::String &&
        psq::tattoo::availableTexture(live.path,psq::tattoo::configuredBlank())))return false;
    for(unsigned i=0;i<5;++i)if(!a.read(i).matches(e.expected[i]))return false;
    for(unsigned i=5;i--;){
        if(!a.read(0).matches(e.expected[0]))return false;
        a.restore(i);
    }
    return !a.read(0).matches(e.expected[0]);
}

int calls{};
struct Slot{
    bool claim{};int writes{};
    std::array<Data,5> values;
    Data read(unsigned i,bool=false){return values[i];}
    bool hasSet(){return claim;}
    void restore(unsigned i){assert(i==4-writes);++writes;values[i]=entry->before[i];}
    Entry* entry;
};
void suspend(){
    ++calls;
    Entry e(true,"Body [Ovl4]");e.expected=e.before;
    e.expected[0].String("PSQ/Overlays/RankTattoos/Rank04.dds");
    e.before[2].Float(0.35f);
    for(int k=0;k<4;++k){
        Slot slot{k==1,0,e.expected,&e};
        if(k==2)slot.values[0].String("user.dds");
        if(k==3)slot.values[1].Int(123);
        assert(detach(slot,e)==(k==0));
        assert(k?slot.writes==0:slot.writes==5 && slot.values[2].amount==0.35f);
    }
}
}
std::mutex jobsLock;
psq::tattoo::MountRetry mountRetry;psq::tattoo::PaintRequests tattooRequests;
bool satietyPumpQueued=false;
std::uint64_t satietyPaintGeneration=0;
constexpr int paint=1;
std::map<std::string,bool> flags;
struct Job {
    int action{},status{},q{};
    RE::PlayerCharacter* actor{};RE::TESQuest* quest{};
    bool flag(const char* name){return flags[name];}
    int integer(const char*){return 1;}
};
std::map<int,Job*> jobs;
int GameplayQuest(RE::TESQuest*){return 1;}
bool IsReady(RE::StaticFunctionTag*){return true;}
int starts=0,ticket=5;
int StartJob(void*,RE::PlayerCharacter*,RE::TESQuest*,void*,int,int,bool,int,bool,float,std::string,bool,int,int,int,int,bool,int,int,bool){
    ++starts;return ticket;
}
void DeferTattooPaint(RE::FormID id){std::scoped_lock guard(jobsLock);tattooRequests.defer(id);}
}
namespace entry23 {
    bool priority{};
    bool playerFirst(int){return priority;}
}
#include "SatietyPaint039.inc"
int main(){
    using namespace appearance22;
    psq::tattoo::MountRetry retry;
    assert(retry.delay(false,true)==0 && retry.delay(true,true)==250);
    auto token=retry.generation;
    assert(retry.fire(token));retry.cancel();assert(!retry.fire(token));
    for(unsigned ms:{250u,500u,1000u}){
        assert(retry.delay(ms==250,true)==ms && retry.delay(false,true)==0);
        assert(retry.fire(retry.generation));
    }
    assert(retry.delay(false,true)==0);
    retry.cancel();assert(retry.delay(true,true)==250);token=retry.generation;
    retry.cancel();assert(!retry.fire(token));
    std::string state="Pending",nodes;
    assert(!psq::tattoo::publishCached(2,3,"obsolete",state,nodes) && state=="Pending" && nodes.empty());
    for(int i=0;i<2;++i){
        state="Pending";nodes.clear();
        assert(psq::tattoo::publishCached(3,3,"Body [Ovl4]",state,nodes));
        assert(state=="Active" && nodes=="Body [Ovl4]");
    }
    auto* scheduler=SKSE::GetTaskInterface();
    auto* quest=RE::TESQuest::instance();
    ReconcileTransformTattoo(true);
    scheduler->runOne();
    assert(starts==0 && tattooRequests.waiting==42);
    RE::PlayerCharacter::GetSingleton()->loaded=true;
    flags["AppearanceRecoveryInProgress"]=true;
    ReconcileTransformTattoo();scheduler->runOne();
    assert(starts==0 && tattooRequests.waiting==42);
    flags["AppearanceRecoveryInProgress"]=false;
    entry23::priority=true;
    ReconcileTransformTattoo();scheduler->runOne();
    assert(starts==0 && tattooRequests.waiting==42 && scheduler->events.empty());
    entry23::priority=false;
    SKSE::ModCallbackEvent swap{"PSQ_EquipmentSwapComplete",quest};
    tattooEquipmentSettled.ProcessEvent(&swap,nullptr);
    WakeDeferredTattoo();
    scheduler->runOne();
    assert(starts==1 && !tattooRequests.waiting);
    ReconcileTransformTattoo();assert(scheduler->events.empty());
    flags["IsHenshinchu"]=true;
    QueueSatietyPaint(nullptr,quest);QueueSatietyPaint(nullptr,quest);scheduler->runOne();
    assert(starts==1 && tattooRequests.waiting);
    flags["IsHenshinchu"]=false;
    ticket=-2;WakeDeferredTattoo();scheduler->runOne();
    assert(starts==2 && tattooRequests.waiting);
    ticket=6;WakeDeferredTattoo();scheduler->runOne();
    assert(starts==3 && !tattooRequests.waiting);
    ReconcileTransformTattoo(true);
    ++satietyPaintGeneration;satietyPumpQueued=false;tattooRequests={};
    scheduler->runOne();assert(starts==3);
    TattooGearChanged();assert(scheduler->events.empty());
    DeferTattooPaint(42);
    TattooGearChanged();TattooGearChanged();
    scheduler->runOne();assert(starts==4);
    auto before=tattooRequests.modelEvent;
    TattooGearChanged();
    tattooRequests.deferAfterDraw(42,before);
    assert(tattooRequests.pending==42);
    KickSatietyPaint();scheduler->runOne();assert(starts==5);
    tattooVisibility42::transformOnly=true;
    tattooEquipmentSettled.ProcessEvent(&swap,nullptr);scheduler->runOne();assert(starts==6);
    tattooVisibility42::transformOnly=false;
    inkV5Armed=true;
    tattooEquipmentSettled.ProcessEvent(&swap,nullptr);
    QueueSatietyPaint(nullptr,quest);QueueSatietyPaint(nullptr,quest);
    assert(scheduler->events.size()==1);scheduler->runOne();assert(starts==7);
    inkV5Armed=false;tattooVisibility42::transformOnly=true;
    tattooRequests={};mountRetry.cancel();auto first=mountRetry.generation;
    DeferTattooPaint(42);assert(mountRetry.delay(true,true)==250);
    int pre=starts;ResumeMount(42,first);scheduler->runOne();assert(starts==pre+1);
    mountRetry.cancel();ResumeMount(42,first);assert(scheduler->events.empty());
    DeferTattooPaint(42);auto stale=mountRetry.generation;assert(mountRetry.delay(true,true)==250);
    QueueSatietyPaint(nullptr,quest);ResumeMount(42,stale);scheduler->runOne();assert(starts==pre+2);
    DeferTattooPaint(42);auto unload=mountRetry.generation;assert(mountRetry.delay(true,true)==250);
    RE::PlayerCharacter::GetSingleton()->loaded=false;ResumeMount(42,unload);assert(scheduler->events.empty());
    std::puts("PASS: production pump handles unloaded 3D, recovery, settle, busy transform, duplicate requests, busy paint and previous-save callbacks");

    auto& c=inkCycle;
    const auto prior=c.epoch.load();assert(c.finish(prior));
    auto event=[](const char* name,bool open){RE::MenuOpenCloseEvent e{name,open};inkEditor.ProcessEvent(&e,nullptr);};
    event("ContainerMenu",true);assert(c.epoch==prior);
    RE::PlayerCharacter::GetSingleton()->loaded=true;
    int frozen=starts;assert(scheduler->events.empty());
    event("RaceSex Menu",true);assert(dsr52::editing);auto suspend=c.epoch.load();
    assert((suspend&1) && !c.finish(prior) && c.pending(suspend));
    event("RaceSex Menu",true);assert(c.epoch==suspend);
    assert(inkNative::calls==1 && starts==frozen && scheduler->events.empty());
    QueueSatietyPaint(nullptr,quest);scheduler->runOne();assert(starts==frozen);
    event("RaceSex Menu",false);assert(!dsr52::editing);scheduler->runOne();assert(starts==frozen+1);
    puts("PASS VM frozen, native detach, backup and ownership, deferred redraw");
    auto resume=c.epoch.load();
    assert(!(resume&1) && !c.finish(suspend) && c.pending(resume));
    c.repair();assert(!c.finish(resume));c.menu(true);c.reset();assert(!(c.epoch&1));
    puts("PASS RaceSex Menu open, duplicate, immediate close, repair and save switch");
}
