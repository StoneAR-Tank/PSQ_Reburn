// Only provider data is cached. Player ownership, current race and granted spells
// are read on every draw. Loaded forms are identified by ID, never kept alive.
namespace settlement50 {
using Tag = RE::StaticFunctionTag;
using String = RE::BSFixedString;
using VM = RE::BSScript::Internal::VirtualMachine;
using Forms = std::vector<RE::TESForm*>;
struct Row {
    int index{};
    RE::FormID source{}, reward{}, extra{};
};
struct Catalog {
    std::string key;
    std::optional<std::filesystem::file_time_type> stamp;
    std::vector<Row> rows;
    RE::FormID lastSource{};
    int lastIndex=-1;
};
Catalog catalog;
std::mutex catalogMutex;
std::optional<std::filesystem::file_time_type> Stamp(const String& key) {
    if(key!="PSQ/RacialTraitsVanilla" && key!="PSQ/RacialTraitsMannaz")return {};
    std::error_code ec;
    auto stamp=std::filesystem::last_write_time(std::filesystem::path("Data/SKSE/Plugins/StorageUtilData")/(std::string(key.c_str())+".json"),ec);
    if(ec)return {};
    return stamp;
}
bool CatalogReady(Tag*,String key) {
    const auto file=Stamp(key);
    std::scoped_lock guard(catalogMutex);
    return file && catalog.key==key.c_str() && file==catalog.stamp;
}
bool PrimeCatalog(Tag*,String key,std::vector<String> owners,std::vector<int> primary,std::vector<int> secondary,std::vector<int> grants) {
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!data || owners.empty() || primary.size()!=owners.size() || secondary.size()>owners.size() || grants.size()>owners.size())return false;
    Catalog next;next.key=key.c_str();next.stamp=Stamp(key);
    for(size_t i=0;i<owners.size();++i) {
        if(!primary[i] || owners[i].empty())continue;
        auto find=[&](int id,const char* plugin){return id?data->LookupForm<RE::SpellItem>(id,plugin):nullptr;};
        auto* source=find(primary[i],owners[i].c_str());
        const int extraID=i<secondary.size()?secondary[i]:0;
        const int grantID=i<grants.size()?grants[i]:0;
        auto* extra=find(extraID,owners[i].c_str());
        auto* reward=grantID?find(grantID,"PSQ PlayerSuccubusQuest.esm"):source;
        if(!source || !reward || (extraID && !extra))continue;
        next.rows.push_back({int(i),source->GetFormID(),reward->GetFormID(),extra&&!grantID?extra->GetFormID():0});
    }
    std::scoped_lock guard(catalogMutex);
    catalog=std::move(next);
    return true;
}
Forms GrantRace(Tag*,RE::Actor* player,RE::Actor* target,String key,Forms owned,int seed) {
    if(!player || player!=RE::PlayerCharacter::GetSingleton())return {};
    if(!target || target==player || target->IsDead() || target->IsChild() || player->IsDead() || !target->HasKeywordString("ActorTypeNPC"))return {player};
    std::vector<Row> rows;
    {std::scoped_lock guard(catalogMutex);if(catalog.key!=key.c_str())return {};rows=catalog.rows;}
    auto known=Convert(owned);
    std::vector<const Row*> eligible;
    for(const auto& row:rows) {
        auto* source=RE::TESForm::LookupByID<RE::SpellItem>(row.source);
        auto* reward=RE::TESForm::LookupByID<RE::SpellItem>(row.reward);
        if(!source || !reward || known.contains(row.source) || !RaceHasTrait(nullptr,target->GetRace(),source) ||
           player->HasSpell(source) || player->HasSpell(reward) || RaceHasTrait(nullptr,player->GetRace(),source))continue;
        eligible.push_back(&row);
    }
    if(eligible.empty())return {player};
    std::mt19937 rng(static_cast<unsigned>(seed));
    const auto& chosen=*eligible[std::uniform_int_distribution<size_t>(0,eligible.size()-1)(rng)];
    auto* extra=chosen.extra?RE::TESForm::LookupByID<RE::SpellItem>(chosen.extra):nullptr;
    auto* reward=RE::TESForm::LookupByID<RE::SpellItem>(chosen.reward);
    if(chosen.extra&&!extra)return {player};
    if(extra&&(player->HasSpell(extra)||RaceHasTrait(nullptr,player->GetRace(),extra)))extra=nullptr;
    if(!reward)return {player};
    if(extra&&!player->AddSpell(extra))return {player};
    if(!player->AddSpell(reward)){if(extra)player->RemoveSpell(extra);return {player};}
    {std::scoped_lock guard(catalogMutex);
     if(catalog.key==key.c_str()){catalog.lastSource=chosen.source;catalog.lastIndex=chosen.index;}}
    return {player,RE::TESForm::LookupByID(chosen.source),reward,extra};
}
int GrantRow(Tag*,String key,RE::TESForm* source) {
    std::scoped_lock guard(catalogMutex);
    return source && catalog.key==key.c_str() && source->GetFormID()==catalog.lastSource?catalog.lastIndex:-1;
}
std::vector<float> SettleAmounts(Tag*,RE::Actor* player,RE::Actor* target,int skill,float before,int limit) {
    if(!player || player!=RE::PlayerCharacter::GetSingleton() || !target || target==player || skill<0 || skill>=18 || limit<=0 || !std::isfinite(before))return {0,0};
    const auto av=RE::ActorValue(int(RE::ActorValue::kOneHanded)+skill);
    if(!player->AsActorValueOwner()||!target->AsActorValueOwner()||target->IsDeleted()||target->IsDisabled())return {0,0};
    const auto current=player->AsActorValueOwner()->GetBaseActorValue(av);
    const auto source=target->AsActorValueOwner()->GetBaseActorValue(av);
    if(!std::isfinite(source) || !std::isfinite(current))return {0,0};
    const auto gained=std::clamp(current-before,0.f,static_cast<float>(limit));
    if(gained>0 && source>1.f)target->AsActorValueOwner()->SetActorValue(av,(std::max)(1.f,source-gained));
    const auto after=target->AsActorValueOwner()->GetBaseActorValue(av);
    return {gained,std::isfinite(after)?std::clamp(source-after,0.f,gained):0.f};
}
float SettleSkill(Tag* tag,RE::Actor* player,RE::Actor* target,int skill,float before,int limit) {
    return SettleAmounts(tag,player,target,skill,before,limit)[0];
}
String SkillAmountText(Tag*,float amount) {
    return String(std::format("{:g}",amount));
}
std::vector<String> GrowthKeys(Tag*,RE::TESForm* holder,RE::Actor* player,String category,String valueName,float actual) {
    auto* quest=holder?holder->As<RE::TESQuest>():nullptr;
    auto q=quest?GameplayQuest(quest):nullptr;
    if(!q)return {};
    auto* prepared=AutoField(q,"UninstallPrepared");auto* busy=AutoField(q,"UninstallCleanupBusy");
    if(!prepared||!prepared->IsBool()||!busy||!busy->IsBool())return {};
    if(!std::isfinite(actual)||actual<=0||!player||player!=RE::PlayerCharacter::GetSingleton()||prepared->GetBool()||busy->GetBool())
        return {String(""),String("")};
    const std::string prefix=std::string("PSQ_Growth_")+category.c_str()+"_";
    return {String(prefix+valueName.c_str()),String(prefix+"Total")};
}
float TraitCredit(Tag*,RE::Actor* player,Forms awarded,int index) {
    return player && player==RE::PlayerCharacter::GetSingleton() && index>=0 && awarded.size()==4 &&
        awarded[0]==player && awarded[1] && awarded[2] ? 10.f:0.f;
}

