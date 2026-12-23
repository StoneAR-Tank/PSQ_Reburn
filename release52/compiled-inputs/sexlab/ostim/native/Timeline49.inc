// Wall-clock time from the accepted player cast. Event observers do not change controls or gear.
namespace timeline49 {
using Clock = std::chrono::steady_clock;
struct Run {
    Clock::time_point start{};
    int owner=-1, epoch=-1, direction{};
    RE::FormID chest{};
    double chestMs=-1, moveMs=-1, unlockMs=-1, acquireMs=-1;
    const char* chestSource="not-observed";
    bool inputKnown{}, movement{}, blocked{};
    double elapsed() const {return std::chrono::duration<double,std::milli>(Clock::now()-start).count();}
    bool matches(int o,int e) const {return direction && o==owner && e==epoch;}
};
Run run;
std::mutex mutex;
const auto origin=Clock::now()-std::chrono::seconds(1);
auto lastReset=origin;
std::array<Run,4> finishing{};
size_t nextFinishing{};
static std::atomic<std::int64_t> lastSignal{};
static std::int64_t micros(){
    return std::chrono::duration_cast<std::chrono::microseconds>(Clock::now()-origin).count();
}
static void signal(){
    lastSignal.store(micros());
    SKSE::log::info("[PSQ-CAST] phase=player-spell");
}
static bool priority(bool queued,bool maintenance){
    const auto signalAt=lastSignal.load();
    return signalAt>0&&psq::coronation::castPriority(micros()-signalAt,queued,maintenance);
}
float CastClock(RE::StaticFunctionTag*) {
    // Called by a tasklet. Only touch the monotonic clock and atomic stamp.
    const auto now=micros(),previous=lastSignal.exchange(now);
    SKSE::log::info("[PSQ-CAST] phase=effect spellToVmMs={:.2f}",
        previous>0&&now>=previous&&now-previous<5000000?(now-previous)/1000.:-1.);
    return std::chrono::duration<float>(Clock::now()-origin).count();
}
void Reset(){std::scoped_lock lock(mutex);lastSignal.store(0);run={};finishing={};nextFinishing=0;lastReset=Clock::now();}
void Align(RE::StaticFunctionTag*,int owner,int epoch,float stamp) {
    if(!std::isfinite(stamp) || stamp<=0)return;
    std::scoped_lock lock(mutex);
    if(!run.matches(owner,epoch) || run.acquireMs>=0)return;
    const auto sinceReset=std::chrono::duration<double>(lastReset-origin).count();
    const auto accepted=std::chrono::duration<double>(run.start-origin).count();
    if(stamp<sinceReset || stamp>accepted)return;
    const auto cast=origin+std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(stamp));
    run.acquireMs=std::chrono::duration<double,std::milli>(run.start-cast).count();
    if(run.chestMs>=0)run.chestMs+=run.acquireMs;
    if(run.moveMs>=0)run.moveMs+=run.acquireMs;
    if(run.unlockMs>=0)run.unlockMs+=run.acquireMs;
    run.start=cast;morph54::align(owner,epoch,cast);
}
void Begin(RE::Actor* player,int owner,int epoch,int direction,RE::TESObjectARMO* original){
    auto* controls=RE::ControlMap::GetSingleton();
    bool worn=original && player->GetWornArmor(RE::BIPED_MODEL::BipedObjectSlot::kBody)==original;
    std::scoped_lock lock(mutex);
    morph54::begin(owner,epoch,direction);
    if(run.direction){finishing[nextFinishing]=run;nextFinishing=(nextFinishing+1)%finishing.size();}
    run={};run.start=Clock::now();run.owner=owner;run.epoch=epoch;run.direction=direction;
    run.inputKnown=controls!=nullptr;
    run.movement=controls && controls->IsMovementControlsEnabled();run.blocked=controls && !run.movement;
    if(original)run.chest=original->GetFormID();
    if(worn){run.chestMs=0;run.chestSource="already-worn";}
}
void Watch(int owner,int epoch,RE::FormID id,bool worn=false){
    std::scoped_lock lock(mutex);
    if(!run.matches(owner,epoch)||run.direction!=1||!id)return;
    if(run.chest!=id){run.chest=id;run.chestMs=-1;run.chestSource="not-observed";}
    if(worn && run.chestMs<0){run.chestMs=run.elapsed();run.chestSource="observed-worn";}
}
void Equipped(RE::FormID id){
    std::scoped_lock lock(mutex);
    if(run.direction && id && id==run.chest && run.chestMs<0){
        run.chestMs=run.elapsed();run.chestSource="equip-event";
    }
}
class Input final:public RE::BSTEventSink<RE::UserEventEnabled>{
    RE::BSEventNotifyControl ProcessEvent(const RE::UserEventEnabled* event,RE::BSTEventSource<RE::UserEventEnabled>*) override{
        if(event){
            constexpr auto movement=RE::UserEvents::USER_EVENT_FLAG::kMovement;
            bool now=event->newUserEventFlag.all(movement),was=event->oldUserEventFlag.all(movement);
            if(now!=was){
                std::scoped_lock lock(mutex);
                if(run.direction){run.inputKnown=true;run.movement=now;run.blocked=true;run.moveMs=now?run.elapsed():-1;}
            }
        }
        return RE::BSEventNotifyControl::kContinue;
    }
};
Input input;
// 1: immediately after PSQ releases its appearance lock. 2: cast teardown returned. 3: aborted cast.
void Mark(RE::StaticFunctionTag*,int owner,int epoch,int stage){
    if(stage==1)appearance22::WakeDeferredTattoo();
    if(stage>=1 && stage<=3)appearance22::PostUnlock501(owner,epoch,stage);
    std::string message;
    int finishedDirection = 0;
    {
        std::scoped_lock lock(mutex);
        Run* selected=&run;
        if(!run.matches(owner,epoch)){
            auto old=std::find_if(finishing.begin(),finishing.end(),[&](const Run& r){return r.matches(owner,epoch);});
            if(old==finishing.end())return;
            selected=&*old;
        }
        auto& r=*selected;
        if(stage==1){if(r.unlockMs<0)r.unlockMs=r.elapsed();return;}
        if(stage!=2 && stage!=3)return;
        finishedDirection=r.direction;
        morph54::end(owner,epoch,stage);
        const char* move=!r.inputKnown?"unavailable":!r.movement?"still-disabled":r.blocked?"re-enabled":"already-enabled";
        double moveMs=r.inputKnown&&r.movement&&!r.blocked?0:r.moveMs;
        message=std::format("[PSQ-PERF] timeline49 direction={} owner={} epoch={} result={} acquireMs={:.1f} chest={:08X} chestMs={:.1f} chestSource={} movement={} movementMs={:.1f} psqUnlockMs={:.1f} totalMs={:.1f}",
            r.direction==1?"enter":"exit",owner,epoch,stage==2?"complete":"aborted",r.acquireMs,r.chest,r.chestMs,r.chestSource,move,moveMs,r.unlockMs,r.elapsed());
        r={};
    }
    SKSE::log::info("{}",message);transformCaller::Report(std::move(message),0);
    if(finishedDirection) externalFormCompat::OnTransformFinished(finishedDirection,owner,epoch,stage==2);
}
}
