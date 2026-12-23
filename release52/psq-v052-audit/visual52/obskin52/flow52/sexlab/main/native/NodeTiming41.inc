namespace exit41 {
using NodeClock=std::chrono::steady_clock;
struct NodeRequest{int owner,epoch;NodeClock::time_point started;};
class NodeTiming : public RE::BSTEventSink<SKSE::NiNodeUpdateEvent> {
public:
    void arm(int owner,int epoch){
        std::scoped_lock g(mutex);pending=NodeRequest{owner,epoch,NodeClock::now()};
    }
    void reset(){std::scoped_lock g(mutex);pending.reset();}
    RE::BSEventNotifyControl ProcessEvent(const SKSE::NiNodeUpdateEvent* e,
        RE::BSTEventSource<SKSE::NiNodeUpdateEvent>*) override {
        if(e && e->reference && e->reference==RE::PlayerCharacter::GetSingleton()){
            appearance22::ReconcileTransformTattoo();
            std::optional<NodeRequest> sample;
            {std::scoped_lock g(mutex);sample=std::exchange(pending,std::nullopt);}
            if(sample){
                auto ms=std::chrono::duration<double,std::milli>(NodeClock::now()-sample->started).count();
                // Other plugins can request rebuilds too. This is an observed actor event.
                if(ms<=5000.)SKSE::log::info("[PSQ-PERF] exit.modelEvent41 owner={} epoch={} nextPlayerNodeEventMs={:.3f}",
                    sample->owner,sample->epoch,ms);
            }
        }
        return RE::BSEventNotifyControl::kContinue;
    }
private:
    std::mutex mutex;
    std::optional<NodeRequest> pending;
};
NodeTiming nodeTiming;
}
