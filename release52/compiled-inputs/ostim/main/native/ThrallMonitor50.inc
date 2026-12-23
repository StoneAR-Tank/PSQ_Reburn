// One game-time-paused timer for the four roster aliases. The VM keeps its old
// public sync entry and persistent baseline; the native cache is only a hint.
namespace thrall50 {
using VM=RE::BSScript::Internal::VirtualMachine;
using Link=RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor>;
using Clock=std::chrono::steady_clock;
constexpr char plugin[]="PSQ PlayerSuccubusQuest.esm";
struct Sample {
    RE::FormID id{};
    int generation{};
    std::vector<float> levels;
    Clock::time_point verified{};
};
std::mutex guard;
std::array<Sample,4> samples;
std::uint64_t sequence{};
bool active{};
struct Cycle { std::uint64_t ticket{}; int checked{},skipped{},sent{}; };
using Batch=std::shared_ptr<Cycle>;

RE::TESQuest* quest(unsigned local) {
    auto* d=RE::TESDataHandler::GetSingleton();
    return d?d->LookupForm<RE::TESQuest>(local,plugin):nullptr;
}
bool eligible(RE::Actor* a) { return a && !a->IsDead() && a->Is3DLoaded(); }
bool allowed(const QuestObject& q) {
    if(!q)return false;
    auto* u=AutoField(q,"UninstallPrepared");auto* c=AutoField(q,"UninstallCleanupBusy");
    return u && u->IsBool() && !u->GetBool() && c && c->IsBool() && !c->GetBool();
}
int generation(const QuestObject& q) {
    auto* g=q?q->GetVariable("ThrallSkillGrowthGeneration"):nullptr;
    return g && g->IsInt()?g->GetSInt():-1;
}
void Reset(){std::scoped_lock l(guard);++sequence;active=false;samples={};}
bool current(std::uint64_t t){std::scoped_lock l(guard);return active && t==sequence;}
void stop(std::uint64_t t) {std::scoped_lock l(guard);if(sequence==t)active=false;}
void step(Batch b,int slot);
class Reply final:public RE::BSScript::IStackCallbackFunctor {
    Batch batch;int next;
    RE::BSTSmartPointer<RE::BSScript::Object> object;
public:
    Reply(Batch b,int s):batch(std::move(b)),next(s){}
    void operator()(RE::BSScript::Variable) override {
        if(auto* tasks=SKSE::GetTaskInterface())tasks->AddTask([b=batch,s=next]{step(b,s);});
    }
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>& o) override{object=o;}
};
bool schedule(std::uint64_t ticket) {
    auto* vm=VM::GetSingleton();
    if(vm) {
        auto b=std::make_shared<Cycle>();b->ticket=ticket;
        Link cb{new Reply(b,0)};
        if(vm->DispatchStaticCall("Utility","Wait",RE::MakeFunctionArguments(30.f),cb))return true;
    }
    stop(ticket);return false;
}
void step(Batch b,int slot) {
    if(!current(b->ticket))return;
    auto* q=quest(3426);auto* holder=quest(41485);auto obj=GameplayQuest(q);
    auto* vm=VM::GetSingleton();
    if(!vm || !holder || !allowed(obj)){stop(b->ticket);return;}
    const int gen=generation(obj);
    for(;slot<4;++slot){
        auto* a=ThrallAt(holder,slot);
        if(!eligible(a)){std::scoped_lock l(guard);samples[slot]={};continue;}
        ++b->checked;
        const auto levels=ThrallInitialSkills(nullptr,a);
        bool cached;
        {std::scoped_lock l(guard);const auto& s=samples[slot];
         cached=s.id==a->GetFormID() && gen>=0 && s.generation==gen && s.levels.size()==18 &&
              s.levels==levels;}
        if(cached){++b->skipped;continue;}
        auto handle=vm->GetObjectHandlePolicy()->GetHandleForObject(q->GetFormType(),q);
        Link cb{new Reply(b,slot+1)};
        if(vm->DispatchMethodCall(handle,"PlayerSuccubusQuestScript","SyncThrallSkillGrowth",
                  RE::MakeFunctionArguments(static_cast<RE::Actor*>(a)),cb)){++b->sent;return;}
    }
    auto* diag=AutoField(obj,"EnableEquipmentDiagnostics");
    if(diag && diag->IsBool() && diag->GetBool())
        SKSE::log::info("[PSQ-PERF] thrall50 checked={} unchanged={} dispatched={}",b->checked,b->skipped,b->sent);
    if(!b->checked)stop(b->ticket);
    else schedule(b->ticket);
}
bool Start(RE::StaticFunctionTag*,RE::Actor* target) {
    if(!ready || !target || !eligible(target))return false;
    auto* h=quest(41485);int slot=InspectThralls(nullptr,h,target,2);
    auto q=GameplayQuest(quest(3426));
    if(slot<0 || slot>=4 || !allowed(q))return false;
    std::uint64_t t;
    {std::scoped_lock l(guard);samples[slot]={};
     if(active)return true;
     active=true;t=++sequence;}
    return schedule(t);
}
bool NeedsCopy(RE::StaticFunctionTag*,RE::Actor* a,std::vector<float> old,std::vector<float> values) {
    if(!ready || values.size()!=18 || old!=values)return true;
    // Equality proves that the stored baseline already matches this sample.
    const int slot=InspectThralls(nullptr,quest(41485),a,2);
    auto obj=GameplayQuest(quest(3426));const int gen=generation(obj);
    if(slot>=0 && slot<4 && eligible(a) && gen>=0 && allowed(obj)){
        std::scoped_lock l(guard);samples[slot]={a->GetFormID(),gen,std::move(values),Clock::now()};
    }
    return false;
}
void Rehydrate(){
    // The roster and meshes may still be attaching just after a save is loaded.
    // Sample once on the next interval. With an empty roster step() stops the clock.
    std::uint64_t t;
    {std::scoped_lock l(guard);if(!ready || active)return;active=true;t=++sequence;}
    schedule(t);
}
void QueueRehydrate(){
    std::uint64_t expected;
    {std::scoped_lock l(guard);expected=sequence;}
    SKSE::GetTaskInterface()->AddTask([expected]{
        {std::scoped_lock l(guard);if(expected!=sequence)return;}
        Rehydrate();
    });
}
void Bind(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("Start","PSQThrall50",Start);
    vm->RegisterFunction("NeedsCopy","PSQThrall50",NeedsCopy);
}
}
