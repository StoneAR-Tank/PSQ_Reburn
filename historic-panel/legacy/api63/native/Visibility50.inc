// Register once, reconcile only after a PSQ request, an equipment change or a rebuilt player model.
namespace vis50 {
using Clock=std::chrono::steady_clock;
using Callback=RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor>;
enum Reason : unsigned { initial=1, gear=2, model=4, loaded=8, lateModel=16 };
struct BipedStamp {
    std::array<std::uintptr_t,2> roots{};
    std::array<std::pair<std::uintptr_t,RE::FormID>,64> parts{};
    bool operator==(const BipedStamp&) const=default;
};
BipedStamp ReadStamp(RE::Actor* actor){
    BipedStamp r;
    if(!actor)return r;
    for(unsigned view=0;view<2;++view){
        r.roots[view]=reinterpret_cast<std::uintptr_t>(actor->Get3D(bool(view)));
        const auto& b=actor->GetBiped(bool(view));if(!b)continue;
        for(unsigned i=0;i<32;++i){
            const auto& entry=b->objects[i];
            r.parts[view*32+i]={reinterpret_cast<std::uintptr_t>(entry.partClone.get()),entry.item?entry.item->GetFormID():0};
        }
    }
    return r;
}
struct Watch {
    RE::FormID quest{};
    int owner{},epoch{},ticket{};
    unsigned dirty{}, runs{}, signals{};
    bool pending{},diagnostics{};
};
Watch watch;
std::mutex watchLock;
std::uint64_t session{};
bool observers{};
bool probePending{};
std::optional<BipedStamp> appliedModel;
void RecordModel(RE::Actor* actor){
    std::scoped_lock g(watchLock);
    if(watch.quest)appliedModel=ReadStamp(actor);
}
void Trace(std::string line){
    SKSE::log::info("{}",line);
    transformCaller::Report(std::move(line),0);
}
void Stop(){
    std::scoped_lock g(watchLock);
    if(watch.quest && watch.diagnostics)
        SKSE::log::info("[PSQ-PERF] hidden50 end owner={} epoch={} signals={} refreshes={}",watch.owner,watch.epoch,watch.signals,watch.runs);
    ++session;watch={};probePending=false;appliedModel.reset();
}
void Deliver(std::uint64_t token);
void ScheduleProbe(std::uint64_t token);
void Wake(unsigned reason){
    std::uint64_t token;bool deliver,probe;
    {
        std::scoped_lock g(watchLock);
        if(!watch.quest)return;
        ++watch.signals;watch.dirty|=reason;
        deliver=!watch.pending;watch.pending=true;token=session;
        probe=reason!=lateModel && !probePending;
        if(probe)probePending=true;
    }
    if(deliver)SKSE::GetTaskInterface()->AddTask([token]{Deliver(token);});
    if(probe)SKSE::GetTaskInterface()->AddTask([token]{ScheduleProbe(token);});
}
class LateProbe final:public RE::BSScript::IStackCallbackFunctor {
    std::uint64_t token;ScriptObject object;
public:
    explicit LateProbe(std::uint64_t t):token(t){}
    void operator()(RE::BSScript::Variable) override{
        SKSE::GetTaskInterface()->AddTask([t=token]{
            bool changed=false;
            {std::scoped_lock g(watchLock);
             if(t!=session || !watch.quest)return;
             probePending=false;
             auto* p=RE::PlayerCharacter::GetSingleton();
             if(p && p->Is3DLoaded())changed=!appliedModel || *appliedModel!=ReadStamp(p);}
            if(changed)Wake(lateModel);
        });
    }
    void SetObject(const ScriptObject& o) override{object=o;}
};
void ScheduleProbe(std::uint64_t token){
    {std::scoped_lock g(watchLock);if(token!=session || !watch.quest)return;}
    Callback cb{new LateProbe(token)};
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    if(!vm || !vm->DispatchStaticCall("Utility","Wait",RE::MakeFunctionArguments(0.75f),cb)){
        std::scoped_lock g(watchLock);if(token==session)probePending=false;
    }
}
void Finish(std::uint64_t token){
    bool again;
    {std::scoped_lock g(watchLock);
     if(token!=session || !watch.quest)return;
     again=watch.dirty!=0;
     watch.pending=again;}
    if(again)SKSE::GetTaskInterface()->AddTask([token]{Deliver(token);});
}
class Applied final:public RE::BSScript::IStackCallbackFunctor {
    std::uint64_t token;
    ScriptObject object;
public:
    explicit Applied(std::uint64_t t):token(t){}
    void operator()(RE::BSScript::Variable) override{
        SKSE::GetTaskInterface()->AddTask([t=token]{Finish(t);});
    }
    void SetObject(const ScriptObject& o) override{object=o;}
};
void Deliver(std::uint64_t token){
    Watch snap;
    {
        std::scoped_lock g(watchLock);
        if(token!=session || !watch.quest)return;
        snap=watch;watch.dirty=0;
    }
    auto* q=RE::TESForm::LookupByID<RE::TESQuest>(snap.quest);
    auto* player=RE::PlayerCharacter::GetSingleton();
    ScriptObject obj;
    if(!player || GuardTransformWrite(player,q,nullptr,snap.owner,snap.epoch,false,&obj)!=1){Finish(token);return;}
    Callback cb{new Applied(token)};
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    if(!vm || !vm->DispatchMethodCall(obj,"ApplyOriginalEquipmentVisibility",RE::MakeFunctionArguments(),cb)){
        Finish(token);return;
    }
    {std::scoped_lock g(watchLock);if(token==session)++watch.runs;}
    if(snap.diagnostics)Trace(std::format("[PSQ-PERF] hidden50 owner={} epoch={} reasonMask={} refresh={} signals={}",
        snap.owner,snap.epoch,snap.dirty,snap.runs+1,snap.signals));
}
bool Arm(RE::StaticFunctionTag*,RE::TESQuest* q,int owner,int epoch,int ticket){
    auto* p=RE::PlayerCharacter::GetSingleton();ScriptObject obj;
    if(!observers || !p || GuardTransformWrite(p,q,nullptr,owner,epoch,false,&obj)!=1)return false;
    auto* diag=AutoField(obj,"EnableEquipmentDiagnostics");
    {
        std::scoped_lock g(watchLock);
        if(watch.quest!=q->GetFormID() || watch.owner!=owner || watch.epoch!=epoch){
            ++session;watch={};probePending=false;appliedModel.reset();
            watch.quest=q->GetFormID();watch.owner=owner;watch.epoch=epoch;
        }
        watch.ticket=ticket;watch.diagnostics=diag && diag->IsBool() && diag->GetBool();
    }
    Wake(initial);return true;
}
class Sources final: public RE::BSTEventSink<RE::TESEquipEvent>,
                     public RE::BSTEventSink<SKSE::NiNodeUpdateEvent>,
                     public RE::BSTEventSink<RE::TESObjectLoadedEvent> {
public:
    RE::BSEventNotifyControl ProcessEvent(const RE::TESEquipEvent* e,RE::BSTEventSource<RE::TESEquipEvent>*) override{
        if(e && e->actor && e->actor.get()==RE::PlayerCharacter::GetSingleton())Wake(gear);
        return RE::BSEventNotifyControl::kContinue;
    }
    RE::BSEventNotifyControl ProcessEvent(const SKSE::NiNodeUpdateEvent* e,RE::BSTEventSource<SKSE::NiNodeUpdateEvent>*) override{
        if(e && e->reference && e->reference==RE::PlayerCharacter::GetSingleton())Wake(model);
        return RE::BSEventNotifyControl::kContinue;
    }
    RE::BSEventNotifyControl ProcessEvent(const RE::TESObjectLoadedEvent* e,RE::BSTEventSource<RE::TESObjectLoadedEvent>*) override{
        if(e && e->loaded && e->formID==0x14)Wake(loaded);
        return RE::BSEventNotifyControl::kContinue;
    }
};
Sources sources;
void Listen(){
    auto* events=RE::ScriptEventSourceHolder::GetSingleton();
    auto* nodes=SKSE::GetNiNodeUpdateEventSource();
    if(!observers && nodes && events){
        events->AddEventSink<RE::TESEquipEvent>(&sources);
        events->AddEventSink<RE::TESObjectLoadedEvent>(&sources);
        nodes->AddEventSink(&sources);
        observers=true;
    }
}
// Resolve the six current selections and active FormList at the validated write boundary.
// StorageUtil and PSQ's protected-form provider supply fresh values to this call.
bool Publish(RE::StaticFunctionTag* tag,RE::TESQuest* q,int owner,int epoch,
        std::vector<RE::TESForm*> protectedItems,RE::TESForm* trx){
    auto* actor=RE::PlayerCharacter::GetSingleton();ScriptObject obj;
    if(!actor || !IsReady(tag))return false;
    int guard=GuardTransformWrite(actor,q,nullptr,owner,epoch,false,&obj);
    if(guard!=1)return guard<0;
    for(const auto* key:{"IsHenshined","AppearanceRecoveryPending","UninstallPrepared","UninstallCleanupBusy"}){
        auto* flag=AutoField(obj,key);
        if(!flag || !flag->IsBool())return false;
        if(flag->GetBool()!=(std::string_view(key)=="IsHenshined"))return true;
    }
    auto* busy=AutoField(obj,"AppearanceEditBusy");
    auto* dir=AutoField(obj,"AppearanceTransformDirection");
    if(!busy || !busy->IsBool() || !dir || !dir->IsInt())return false;
    if(busy->GetBool() && dir->GetSInt()==2)return true;
    std::vector<RE::TESForm*> selected;
    for(const auto* key:{"PSQSuccubusCuirass","PSQSuccubusBoots","PSQSuccubusGauntlets","PSQSuccubusHorns","PSQSuccubusWings","PSQSuccubusTail"}){
        auto* field=AutoField(obj,key);
        if(!field || !field->IsObject())return false;
        if(auto* form=field->Unpack<RE::TESForm*>())selected.push_back(form);
    }
    auto* field=AutoField(obj,"OrgArmorList");
    auto* list=field && field->IsObject()?field->Unpack<RE::BGSListForm*>():nullptr;
    if(!list)return false;
    if(trx)protectedItems.push_back(trx);
    return SetHidden(tag,actor,appearance22::ListContents(list),std::move(protectedItems),std::move(selected));
}
}
