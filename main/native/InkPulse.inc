// All scene access stays on the game thread. Only a shader that already emits
// light on a verified, player-owned PSQ overlay is eligible. No NiOverride writes.
namespace inkPulse {
using Clock=std::chrono::steady_clock;
using Kind=psq::feedback::Kind;
using Light=RE::BSLightingShaderProperty;
psq::feedback::Source sample;
struct Lease {
    std::uint64_t token{};
    RE::BSFixedString node,texture;
    RE::NiPointer<Light> property;
    Clock::time_point begin{};
    Kind kind{};
    float base{},last{};
};
std::optional<Lease> current;
std::uint64_t serial{};
static Light* find(RE::PlayerCharacter* player,const RE::BSFixedString& node,const RE::BSFixedString& texture) {
    if(!player||!player->Is3DLoaded()||node.empty()||texture.empty())return nullptr;
    auto* root=player->Get3D(false);
    auto* part=root?root->GetObjectByName(node):nullptr;
    auto* geo=part?part->AsGeometry():nullptr;
    if(!geo||geo->GetAppCulled())return nullptr;
    auto* p=netimmerse_cast<Light*>(geo->GetGeometryRuntimeData().shaderProperty.get());
    if(!p||!p->emissiveColor||!p->material||p->material->GetType()!=RE::BSShaderMaterial::Type::kLighting)return nullptr;
    auto* tex=p->GetBaseTexture();
    const auto* name=tex?tex->name.c_str():nullptr;
    return name&&*name&&psq::tattoo::sameTexture(name,texture.c_str())?p:nullptr;
}
void stop(){
    if(!current)return;
    auto& a=*current;
    if(auto* p=a.property.get();p && psq::feedback::owns(p->emissiveMult,a.last)){
        auto* tex=p->material?p->GetBaseTexture():nullptr;
        if(tex&&tex->name.c_str()&&psq::tattoo::sameTexture(tex->name.c_str(),a.texture.c_str()))
            p->emissiveMult=a.base;
    }
    current.reset();
}
void clearDaily();
void wakeDaily();
void reset(){stop();clearDaily();sample={};}
void frame(std::uint64_t n);
template<void (*tick)(std::uint64_t),int interval> class Wake {
    std::mutex mutex;
    std::condition_variable_any changed;
    std::uint64_t next{};
    std::jthread worker{[this](std::stop_token cancel){
        std::unique_lock lock(mutex);
        while(!cancel.stop_requested()){
            changed.wait(lock,cancel,[&]{return next!=0;});
            if(cancel.stop_requested())break;
            const auto id=next;
            changed.wait_for(lock,cancel,std::chrono::milliseconds(interval),[&]{return id!=next;});
            if(cancel.stop_requested())break;
            if(id!=next)continue;
            next=0;
            lock.unlock();
            if(auto* tasks=SKSE::GetTaskInterface())tasks->AddTask([id]{tick(id);});
            lock.lock();
        }
    }};
public:
    void schedule(std::uint64_t n){
        {std::scoped_lock lock(mutex);next=n;}
        changed.notify_one();
    }
};
void schedule(std::uint64_t n)noexcept{
    try{static Wake<frame,12> worker;worker.schedule(n);}
    catch(...){stop();}
}
void frame(std::uint64_t n){
    if(!current||current->token!=n)return;
    auto& a=*current;
    const float t=std::chrono::duration<float>(Clock::now()-a.begin).count();
    auto* p=find(RE::PlayerCharacter::GetSingleton(),a.node,a.texture);
    if(!p||p!=a.property.get()||!psq::feedback::owns(p->emissiveMult,a.last)||t>=psq::feedback::duration(a.kind)){
        stop();return;
    }
    a.last=psq::feedback::pulse(a.base,t,a.kind);
    p->emissiveMult=a.last;
    schedule(n);
}
void observe(appearance22::Job& job,const std::string& node,RE::BSFixedString texture,int pattern,int rank,bool enabled){
    auto* player=RE::PlayerCharacter::GetSingleton();
    if(!player||player!=job.actor)return;
    const auto kind=sample.sample({player->GetFormID(),job.epoch,rank,pattern,job.ratio,job.flag("IsHenshined")});
    if(kind==Kind::evolve&&!job.option)psqAudio::accent(0x809);
    if(!enabled||kind==Kind::none||job.option||node.empty())return;
    stop();
    RE::BSFixedString label(node);
    auto* p=find(player,label,texture);
    if(!p||!std::isfinite(p->emissiveMult)||p->emissiveMult<=0.f||p->emissiveMult>=4.f)return;
    current.emplace(Lease{++serial,label,texture,RE::NiPointer<Light>(p),Clock::now(),kind,p->emissiveMult,p->emissiveMult});
    schedule(serial);
}
}
