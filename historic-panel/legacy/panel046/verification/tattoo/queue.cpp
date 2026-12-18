#include "../../native/TattooVisibility42.h"
#include <algorithm>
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
using FormID=unsigned;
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
namespace log {void warn(const char*,const char*){}}
}
namespace weilong {template<class T>T* form(int){return T::instance();}}
namespace external33 {bool HasNiOverride(void*){return true;}}
namespace tattooVisibility42 {bool transformOnly=false;}
namespace runtime34 {template<class T>float EnergyRatio(T&){return 0.4f;}}
namespace appearance22 {
std::mutex jobsLock;
psq::tattoo::PaintRequests tattooRequests;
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
#include "../../native/SatietyPaint039.inc"
int main(){
    using namespace appearance22;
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
    std::puts("PASS: production pump handles unloaded 3D, recovery, settle, busy transform, duplicate requests, busy paint and previous-save callbacks");
}
