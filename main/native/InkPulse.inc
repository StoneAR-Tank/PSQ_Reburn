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

namespace inkPulse::flow {
using Tex=RE::NiPointer<RE::NiTexture>;
using Prop=RE::BSShaderProperty;
using Layer=RE::BSTSmartPointer<RE::BSEffectShaderData>;
constexpr int count=50;
int frameNumber(){
    auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now().time_since_epoch()).count();
    return int(((ms%25000)*18/1000)%count);
}
int slot(std::string_view prefix){
    return prefix=="PSQ_PlayerTattoo"?0:prefix=="PSQ_BuiltinHands"?1:prefix=="PSQ_BuiltinFace"?2:-1;
}
struct Track {
    std::string node,path,stem;
    float alpha{};
    RE::NiPointer<Prop> prop;
    Layer layer;
    const void* material{};
    std::array<Tex,count> cache{};
    std::array<bool,count> tried{};
    bool logged{},warned{};
    void detach(){
        if(prop&&layer&&prop->effectData.get()==layer.get())prop->SetEffectShaderData({});
        layer.reset();prop.reset();material=nullptr;
    }
    void reset(){
        detach();node.clear();path.clear();stem.clear();alpha=0;
        for(auto& t:cache)t.reset();
        tried.fill(false);logged=warned=false;
    }
    Tex fetch(int n){
        if(stem.empty()||n<0||n>=count)return {};
        if(!tried[n]){
            tried[n]=true;
            const auto file=std::format(R"(textures\PSQ\InkV5Flow\{}\{:02}.dds)",stem,n);
            if(external33::HasResource(("Data\\"+file).c_str()))
                RE::BSShaderManager::GetTexture(file.c_str(),true,cache[n],false);
            if(!cache[n]&&!warned){
                SKSE::log::warn("[PSQ-InkFlow] missing {}",file);warned=true;
            }
        }
        return cache[n];
    }
    void step(RE::NiAVObject* root,int n,RE::PlayerCharacter* faceOwner=nullptr){
        auto* a=root?root->GetObjectByName(RE::BSFixedString(node)):nullptr;
        if(!a&&faceOwner)if(auto* face=faceOwner->GetFaceNodeSkinned())
            a=face->GetObjectByName(RE::BSFixedString(node));
        auto* g=a?a->AsGeometry():nullptr;
        auto* p=g?g->GetGeometryRuntimeData().shaderProperty.get():nullptr;
        auto* m=p?p->material:nullptr;
        auto* base=m?p->GetBaseTexture():nullptr;
        if(!g||g->GetAppCulled()||ownership.Contains(g)||!base||!base->name.c_str()||
           !psq::tattoo::sameTexture(path,base->name.c_str())||!p->AcceptsEffectData()){
            detach();return;
        }
        if(prop.get()!=p || material!=m || p->effectData.get()!=layer.get())detach();
        if(!layer&&p->effectData)return;
        auto t=fetch(n);
        if(!t){detach();return;}
        if(!layer){
            prop.reset(p);material=m;layer=RE::make_smart<RE::BSEffectShaderData>();
            layer->ignoreTextureAlpha=false;
            layer->ignoreBaseGeomTexAlpha=false;
            layer->zTestFunc=RE::BSGraphics::DepthStencilDepthMode::kTest;
            layer->textureClampMode=RE::BSGraphics::TextureAddressMode::kClampSClampT;
            layer->fillColor=RE::NiColorA(1.f,.56f,.72f,1.f);
            layer->baseFillScale=1.3f;
            layer->baseRimAlpha=0.f;
            layer->edgeExponent=2.f;
        }
        layer->baseFillAlpha=.64f*alpha;
        if(layer->baseTexture.get()!=t.get()||!p->effectData){
            layer->baseTexture=t;
            p->SetEffectShaderData(layer);
            if(!logged&&p->effectData.get()==layer.get()){
                SKSE::log::info("[PSQ-InkFlow] active {} {}",node,stem);
                logged=true;
            }
        }
    }
};
static std::array<Track,3> tracks;
void clear(){for(auto& v:tracks)v.reset();}
void drop(std::string_view key){
    int i=slot(key);if(i>=0)tracks[i].reset();
}
void bind(std::string_view key,const std::string& node,const char* texture,float opacity){
    int i=slot(key);if(i<0)return;
    auto& v=tracks[i];
    if(!tattooVisibility42::flowOn||!texture||!*texture||!psq::inkChoice::overlay(i,node)||
       !std::isfinite(opacity)||opacity<=0){
        v.reset();return;
    }
    if(v.node!=node||v.path!=texture){
        v.reset();
        bool valid=false;
        for(int r=1;r<=10&&!valid;++r){
            const auto file=i==0?InkFileV5("Rank",r):InkRegionV5(i==1?1:3,r);
            valid=!file.empty()&&psq::tattoo::sameTexture(file,texture);
        }
        if(!valid)return;
        // Resolve once per validated tattoo rather than once per frame.
        v.node=node;v.path=texture;
        v.stem=std::filesystem::path(v.path).stem().string();
    }
    v.alpha=std::clamp(opacity,0.f,1.f);
    wakeDaily();
}
bool tick(RE::PlayerCharacter* player){
    if(!tattooVisibility42::flowOn){clear();return false;}
    bool active=false;
    auto* root=player?player->Get3D(false):nullptr;
    int n=frameNumber();
    for(unsigned i=0;i<tracks.size();++i){
        auto& v=tracks[i];
        if(v.node.empty())continue;
        if(!root){v.reset();continue;}
        active=true;v.step(root,n,i==2?player:nullptr);
    }
    return active;
}
}
