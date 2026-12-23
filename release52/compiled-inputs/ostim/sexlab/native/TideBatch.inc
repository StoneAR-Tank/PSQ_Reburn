// Independent calls only. The second set of calls (e.g. update after add)
// starts after ALL receipts from the first set, never on the VM worker.
// No game form, job or coroutine is retained in a provider listener.
namespace appearance22 {
struct TideBatch {
    static constexpr unsigned capacity=16;
    struct Results {
        std::array<Value,capacity> values{};
        unsigned pending{},done{},failed{};
        std::mutex lock;
        Callback completion;
        void accept(unsigned i, Value v,bool ok){
            Callback notify;
            {
                std::scoped_lock g(lock);
                const auto bit=1u<<i;
                if(done&bit)return;
                done|=bit;
                if(!ok)failed|=bit;
                values[i]=std::move(v);
                if(!--pending)notify=std::move(completion);
            }
            if(notify)(*notify)(Value{});
        }
    };
    class Sink final:public RE::BSScript::IStackCallbackFunctor {
        std::shared_ptr<Results> results;
        unsigned index;
        ScriptObject bound;
    public:
        Sink(std::shared_ptr<Results> r,unsigned i):results(std::move(r)),index(i){}
        void operator()(Value v)override{results->accept(index,std::move(v),true);}
        void SetObject(const ScriptObject& o)override{bound=o;}
    };
    std::shared_ptr<Results> receipts=std::make_shared<Results>();
    std::vector<Job::Request> calls;
    unsigned add(Job::Request r){
        if(calls.size()>=capacity)throw std::length_error("PSQ tide batch overflow");
        const auto i=unsigned(calls.size());
        calls.emplace_back(std::move(r));
        return i;
    }
    bool empty()const{return calls.empty();}
    bool ok()const{return !receipts->failed;}
    const Value& operator[](unsigned n)const{return receipts->values.at(n);}
    Job::Request issue(Job& j){
        // Prepare all callbacks before the first dispatch. A failed submit
        // occupies its own result and can never strand a sibling callback.
        return {j,[this](Callback& completion){
            const auto count=unsigned(calls.size());
            if(!count)return false;
            std::array<Callback,capacity> callbacks{};
            for(unsigned i=0;i<count;++i)callbacks[i]=Callback(new Sink(receipts,i));
            receipts->pending=count;
            receipts->completion=completion;
            for(unsigned i=0;i<count;++i){
                bool sent=false;
                try{sent=calls[i].submit(callbacks[i]);}catch(const std::exception&){}
                if(!sent)receipts->accept(i,Value{},false);
            }
            calls.clear();
            return true;
        }};
    }
};
}
