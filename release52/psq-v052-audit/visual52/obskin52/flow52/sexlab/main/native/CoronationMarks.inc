namespace coronation {
// Event source can outlive the loaded 3D. It only ever sees one static sink and
// one atomic mailbox, no borrowed job, NiPointer, actor, or coroutine.
class MarkerSink final : public RE::BSTEventSink<RE::BSAnimationGraphEvent> {
    std::atomic<uint64_t> inbox{};
    std::atomic<unsigned> observed{},payloadHits{},unknownRose{};
    std::atomic<RE::TESObjectREFR*> performer{};
    static constexpr uint64_t prefix(uint64_t n){return n<<16;}
public:
    RE::BSEventNotifyControl ProcessEvent(const RE::BSAnimationGraphEvent* e,RE::BSTEventSource<RE::BSAnimationGraphEvent>*) override {
        constexpr auto next=RE::BSEventNotifyControl::kContinue;
        auto value=inbox.load(std::memory_order_acquire);
        if(!value||!e||!e->holder||e->holder!=performer.load())return next;
        const auto epoch=value>>16;
        std::string_view name=e->tag.c_str()?e->tag.c_str():"";
        ++observed;
        auto normalize=[](std::string_view s){
            while(!s.empty() && (s.front()==' '||s.front()=='\t'))s.remove_prefix(1);
            while(!s.empty() && (s.back()==' '||s.back()=='\t'||s.back()=='\r'||s.back()=='\n'))s.remove_suffix(1);
            return s;
        };
        auto rose=[](std::string_view s){return s.size()>=7&&!_strnicmp(s.data(),"PSQRose",7);};
        name=normalize(name);
        if(!rose(name)){
            const char* payload=e->payload.c_str();
            if(!payload || !rose(normalize(payload)))return next;
            name=normalize(payload);++payloadHits;
        }
        for(unsigned i=0;i<std::size(rc::marks);++i){
            const std::string_view expected=rc::marks[i].name;
            if(name.size()!=expected.size() || _strnicmp(name.data(),expected.data(),name.size()))continue;
            while((value>>16)==epoch && !inbox.compare_exchange_weak(value,value|(uint64_t{1}<<i))){}
            return next;
        }
        ++unknownRose;
        return next;
    }
    bool arm(Player* actor,uint64_t n){
        if(!actor||!n||(prefix(n)>>16)!=n)return false;
        if(auto prev=inbox.load(std::memory_order_acquire)>>16){
            if(prev==n)return performer.load()==actor;
            disarm(prev);
        }
        observed=0;payloadHits=0;unknownRose=0;
        performer.store(actor);
        inbox.store(prefix(n),std::memory_order_release);
        if(actor->AddAnimationGraphEventSink(this))return true;
        performer.store(nullptr);
        inbox.store(0,std::memory_order_release);
        return false;
    }
    unsigned read(uint64_t n){
        auto value=inbox.load(std::memory_order_acquire);
        while((value>>16)==n){
            if(inbox.compare_exchange_weak(value,prefix(n)))return unsigned(value&65535u);
        }
        return 0;
    }
    void disarm(uint64_t n){
        auto value=inbox.load();
        if(!n||(value>>16)!=n)return;
        inbox.store(0,std::memory_order_release);
        SKSE::log::info("[PSQ-ROSE] graphEvents={} rosePayload={} unknownRose={} serial={}",observed.load(),payloadHits.load(),unknownRose.load(),n);
        auto* old=performer.exchange(nullptr);
        auto* p=Player::GetSingleton();
        if(p&&p==old)p->RemoveAnimationGraphEventSink(this);
    }
};
static MarkerSink markerSink;
}
