// Positive proof of unchanged state only. All negative and unknown results
// return to the original quest checks and their localized notifications.
// ClaimEditTicket still owns serialization, the load epoch and the busy gate.
namespace flow50 {
bool ClearPath(RE::StaticFunctionTag*,RE::TESQuest* q,RE::Actor* a,int epoch){
    if(!q||!a||a!=RE::PlayerCharacter::GetSingleton()||!a->Is3DLoaded()||!a->GetRace()||epoch<0)return false;
    try{
        auto obj=GameplayQuest(q);
        if(!obj)return false;
        appearance22::Job j;
        j.q=obj;j.actor=a;j.quest=q;j.epoch=epoch;
        const bool manual=j.integer("QueuedTransformEpoch")==epoch&&timeline49::lastSignal.load()>0;
        if(manual){
            SKSE::log::info("[PSQ-CAST] phase=preflight epoch={} owner={} recovery={} edit={} transforming={} body={} pool={} uninstall={} raceSync={}",
                epoch,j.integer("AppearanceOperationId"),j.flag("AppearanceRecoveryPending")||j.flag("AppearanceRecoveryInProgress"),
                j.flag("AppearanceEditBusy"),j.flag("IsHenshinchu"),j.flag("BodySelectionRefreshBusy"),
                j.flag("StatPoolEditBusy"),j.flag("UninstallPrepared")||j.flag("UninstallCleanupBusy"),
                j.prop<RE::TESRace>("PlayerAppearanceRace")!=a->GetRace());
            // The shortened path assumes an idle writer. Let the complete
            // quest checks run if a previous stat or body edit is finishing.
            if(j.flag("StatPoolEditBusy")||j.flag("BodySelectionRefreshBusy"))return false;
        }
        if(j.integer("PSQLoadEpoch")!=epoch||j.prop<RE::Actor>("PlayerRef")!=a||
           j.prop<RE::TESRace>("PlayerAppearanceRace")!=a->GetRace()||
           j.flag("UninstallPrepared")||j.flag("UninstallCleanupBusy")||
           j.flag("AppearanceRecoveryInProgress")||j.flag("AppearanceRecoveryPending"))return false;
        // A potentially running alternate-start quest must check its stages.
        if(j.flag("AppearanceEditBusy"))return false;
        if(!j.flag("AlternateStartReleased")){
            if(!j.flag("AlternateStartChecked"))return false;
            const auto& alternate=j.field("AlternateStartChargen");
            if(!alternate.IsNoneObject()&&(!alternate.IsObject()||alternate.GetObject()))return false;
        }
        const auto air=external33::Airborne(nullptr,q);
        const bool beast=external33::Beast(a->GetRace());
        if(manual)SKSE::log::info("[PSQ-CAST] phase=ground epoch={} airborne={} beast={}",epoch,air,beast);
        return air==0&&!beast;
    }catch(const std::exception&){return false;}
}
}

