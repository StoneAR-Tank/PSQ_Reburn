namespace flow50 {
    void Observed(int owner,int epoch,bool local);
    void FinishSkin06(int owner,int epoch);
    void Reset();
}
namespace morph54 {
static std::atomic<unsigned> outfitRevision50{};
using Clock=std::chrono::steady_clock;
struct Batch {
    int owner=-1, epoch=-1, direction=0, equipped=0, removed=0, attempts=0, submitted=0, ticket=0;
    bool ended=false, closed=false, armed=false, registered=false;
    unsigned localRefreshes=0;
    double lastRefresh=-1;
    bool requesting=false;
    int requestedGeneration=-1, confirmedGeneration=-1;
    int nodes=0, postEvents=0;
    double last=-1;
    Clock::time_point start{};
};
std::mutex lock;
std::deque<Batch> batches;
void log(const Batch& b,const char* state) {
    SKSE::log::info("[PSQ-PERF] morph54 direction={} owner={} epoch={} state={} equipEvents={} unequipEvents={} armorEvents={} nodeEvents={} events={} attempts={} submitted={} ticket={} lastConfirmedMs={:.1f} localRefreshes={} lastRefreshMs={:.1f}",
        b.direction==1?"enter":"exit",b.owner,b.epoch,state,b.equipped,b.removed,b.equipped+b.removed,b.nodes,b.equipped+b.removed+b.nodes,b.attempts,b.submitted,b.ticket,b.last,b.localRefreshes,b.lastRefresh);
}
void begin(int owner,int epoch,int dir) {
    flow50::Reset(); // discard an old post-refresh receipt before the next owner
    std::scoped_lock guard(lock);
    batches.emplace_back();auto& b=batches.back();b.owner=owner;b.epoch=epoch;b.direction=dir;b.start=Clock::now();
    if(batches.size()>8)batches.pop_front();
}
void align(int owner,int epoch,Clock::time_point time){
    std::scoped_lock guard(lock);
    for(auto& b:batches)if(b.owner==owner && b.epoch==epoch)b.start=time;
}
void event(bool equip,RE::FormID form){
    std::scoped_lock guard(lock);
    if(batches.empty())return;
    auto& b=batches.back();
    if(!b.ended)++(equip?b.equipped:b.removed);
    else if(b.armed)++b.postEvents;
    if(!b.closed&&(!b.ended||b.armed))
        SKSE::log::info("[PSQ-GEAR] inventory owner={} epoch={} form={:08X} equipped={} post={} elapsedMs={:.1f}",
            b.owner,b.epoch,form,equip,b.ended,std::chrono::duration<double,std::milli>(Clock::now()-b.start).count());
}
void end(int owner,int epoch,int stage){
    if(stage!=3)flow50::FinishSkin06(owner,epoch);
    std::scoped_lock guard(lock);
    for(auto& b:batches)if(b.owner==owner && b.epoch==epoch){b.ended=true;if(stage==3)b.closed=true;log(b,stage==3?"aborted":"transform-finished");}
}
void Node(RE::StaticFunctionTag*){std::scoped_lock guard(lock);if(!batches.empty()){auto& b=batches.back();if(!b.ended)++b.nodes;else if(b.armed)++b.postEvents;}}
bool NeedsSubscription(RE::StaticFunctionTag*) {
    std::scoped_lock guard(lock);
    return batches.empty() || batches.back().ended || !batches.back().registered;
}
void Registered(RE::StaticFunctionTag*) {
    std::scoped_lock guard(lock);
    if(!batches.empty()&&!batches.back().ended)batches.back().registered=true;
}
void LocalRefresh(RE::StaticFunctionTag*,int owner,int epoch) {
    // No VM callbacks while holding the batch mutex.
    flow50::Observed(owner,epoch,true);
    std::scoped_lock guard(lock);
    for(auto& b:batches)if(b.owner==owner && b.epoch==epoch && !b.closed && (!b.ended||b.armed)){
        ++b.localRefreshes;b.requesting=false;b.ticket=0;
        b.lastRefresh=std::chrono::duration<double,std::milli>(Clock::now()-b.start).count();
        log(b,"local-refresh-returned");
    }
}
void Arm(RE::StaticFunctionTag*,int owner,float epoch){std::scoped_lock guard(lock);for(auto& b:batches)if(b.owner==owner && b.epoch==int(epoch))b.armed=true;}
void Normal(RE::StaticFunctionTag*){std::scoped_lock guard(lock);if(!batches.empty() && batches.back().ended)batches.back().armed=false;}
void Done(RE::StaticFunctionTag*){std::scoped_lock guard(lock);if(!batches.empty()){auto& b=batches.back();if(b.ended && b.armed){log(b,b.lastRefresh>=0?"batch-complete":"batch-ended-without-confirmation");b.armed=false;}}}
void reset(){std::scoped_lock guard(lock);batches.clear();}
// Called only after the saved provider ticket has been checked. A reentrant VM
// stack can arrive before the first RequestEquipmentMorphRefresh has returned.
int SubmissionAction(RE::StaticFunctionTag*,int owner,int epoch){
    std::scoped_lock guard(lock);
    for(auto& b:batches)if(b.owner==owner && b.epoch==epoch && !b.closed && (!b.ended||b.armed)){
        if(b.requesting || b.ticket>0)return 0;
        int events=b.equipped+b.removed+b.nodes+b.postEvents;
        if(events==b.confirmedGeneration)return 2;
        b.requestedGeneration=events;b.requesting=true;
        break;
    }
    return 1;
}
int submitted(RE::StaticFunctionTag*,int owner,int epoch,int ticket){
    std::scoped_lock guard(lock);
    for(auto& b:batches)if(b.owner==owner && b.epoch==epoch && !b.closed && (!b.ended||b.armed||b.requesting)){
        ++b.attempts;b.requesting=false;if(ticket>0){++b.submitted;b.ticket=ticket;} log(b,ticket>0?"submitted":"rejected");
    }
    return ticket;
}
int polled(RE::StaticFunctionTag*,int owner,int epoch,int ticket,int status){
    if(status==1&&ticket>0)flow50::Observed(owner,epoch,false);
    std::scoped_lock guard(lock);
    for(auto& b:batches)if(!b.closed && b.owner==owner && b.epoch==epoch && b.ticket==ticket && ticket>0 && status!=0){
        if(status==1){
            b.last=b.lastRefresh=std::chrono::duration<double,std::milli>(Clock::now()-b.start).count();
            b.confirmedGeneration=b.requestedGeneration;
            outfitRevision50.fetch_add(1,std::memory_order_release);
        }
        log(b,status==1?"provider-confirmed":"provider-failed");b.ticket=0;
    }
    return status;
}
}