int CheckReceipt(Tag*,RE::TESQuest* quest,RE::TESForm* target,float vaginal,float anal,int request,int epoch) {
    if(target!=RE::PlayerCharacter::GetSingleton())return -1;
    auto obj=GameplayQuest(quest);
    if(!obj)return -2;
    auto* beforeV=obj->GetVariable("FHUTransferBeforeVaginal");
    auto* beforeA=obj->GetVariable("FHUTransferBeforeAnal");
    auto* uncertain=obj->GetVariable("FHUTransferUncertain");
    if(!beforeV || !beforeV->IsFloat() || !beforeA || !beforeA->IsFloat() || !uncertain || !uncertain->IsBool())return -2;
    if(FHUReceipt(nullptr,quest,request,epoch,1)!=1)return -1;
    if(!std::isfinite(vaginal)||!std::isfinite(anal)||!std::isfinite(beforeV->GetFloat())||!std::isfinite(beforeA->GetFloat())||
       std::abs(vaginal-beforeV->GetFloat())>0.001f || std::abs(anal-beforeA->GetFloat())>0.001f)return 1;
    if(uncertain->GetBool())return 2;
    auto* data=RE::TESDataHandler::GetSingleton();
    auto* provider=data?data->LookupForm<RE::TESQuest>(3427,"sr_FillHerUp.esp"):nullptr;
    const auto jobs=CountInflaterJobs(nullptr,RE::PlayerCharacter::GetSingleton(),provider);
    return jobs<0?-2:jobs>1?2:0;
}
float CommitCredit(Tag*,RE::TESQuest* quest,int request,int epoch,float removed) {
    auto q=GameplayQuest(quest);
    auto* conversion=q?q->GetVariable("FHUTransferConversion"):nullptr;
    if(!conversion || !conversion->IsFloat() || !std::isfinite(removed) || removed<=0)return -2;
    float credit=removed*conversion->GetFloat();
    if(!std::isfinite(credit) || credit<0)return -2;
    if(FHUReceipt(nullptr,quest,request,epoch,2)!=1)return -1;
    return credit;
}
void ProviderStarted(Tag*,RE::TESQuest* quest){
    auto q=GameplayQuest(quest);if(!q)return;
    auto* waiting=q->GetVariable("FHUActiveDigestionWaiting");auto* uncertain=q->GetVariable("FHUTransferUncertain");
    if(!waiting||!waiting->IsBool()||!waiting->GetBool()||!uncertain||!uncertain->IsBool()||uncertain->GetBool())return;
    auto* data=RE::TESDataHandler::GetSingleton();auto* provider=data?data->LookupForm<RE::TESQuest>(3427,"sr_FillHerUp.esp"):nullptr;
    if(CountInflaterJobs(nullptr,RE::PlayerCharacter::GetSingleton(),provider)>1)uncertain->SetBool(true);
}

