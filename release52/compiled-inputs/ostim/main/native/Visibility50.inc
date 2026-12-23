// Register once, reconcile only after a PSQ request, an equipment change or a rebuilt player model.
namespace vis50 {
using Clock=std::chrono::steady_clock;
using Callback=RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor>;
enum Reason : unsigned { initial=1, gear=2, model=4, loaded=8, lateModel=16 };
struct BipedStamp {
    std::array<std::uintptr_t,2> roots{};
    std::array<std::pair<std::uintptr_t,RE::FormID>,64> parts{};
    std::array<unsigned,2> culled{};
    bool operator==(const BipedStamp&) const=default;
};
BipedStamp ReadStamp(RE::Actor* actor){
    BipedStamp r;
    if(!actor)return r;
    for(unsigned view=0;view<2;++view){
        r.roots[view]=reinterpret_cast<std::uintptr_t>(actor->Get3D(bool(view)));
        const auto& b=actor->GetBiped(bool(view));if(!b)continue;
        for(unsigned i=0;i<32;++i){
            const auto& part=b->objects[i];
            r.parts[view*32+i]={reinterpret_cast<std::uintptr_t>(part.partClone.get()),part.item?part.item->GetFormID():0};
            if(part.partClone&&part.partClone->GetAppCulled())r.culled[view]|=1u<<i;
        }
    }
    return r;
}
struct Watch {
    RE::FormID quest{};
    int owner{},epoch{},ticket{};
    unsigned dirty{}, runs{}, signals{};
    bool pending{},diagnostics{},hideConfirmed{};
};
Watch watch;
std::mutex watchLock;
std::uint64_t session{};
bool observers{};
bool probePending{};
bool loadHide{}, loadQueued{};
std::optional<BipedStamp> appliedModel;
void TraceChestAttachments(RE::Actor* actor,const IDs& selected,int owner,int epoch){
    auto* data=RE::TESDataHandler::GetSingleton();
    const auto& biped=actor->GetBiped(false);
    if(!data || !biped)return;
    for(auto id:selected){
        auto* armor=RE::TESForm::LookupByID<RE::TESObjectARMO>(id);
        if(!armor)continue;
        const auto outfit=outfitPlanner28::Identify(*data,armor);
        if(outfit.part!=0 || (outfit.selection!=1 && outfit.selection!=6))continue;
        const auto equippedMask=armor->GetSlotMask().underlying();
        auto renderedMask=equippedMask;
        for(const auto* addon:armor->armorAddons)if(addon)renderedMask|=addon->GetSlotMask().underlying();
        std::string state;
        for(unsigned slot=0;slot<32;++slot){
            if(!(renderedMask & (1u<<slot)))continue;
            const auto& part=biped->objects[slot];
            const auto* clone=part.partClone.get();
            bool culled=false;
            unsigned depth=0;
            for(auto* node=clone;node && depth<128;node=node->parent,++depth)culled|=node->GetAppCulled();
            state+=std::format(" {}=item:{:08X}/addon:{:08X}/3d:{}/culled:{}",slot+30,
                part.item?part.item->GetFormID():0,part.addon?part.addon->GetFormID():0,clone!=nullptr,culled);
        }
        SKSE::log::info("[PSQ-CHEST] owner={} epoch={} race={:08X} set={} family={} expectedArmor={:08X} expectedAddons={} equipMask={:08X} renderMask={:08X}{}",
            owner,epoch,actor->GetRace()?actor->GetRace()->GetFormID():0,outfit.selection==1?"DX":"Shinano",
            outfit.ube?"UBE":"3BA",id,armor->armorAddons.size(),equippedMask,renderedMask,state);
    }
}
void RecordModel(RE::Actor* actor,const IDs& selected){
    std::scoped_lock g(watchLock);
    if(!watch.quest)return;
    const auto model=ReadStamp(actor);
    if(watch.diagnostics && appliedModel!=model)TraceChestAttachments(actor,selected,watch.owner,watch.epoch);
    appliedModel=model;
}
void Trace(std::string line){
    SKSE::log::info("{}",line);
    transformCaller::Report(std::move(line),0);
}
void Stop(){
    std::scoped_lock g(watchLock);
    if(watch.quest && watch.diagnostics)
        SKSE::log::info("[PSQ-PERF] hidden50 end owner={} epoch={} signals={} refreshes={}",watch.owner,watch.epoch,watch.signals,watch.runs);
    ++session;watch={};probePending=false;loadHide=false;loadQueued=false;appliedModel.reset();
}
// Rebuild only the saved accessory selection, while the full load reconciliation is pending.
// Slot 52 stays with the authoritative refresh which also knows the current TRX attachment.
bool StableForm(const ScriptObject& obj){
    if(!obj)return false;
    for(auto key:{"IsHenshined","IsHenshinchu","AppearanceRecoveryPending","UninstallPrepared","UninstallCleanupBusy","AppearanceEditBusy"}){
        auto* f=AutoField(obj,key);
        if(!f || !f->IsBool() || f->GetBool()!=(std::string_view(key)=="IsHenshined"))return false;
    }
    return true;
}
void HideRecorded(RE::Actor* actor,const ScriptObject& obj,const char* phase){
    if(!actor || !actor->Is3DLoaded() || !obj)return;
    auto* list=execution21::property<RE::BGSListForm>(obj,"OrgArmorList");
    if(!list)return;
    const auto originals=Convert(appearance22::ListContents(list));
    if(originals.empty())return;
    auto protect=appearance22::ReadProtectedArmor42(nullptr,actor);
    if(protect.size()!=13)return;
    for(auto id:originals){
        auto* armor=RE::TESForm::LookupByID<RE::TESObjectARMO>(id);
        if(armor && (armor->GetSlotMask().underlying() & (1u<<22)))protect.push_back(armor);
    }
    IDs selected;
    for(auto key:{"PSQSuccubusCuirass","PSQSuccubusBoots","PSQSuccubusGauntlets","PSQSuccubusHorns","PSQSuccubusWings","PSQSuccubusTail"}){
        auto* f=AutoField(obj,key);
        if(!f || !f->IsObject())return;
        if(auto* item=f->Unpack<RE::TESForm*>())selected.insert(item->GetFormID());
    }
    if(auto* crown=weilong::selectedHead())selected.insert(crown->GetFormID());
    dsr52::preserveWorn(actor,[&](auto* item){selected.insert(item->GetFormID());});
    std::scoped_lock g(lock);
    const auto protection=Convert(protect);
    Apply(actor,originals,protection,selected,false);
    if(std::string_view(phase)!="model"){
        const auto& biped=actor->GetBiped(false);
        IDs reported;
        if(biped)for(std::size_t i=0;i<32;++i){
            const auto& part=biped->objects[i];
            auto* item=part.item?part.item->As<RE::TESObjectARMO>():nullptr;
            if(!item || !part.partClone || !part.partClone->GetAppCulled())continue;
            auto id=item->GetFormID();
            if(psq::visibility::Eligible(item->GetSlotMask().underlying(),originals.contains(id),selected.contains(id),protection.contains(id),item==actor->GetSkin()) && reported.insert(id).second)
                SKSE::log::info("[PSQ-GEAR] {} hidden item={:08X} slot={} name={}",phase,id,i+30,item->GetName());
        }
        SKSE::log::info("[PSQ-GEAR] {} accessories recorded={} visibleItemsHidden={}",phase,originals.size(),reported.size());
    }
}
void ApplyLoad(std::uint64_t token){
    {std::scoped_lock g(watchLock);
     if(token!=session || !loadHide || watch.quest)return;
     loadQueued=false;}
    auto* quest=weilong::form<RE::TESQuest>(0xd62);
    auto obj=quest?GameplayQuest(quest):nullptr;
    if(StableForm(obj))HideRecorded(RE::PlayerCharacter::GetSingleton(),obj,"load");
}
class LoadPolicy final:public RE::BSScript::IStackCallbackFunctor {
    std::uint64_t token;
    ScriptObject object;
public:
    explicit LoadPolicy(std::uint64_t t):token(t){}
    void SetObject(const ScriptObject& o) override{object=o;}
    void operator()(RE::BSScript::Variable result) override{
        if(!result.IsInt() || result.GetSInt()!=1 || !SKSE::GetTaskInterface())return;
        {std::scoped_lock g(watchLock);
         if(token!=session || watch.quest)return;
         loadHide=loadQueued=true;}
        SKSE::GetTaskInterface()->AddTask([t=token]{ApplyLoad(t);});
    }
};
void BeginLoad(){
    if(!SKSE::GetTaskInterface())return;
    std::uint64_t token;
    {std::scoped_lock g(watchLock);token=session;}
    SKSE::GetTaskInterface()->AddTask([token]{
        {std::scoped_lock g(watchLock);if(token!=session || watch.quest)return;}
        auto* quest=weilong::form<RE::TESQuest>(0xd62);
        auto obj=quest?GameplayQuest(quest):nullptr;
        if(!StableForm(obj))return;
        Callback cb{new LoadPolicy(token)};
        if(auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton())
            vm->DispatchStaticCall("StorageUtil","GetIntValue",RE::MakeFunctionArguments(
                static_cast<RE::TESForm*>(quest),RE::BSFixedString("PSQ_HideOriginalAccessories"),1),cb);
    });
}
void Deliver(std::uint64_t token);
void ScheduleProbe(std::uint64_t token);
void Wake(unsigned reason){
    if(!SKSE::GetTaskInterface())return;
    std::uint64_t token;bool deliver,probe;
    {
        std::scoped_lock g(watchLock);
        if(!watch.quest){
            if(loadHide && !loadQueued){
                loadQueued=true;
                SKSE::GetTaskInterface()->AddTask([t=session]{ApplyLoad(t);});
            }
            return;
        }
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
        if(!SKSE::GetTaskInterface())return;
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
    if(again)if(auto* tasks=SKSE::GetTaskInterface())tasks->AddTask([token]{Deliver(token);});
}
class Applied final:public RE::BSScript::IStackCallbackFunctor {
    std::uint64_t token;
    ScriptObject object;
public:
    explicit Applied(std::uint64_t t):token(t){}
    void operator()(RE::BSScript::Variable) override{
        if(auto* tasks=SKSE::GetTaskInterface())tasks->AddTask([t=token]{Finish(t);});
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
    if(!player || !q || GuardTransformWrite(player,q,nullptr,snap.owner,snap.epoch,false,&obj)!=1){Finish(token);return;}
    if(snap.hideConfirmed && (snap.dirty & (model|loaded|lateModel)) && StableForm(obj)){
        const auto stamp=ReadStamp(player);
        bool replaced;
        {std::scoped_lock g(watchLock);if(token!=session)return;replaced=appliedModel!=stamp;}
        // Same actor, owner and world with a confirmed complete receipt.
        // A body sample may submit multiple NiNode updates for one biped.
        // Still honour every inventory, load, user and changed-cull request.
        if(!replaced&&snap.dirty==model){Finish(token);return;}
        if(replaced)HideRecorded(player,obj,"model");
    }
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
    if(!observers || !p || !q || !SKSE::GetTaskInterface() || GuardTransformWrite(p,q,nullptr,owner,epoch,false,&obj)!=1)return false;
    auto* diag=AutoField(obj,"EnableEquipmentDiagnostics");
    {
        std::scoped_lock g(watchLock);
        if(watch.quest!=q->GetFormID() || watch.owner!=owner || watch.epoch!=epoch){
            ++session;watch={};probePending=false;loadHide=false;loadQueued=false;appliedModel.reset();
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
    if(!actor || !q || !IsReady(tag))return false;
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
    if(auto* crown=weilong::selectedHead())selected.push_back(crown);
    dsr52::preserveWorn(actor,[&](auto* item){selected.push_back(item);});
    if(trx)protectedItems.push_back(trx);
    bool accepted=SetHidden(tag,actor,appearance22::ListContents(list),std::move(protectedItems),std::move(selected));
    if(accepted){
        std::scoped_lock g(watchLock);
        if(watch.quest==q->GetFormID() && watch.owner==owner && watch.epoch==epoch)watch.hideConfirmed=true;
    }
    return accepted;
}
}