namespace flow50 {
// A proof expires on load, publication, invalidation or any intervening writer.
// No proof is serialized. A dirty legacy plan always takes the full quest path.
struct Clean18 { int epoch{},owner{}; std::uint64_t rev{}; };
static Clean18 clean18;
static bool safe18(appearance22::Job& j,int owner,int epoch){
    auto* data=RE::TESDataHandler::GetSingleton();
    return data&&j.q&&owner>0&&runtime34::GearCurrent(j,owner,true,epoch)&&
        !j.flag("UninstallPrepared")&&!j.flag("UninstallCleanupBusy")&&
        !j.flag("AppearanceRecoveryInProgress")&&!j.flag("AppearanceRecoveryPending")&&
        !outfitPlanner28::Loaded(*data,"SexLab TDF Aggressive Prostitution.esp");
}
bool prepare18(RE::StaticFunctionTag*,int owner,int epoch){
    using namespace appearance22;
    try{
        Job j;j.quest=weilong::form<RE::TESQuest>(0xd62);if(!j.quest)return false;
        j.q=GameplayQuest(j.quest);
        if(!safe18(j,owner,epoch)||!j.field("DeferredTransformRefillClaimKey").GetString().empty())return false;
        auto& request=j.field("DeferredTransformRefillRequest");
        auto& op=j.field("DeferredTransformRefillOwner");
        auto& load=j.field("DeferredTransformRefillLoadEpoch");
        auto& until=j.field("DeferredTransformRefillUntil");
        auto& floors=j.field("DeferredTransformRefillFloors");
        auto empty=j.field("EmptyFloatArray");
        if(!request.IsInt()||request.GetSInt()==INT_MAX||!op.IsInt()||!load.IsInt()||!until.IsFloat())return false;
        std::scoped_lock lock(planLock31);
        if(plan31||clean18.owner<=0||clean18.owner!=owner-1||clean18.epoch!=epoch||clean18.rev!=revision31)return false;
        request.SetSInt(request.GetSInt()+1);op.SetSInt(-1);load.SetSInt(-1);
        until.SetFloat(0.f);floors=std::move(empty);
        clean18={epoch,owner,++revision31};
        return true;
    }catch(...){return false;}
}
using VM18=RE::BSScript::Internal::VirtualMachine;
using Latent18=RE::BSScript::LatentStatus;
struct Flush18 final:RE::BSScript::IStackCallbackFunctor{
    VM18* vm{};RE::VMStackID stack{};int owner{},epoch{};std::uint64_t revision{};
    std::weak_ptr<appearance22::TideBatch::Results> receipts;
    RE::BSTSmartPointer<RE::BSScript::Object> bound;
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>& o)override{bound=o;}
    void operator()(RE::BSScript::Variable)override{
        auto values=receipts.lock();
        SKSE::GetTaskInterface()->AddTask([vm=vm,stack=stack,owner=owner,epoch=epoch,revision=revision,values]{
            using namespace appearance22;
            bool ok=false;
            try{
                Job j;j.quest=weilong::form<RE::TESQuest>(0xd62);if(j.quest)j.q=GameplayQuest(j.quest);
                if(values&&!values->failed&&safe18(j,owner,epoch)&&
                   std::all_of(values->values.begin(),values->values.begin()+5,[](auto& v){return v.IsBool();})&&
                   values->values[5].IsInt()&&values->values[6].IsInt()){
                    std::scoped_lock lock(planLock31);
                    if(revision==revision31&&!plan31){
                        clean18={epoch,owner,revision};ok=true;
                    }
                }
            }catch(...){}
            vm->ReturnLatentResult(stack,bool(ok));
        });
    }
};
Latent18 finish18(VM18* vm,RE::VMStackID stack,RE::StaticFunctionTag*,int owner,int epoch){
    using namespace appearance22;
    if(!SKSE::GetTaskInterface())return Latent18::kFailed;
    auto fallback=[vm,stack](){
        SKSE::GetTaskInterface()->AddTask([vm,stack]{vm->ReturnLatentResult(stack,false);});
        return Latent18::kStarted;
    };
    try{
        Job j;j.quest=weilong::form<RE::TESQuest>(0xd62);
        if(!j.quest||!SKSE::GetTaskInterface())return fallback();
        j.q=GameplayQuest(j.quest);
        if(!safe18(j,owner,epoch))return fallback();
        TideBatch batch;
        auto* q=static_cast<RE::TESForm*>(j.quest);
        for(auto name:{"PSQ_EquipPlanOwner","PSQ_EquipPlanHide","PSQ_EquipPlanLoad","PSQ_EquipPlanUBE"})
            batch.add(j.global("StorageUtil","UnsetIntValue",q,String(name)));
        batch.add(j.global("StorageUtil","UnsetFormValue",q,String("PSQ_EquipPlanRace")));
        for(auto name:{"PSQ_EquipPlanParts","PSQ_EquipPlanStrip"})
            batch.add(j.global("StorageUtil","FormListClear",q,String(name)));
        auto* receipt=new Flush18;Callback cb{receipt};
        receipt->vm=vm;receipt->stack=stack;receipt->owner=owner;receipt->epoch=epoch;
        receipt->receipts=batch.receipts;
        {
            std::scoped_lock lock(planLock31);
            if(!plan31||plan31->owner!=owner||plan31->epoch!=epoch)return fallback();
            clean18={};plan31.reset();receipt->revision=++revision31;
        }
        if(batch.issue(j).submit(cb))return Latent18::kStarted;
    }catch(...){}
    return fallback();
}
}