// A single manual digestion transaction owns its waiting stack. PSQ's existing
// save fields and provider event remain the transaction authority.
struct Pending {
    RE::VMStackID stack{};
    int token{},request{},owner{},slot{},phase{},checks{};
    RE::FormID quest{},provider{};
    float elapsed{};
};
std::mutex waitMutex;
std::optional<Pending> pending;
int sequence=0;
struct WaitIdentity {
    RE::VMStackID id{};RE::FormID quest{},provider{};int slot{},request{},owner{},phase{};
    bool operator==(const WaitIdentity&) const=default;
};
WaitIdentity Identity(const Pending& p){return {p.stack,p.quest,p.provider,p.slot,p.request,p.owner,p.phase};}
// Only populated in the short interval between pre-load and post-load. Live
// completion and recovery claim the same identity before waking the VM.
bool loadingWaits{};
std::uint64_t waitLoadEpoch{};
std::vector<WaitIdentity> returnedDuringLoad;
bool ClaimOnce(const WaitIdentity& key){
    if(std::find(returnedDuringLoad.begin(),returnedDuringLoad.end(),key)!=returnedDuringLoad.end())return false;
    returnedDuringLoad.push_back(key);return true;
}

const RE::BSScript::StackFrame* WaitFrame(const RE::BSScript::Stack& stack) {
    if(stack.state.get()!=RE::BSScript::Stack::State::kWaitingOnLatentFunction)return nullptr;
    auto* f=stack.top;
    if(!f||f->parent!=&stack||!f->owningFunction||f->owningFunction->GetObjectTypeName()!="PSQSettlement50")return nullptr;
    if(f->owningFunction->GetName()=="Await")f=f->previousFrame;
    if(!f||f->parent!=&stack||!f->owningFunction||f->owningFunction->GetObjectTypeName()!="PSQSettlement50"||
       f->owningFunction->GetName()!="SuspendedWait"||!f->owningFunction->GetIsStatic()||
       f->owningFunction->GetIsNative()||f->owningFunction->GetStackFrameSize()<6)return nullptr;
    return f;
}
// Recovery only. A missing provider may leave None, an empty typed object or
// a VM handle which no longer resolves. Never admit these through live Await.
std::optional<WaitIdentity> SavedIdentity(const RE::BSScript::Stack& stack,RE::TESQuest* core,RE::TESQuest* expected) {
    const auto* f=WaitFrame(stack);
    if(!f||!core)return {};
    const auto page=f->GetPageForFrame();
    auto param=[&](int i){return &f->GetStackFrameVariable(i,page);};
    if(!param(0)->IsObject()||param(0)->Unpack<RE::TESQuest*>()!=core)return {};
    for(int i=2;i<6;++i)if(!param(i)->IsInt())return {};
    const int slot=param(2)->GetSInt(),request=param(3)->GetSInt(),owner=param(4)->GetSInt(),phase=param(5)->GetSInt();
    if(slot<0||request<=0||owner<=0||phase<0||phase>1)return {};
    const auto* arg=param(1);
    if(!arg->IsObject()&&!arg->IsNoneObject())return {};
    auto* provider=arg->IsObject()?arg->Unpack<RE::TESQuest*>():nullptr;
    if(provider&&provider!=expected)return {};
    if(!provider){
        if(arg->IsObject()&&arg->Unpack<RE::TESForm*>())return {}; // live non-quest
        // A missing optional mod is not sufficient proof on its own. The
        // outer PSQ frame must also be one of the two original call sites.
        const auto* caller=f->previousFrame;
        if(!caller||caller->parent!=&stack||!caller->owningFunction||
           caller->owningFunction->GetObjectTypeName()!="PlayerSuccubusQuestScript"||
           caller->owningFunction->GetName()!=(phase?"WaitForCompletedFHUThread":"TransferFHUPoolToPSQ")||
           caller->owningFunction->GetStackFrameSize()<4)return {};
        const auto parentPage=caller->GetPageForFrame();
        auto same=[&](int index,int value){
            const auto& v=caller->GetStackFrameVariable(index,parentPage);
            return v.IsInt()&&v.GetSInt()==value;
        };
        if(!same(3,owner)||(phase&&(!same(1,slot)||!same(2,request))))return {};
    }
    return WaitIdentity{stack.stackID,core->GetFormID(),provider?provider->GetFormID():0u,slot,request,owner,phase};
}
void RecoverSavedWaits(std::uint64_t epoch) {
    // Once after a load attempt. Also recover if the save was taken between
    // enqueuing the watchdog and the VM starting that second stack.
    {std::scoped_lock guard(waitMutex);if(!loadingWaits||waitLoadEpoch!=epoch)return;}
    auto* vm=VM::GetSingleton();
    auto* data=RE::TESDataHandler::GetSingleton();
    auto* core=data?data->LookupForm<RE::TESQuest>(0xD62,"PSQ PlayerSuccubusQuest.esm"):nullptr;
    auto* expected=data?data->LookupForm<RE::TESQuest>(3427,"sr_FillHerUp.esp"):nullptr;
    struct Candidate {
        WaitIdentity key;
        RE::BSTSmartPointer<RE::BSScript::Stack> pin;
        std::uintptr_t top;
    };
    std::vector<Candidate> recovered;
    {std::scoped_lock guard(waitMutex);
     if(!loadingWaits||waitLoadEpoch!=epoch)return;
     if(!vm||!core){loadingWaits=false;returnedDuringLoad.clear();return;}
     RE::BSSpinLockGuard stacks(vm->runningStacksLock);
     for(const auto& [id,stack]:vm->allRunningStacks){
         if(!stack||stack->stackID!=id||(pending&&pending->stack==id))continue;
         if(auto key=SavedIdentity(*stack,core,expected))
             recovered.push_back({*key,stack,reinterpret_cast<std::uintptr_t>(stack->top)});
     }}
    // ReturnLatentResult can wake other stacks. Keep the Await barrier up,
    // check each pinned stack immediately before its own return, and never
    // call the VM while holding its running-stack lock or our transaction lock.
    for(const auto& item:recovered){
        const auto id=item.key.id;
        {std::scoped_lock guard(waitMutex);
         if(!loadingWaits||waitLoadEpoch!=epoch)return;
         if(pending&&pending->stack==id)continue;
         RE::BSSpinLockGuard stacks(vm->runningStacksLock);
         const auto it=vm->allRunningStacks.find(id);
         if(it==vm->allRunningStacks.end()||it->second.get()!=item.pin.get()||
            reinterpret_cast<std::uintptr_t>(item.pin->top)!=item.top||
            SavedIdentity(*item.pin,core,expected)!=item.key||!ClaimOnce(item.key))continue;}
        vm->ReturnLatentResult(id,int(-1));
    }
    std::scoped_lock guard(waitMutex);
    if(waitLoadEpoch==epoch){loadingWaits=false;returnedDuringLoad.clear();}
}
auto MakeRecoveryTask(){
    std::scoped_lock lock(waitMutex);
    return [epoch=waitLoadEpoch](){RecoverSavedWaits(epoch);};
}
void FinishWait(VM* vm,const Pending& p,int code) {
    {std::scoped_lock lock(waitMutex);
     if(!pending || pending->token!=p.token || Identity(*pending)!=Identity(p))return;
     if(loadingWaits&&!ClaimOnce(Identity(p)))return;
     pending.reset();}
    SKSE::log::debug("[PSQ-PERF] fhu.wait50 request={} phase={} checks={} result={}",p.request,p.phase,p.checks,code);
    vm->ReturnLatentResult(p.stack,int(code));
}
int Observe(const Pending& p) {
    auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(p.quest);
    auto* player=RE::PlayerCharacter::GetSingleton();
    auto* provider=RE::TESForm::LookupByID<RE::TESQuest>(p.provider);
    auto obj=GameplayQuest(quest);
    if(!obj||!player||!provider)return -1;
    runtime34::Job j;j.q=obj;j.quest=quest;
    if(j.integer("FHUTransferSerial")!=p.request || j.integer("ActiveDigestionGeneration")!=p.owner ||
       j.flag("UninstallPrepared") || j.flag("UninstallCleanupBusy"))return 0;
    const bool waiting=j.flag("FHUActiveDigestionWaiting"),done=j.flag("FHUActiveDigestionFinished");
    if(!p.phase&&!waiting)return done?1:0;
    if(p.phase && !done)return 0;
    auto* vm=VM::GetSingleton();auto* policy=vm?vm->GetObjectHandlePolicy():nullptr;
    QuestObject source;
    if(!policy || !vm->FindBoundObject(policy->GetHandleForObject(provider->GetFormType(),provider),"sr_inflateQuest",source) || !source)return -1;
    auto* threads=AutoField(source,"threads");
    if(!threads || !threads->IsObjectArray() || !threads->GetArray())return -1;
    auto slots=threads->GetArray();
    if(p.slot<0||static_cast<unsigned>(p.slot)>=slots->size())return -1;
    int jobs=0;bool slotHasPlayer=false,hasSlot=false;
    for(unsigned i=0;i<slots->size();++i){
        auto& v=(*slots)[i];if(!v.IsObject()||!v.GetObject())continue;
        auto* alias=v.Unpack<RE::BGSRefAlias*>();if(!alias)return -1;
        if(static_cast<int>(i)==p.slot)hasSlot=true;
        if(alias->GetActorReference()==player){++jobs;if(static_cast<int>(i)==p.slot)slotHasPlayer=true;}
    }
    if(!hasSlot)return -1;
    if(!p.phase){
        if(jobs>1)j.field("FHUTransferUncertain").SetBool(true);
        return p.elapsed>=10.f?3:4;
    }
    if(slotHasPlayer)return jobs>1?2:p.elapsed>=3.f?3:4;
    auto* faction=AutoField(source,"inflaterAnimatingFaction");
    if(!faction||!faction->IsObject())return -1;
    auto* animate=faction->Unpack<RE::TESFaction*>();
    return jobs || (animate&&player->IsInFaction(animate))?5:1;
}
float Tick(Tag*,int id,int token,RE::TESQuest* quest,int request,int owner,int phase) {
    auto* vm=VM::GetSingleton();if(!vm)return 0;
    Pending p{};bool active=false;
    {std::scoped_lock lock(waitMutex);
     if(pending && pending->stack==static_cast<RE::VMStackID>(id)){
         if(pending->token!=token)return 0;
         p=*pending;active=true;
     }}
    // Only the successful/failed load hook recovers an abandoned stack.
    // A serialized old timer must never wake a different, recycled stack ID.
    if(!active)return 0;
    if(!quest || p.quest!=quest->GetFormID()||p.request!=request||p.owner!=owner||p.phase!=phase)return 0;
    int result=-1;
    try {result=Observe(p);}catch(const std::exception&){result=-1;}
    if(result!=4){FinishWait(vm,p,result);return 0;}
    float delay=(std::min)(p.checks==0?0.25f:p.checks==1?0.5f:1.f,(p.phase?3.f:10.f)-p.elapsed);
    {std::scoped_lock lock(waitMutex);if(!pending||pending->token!=token)return 0;++pending->checks;pending->elapsed+=delay;}
    return delay;
}
void Signal(Tag*,RE::TESQuest* quest) {
    Pending p;
    {std::scoped_lock lock(waitMutex);if(!pending||pending->phase||!quest||pending->quest!=quest->GetFormID())return;p=*pending;}
    auto* vm=VM::GetSingleton();if(!vm)return;
    int result=-1;
    try{result=Observe(p);}catch(const std::exception&){result=-1;}
    if(result!=4)FinishWait(vm,p,result);
}
using Latent=RE::BSScript::LatentStatus;
Latent Await(VM* vm,RE::VMStackID id,Tag*,RE::TESQuest* quest,RE::TESQuest* provider,int slot,int request,int owner,int phase) {
    if(!vm||!quest||!provider||phase<0||phase>1)return Latent::kFailed;
    Pending p;
    {std::scoped_lock lock(waitMutex);
     if(loadingWaits||pending)return Latent::kFailed;
     sequence=sequence==INT_MAX?1:sequence+1;
     p={id,sequence,request,owner,slot,phase,0,quest->GetFormID(),provider->GetFormID()};pending=p;}
    RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> unused;
    if(!vm->DispatchStaticCall("PSQSettlement50","Watchdog",RE::MakeFunctionArguments(int(id),int(p.token),
          static_cast<RE::TESQuest*>(quest),int(request),int(owner),int(phase)),unused)){
        {std::scoped_lock lock(waitMutex);if(pending&&pending->token==p.token)pending.reset();}
        return Latent::kFailed;
    }
    return Latent::kStarted;
}
void Reset(bool loading=true) {
    {std::scoped_lock guard(catalogMutex);catalog={};}
    {std::scoped_lock guard(waitMutex);++waitLoadEpoch;pending.reset();loadingWaits=loading;returnedDuringLoad.clear();}
}
void Register(RE::BSScript::IVirtualMachine* vm) {
    constexpr auto cls="PSQSettlement50";
    vm->RegisterFunction("CatalogReady",cls,CatalogReady);vm->RegisterFunction("PrimeCatalog",cls,PrimeCatalog);
    vm->RegisterFunction("GrantRace",cls,GrantRace);vm->RegisterFunction("GrantRow",cls,GrantRow);
    vm->RegisterFunction("GrowthKeys",cls,GrowthKeys);vm->RegisterFunction("TraitCredit",cls,TraitCredit);
    vm->RegisterFunction("SettleSkill",cls,SettleSkill);vm->RegisterFunction("CheckReceipt",cls,CheckReceipt);
    vm->RegisterFunction("SettleAmounts",cls,SettleAmounts);vm->RegisterFunction("SkillAmountText",cls,SkillAmountText);
    vm->RegisterFunction("CommitCredit",cls,CommitCredit);
    vm->RegisterFunction("ProviderStarted",cls,ProviderStarted);
    vm->RegisterLatentFunction<int>("Await",cls,Await);
    vm->RegisterFunction("Tick",cls,Tick);vm->RegisterFunction("Signal",cls,Signal);
}
}
