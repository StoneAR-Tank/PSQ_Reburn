#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>
#include <random>
#include <format>
#include <atomic>
#include "SceneQueue.h"
#include "SceneRules.h"
#include "../native/AddressGuard.h"
#include "Nonlethal.h"
#ifdef GetObject
#undef GetObject
#endif

#ifdef PSQ_QUEUE_OSTIM
#include "NPCOStim.inc"
#endif
namespace {
// Generation seed only. An unavailable entropy provider must not throw in DllMain.
static int sessionSeed() noexcept {
    return static_cast<int>(std::chrono::steady_clock::now().time_since_epoch().count() & 0x3fffffff);
}
psq::SceneQueue queue{sessionSeed()};
using Tag=RE::StaticFunctionTag;
std::atomic_bool verifiedStoreScript{false};
std::atomic_int recoveredRequest{-1};
bool FirstRecovery(Tag*,int request){return request>=0 && recoveredRequest.exchange(request,std::memory_order_relaxed)!=request;}
void Open(Tag*,int t,int e,int g){queue.open({t,e,g});}
int Current(Tag*,int t,int e,int g){return queue.current({t,e,g});}
std::atomic_uint64_t world{};
struct RoleTicket {
    RE::FormID thread{}, other{};
    RE::BGSRefAlias* animation{};
    int playerSlot{}, role{};
    bool started{};
};
std::mutex roleMutex;
RoleTicket ticket;
void StampRole(Tag*,RE::TESQuest* thread,RE::Actor* other,RE::BGSRefAlias* anim,int slot,int role){
    if(!thread||!other||!anim)return;
    std::scoped_lock lock(roleMutex);
    ticket={thread->GetFormID(),other->GetFormID(),anim,slot,role,false};
}
void DropRole(Tag*,RE::TESQuest* thread){
    std::scoped_lock lock(roleMutex);
    if(!thread||ticket.thread==thread->GetFormID())ticket={};
}
int ReadRole(Tag*,RE::TESQuest* thread,RE::Actor* other,RE::BGSRefAlias* anim,int slot,int phase){
    if(!thread||!other||!anim)return -1;
    std::scoped_lock lock(roleMutex);
    if(ticket.thread!=thread->GetFormID())return -1;
    if(ticket.other!=other->GetFormID()||ticket.animation!=anim||slot!=ticket.playerSlot ||
       (phase==0&&ticket.started)){ticket={};return -1;}
    if(phase==1&&!ticket.started){ticket={};return -1;}
    auto role=ticket.role;
    if(phase==0)ticket.started=true;else ticket={};
    return role;
}
bool HoldDrainPaint(Tag*){return queue.holdPaint();}
bool HoldCatalog(Tag*){return queue.holdCatalog();}
bool ContinueCatalog(Tag*,bool current,int load,int sync){return queue.continueCatalog(current,load,sync);}
bool HoldDrainStats(Tag*){return queue.holdStats();}
float SeparateAmount(Tag*,float duration,float rank,int arousal,bool aggressive){
    auto start=std::chrono::steady_clock::now();
    if(!std::isfinite(duration)||!std::isfinite(rank)||duration<=0||rank<=0)return 0.f;
    float amount=duration*rank;
    amount*=static_cast<float>((std::max)(50,arousal))/50.f;
    if(aggressive)amount*=2.f;
    queue.recordArithmetic(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
    return std::isfinite(amount)?amount:0.f;
}
void MarkEnd(Tag*,int t,int e,int g){queue.markEnd({t,e,g});}
std::string EndMetrics(Tag*,int t,int e,int g,std::string timing){
    return std::format("{} endSexSettleMs={:.3f} receiptNativeMs={:.6f} receiptNativeScope=amountArithmeticTotal",timing,queue.endMs({t,e,g}),queue.arithmeticMs({t,e,g}));
}
int BeginPreparation(Tag*){return queue.beginPreparation();}
void ReleasePaint(){
    auto* tasks=SKSE::GetTaskInterface();
    if(!tasks)return;
    const auto generation=world.load();
    const auto work=queue.takeBackground();
    if(!work)return;
    tasks->AddTask([generation,work]{
        if(generation!=world.load())return;
        auto* data=RE::TESDataHandler::GetSingleton();
        auto* q=data?data->LookupForm<RE::TESQuest>(0xD62,"PSQ PlayerSuccubusQuest.esm"):nullptr;
        auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
        if(!q || !vm)return;
        // Rechecking the three dirty bits independently ensures that an
        // absent optional racial script cannot suppress stats or painting.
        auto background=[&](const char* method){
            RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> reply;
            if(!vm->DispatchStaticCall("PSQBackground039",method,RE::MakeFunctionArguments(static_cast<RE::TESQuest*>(q)),reply))
                SKSE::log::warn("[PSQ-SCENE] optional refresh unavailable: {}",method);
        };
        if(work.stats&&!queue.holdStats())background("RefreshDrainStats");
        if(work.catalog&&generation==world.load()&&!queue.holdCatalog()){
            auto* policy=vm->GetObjectHandlePolicy();
            RE::BSTSmartPointer<RE::BSScript::Object> script;
            if(policy&&vm->FindBoundObject(policy->GetHandleForObject(q->GetFormType(),q),"PlayerSuccubusQuestScript",script)&&script){
                RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> reply;
                vm->DispatchMethodCall(script,"SyncRacialTraitDisplay",RE::MakeFunctionArguments(),reply);
            }
        }
        if(work.paint&&generation==world.load()&&!queue.holdPaint()){
            background("QueueSatietyPaint");
            SKSE::log::info("[PSQ-SCENE] tattooSuppressedDuringScene={}",work.paint);
        }
    });
}
void EndPreparation(Tag*,int token){queue.endPreparation(token);ReleasePaint();}
void CatalogIdle(Tag*,int load,int sync){queue.catalogIdle(load,sync);ReleasePaint();}
void Forget(Tag*,int t,int e,int g){queue.forget({t,e,g});ReleasePaint();}
// Tracked StorageUtil gear and provider gender remain authoritative at the caller.
int WornRole(Tag*,RE::Actor* who){
    if(!who||who->IsDeleted())return -1;
    if(who->HasKeywordString("TNG_Gentlewoman"))return 0;
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!data)return -1;
    constexpr auto trx="SOS - TRX - Futanari Addon.esp";
    const bool hasTrx=data->LookupLoadedModByName(trx)||data->LookupLoadedLightModByName(trx);
    if(hasTrx){
        auto* faction=data->LookupForm<RE::TESFaction>(0xD63,trx);
        if(faction && who->IsInFaction(faction))return 0;
    }
    auto* worn=who->GetWornArmor(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(1u<<22));
    if(!worn)return 1;
    if(worn==data->LookupForm<RE::TESObjectARMO>(0xCBF5,"PSQ PlayerSuccubusQuest.esm") ||
       (worn->HasKeywordString("SOS_Genitals")&&!worn->HasKeywordString("SOS_PubicHair")))return 0;
    if(hasTrx){
        auto id=worn->GetLocalFormID();
        switch(id){
        case 0x842:case 0x840:case 0x83E:case 0x36C0D:case 0x36C0B:case 0x36C09:
        case 0x83C:case 0x35BE4:case 0xD77:
            if(worn==data->LookupForm<RE::TESObjectARMO>(id,trx))return 0;
        }
    }
    return 2; // Check old-save quest armor properties.
}
int Reserve(Tag*,int h,int actor){return queue.reserve(h,actor);}
bool Observe(Tag*,int receipt,int count){return queue.observe(receipt,count);}
bool Offer(Tag*,int receipt,int count,int paid){return queue.offer(receipt,count,paid);}
bool CurrentRoster(Tag*,int receipt){return queue.currentRoster(receipt);}
float Positive(Tag*,float value){return std::isfinite(value)&&value>0.f?value:0.f;}
bool BuiltinStore(Tag*,RE::SpellItem* spell){
    if(!spell||spell->effects.size()!=1)return false;
    auto* file=spell->GetFile(0);
    if(!file||file->GetFilename().empty()||::_stricmp(file->GetFilename().data(),"PSQ PlayerSuccubusQuest.esm")||spell->GetFile()!=file||spell->GetLocalFormID()!=0x1D3C)return false;
    auto* entry=spell->effects[0];auto* effect=entry?entry->baseEffect:nullptr;
    if(!effect||effect->GetFile(0)!=file||effect->GetFile()!=file||effect->GetLocalFormID()!=0x1D38)return false;
    if(verifiedStoreScript.load(std::memory_order_relaxed))return true;
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    RE::BSTSmartPointer<RE::BSScript::ObjectTypeInfo> type;
    if(!vm||!vm->GetScriptObjectType("psqinternalsemenscript",type)||!type)return false;
    const auto* funcs=type->GetMemberFuncIter();
    for(std::uint32_t i=0;funcs&&i<type->GetNumMemberFuncs();++i)
        if(funcs[i].func&&funcs[i].func->GetName()=="CreditStored044"){
            verifiedStoreScript.store(true,std::memory_order_relaxed);
            return true;
        }
    return false;
}
bool StableBefore(Tag*,int receipt){return queue.stableBefore(receipt);}
void Publish(Tag*,int receipt,int flags,float time){queue.publish(receipt,flags,time);}
void Roster(Tag*,int h){queue.roster(h);}
int Acquire(Tag*,int h){return queue.acquire(h);}
bool Pop(Tag*,int owner,RE::reference_array<int> data,RE::reference_array<float> clock){
    if(data.size()!=3||clock.size()!=1){queue.releaseWorker(owner);return false;}
    psq::Receipt item;
    if(!queue.pop(owner,item))return false;
    data[0]=item.actor;data[1]=item.count;data[2]=item.flags;clock[0]=item.time;return true;
}
bool Busy(Tag*,int h){return queue.busy(h);}
bool NextSame(Tag*,int owner,RE::Actor* source,RE::reference_array<int> data,RE::reference_array<float> clock){
    if(!source||source->IsDisabled()||source->IsDeleted()||source->IsDead()||data.size()!=3||clock.size()!=1)return false;
    psq::Receipt item;
    if(!queue.popSame(owner,source->GetFormID(),item))return false;
    data[0]=item.actor;data[1]=item.count;data[2]=item.flags;clock[0]=item.time;
    return true;
}
bool Close(Tag*,int t,int e,int g){if(!queue.close({t,e,g}))return false;ReleasePaint();return true;}
bool Stop(Tag*,int h){return queue.stop(h);}
int Audit(Tag*,int h,bool final){return queue.audit(h,final);}
float SeparateTime(Tag*,int t,int e,int g,int actor){return queue.separateTime({t,e,g},actor);}
std::string Timing(Tag*,int t,int e,int g){
    const auto m=queue.metrics({t,e,g});
    auto summary=std::format("thread={} receipts={} normal={} fast={} peakQueued={} queuedMs={:.2f} longestQueuedMs={:.2f} dispatchMs={:.2f} longestMs={:.2f} externalCasts={} castMs={:.2f} longestCastMs={:.2f}",t,m.receipts,m.normal,m.fast,m.maxQueued,m.queueMs,m.worstQueueMs,m.dispatchMs,m.longestMs,m.casts,m.castMs,m.longestCastMs);
    summary+=std::format(" completed={} receiptTotalMs={:.3f} receiptMaxMs={:.3f}",m.completed,m.totalReceiptMs,m.worstReceiptMs);
    summary+=std::format(" pendingDuplicates={}",queue.duplicates());
    for(const auto& r:m.timings){
        summary+=std::format("\n[PSQ-RECEIPT] thread={} epoch={} generation={} ticket={} actor={:08X} count={} queueMs={:.3f} processingMs={:.3f} receiptMs={:.3f}",
            t,e,g,r.ticket,static_cast<std::uint32_t>(r.actor),r.count,r.queuedMs,r.processingMs,r.totalMs);
    }
    return summary;
}
void RecordCast(Tag*,int tid,int epoch,int gen,float ms){queue.recordCast({tid,epoch,gen},ms);}
int TrackedCount(Tag*,RE::BGSRefAlias* alias){
    if(!alias)return -1;
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    auto* policy=vm?vm->GetObjectHandlePolicy():nullptr;
    RE::BSTSmartPointer<RE::BSScript::Object> object;
    if(!policy||!vm->FindBoundObject(policy->GetHandleForObject(RE::BGSRefAlias::VMTYPEID,alias),"sslActorAlias",object)||!object)return -1;
    // Resolve the variable from this provider's metadata. Read its value through the VM.
    const auto* field=object->GetVariable("Orgasms");
    if(!field)return -1;
    RE::BSScript::Variable snapshot;
    auto index=static_cast<std::uint32_t>(field-object->variables);
    return vm->GetVariableValue(object,index,snapshot)&&snapshot.IsInt()?snapshot.GetSInt():-1;
}
int TrackedActorCount(Tag* tag,RE::BGSRefAlias* alias,RE::Actor* actor){
    if(!actor)return -2;
    if(!alias)return -1;
    if(alias->GetActorReference()!=actor)return -2;
    int count=TrackedCount(tag,alias);
    return alias->GetActorReference()==actor?count:-2;
}
int MemberState(Tag*,RE::Actor* actor){
    if(!actor||actor->IsDeleted()||actor->IsDisabled()||actor->IsDead())return 0;
    return actor->IsEssential()||actor->IsProtected()||actor->IsChild()?1:2;
}
int Disposition(Tag*,int current,float amount,float rank,float roll){return psq::disposition(current,amount,rank,roll);}
bool HasDigestJob(Tag*,RE::TESQuest* provider,RE::Actor* player,RE::BSFixedString expected){
    if(!provider||!player||expected.empty())return false;
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    auto* policy=vm?vm->GetObjectHandlePolicy():nullptr;
    using Object=RE::BSTSmartPointer<RE::BSScript::Object>;
    Object script;
    if(!policy||!vm->FindBoundObject(policy->GetHandleForObject(provider->GetFormType(),provider),"sr_inflateQuest",script)||!script)return false;
    auto read=[&](const Object& obj,const char* key,RE::BSScript::Variable& out){
        auto field=obj->GetVariable(key);
        return field&&vm->GetVariableValue(obj,static_cast<std::uint32_t>(field-obj->variables),out);
    };
    RE::BSScript::Variable threads;
    if(!read(script,"::threads_var",threads)||!threads.IsObjectArray())return false;
    auto slots=threads.GetArray();
    if(!slots)return false;
    bool found=false;
    for(auto& slot:*slots){
        if(!slot.IsObject()||!slot.GetObject())continue;
        auto* alias=slot.Unpack<RE::BGSRefAlias*>();
        if(!alias||alias->GetActorReference()!=player)continue;
        Object job;
        RE::BSScript::Variable callback;
        if(found||!vm->FindBoundObject(policy->GetHandleForObject(RE::BGSRefAlias::VMTYPEID,alias),"sr_inflateThread",job)||!job||!read(job,"cb",callback)||!callback.IsString()||callback.GetString()!=expected)return false;
        found=true;
    }
    return found;
}
std::vector<RE::Actor*> UniqueMembers(Tag*,std::vector<RE::Actor*> raw){return psq::uniqueMembers(raw);}
RE::Actor* ResolveMember(Tag* tag,int id){
    auto* actor=id?RE::TESForm::LookupByID<RE::Actor>(static_cast<RE::FormID>(id)):nullptr;
    return MemberState(tag,actor)?actor:nullptr;
}
std::vector<int> PreviousSlots(Tag*,std::vector<RE::Actor*> people,std::vector<RE::Actor*> previous){
    return psq::previousSlots(people,previous);
}
std::vector<int> DepartedSlots(Tag*,std::vector<RE::Actor*> previous,std::vector<RE::Actor*> people,RE::Actor* player){
    return psq::departedSlots(previous,people,player);
}
float Affordable(Tag*,float requested,float available){return psq::affordable(requested,available);}
bool SameMembers(Tag*,std::vector<RE::Actor*> raw,std::vector<RE::Actor*> saved){return psq::sameMembers(raw,saved);}
#include "CommitNonlethal048.inc"
bool Register(RE::BSScript::IVirtualMachine* vm){
    if(!vm)return false;
    vm->RegisterFunction("CommitNonlethal048","PSQSceneQueue",CommitNonlethal048);
#ifdef PSQ_QUEUE_OSTIM
    npcOStim::bind(vm);
#endif
#define REG(fn) vm->RegisterFunction(#fn,"PSQSceneQueue",fn,true)
    REG(Open);REG(Current);REG(Forget);REG(Reserve);REG(Observe);REG(Publish);REG(Roster);
    REG(Acquire);REG(Pop);REG(Busy);REG(Close);REG(Stop);REG(StableBefore);
    REG(Audit);REG(SeparateTime);REG(Timing);REG(Offer);REG(Positive);REG(CurrentRoster);
    REG(Disposition);REG(FirstRecovery);REG(Affordable);REG(RecordCast);
    REG(HoldDrainPaint);REG(HoldCatalog);REG(HoldDrainStats);REG(BeginPreparation);REG(EndPreparation);
    REG(SeparateAmount);REG(MarkEnd);REG(EndMetrics);
    REG(ContinueCatalog);REG(CatalogIdle);
    vm->RegisterFunction("NextSame","PSQSceneQueue",NextSame);
    vm->RegisterFunction("ReadRole","PSQSceneQueue",ReadRole);
    vm->RegisterFunction("StampRole","PSQSceneQueue",StampRole);
    vm->RegisterFunction("DropRole","PSQSceneQueue",DropRole);
    vm->RegisterFunction("WornRole","PSQSceneQueue",WornRole);
#undef REG
    vm->RegisterFunction("TrackedCount","PSQSceneQueue",TrackedCount);
    vm->RegisterFunction("TrackedActorCount","PSQSceneQueue",TrackedActorCount);
    vm->RegisterFunction("MemberState","PSQSceneQueue",MemberState);
    vm->RegisterFunction("ResolveMember","PSQSceneQueue",ResolveMember);
    vm->RegisterFunction("PreviousSlots","PSQSceneQueue",PreviousSlots);
    vm->RegisterFunction("DepartedSlots","PSQSceneQueue",DepartedSlots);
    vm->RegisterFunction("HasDigestJob","PSQSceneQueue",HasDigestJob);
    vm->RegisterFunction("UniqueMembers","PSQSceneQueue",UniqueMembers);
    vm->RegisterFunction("SameMembers","PSQSceneQueue",SameMembers);
    vm->RegisterFunction("BuiltinStore","PSQSceneQueue",BuiltinStore);
    return true;
}
void Message(SKSE::MessagingInterface::Message* m){
    if(m&&(m->type==SKSE::MessagingInterface::kPreLoadGame||m->type==SKSE::MessagingInterface::kNewGame)){
        verifiedStoreScript.store(false,std::memory_order_relaxed);
        recoveredRequest.store(-1,std::memory_order_relaxed);
        DropRole(nullptr,nullptr);
        ++world;
        queue.reset();
#ifdef PSQ_QUEUE_OSTIM
        npcOStim::reset();
#endif
    }
}
}
SKSEPluginLoad(const SKSE::LoadInterface* skse){
    if(!skse)return false;
    SKSE::Init(skse);
    if(!psq::address::ready()){
        SKSE::log::error("PSQ v0.5 Scene Queue needs a valid Address Library for {}",skse->RuntimeVersion().string());
        return false;
    }
    auto* papyrus=SKSE::GetPapyrusInterface();auto* messages=SKSE::GetMessagingInterface();
    if(!papyrus||!messages||!SKSE::GetTaskInterface()||!papyrus->Register(Register)||!messages->RegisterListener(Message))return false;
    SKSE::log::info("PSQ v0.5 internal B04 Scene Queue loaded");
    return true;
}
SKSEPluginInfo(.Version=REL::Version{0,44,0,0},.Name="PSQ Scene Queue",.Author="PSQ Reburn contributors",.SupportEmail="",.StructCompatibility=SKSE::StructCompatibility::Independent,.RuntimeCompatibility=SKSE::VersionIndependence::AddressLibrary)

