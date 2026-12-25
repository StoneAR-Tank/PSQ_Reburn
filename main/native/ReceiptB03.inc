// Transient receipts. No actor, 3D, provider or VM object is stored between frames.
// An accepted BCNG request owns the selection, not necessarily the visible texture.
namespace flow50 {
using ID=RE::FormID;
struct Skin {
    ID quest{},actor{};
    int owner{},epoch{},ticket{};
    unsigned generation{},issued{},returned{};
    bool dirty{};
    std::string wanted;
    bool queued{};
};
struct Values final:morphRace50::Body::Values {
    std::vector<std::tuple<std::string,std::string,float>> rows;
    bool valid{true};
    void Visit(RE::TESObjectREFR*,const char* name,const char* key,float value) override {
        if(!name||!key||!std::isfinite(value)||rows.size()>=8192){valid=false;return;}
        rows.emplace_back(name,key,value);
    }
};
struct Weight {
    int owner{-1},epoch{-1},generation{-1};
    ID race{};
    float weight{};
    vis50::BipedStamp stamp{};
    std::vector<std::tuple<std::string,std::string,float>> rows;
    bool returned{},spent{};
};
static std::mutex mutex;
static Skin watch,settled06;
static Weight last;
static unsigned serial{};
void Reset(){
    appearance22::tide52::concealed={};
    std::scoped_lock g(mutex);++serial;watch={};settled06={};last={};
}
static bool same(const refresh50::Receipt& r,const Skin& s){
    return r.active&&r.accepted&&s.generation&&s.quest==r.quest&&s.actor==r.actor&&
        s.owner==r.owner&&s.epoch==r.epoch&&s.ticket==r.ticket;
}
static void schedule(unsigned generation);
// An accepted skin selection and the provider's live texture probe are
// separate evidence. On an inconclusive final read, check selection once,
// without reapplying a skin or overriding an external change.
class Selected final:public RE::BSScript::IStackCallbackFunctor {
    ScriptObject object;
    Skin copy;
public:
    explicit Selected(Skin s):copy(std::move(s)){}
    void SetObject(const ScriptObject& o) override {object=o;}
    void operator()(RE::BSScript::Variable value) override {
        std::scoped_lock g(mutex);
        if(serial!=copy.generation)return;
        const auto id=value.IsString()?RE::BSFixedString(value.GetString()):RE::BSFixedString{};
        if(id.c_str()&&copy.wanted==id.c_str())settled06=copy;
        SKSE::log::info("[PSQ-PERF] skinSelection owner={} epoch={} ticket={} selection={} live=unverified",
            copy.owner,copy.epoch,copy.ticket,!value.IsString()?"unknown":
            (id.c_str()&&copy.wanted==id.c_str()?"matched":"changed"));
    }
};
// Only after the final appearance notification. This read cannot change
// provider ownership, apply a skin, or block user input.
class Live06 final:public RE::BSScript::IStackCallbackFunctor {
    ScriptObject object;
    Skin s;
public:
    explicit Live06(Skin v):s(std::move(v)){}
    void SetObject(const ScriptObject& o) override {object=o;}
    void operator()(RE::BSScript::Variable value) override {
        std::scoped_lock g(mutex);
        if(s.generation!=serial)return;
        int state=value.IsInt()?value.GetSInt():-1;
        SKSE::log::info("[PSQ-B06] finalSkin owner={} epoch={} ticket={} state={} live={}",s.owner,s.epoch,s.ticket,state,state==1?"verified":"unverified");
    }
};
void FinishSkin06(int owner,int epoch){
    Skin s;
    {
        std::scoped_lock g(mutex);
        if(!settled06.generation||settled06.owner!=owner||settled06.epoch!=epoch)return;
        s=settled06;settled06={};
    }
    auto* tasks=SKSE::GetTaskInterface();if(!tasks)return;
    tasks->AddTask([s]{
        {std::scoped_lock g(mutex);if(s.generation!=serial)return;}
        auto* p=RE::PlayerCharacter::GetSingleton();
        auto* q=RE::TESForm::LookupByID<RE::TESQuest>(s.quest);
        auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
        if(!p||p->GetFormID()!=s.actor||!q||!vm||GuardTransformWrite(p,q,nullptr,s.owner,s.epoch,false)!=1)return;
        vis50::Callback cb(new Live06(s));
#if defined(PSQ_PROVIDER_OBSKIN)
        if(!vm->DispatchStaticCall("PSQOSkinRelay","GetSkinApplicationState",
#else // PSQ_PROVIDER_OBSKIN
        if(!vm->DispatchStaticCall("BCNGPSQBridge","GetSkinApplicationState",
#endif // PSQ_PROVIDER_OBSKIN
            RE::MakeFunctionArguments(static_cast<RE::Actor*>(p),RE::BSFixedString(s.wanted)),cb)&&cb)(*cb)(RE::BSScript::Variable{});
    });
}
static void checkSelection(Skin copy){
    auto* task=SKSE::GetTaskInterface();if(!task)return;
    task->AddTask([copy]{
        {std::scoped_lock g(mutex);if(serial!=copy.generation)return;}
        auto* p=RE::PlayerCharacter::GetSingleton();
        auto* q=RE::TESForm::LookupByID<RE::TESQuest>(copy.quest);
        auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
        if(!p||p->GetFormID()!=copy.actor||!q||!vm||
            GuardTransformWrite(p,q,nullptr,copy.owner,copy.epoch,false)!=1)return;
        vis50::Callback cb(new Selected(copy));
#if defined(PSQ_PROVIDER_OBSKIN)
        if(!vm->DispatchStaticCall("PSQOSkinRelay","GetSkinSelectionId",
#else // PSQ_PROVIDER_OBSKIN
        if(!vm->DispatchStaticCall("BCNGPSQBridge","GetSkinSelectionId",
#endif // PSQ_PROVIDER_OBSKIN
            RE::MakeFunctionArguments(static_cast<RE::Actor*>(p)),cb)&&cb)(*cb)(RE::BSScript::Variable{});
    });
}
class State final:public RE::BSScript::IStackCallbackFunctor {
    ScriptObject object;
    Skin copy;
public:
    explicit State(Skin s):copy(std::move(s)){}
    void SetObject(const ScriptObject& o) override{object=o;}
    void operator()(RE::BSScript::Variable value) override {
        const int state=value.IsInt()?value.GetSInt():-1;
        bool next=false;
        {
            std::scoped_lock g(mutex,refresh50::m);
            auto& r=refresh50::latest[refresh50::transformSkin];
            if(copy.generation!=watch.generation||!same(r,copy)||copy.issued!=watch.issued)return;
            watch.returned=copy.issued;
            const bool confirmed=state==1;
            next=!confirmed&&watch.dirty&&watch.issued<2;
            const bool terminal=confirmed||watch.issued==2;
            const char* phase=confirmed?"verified":state<0?"unavailable":terminal?"live-not-verified":"awaiting-model";
            SKSE::log::info("[PSQ-PERF] skinReceipt owner={} epoch={} ticket={} phase={} state={} read={} target={} probe={} sinceQueueMs={:.1f}",
                copy.owner,copy.epoch,copy.ticket,phase,state,copy.issued,copy.wanted.empty()?"<default>":copy.wanted.c_str(),state==1?"matched":state==0?"not-matched-or-untracked":"unavailable",
                std::chrono::duration<double,std::milli>(refresh50::Clock::now()-r.start).count());
            if(terminal){r.active=false;watch={};}
        }
        if(next)schedule(copy.generation);
        else if(state==0&&copy.issued==2)checkSelection(copy);
    }
};
static void schedule(unsigned generation){
    auto* task=SKSE::GetTaskInterface();if(!task)return;
    {
        std::scoped_lock g(mutex);
        if(!generation||generation!=watch.generation||watch.queued||!watch.dirty||
           watch.issued>=2||watch.issued!=watch.returned)return;
        watch.queued=true;
    }
    task->AddTask([generation]{
        Skin s;
        {
            std::scoped_lock g(mutex,refresh50::m);
            if(watch.generation!=generation||!watch.queued)return;
            watch.queued=false;
            if(!same(refresh50::latest[0],watch)){watch={};return;}
            if(!watch.dirty||watch.issued!=watch.returned||watch.issued>=2)return;
            ++watch.issued;watch.dirty=false;s=watch;
        }
        auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(s.quest);
        auto* actor=RE::PlayerCharacter::GetSingleton();
        auto obj=quest?GameplayQuest(quest):nullptr;
        auto* op=obj?AutoField(obj,"AppearanceOperationId"):nullptr;
        auto* epoch=obj?obj->GetVariable("PSQLoadEpoch"):nullptr;
        auto* active=obj?AutoField(obj,"IsHenshined"):nullptr;
        if(!actor||actor->GetFormID()!=s.actor||!epoch||!epoch->IsInt()||epoch->GetSInt()!=s.epoch||
           !op||!op->IsInt()||op->GetSInt()!=s.owner||!active||!active->IsBool()||!active->GetBool()){
            std::scoped_lock g(mutex);
            if(generation==watch.generation)watch={};
            return;
        }
        auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
        vis50::Callback cb(new State(s));
#if defined(PSQ_PROVIDER_OBSKIN)
        if(!vm||!vm->DispatchStaticCall("PSQOSkinRelay","GetSkinApplicationState",
#else // PSQ_PROVIDER_OBSKIN
        if(!vm||!vm->DispatchStaticCall("BCNGPSQBridge","GetSkinApplicationState",
#endif // PSQ_PROVIDER_OBSKIN
            RE::MakeFunctionArguments(static_cast<RE::Actor*>(actor),RE::BSFixedString(s.wanted)),cb)){
            if(cb)(*cb)(RE::BSScript::Variable{});
        }
    });
}
bool ObserveSkin(RE::StaticFunctionTag*,RE::TESQuest* q,RE::Actor* player,int ticket,float number,RE::BSFixedString wanted){
    int epoch;
    if(!q||!player||player!=RE::PlayerCharacter::GetSingleton()||!refresh50::Epoch(number,epoch)||
       !wanted.c_str()||!*wanted.c_str()||!SKSE::GetTaskInterface())return false;
    auto obj=GameplayQuest(q);
    auto* op=obj?AutoField(obj,"AppearanceOperationId"):nullptr;
    if(!op||!op->IsInt())return false;
    unsigned gen;
    {
        std::scoped_lock g(mutex,refresh50::m);
        auto& r=refresh50::latest[0];
        if(!r.active||!r.accepted||ticket!=r.ticket||!refresh50::Same(r,q,player,op->GetSInt(),epoch))return false;
        if(same(r,watch)&&watch.wanted==wanted.c_str())return true;
        gen=++serial;
        if(!gen)gen=++serial;
        watch={r.quest,r.actor,r.owner,r.epoch,ticket,gen,0,0,true,wanted.c_str()};
    }
    schedule(gen);
    return true;
}
// An actual provider/model completion can cause one last read. No timed
// wakeups, no speculative re-application, and no change to takeover handling.
void Observed(int owner,int epoch,bool local){
    unsigned gen=0;
    {
        std::scoped_lock g(mutex);
        if(local&&owner==last.owner&&epoch==last.epoch)last.returned=true;
        if(watch.generation&&owner==watch.owner&&epoch==watch.epoch&&watch.issued<=1){
            watch.dirty=true;
            if(watch.returned==watch.issued)gen=watch.generation;
        }
    }
    if(gen)schedule(gen);
}
bool Covered(RE::StaticFunctionTag*,RE::TESQuest* q,RE::Actor* a,RE::TESForm* item,int owner,int epoch){
    if(!q||!a||!item||a!=RE::PlayerCharacter::GetSingleton())return false;
    auto* gear=item->As<RE::TESObjectARMO>();
    if(!gear||!appearance22::tide52::concealed.item)return false;
    appearance22::Job job;
    job.quest=q;job.actor=a;job.owner=owner;job.epoch=epoch;
    if(GuardTransformWrite(a,q,nullptr,owner,epoch,false,&job.q)!=1)return false;
    try{
        if(!appearance22::tide52::stillCovered(job,gear))return false;
        SKSE::log::info("[PSQ-PERF] covered52 owner={} epoch={} stage=finish providerWrites=0",owner,epoch);
        return true;
    }catch(const std::exception&){return false;}
}
bool SameWeight(RE::StaticFunctionTag*,RE::Actor* a,int owner,int epoch){
    if(!a||a!=RE::PlayerCharacter::GetSingleton()||!a->GetRace()||!a->Is3DLoaded()||!a->GetActorBase()||
       !morphRace50::api||owner<=0||epoch<0)return false;
    Weight current;
    bool second=false;
    {
        std::scoped_lock g(morph54::lock);
        if(morph54::batches.empty())return false;
        auto& b=morph54::batches.back();
        if(b.owner!=owner||b.epoch!=epoch||b.closed||b.requesting||b.ticket||
           (b.ended&&!b.armed))return false;
        second=b.armed&&b.ended&&b.localRefreshes==1&&b.postEvents==0;
        current.generation=b.equipped+b.removed+b.nodes+b.postEvents;
    }
    current.owner=owner;current.epoch=epoch;
    current.race=a->GetRace()->GetFormID();current.weight=a->GetActorBase()->GetWeight();
    current.stamp=vis50::ReadStamp(a);
    Values keys;
    try{morphRace50::api->VisitMorphValues(a,keys);}
    catch(const std::exception&){keys.valid=false;}
    if(!keys.valid||keys.rows.empty()||!current.stamp.roots[0]){
        std::scoped_lock g(mutex);last={};return false;
    }
    current.rows=std::move(keys.rows);
    std::scoped_lock g(mutex);
    if(second&&!last.spent&&last.returned&&last.owner==owner&&last.epoch==epoch&&
       last.generation==current.generation&&last.weight==current.weight&&last.race==current.race&&
       last.stamp==current.stamp&&last.rows==current.rows){
        last.spent=true;
        SKSE::log::info("[PSQ-PERF] sameWeight owner={} epoch={} keys={} phase=merged",owner,epoch,last.rows.size());
        return true;
    }
    last=std::move(current);return false;
}
}
