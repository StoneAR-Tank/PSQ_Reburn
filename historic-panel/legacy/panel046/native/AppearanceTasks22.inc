namespace appearance22 {
using Value = RE::BSScript::Variable;
using String = RE::BSFixedString;
using Forms = std::vector<RE::TESForm*>;
using VM = RE::BSScript::Internal::VirtualMachine;
using Callback = RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor>;
enum Operation { paint, snapshot, beginVisual, finishVisual, interruptVisual, entryStats, exitRestore, bodyRequest, bodyJoin, transformSatiety, stages31, publish31, retry31, menuRetry31, equipPhase32, strip32, progress32, energyClock32, entryChoice32, captureHair32, bodyDispatch33, menuOutfit40, lookRecovery40, slotProbe41, eyeRetry41, scalePass41, slotCleanup43, menuBreastScale04, menuBodyScale04 };

// Nested tasks transfer directly to their caller. Only a real provider or
// game-time wait suspends the job. All resumes which touch game data run on
// the game thread. A callback owns a ticket and never owns a game pointer.
struct Task {
    struct promise_type;
    using Handle = std::coroutine_handle<promise_type>;
    struct promise_type {
        int result{-1};
        std::exception_ptr error;
        std::coroutine_handle<> caller{std::noop_coroutine()};
        Task get_return_object(){ return Task{Handle::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        struct Finish : std::suspend_always {
            std::coroutine_handle<> await_suspend(Handle h) noexcept {return h.promise().caller;}
        };
        Finish final_suspend() noexcept { return {}; }
        void return_value(int value) noexcept {result=value;}
        void unhandled_exception() noexcept {error=std::current_exception();}
    };
    Handle frame;
    explicit Task(Handle h):frame(h){}
    Task(Task&& other) noexcept:frame(std::exchange(other.frame,{})){}
    ~Task(){if(frame)frame.destroy();}
    bool await_ready() const noexcept {return false;}
    std::coroutine_handle<> await_suspend(std::coroutine_handle<> caller) noexcept {
        frame.promise().caller=caller;return frame;
    }
    int await_resume() const {
        if(frame.promise().error)std::rethrow_exception(frame.promise().error);
        return frame.promise().result;
    }
};
struct Job;
using ReceiptTime31=std::chrono::steady_clock::time_point;
void Deliver(int id, unsigned serial, Value value, ReceiptTime31 received=std::chrono::steady_clock::now());
// SKSE may drain tasks enqueued by the task it is currently running. A
// poll must yield real time so the game and Papyrus can produce the reply.
class PollTimer {
    using Clock = std::chrono::steady_clock;
    struct Wake { Clock::time_point due; int id; unsigned serial; };
    std::mutex mutex;
    std::condition_variable_any changed;
    std::deque<Wake> pending;
    std::jthread worker{[this](std::stop_token stop) {
        std::unique_lock lock(mutex);
        while (!stop.stop_requested()) {
            changed.wait(lock,stop,[this]{return !pending.empty();});
            if (stop.stop_requested()) return;
            auto wake=pending.front();
            changed.wait_until(lock,stop,wake.due,[]{return false;});
            if (stop.stop_requested()) return;
            pending.pop_front();
            lock.unlock();
            SKSE::GetTaskInterface()->AddTask([wake]{Deliver(wake.id,wake.serial,Value{});});
            lock.lock();
        }
    }};
public:
    void schedule(int id,unsigned serial) {
        {
            std::scoped_lock lock(mutex);
            pending.push_back({Clock::now()+std::chrono::milliseconds(16),id,serial});
        }
        changed.notify_one();
    }
};
class Reply final : public RE::BSScript::IStackCallbackFunctor {
public:
    Reply(int id,unsigned serial):id_(id),serial_(serial){}
    void operator()(Value v) override {
        SKSE::GetTaskInterface()->AddTask([id=id_,s=serial_,v=std::move(v),received=std::chrono::steady_clock::now()]() mutable {Deliver(id,s,std::move(v),received);});
    }
    void SetObject(const ScriptObject& obj) override {object_=obj;}
private:
    int id_; unsigned serial_;
    ScriptObject object_;
};
struct Job {
    int id{},owner{},epoch{},action{};
    bool busy{},option{},originalsRecorded{},diagnostics{},backgroundPaint{};
    std::chrono::steady_clock::time_point created=std::chrono::steady_clock::now();
    float ratio{};
    String preset; bool waitForBody{}; int observedRequest{};
    RE::Actor* actor{};
    RE::TESQuest* quest{};
    RE::TESRace* race{};
    ScriptObject q,fx;
    std::optional<Task> task;
    std::coroutine_handle<> suspended{};
    unsigned serial{};
    std::atomic<int> status{2};
    std::atomic<unsigned> polls{0};
    Value reply;
    ReceiptTime31 arrival31{};
    Forms packet;
    int family{};
    int menuPart{-1}, menuChoice{};
    std::vector<Callback> observers;
    void wakeObserver() {
        if (status != 2) {
            auto waiting = std::move(observers);
            for (auto& cb : waiting) (*cb)(Value{});
        }
    }

    Value& field(const char* name) const {
        auto* v=AutoField(q,name);
        if(!v)v=q->GetVariable(name);
        if(!v)throw std::runtime_error(name);
        return *v;
    }
    bool flag(const char* k) const {return field(k).GetBool();}
    int integer(const char* k) const {return field(k).GetSInt();}
    template<class T> T* prop(const char* k) const {return field(k).Unpack<T*>();}
    RE::TESObjectREFR* ref() const {return actor;}
    RE::TESForm* form() const {return actor;}
    bool current() const {return GuardTransformWrite(actor,quest,race,owner,epoch,busy)==1;}

    struct DispatchRejected : std::runtime_error {
        DispatchRejected() : std::runtime_error("provider dispatch") {}
    };
    struct Request {
        Job& j;
        std::function<bool(Callback&)> submit;
        bool await_ready() const noexcept {return false;}
        bool await_suspend(std::coroutine_handle<> h){
            j.suspended=h;
            Callback cb{new Reply(j.id,++j.serial)};
            if(!submit(cb))throw DispatchRejected{};
            return true;
        }
        Value await_resume() const {return std::move(j.reply);}
    };
    Request nextUpdate(){
        return {*this,[id=id,s=serial+1](Callback&){
            static PollTimer timer;
            timer.schedule(id,s);
            return true;
        }};
    }
    template<class... A> Request global(const char* cls,const char* fn,A... a){
        return {*this,[=,args=std::make_tuple(std::move(a)...)](Callback& cb) mutable {
            return std::apply([&](auto&... x){return VM::GetSingleton()->DispatchStaticCall(cls,fn,RE::MakeFunctionArguments(std::move(x)...),cb);},args);
        }};
    }
    template<class... A> Request method(ScriptObject obj,const char* fn,A... a){
        return {*this,[obj,fn,args=std::make_tuple(std::move(a)...)](Callback& cb) mutable {
            return std::apply([&](auto&... x){return VM::GetSingleton()->DispatchMethodCall(obj,fn,RE::MakeFunctionArguments(std::move(x)...),cb);},args);
        }};
    }
    template<class... A> Request engine(RE::TESForm* f,const char* cls,const char* fn,A... a){
        return {*this,[f,cls,fn,args=std::make_tuple(std::move(a)...)](Callback& cb) mutable {
            auto* vm=VM::GetSingleton();
            auto h=vm->GetObjectHandlePolicy()->GetHandleForObject(f->GetFormType(),f);
            return std::apply([&](auto&... x){return vm->DispatchMethodCall(h,cls,fn,RE::MakeFunctionArguments(std::move(x)...),cb);},args);
        }};
    }
};
std::mutex jobsLock;
std::unordered_map<int,std::shared_ptr<Job>> jobs;
int sequence=1;
psq::tattoo::PaintRequests tattooRequests;
bool satietyPumpQueued{};
std::uint64_t satietyPaintGeneration{};
void KickSatietyPaint();
void QueueSatietyPaint(RE::StaticFunctionTag*,RE::TESQuest*);
void WakeDeferredTattoo();
unsigned long long TattooEventStamp(){
    std::scoped_lock guard(jobsLock);
    return tattooRequests.modelEvent;
}
void DeferAfterTattooDraw(RE::FormID quest,unsigned long long started){
    std::scoped_lock guard(jobsLock);
    tattooRequests.deferAfterDraw(quest,started);
}
void DeferTattooPaint(RE::FormID quest) {
    std::scoped_lock guard(jobsLock);
    tattooRequests.defer(quest);
}
void Reset(){
    std::scoped_lock lock(jobsLock);
    jobs.clear();
    tattooRequests={};
    satietyPumpQueued=false;
    ++satietyPaintGeneration;
}
std::shared_ptr<Job> Find(int id){
    std::scoped_lock lock(jobsLock);auto it=jobs.find(id);return it==jobs.end()?nullptr:it->second;
}
Task ExitRestore(Job&); Task BodyRequest(Job&); Task JoinRequest(Job&); Task Paint(Job&); Task Snapshot(Job&); Task Visual(Job&); Task EntryStats(Job&);
Task RefreshTransformSatiety(Job&);
Task Child32(Job&, Operation action, bool option, float ratio=0.f,int request=0);
Task Stages31(Job&); Task Publish31(Job&); Task Retry31(Job&); Task MenuRetry31(Job&); Task EquipPhase32(Job&); Task Strip32(Job&); Task Progress32(Job&,const char*); Task EnergyClock32(Job&); Task EntryChoice32(Job&); Task CaptureHair32(Job&); Task BodyDispatch33(Job&); Task MenuOutfit40(Job&); Task LookRecovery40(Job&); Task SlotProbe41(Job&); Task SlotCleanup43(Job&); Task EyeRetry41(Job&); Task ScalePass41(Job&); Task MenuBreastScale04(Job&); Task MenuBodyScale04(Job&);

void ReportTaskResult(const Job& j,int result){
    if(j.diagnostics && j.action>=exitRestore && result!=2){
        auto elapsed=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-j.created).count();
        transformCaller::Report(std::format("[PSQ-PERF] appearance.task25 owner={} epoch={} action={} result={} elapsedMs={:.1f}",j.owner,j.epoch,j.action,result,elapsed));
    }
}
void FinishDrive(const std::shared_ptr<Job>& j) {
    ReportTaskResult(*j,j->status);
    j->wakeObserver();
    if(j->action!=paint || j->status==2)return;
    if(j->backgroundPaint){
        std::scoped_lock lock(jobsLock);
        jobs.erase(j->id);
    }
    KickSatietyPaint();
}
void Drive(const std::shared_ptr<Job>& j) {
    if(!j || j->status!=2)return;
    if(!j->current()){
        const bool changedPaintRace=j->action==paint && j->actor->GetRace()!=j->race &&
            GuardTransformWrite(j->actor,j->quest,nullptr,j->owner,j->epoch,j->busy)==1;
        j->task.reset();j->status=-1;
        if(changedPaintRace)QueueSatietyPaint(nullptr,j->quest);
        FinishDrive(j);return;
    }
    try {
        if(!j->task) {
            if(j->action==slotCleanup43) j->task.emplace(SlotCleanup43(*j));
            else if(j->action==scalePass41) j->task.emplace(ScalePass41(*j));
            else if(j->action==menuBreastScale04) j->task.emplace(MenuBreastScale04(*j));
            else if(j->action==menuBodyScale04) j->task.emplace(MenuBodyScale04(*j));
            else if(j->action==slotProbe41) j->task.emplace(SlotProbe41(*j));
            else if(j->action==eyeRetry41) j->task.emplace(EyeRetry41(*j));
            else if(j->action==lookRecovery40) j->task.emplace(LookRecovery40(*j));
            else if(j->action==menuOutfit40) j->task.emplace(MenuOutfit40(*j));
            else if(j->action==stages31) j->task.emplace(Stages31(*j));
            else if(j->action==bodyDispatch33) j->task.emplace(BodyDispatch33(*j));
            else if(j->action==entryChoice32) j->task.emplace(EntryChoice32(*j));
            else if(j->action==captureHair32) j->task.emplace(CaptureHair32(*j));
            else if(j->action==strip32) j->task.emplace(Strip32(*j));
            else if(j->action==progress32) j->task.emplace(Progress32(*j,j->preset.c_str()));
            else if(j->action==energyClock32) j->task.emplace(EnergyClock32(*j));
            else if(j->action==equipPhase32) j->task.emplace(EquipPhase32(*j));
            else if(j->action==publish31) j->task.emplace(Publish31(*j));
            else if(j->action==retry31) j->task.emplace(Retry31(*j));
            else if(j->action==menuRetry31) j->task.emplace(MenuRetry31(*j));
            else if(j->action==transformSatiety) j->task.emplace(RefreshTransformSatiety(*j));
            else if(j->action==bodyJoin) j->task.emplace(JoinRequest(*j));
            else if(j->action==exitRestore) j->task.emplace(ExitRestore(*j));
            else if(j->action==bodyRequest) j->task.emplace(BodyRequest(*j));
            else if(j->action==entryStats) j->task.emplace(EntryStats(*j));
            else j->task.emplace(j->action==paint?Paint(*j):j->action==snapshot?Snapshot(*j):Visual(*j));
            j->suspended=j->task->frame;
        }
        j->suspended.resume();
        if(j->task->frame.done())j->status=j->task->await_resume();
    }catch(const std::exception& e){
        transformCaller::Report(std::format("[PSQ-RECOVERY] appearance task failed; owner={}; action={}; reason={}",j->owner,j->action,e.what()));
        j->status=j->originalsRecorded && j->current()?3:-1;
    }
    FinishDrive(j);
}
void Deliver(int id,unsigned serial,Value value,ReceiptTime31 received){
    auto j=Find(id);
    if(!j || j->serial!=serial || j->status!=2)return;
    j->arrival31=received;
    j->reply=std::move(value);j->polls=0;Drive(j);
}
int StartJob(RE::StaticFunctionTag*,RE::Actor* actor,RE::TESQuest* quest,RE::ActiveEffect* effect,
          int owner,int epoch,bool busy,int action,bool option,float ratio,String preset={},bool waitForBody=false,int observedRequest=0, ScriptObject heldEffect={}, Forms packet={}, int family=0,bool onGameThread=false,int menuPart=-1,int menuChoice=0,bool backgroundPaint=false){
    if(!actor || actor!=RE::PlayerCharacter::GetSingleton() || !quest || action<paint || action>menuBodyScale04 ||
        ((action==entryStats || action==transformSatiety || action==menuBreastScale04 || action==menuBodyScale04) && !busy))return -1;
    auto job=std::make_shared<Job>();
    job->menuPart=menuPart; job->menuChoice=menuChoice; job->backgroundPaint=backgroundPaint;
    job->packet=std::move(packet);job->family=family;
    job->actor=actor;job->quest=quest;job->owner=owner;job->epoch=epoch;job->busy=busy;
    job->race=actor->GetRace();job->action=action;job->option=option;job->ratio=ratio;job->preset=preset;job->waitForBody=waitForBody;job->observedRequest=observedRequest;
    if(GuardTransformWrite(actor,quest,job->race,owner,epoch,busy,&job->q)!=1)return -1;
    // Paint resolves the actor's current race and sex, and validates the live
    // model during the pass. An old quest race must not strand its receipts.
    if(action!=paint){
        auto* expected=job->q->GetVariable("PlayerAppearanceRace");
        if(!expected)return -1;
        auto* race=expected->Unpack<RE::TESRace*>();
        if(action!=menuRetry31 && race && race!=job->race)return -1;
    }
    if(auto* diag=AutoField(job->q,"EnableEquipmentDiagnostics");diag && diag->IsBool())job->diagnostics=diag->GetBool();
    if ((action==transformSatiety || action==scalePass41 || action==slotProbe41 || action==slotCleanup43) && heldEffect) job->fx=heldEffect;
    if((action>=beginVisual && action<=interruptVisual) || action==stages31 || action==progress32){
        job->fx=heldEffect ? heldEffect : transformCaller::Resolve(effect,quest,owner);
        if(!job->fx)return -1;
    }
    {
        std::scoped_lock lock(jobsLock);
        // An old caller can disappear during recovery without polling its
        // terminal receipt. A newer owner cannot consume that receipt.
        std::erase_if(jobs,[&](const auto& row){
            const auto& prior=*row.second;
            return prior.quest==quest && (prior.owner!=owner || prior.epoch!=epoch) &&
                (prior.status!=2 || prior.action==entryStats || prior.backgroundPaint);
        });
        // A second paint must see the first paint's actual ownership receipts.
        std::shared_ptr<Job> sharedRefresh;
        for (const auto& [id, existing] : jobs) {
            if (existing->status != 2 || existing->action != action || existing->quest != quest ||
                existing->owner != owner || existing->epoch != epoch ||
                (action == eyeRetry41 && (existing->observedRequest!=observedRequest || existing->family!=family || existing->menuPart!=menuPart)) ||
                ((action == bodyJoin || action == menuRetry31) && existing->observedRequest != observedRequest) ||
                (action == lookRecovery40 && existing->observedRequest != observedRequest &&
                    (observedRequest < 2 || existing->observedRequest < 2))) continue;
            if (action != transformSatiety) return -2;
            sharedRefresh = existing;
            break;
        }
        do{sequence=sequence==INT_MAX?2:sequence+1;}while(jobs.contains(sequence));
        // Each stack consumes its own receipt. The shared job still receives
        // callbacks under its original id until it has a terminal outcome.
        if (sharedRefresh) {
            jobs.emplace(sequence, std::move(sharedRefresh));
            return sequence;
        }
        job->id=sequence;jobs.emplace(job->id,job);
    }
    // Only a parent already inside Drive may execute the first slice inline.
    if (onGameThread) Drive(job);
    else SKSE::GetTaskInterface()->AddTask([id=job->id]{Drive(Find(id));});
    return job->id;
}
int Start(RE::StaticFunctionTag* tag,RE::Actor* a,RE::TESQuest* q,RE::ActiveEffect* fx,int owner,int epoch,bool busy,int action,bool option,float ratio){
    if(action==bodyRequest || action==bodyJoin || action==stages31 || action==publish31 || action==menuRetry31 || action>=equipPhase32)return -1;
    if (action==retry31) {
        if (!busy || !a || a!=RE::PlayerCharacter::GetSingleton() || a->IsDead() || !a->Is3DLoaded()) return -1;
        if (!q) return -1;
        auto script=GameplayQuest(q);
        for (const char* key : {"IsHenshined","IsHenshinchu","AppearanceRecoveryPending","UninstallPrepared","UninstallCleanupBusy"}) {
            auto* value=script ? AutoField(script,key) : nullptr;
            if (!value || !value->IsBool() || value->GetBool()) return -1;
        }
    }
    return StartJob(tag,a,q,fx,owner,epoch,busy,action,option,ratio);
}
int StartBody(RE::StaticFunctionTag* tag,RE::Actor* a,RE::TESQuest* q,int owner,int epoch,bool busy,bool apply,String preset,bool wait){
    return StartJob(tag,a,q,nullptr,owner,epoch,busy,bodyRequest,apply,0.0f,apply?preset:String{},wait);
}
int JoinBody(RE::StaticFunctionTag* tag,RE::Actor* actor,RE::TESQuest* q,int owner,int epoch,bool busy,int request){
    if(request<=0)return -1;
    return StartJob(tag,actor,q,nullptr,owner,epoch,busy,bodyJoin,false,0.0f,{},true,request);
}
// Worker threads only inspect the receipt. Terminal consumption, timeout and frame
// destruction stay on the game thread, including when an old caller resumes.
bool Peek(RE::StaticFunctionTag*,int id,RE::TESQuest* q,int owner,int epoch){
    std::scoped_lock guard(jobsLock);
    auto it=jobs.find(id);
    if(it==jobs.end())return false;
    auto& j=*it->second;
    return j.quest==q && j.owner==owner && j.epoch==epoch && j.status==2 && ++j.polls<3600;
}
// A transform cursor only needs a hint to schedule its next ordinary poll.
// Read scalars under the registry lock. Poll alone handles deadlines, ownership
// of the quest and terminal consumption on the synchronized game path.
bool PendingForPump(int id,int owner,int epoch){
    std::scoped_lock guard(jobsLock);
    auto it=jobs.find(id);
    return it!=jobs.end() && it->second->owner==owner && it->second->epoch==epoch &&
        it->second->status.load()==2;
}
int Poll(RE::StaticFunctionTag*,int id,RE::TESQuest* quest,int owner,int epoch){
    std::unique_lock lock(jobsLock);
    std::shared_ptr<Job> cancelled;
    auto it=jobs.find(id);
    if(it==jobs.end() || it->second->quest!=quest || it->second->owner!=owner || it->second->epoch!=epoch)return -1;
    int result=it->second->status;
    if(result==2 && ++it->second->polls>=3600){
        if(RE::UI::GetSingleton()->GameIsPaused())it->second->polls=0;
        else{
            result=it->second->originalsRecorded && it->second->current()?3:-1;
            it->second->status=result;
            cancelled=it->second;
            ReportTaskResult(*it->second,result);
        }
    }
    const bool finishedPaint=result!=2 && it->second->action==paint;
    if(result!=2)jobs.erase(it);
    lock.unlock();
    if (cancelled) cancelled->wakeObserver();
    if (finishedPaint) KickSatietyPaint();
    return result;
}
}

