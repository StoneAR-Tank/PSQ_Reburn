namespace appearance22 {
using SlotClock49 = std::chrono::steady_clock;
double SlotMs49(SlotClock49::time_point from, SlotClock49::time_point to) {
    return std::chrono::duration<double,std::milli>(to-from).count();
}
bool TraceSlot49(Job& j) {
    auto* trace=j.fx ? j.fx->GetVariable("TraceStageTimings") : nullptr;
    return j.diagnostics || (trace && trace->IsBool() && trace->GetBool());
}
void SlotReport49(Job& j,std::string line) {
    if(j.diagnostics) SKSE::log::info("{}",line);
    transformCaller::Report(std::move(line),0);
}

// These provider getters are independent. Each writes to its own result slot. Only
// the final reply wakes the operation on the game thread via the normal job ticket.
// No actor, coroutine, or saved-state pointer is held by a provider callback.
struct SlotReads49 {
    static constexpr std::array keys{"PSQ_HasPenis","PSQ_TRXFutaItem",
        "PSQ_TRXFutaClothed","PSQ_TRXFutaOriginal52","PSQ_TRXFutaGenderOwned","PSQ_BCNGFutaOwned","PSQ_TRXFutaSizeOwned","PSQ_B06_TRX_HumanOff"};
    std::array<Value,keys.size()> values{};
    std::array<bool,keys.size()> received{};
    size_t pending=keys.size();
    std::mutex mutex;
    Callback completion;
    void receive(size_t index,Value value) {
        Callback notify;
        { std::scoped_lock lock(mutex);
          if(received[index])return;
          values[index]=std::move(value);
          received[index]=true;
          if(!--pending)notify=std::move(completion); }
        if(notify)(*notify)(Value{});
    }
};
class SlotReply49 final : public RE::BSScript::IStackCallbackFunctor {
    std::shared_ptr<SlotReads49> reads;
    size_t index;
    ScriptObject object;
public:
    SlotReply49(std::shared_ptr<SlotReads49> state,size_t n):reads(std::move(state)),index(n){}
    void operator()(Value value) override {reads->receive(index,std::move(value));}
    void SetObject(const ScriptObject& obj) override {object=obj;}
};
Job::Request ReadSlotState49(Job& j,std::shared_ptr<SlotReads49> state) {
    return {j,[&j,state](Callback& cb){
        state->completion=cb;
        for(size_t i=0;i<state->keys.size();++i){
            Callback reply{new SlotReply49(state,i)};
            String key(state->keys[i]);
            const bool form=i==1 || i==3;
            auto request=form ? j.global("StorageUtil","GetFormValue",j.form(),key,static_cast<RE::TESForm*>(nullptr))
                              : j.global("StorageUtil","GetIntValue",j.form(),key,0);
            if(!request.submit(reply))state->receive(i,Value{});
        }
        return true;
    }};
}
struct SlotTimes49 {
    double records{},coverage{},guards{},power{},size{},skin{},write{},skinQueue{},sizeQueue{};
};
enum class LegacySlot43 { empty, present, unknown };
struct LegacyRead43 {
    LegacySlot43 state;
    unsigned id{};
    int count{};
};
LegacyRead43 InspectLegacy43(Job& j) {
    std::vector<RE::TESObjectARMO*> items;
    for(auto key:{"FemaleSchlongA","FemaleSchlongB","FemaleSchlongC","FemaleSchlongD","FemaleSchlongE"})
        items.push_back(j.prop<RE::TESObjectARMO>(key));
    if(std::none_of(items.begin(),items.end(),[](auto* item){return item!=nullptr;}) ||
       NoLegacyArmor(nullptr,j.actor,items)) return {LegacySlot43::empty};
    for(auto* item:items){
        if(!item) continue;
        const auto state=ReadArmorState(nullptr,j.actor,item);
        if(state.size()==2 && state[0]>0) return {LegacySlot43::present,item->GetFormID(),state[0]};
    }
    return {LegacySlot43::unknown};
}

bool NormalSlotExit43(Job& j) {
    return j.current() && j.integer("AppearanceTransformDirection")==2 &&
        !j.flag("AppearanceRecoveryPending") && !j.flag("AppearanceRecoveryRequested") &&
        !j.flag("AppearanceRecoveryInProgress") && !j.flag("UninstallCleanupBusy") && !j.flag("UninstallPrepared") &&
        j.race && exit41::Tracked(j.quest->GetFormID(),j.race->GetFormID(),j.epoch);
}

#include "TideAttachment.inc"
// This mailbox owns no VM or actor pointers. Mark can run on a Papyrus tasklet.
struct Unlock501 {RE::FormID quest{};int owner{},epoch{};bool exit{};};
static Unlock501 pending501;
static std::mutex unlockLock501;
static void tide52::stage501(Job& j,bool exit){
    std::scoped_lock lock(unlockLock501);
    pending501={j.quest->GetFormID(),j.owner,j.epoch,exit};
}
void ClearUnlock501(){std::scoped_lock lock(unlockLock501);pending501={};}
Task Follow501(Job& j){if(j.option)co_return co_await tide52::clearGender18(j);co_return co_await tide52::providers501(j);}
void ResumeSkin501(int,int);
void PostUnlock501(int owner,int epoch,int stage){
    auto* tasks=SKSE::GetTaskInterface();
    if(!tasks)return;
    tasks->AddTask([=]{
        if(stage==1)ResumeSkin501(owner,epoch);
        Unlock501 key;
        {
            std::scoped_lock lock(unlockLock501);
            key=pending501;
            if(!key.quest||key.owner!=owner||key.epoch!=epoch)return;
            if(stage==3){pending501={};return;}
        }
        auto* q=RE::TESForm::LookupByID<RE::TESQuest>(key.quest);
        auto* p=RE::PlayerCharacter::GetSingleton();
        Job check;check.actor=p;check.quest=q;check.owner=owner;check.epoch=epoch;
        if(!p||!q||GuardTransformWrite(p,q,nullptr,owner,epoch,false,&check.q)!=1)return;
        try{if(!(key.exit?tide52::exitReady18(check):tide52::ready501(check)))return;}catch(...){return;}
        {
            std::scoped_lock lock(unlockLock501);
            if(pending501.owner!=owner||pending501.epoch!=epoch||pending501.quest!=key.quest)return;
            pending501={};
        }
        StartJob(nullptr,p,q,nullptr,owner,epoch,false,follow501,key.exit,0.f,{},false,0,{}, {},0,true);
    });
}

// Capture before dismantling the attachment. Removal clears the identity
// and HasPenis records, so the human-form decision must survive the yields.
Task SlotCleanup43(Job& j) {
    using Clock=std::chrono::steady_clock;
    const auto begin=Clock::now();
    Value keep;
    try { keep=co_await j.global("StorageUtil","GetIntValue",j.form(),String("PSQ_StillEquipPenis"),0); }
    catch(const std::exception&) { /* Delegate only before any cleanup write. */ }
    const auto read=Clock::now();
    if(!keep.IsInt()) {
        // No mutation has been issued. Delegate to the complete old entry.
        co_await j.method(j.q,"ExitTRXTargetFuta",j.actor,true);
        if(TraceSlot49(j)) SlotReport49(j,std::format("[PSQ-PERF] exit.slot52Cleanup43 owner={} epoch={} mode=provider-fallback totalMs={:.2f}",j.owner,j.epoch,
            std::chrono::duration<double,std::milli>(Clock::now()-begin).count()));
        co_return 1;
    }
    int direct=0;
    if(j.observedRequest==1&&j.option&&keep.GetSInt()==0)direct=co_await tide52::leave(j);
    if(direct<0)co_return -1;
    if(!direct)co_await j.method(j.q,"RemoveTRXFuta",j.actor,true);
    const auto removed=Clock::now();
    // Query after removal: a clashing original slot may have just been restored.
    const bool tracked=j.option && NormalSlotExit43(j);
    bool runLegacy=true;
    if(tracked){
        try { runLegacy=InspectLegacy43(j).state!=LegacySlot43::empty; }
        catch(const std::exception&) { /* Unknown inventory uses the established removal path. */ }
    }
    const auto inspected=Clock::now();
    if(runLegacy) co_await j.method(j.q,"RemoveLegacyFutaItems",j.actor);
    const auto legacy=Clock::now();
    int equipResult=-1;
    if(keep.GetSInt()==1){
        auto result=co_await j.method(j.q,"EquipTRXFuta",j.actor,false);
        equipResult=result.IsBool()?int(result.GetBool()):-2;
    }
    const auto end=Clock::now();
    auto ms=[](auto a,auto b){return std::chrono::duration<double,std::milli>(b-a).count();};
    if(TraceSlot49(j)) SlotReport49(j,std::format("[PSQ-PERF] exit.slot52Cleanup43 owner={} epoch={} mode={} keepReadMs={:.2f} removeTrxMs={:.2f} legacyCheckMs={:.2f} legacyRan={} legacyMs={:.2f} equipHumanRan={} equipResult={} equipHumanMs={:.2f} totalMs={:.2f}",
        j.owner,j.epoch,tracked?"tracked":"conservative",ms(begin,read),ms(read,removed),ms(removed,inspected),runLegacy,ms(inspected,legacy),
        keep.GetSInt()==1,equipResult,ms(legacy,end),ms(begin,end)));
    co_return 1;
}

// Keep an existing PSQ attachment only when both forms use that exact item,
// the saved ownership and the current equipment agree and nothing else is due back.
Task RetainAttachment42(Job& j, const char*& reason, bool& activeRecord, SlotTimes49& timing) {
    using Armor=RE::TESObjectARMO;
    reason="selection";
    auto* selected=j.prop<Armor>("PlayerHumanSchlong");
    if(!selected || selected!=j.prop<Armor>("PlayerSuccubusSchlong") || IsUBEActor(nullptr,j.actor)!=0) co_return 0;
    auto* base=j.actor->GetActorBase();
    if(!base || base->GetSex()!=RE::SEX::kFemale){reason="actor-base";co_return 0;}
    const auto start=SlotClock49::now();
    auto stamp=start;
    auto lap=[&](){auto now=SlotClock49::now();double ms=SlotMs49(stamp,now);stamp=now;return ms;};
    reason="ownership";
    auto keep=co_await j.global("StorageUtil","GetIntValue",j.form(),String("PSQ_StillEquipPenis"),0);
    if(!keep.IsInt() || keep.GetSInt()!=1){timing.records=lap();co_return 0;}
    auto state49=std::make_shared<SlotReads49>();
    co_await ReadSlotState49(j,state49);
    timing.records=lap();
    auto& [has,item,clothed,saved,gender,skin,size,humanOff]=state49->values;
    if(!humanOff.IsInt()||humanOff.GetSInt()!=0){reason="human-disabled-or-unknown";co_return 0;}
    if(!has.IsInt() || has.GetSInt()!=1) co_return 0;
    activeRecord=true;
    reason="item-record";
    if(!item.IsObject() || item.Unpack<RE::TESForm*>()!=selected) co_return 0;
    reason="selected-model";
    auto* data=RE::TESDataHandler::GetSingleton();
    constexpr auto plugin="SOS - TRX - Futanari Addon.esp";
    if(!data || !outfitPlanner28::Loaded(*data,plugin) ||
       (!external33::HasResource("Data/meshes/[TRX] Futa addon/Regular/trx_schlong_1.nif") &&
        !external33::HasResource("Data/meshes/[TRX] Futa addon/trx_schlong_1.nif"))) co_return 0;
    bool supported=false;
    for(unsigned i=0;i<3;++i){
        auto* itemChoice=data->LookupForm<Armor>(224269u-2*i,plugin);
        if(!itemChoice) itemChoice=data->LookupForm<Armor>(2114u-2*i,plugin);
        if(itemChoice==selected){supported=true;break;}
    }
    if(!supported) co_return 0;
    reason="provider-state";
    if(!clothed.IsInt() || !gender.IsInt() || !skin.IsInt() || !size.IsInt() ||
       !saved.IsObject()) co_return 0;
    auto* old=saved.IsObject()?saved.Unpack<Armor*>():nullptr;
    auto* worn=j.actor->GetWornArmor(RE::BIPED_MODEL::BipedObjectSlot::kModPelvisSecondary);
    auto* snapshot=j.prop<Armor>("OrgSlot52");
    reason="inventory";
    const auto state=ReadArmorState(nullptr,j.actor,selected);
    if(state.size()!=2 || state[0]<=0 || (clothed.GetSInt()!=0 && clothed.GetSInt()!=1) ||
       (clothed.GetSInt()==1 ? state[1]!=0 : state[1]!=1)) co_return 0;
    reason="original-slot";
    if((old && !worn && old!=selected) || (snapshot && snapshot!=worn && snapshot!=selected && snapshot!=old))
        co_return 0;
    reason="coverage";
    auto covered=co_await j.method(j.q,"IsTRXFutaCovered",j.actor,selected);
    timing.coverage=lap();
    if(!covered.IsBool() || covered.GetBool()!=(clothed.GetSInt()==1)) co_return 0;
    const auto legacy=InspectLegacy43(j);
    auto* spell=j.prop<RE::SpellItem>("PowerOfFutanari");
    constexpr bool powerWanted=false;
    const bool powerHeld=spell && j.actor->HasSpell(spell);
#if defined(PSQ_TARGET_OSTIM)
    constexpr bool genderWanted=false;
#else // PSQ_TARGET_OSTIM
    const bool genderWanted=j.flag("AutoGenderSwitch");
#endif // PSQ_TARGET_OSTIM
    const int genderOwned=gender.GetSInt();
    const bool powerMismatch=powerWanted!=powerHeld;
    const bool genderMismatch=(genderOwned==1)!=genderWanted;
    if(j.diagnostics) SKSE::log::info("[PSQ-PERF] exit.slot52Guards43 owner={} epoch={} legacy={} legacyForm={:08X} legacyCount={} powerMismatch={} powerWanted={} powerHeld={} spellPresent={} genderMismatch={} genderAuto={} genderOwned={}",
        j.owner,j.epoch,legacy.state==LegacySlot43::empty?"empty":legacy.state==LegacySlot43::present?"present":"unknown",
        legacy.id,legacy.count,powerMismatch,powerWanted,powerHeld,spell!=nullptr,genderMismatch,genderWanted,genderOwned);
    if(legacy.state!=LegacySlot43::empty){
        reason=legacy.state==LegacySlot43::present?"legacy-item":"legacy-inventory-unknown";
        co_return 0;
    }
    if(powerMismatch && !spell){reason="power-form-missing";co_return 0;}
    if(genderOwned!=0 && genderOwned!=1){reason="gender-record-invalid";co_return 0;}
#if defined(PSQ_TARGET_OSTIM)
    // A pre-existing ownership record is ambiguous. Let the OStim provider reconcile it.
    if(genderMismatch){reason="gender-release";co_return 0;}
#else // PSQ_TARGET_OSTIM
    if(genderMismatch){
        // AutoGenderSwitch permits an override; it does not mean PSQ owns one.
        // Only the original provider path may acquire or release gender ownership.
        if(genderOwned==1){reason="gender-release";co_return 0;}
        auto provider=j.field("SexLab");
        if(!provider.IsObject()){reason="gender-provider-unknown";co_return 0;}
        if(provider.GetObject() && outfitPlanner28::Loaded(*data,"SexLab.esm")){
            reason="gender-provider-read";
            auto currentGender=co_await j.method(provider.GetObject(),"GetGender",j.actor);
            if(j.diagnostics) SKSE::log::info("[PSQ-PERF] exit.slot52Gender43 owner={} epoch={} providerGender={}",j.owner,j.epoch,
                currentGender.IsInt()?currentGender.GetSInt():-1);
            if(!currentGender.IsInt() || currentGender.GetSInt()<0 || currentGender.GetSInt()>3) co_return 0;
            if(currentGender.GetSInt()==1){reason="gender-override-needed";co_return 0;}
            if(currentGender.GetSInt()!=0){reason="gender-other";co_return 0;}
        }
    }
#endif // PSQ_TARGET_OSTIM
    reason="operation";
#if defined(PSQ_TARGET_OSTIM)
    if(!NormalSlotExit43(j) ||
#else // PSQ_TARGET_OSTIM
    if(!NormalSlotExit43(j) || j.flag("AutoGenderSwitch")!=genderWanted ||
#endif // PSQ_TARGET_OSTIM
       j.actor->GetWornArmor(RE::BIPED_MODEL::BipedObjectSlot::kModPelvisSecondary)!=worn ||
       j.prop<Armor>("PlayerHumanSchlong")!=selected || j.prop<Armor>("OrgSlot52")!=snapshot) co_return 0;
    const auto syncStart=std::chrono::steady_clock::now();
    timing.guards=lap();
    if(powerMismatch){
        reason="power-sync";
        co_await j.engine(j.actor,"Actor","RemoveSpell",spell);
        if(j.actor->HasSpell(spell)!=powerWanted || !NormalSlotExit43(j)) co_return 0;
    }
    const auto powerDone=std::chrono::steady_clock::now();
    const bool clearSize=clothed.GetSInt()==1 && size.GetSInt()==1;
    if(clearSize) co_await j.method(j.q,"ClearTRXFutaSize",j.actor);
    const auto sizeDone=std::chrono::steady_clock::now();
    if(skin.GetSInt()==1) co_await j.method(j.q,"RestoreBCNGFutaSkin",j.actor);
    const auto skinDone=std::chrono::steady_clock::now();
    co_await j.global("StorageUtil","SetIntValue",j.form(),String("PSQ_TRXFutaTransformed"),0);
    timing.power=SlotMs49(syncStart,powerDone);
    timing.size=SlotMs49(powerDone,sizeDone);
    timing.skin=SlotMs49(sizeDone,skinDone);
    stamp=skinDone;
    timing.write=lap();
    co_await j.method(j.q,"QueueBCNGFutaSkin",j.actor);
    timing.skinQueue=lap();
    co_await j.method(j.q,"QueueTRXFutaSize",j.actor);
    timing.sizeQueue=lap();
    if(j.diagnostics){
        auto ms=[](auto a,auto b){return std::chrono::duration<double,std::milli>(b-a).count();};
        SKSE::log::info("[PSQ-PERF] exit.slot52Retained43 owner={} epoch={} powerRan={} powerMs={:.2f} clearSizeRan={} clearSizeMs={:.2f} restoreSkinRan={} restoreSkinMs={:.2f} recordAndQueueMs={:.2f}",
            j.owner,j.epoch,powerMismatch,ms(syncStart,powerDone),clearSize,ms(powerDone,sizeDone),skin.GetSInt()==1,ms(sizeDone,skinDone),
            ms(skinDone,std::chrono::steady_clock::now()));
    }
#if defined(PSQ_TARGET_OSTIM)
    if(!NormalSlotExit43(j) ||
#else // PSQ_TARGET_OSTIM
    if(!NormalSlotExit43(j) || j.flag("AutoGenderSwitch")!=genderWanted ||
#endif // PSQ_TARGET_OSTIM
       j.prop<Armor>("OrgSlot52")!=snapshot ||
       j.prop<Armor>("PlayerHumanSchlong")!=selected || j.prop<Armor>("PlayerSuccubusSchlong")!=selected)
        co_return 0;
#if defined(PSQ_TARGET_OSTIM)
    reason=powerMismatch?"retained-power-sync":"retained";
#else // PSQ_TARGET_OSTIM
    reason=powerMismatch?"retained-power-sync":genderMismatch?"retained-gender-unchanged":"retained";
#endif // PSQ_TARGET_OSTIM
    co_return 4;
}
// Read the player's actual PapyrusUtil ownership records, including changes
// made outside PSQ. Unavailable/truncated provider data takes the full route.
Task SlotProbe41(Job& j){
    constexpr std::array ints{"PSQ_StillEquipPenis","PSQ_HasPenis","PSQ_TRXFutaAdded",
        "PSQ_TRXFutaClothed","PSQ_TRXFutaSizeOwned","PSQ_TRXFutaGenderOwned","PSQ_BCNGFutaOwned"};
    constexpr std::array forms{"PSQ_TRXFutaItem","PSQ_TRXFutaOriginal52"};
    auto before=std::chrono::steady_clock::now();
    const char* reason="provider";
    bool activeRecord=false;
    int retained=0;
    SlotTimes49 timing;
    try { retained=co_await RetainAttachment42(j,reason,activeRecord,timing); }
    catch(const std::exception&) { reason="provider-error"; }
    if(TraceSlot49(j))SlotReport49(j,std::format("[PSQ-PERF] exit.slot52Probe49 owner={} epoch={} decision={} retainResult={} recordBatchMs={:.1f} inventoryAndCoverageMs={:.1f} legacyAndGenderMs={:.1f} powerMs={:.1f} clearSizeMs={:.1f} restoreSkinMs={:.1f} writeMs={:.1f} skinQueueMs={:.1f} sizeQueueMs={:.1f} probeMs={:.1f}",
        j.owner,j.epoch,reason,retained,timing.records,timing.coverage,timing.guards,timing.power,timing.size,timing.skin,timing.write,timing.skinQueue,timing.sizeQueue,SlotMs49(before,SlotClock49::now())));
    if(j.diagnostics) SKSE::log::info("[PSQ-PERF] exit.slot52Check43 owner={} decision={} elapsedMs={:.2f}",j.owner,reason,
        std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-before).count());
    if(retained==4) co_return 4;
    if(activeRecord) co_return 1;
    bool dirty=false, precise=false;
    try {
        // Nine fixed keys in one VM round trip. Do not enumerate unrelated mods.
        TideBatch values;
        for(auto k:ints)values.add(j.global("StorageUtil","GetIntValue",j.form(),String(k),0));
        for(auto k:forms)values.add(j.global("StorageUtil","GetFormValue",j.form(),String(k),static_cast<RE::TESForm*>(nullptr)));
        co_await values.issue(j);
        if(!j.current())co_return -1;
        precise=values.ok();
        for(unsigned i=0;i<ints.size()+forms.size();++i){
            const auto& v=values[i];
            if(i<ints.size()){
                if(!v.IsInt()){precise=false;break;}
                dirty|=v.GetSInt()!=0;
            }else if(v.IsObject())dirty|=bool(v.GetObject());
            else if(!v.IsNoneObject()){precise=false;break;}
        }
    }catch(const std::exception&){precise=false;}
    if(!precise){
        auto exact=co_await j.method(j.q,"HasTransformSlot52State",j.actor);
        dirty=!exact.IsBool() || exact.GetBool();
    }
    auto* spell=j.prop<RE::SpellItem>("PowerOfFutanari");
    dirty=dirty || (spell && j.actor->HasSpell(spell));
    if(TraceSlot49(j))SlotReport49(j,std::format("[PSQ-PERF] exit.slot52Records41 owner={} full={} exactFallback={} probeMs={:.2f}",j.owner,dirty,!precise,
        std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-before).count()));
    // Only a complete enumeration
    // can prove that the ordinary saved armor is the sole record to restore.
    if(!dirty && precise && j.prop<RE::TESObjectARMO>("OrgSlot52")) co_return 5;
    co_return dirty?1:0;
}
}
