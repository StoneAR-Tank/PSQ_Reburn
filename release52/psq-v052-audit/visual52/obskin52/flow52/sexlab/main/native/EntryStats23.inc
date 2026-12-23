namespace entry23 {
using Job = appearance22::Job;

// Only low-priority refresh callers can yield. Their existing pending flags
// are consumed by the normal refresh path. Do not steal a live generation.
static bool playerFirst(const ScriptObject& q){
    if(!q||!timeline49::lastSignal.load())return false;
    auto* queued=q->GetVariable("QueuedTransformEpoch");
    auto* epoch=q->GetVariable("PSQLoadEpoch");
    if(!queued||!epoch||!queued->IsInt()||!epoch->IsInt()||epoch->GetSInt()<0)return false;
    for(auto key:{"PSQReloadBusy","TransformLoadInitializing"}){
        auto* f=q->GetVariable(key);
        if(!f||!f->IsBool()||f->GetBool())return false;
    }
    return timeline49::priority(queued->GetSInt()==epoch->GetSInt(),false);
}

// The same generation is checked by legacy Papyrus writers. Acquire and
// release it in one native call, including when a legacy caller takes it.
int Begin(const ScriptObject& q,int owner,bool allow) {
    if (!q) return -1;
    auto* id=AutoField(q,"AppearanceOperationId");
    auto* busy=q->GetVariable("StatPoolEditBusy");
    auto* gen=q->GetVariable("StatPoolEditEpoch");
    if (!id || !id->IsInt() || !busy || !busy->IsBool() || !gen || !gen->IsInt() ||
        id->GetSInt()!=owner || busy->GetBool()) return -1;
    if (!allow) {
        if(playerFirst(q)){
            SKSE::log::info("[PSQ-CAST] phase=yield writer=stat-refresh owner={}",owner);
            return -1;
        }
        for (auto name:{"AppearanceEditBusy","IsHenshinchu","AppearanceRecoveryPending",
                        "AppearanceRecoveryRequested","UninstallPrepared","UninstallCleanupBusy"}) {
            auto* f=AutoField(q,name);
            if (!f) f=q->GetVariable(name);
            if (!f || !f->IsBool() || f->GetBool()) return -1;
        }
    }
    int next=gen->GetSInt()==INT_MAX?1:gen->GetSInt()+1;
    gen->SetSInt(next);
    busy->SetBool(true);
    return next;
}
void End(const ScriptObject& q,int epoch) {
    if (!q || epoch<0) return;
    auto* gen=q->GetVariable("StatPoolEditEpoch");
    auto* busy=q->GetVariable("StatPoolEditBusy");
    if (gen && gen->IsInt() && busy && busy->IsBool() && gen->GetSInt()==epoch) busy->SetBool(false);
}
struct Edit {
    ScriptObject q;
    int epoch;
    ~Edit(){ End(q,epoch); }
};
int BeginEdit(RE::StaticFunctionTag*,RE::TESQuest* quest,int owner,bool allow) {
    return Begin(GameplayQuest(quest),owner,allow);
}
void EndEdit(RE::StaticFunctionTag*,RE::TESQuest* quest,int epoch) {
    End(GameplayQuest(quest),epoch);
}

// Public compatibility entry for maintenance, MCM and exit. These calls
// preserve current resources. Only an owned entry below grants a refill.
int SyncBonus(RE::StaticFunctionTag*,RE::Actor* actor,RE::TESQuest* quest,int owner,int load,
        int poolEpoch,bool during,bool force,bool removing) {
    auto q=GameplayQuest(quest);
    if (!q || !actor || actor!=RE::PlayerCharacter::GetSingleton()) return -1;
    auto* id=AutoField(q,"AppearanceOperationId");
    auto* busy=AutoField(q,"AppearanceEditBusy");
    auto* pending=q->GetVariable("TransformBuffRefreshPending");
    auto* forced=q->GetVariable("ForceTransformBuffRefresh");
    if (!id || !id->IsInt() || !pending || !pending->IsBool() || !forced || !forced->IsBool() ||
        !busy || !busy->IsBool()) return -1;
    if (owner<0) {
        if (removing && busy->GetBool()) {pending->SetBool(true); return 2;}
        owner=id->GetSInt();
    }
    if (GuardTransformWrite(actor,quest,nullptr,owner,load,during)!=1) return -1;
    auto* direction=AutoField(q,"AppearanceTransformDirection");
    if (during && (!direction || !direction->IsInt() || direction->GetSInt()!=1)) return -1;
    const bool external=poolEpoch>=0;
    Edit held{q,external?-1:Begin(q,owner,during || removing)};
    if (!external) poolEpoch=held.epoch;
    if (poolEpoch<0) {pending->SetBool(true);return 2;}
    if (CheckPoolWriter(nullptr,actor,quest,owner,load,poolEpoch,false)!=1) return -1;
    const bool consume=!external && !removing;
    int result=bonus23::Sync(actor,quest,q,owner,load,poolEpoch,during,force || (consume && forced->GetBool()),removing);
    if (result==1 && consume) {forced->SetBool(false);pending->SetBool(false);}
    if (result!=1) pending->SetBool(true);
    return result;
}
bool Current(Job& j) {
    if (!j.current()) return false;
    auto* savedRace=j.prop<RE::TESRace>("PlayerAppearanceRace");
    return (!savedRace || savedRace==j.race) && j.integer("TransformEntryLoadEpoch")==j.epoch &&
        j.integer("AppearanceTransformDirection")==1 && j.flag("IsHenshined") &&
        j.flag("AppearanceSnapshotReady") && !j.flag("UninstallPrepared") &&
        !j.flag("UninstallCleanupBusy") && !j.flag("AppearanceRecoveryPending") &&
        !j.flag("AppearanceRecoveryRequested") && pools23::Alive(j.actor);
}
bool Ready(Job& j) {
    if (!bonus23::Ready(j.actor,j.prop<RE::SpellItem>("SuccubusHenshinBonusSpell"),
        j.field("StableTransformMagnitudes").Unpack<std::vector<float>>())) return false;
    if (j.integer("ContinuousAbilityMode")==1) {
        auto* data=RE::TESDataHandler::GetSingleton();
        auto* rank=data?data->LookupForm<RE::SpellItem>(41656,"PSQ PlayerSuccubusQuest.esm"):nullptr;
        if (!bonus23::Ready(j.actor,rank,{})) return false;
    }
    auto* legacy=j.prop<RE::SpellItem>("StableAppliedSatiationSpell");
    return !legacy || !j.actor->HasSpell(legacy) ||
        bonus23::Ready(j.actor,legacy,j.field("StableAppliedSatiationMagnitudes").Unpack<std::vector<float>>());
}
// Old suspended adapters expect the sample taken before the restore and own
// the pool generation already. Do not acquire it recursively or publish a
// completed entry on their behalf.
std::vector<float> FillLocked(RE::StaticFunctionTag*, RE::Actor* actor,RE::TESQuest* quest,int owner,int load,int poolEpoch) {
    if (!actor || actor!=RE::PlayerCharacter::GetSingleton()) return {};
    Job j;
    j.actor=actor;j.quest=quest;j.race=actor->GetRace();j.owner=owner;j.epoch=load;j.busy=true;
    if (GuardTransformWrite(actor,quest,j.race,owner,load,true,&j.q)!=1 ||
        CheckPoolWriter(nullptr,actor,quest,owner,load,poolEpoch,true,j.race)!=1) return {};
    try {
        auto* ability=j.prop<RE::SpellItem>("SuccubusHenshinBonusSpell");
        pools23::SampleValues before,after;
        if (!Current(j) || j.integer("TransformAttributesRefilledOwner")==owner ||
            bonus23::Mode(j.q)<=0 || !ability || !actor->HasSpell(ability) ||
            !pools23::Sample(actor,before) || !pools23::Fill(actor,after)) return {};
        return std::vector<float>(before.begin(),before.end());
    }catch(const std::exception&){return {};}
}
// 1 complete, 2 legitimate contention/engine work outstanding, -1 invalid.
// No actor writes occur after the completion receipt.
int Try(Job& j,bool final,bool maintained,int& mask) {
    const auto started=std::chrono::steady_clock::now();
    mask=0;
    if (!Current(j)) return -1;
    if (j.integer("TransformAttributesRefilledOwner")==j.owner ||
        (!final && j.integer("TransformPoolsPrimedOwner")==j.owner &&
         j.integer("PrimedTransformPoolLoad")==j.epoch)) return 1;
    Edit held{j.q,Begin(j.q,j.owner,true)};
    if (held.epoch<0) return j.flag("StatPoolEditBusy")?2:-1;
    const int mode=bonus23::Mode(j.q);
    if (mode<0) return -1;
    if (final && mode && !maintained) {
        mask=MaintenanceMask(j.actor,j.q);
        if (mask<0) return -1;
        if (mask) return 2;
    }
    const int sync=bonus23::Sync(j.actor,j.quest,j.q,j.owner,j.epoch,held.epoch,true,j.flag("ForceTransformBuffRefresh"));
    if (sync!=1) return sync;
    j.field("ForceTransformBuffRefresh").SetBool(false);
    j.field("TransformBuffRefreshPending").SetBool(false);
    if (!mode) return 1;
    if (final && !Ready(j)) {
        // An absent provider or deleted base effect cannot become active by
        // waiting another frame. Contention remains retryable for live forms.
        if(!bonus23::ValidEffects(j.prop<RE::SpellItem>("SuccubusHenshinBonusSpell"),3))return -1;
        if(j.integer("ContinuousAbilityMode")==1){
            auto* data=RE::TESDataHandler::GetSingleton();
            if(!data || !bonus23::ValidEffects(data->LookupForm<RE::SpellItem>(41656,"PSQ PlayerSuccubusQuest.esm"),3))return -1;
        }
        auto* legacy=j.prop<RE::SpellItem>("StableAppliedSatiationSpell");
        if(legacy && j.actor->HasSpell(legacy) && !bonus23::ValidEffects(legacy,3))return -1;
        return 2;
    }
    pools23::SampleValues values;
    if (!pools23::Sample(j.actor,values)) return -1;
    const bool restored=!pools23::Full(values);
    if (restored && !pools23::Fill(j.actor,values)) return -1;
    if (!Current(j)) return -1;
    if (final) j.field("TransformAttributesRefilledOwner").SetSInt(j.owner);
    else {
        j.field("PrimedTransformPoolValues").Pack(std::vector<float>(values.begin(),values.end()));
        j.field("PrimedTransformPoolLoad").SetSInt(j.epoch);
        j.field("TransformPoolsPrimedOwner").SetSInt(j.owner);
    }
    if (j.flag("EnableEquipmentDiagnostics")) {
        const auto elapsed=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-started).count();
        transformCaller::Report(std::format("[PSQ-REFILL] api=23; phase={}; owner={}; restored={}; nativeMs={:.3f}; health={:.2f}/{:.2f}; magicka={:.2f}/{:.2f}; stamina={:.2f}/{:.2f}",
            final?"final":"prime",j.owner,restored,elapsed,values[0],values[3],values[1],values[4],values[2],values[5]));
    }
    return 1;
}
int Now(RE::StaticFunctionTag*,RE::Actor* actor,RE::TESQuest* quest,int owner,int load,bool final) {
    if (!actor || actor!=RE::PlayerCharacter::GetSingleton()) return -1;
    Job j;
    j.actor=actor;j.quest=quest;j.race=actor->GetRace();j.owner=owner;j.epoch=load;j.busy=true;
    if (GuardTransformWrite(actor,quest,j.race,owner,load,true,&j.q)!=1) return -1;
    int mask;
    try {return Try(j,final,false,mask);}
    catch (const std::exception& e){transformCaller::Report(std::format("[PSQ-REFILL] binding failure: {}",e.what()));return -1;}
}
}
namespace appearance22 {
Task EntryStats(Job& j) {
    bool maintained=false;
    for (int attempt=0;attempt<100;++attempt) {
        int mask=0;
        int status=entry23::Try(j,j.option,maintained,mask);
        if (status!=2) co_return status;
        if (mask) {
            entry23::Edit held{j.q,entry23::Begin(j.q,j.owner,true)};
            if (held.epoch>=0) {
                if ((co_await MaintainEntryStats(j,mask,held.epoch))!=1) co_return -1;
                maintained=true;
                continue;
            }
        }
        // Retry only while a real writer holds the pool or an engine effect is pending.
        co_await j.global("Utility","Wait",0.05f);
    }
    transformCaller::Report(std::format("[PSQ-REFILL] entry sync timed out; owner={}; final={}",j.owner,j.option));
    co_return -1;
}
}
