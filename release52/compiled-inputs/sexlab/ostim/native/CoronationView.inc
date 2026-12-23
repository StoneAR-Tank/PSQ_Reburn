// Only the game thread owns any NiPointer or sound handle here. Never change a base form.
namespace coronation {
namespace rc=psq::coronation;
using Job=appearance22::Job;
using Task=appearance22::Task;
using Clock=std::chrono::steady_clock;
using AV=RE::NiAVObject;
using Node=RE::NiNode;
using Geo=RE::BSGeometry;
using Property=RE::BSShaderProperty;
using Form=RE::FormID;
using Player=RE::PlayerCharacter;
template<class T> using Ref=RE::NiPointer<T>;
using Glow=RE::BSTSmartPointer<RE::BSEffectShaderData>;
using Name=RE::BSFixedString;
inline constexpr auto esp="PSQ PlayerSuccubusQuest.esm";
inline constexpr auto filename="PSQ\\FX\\Coronation\\Rosette.nif";
inline constexpr auto porcelain="textures\\PSQ\\Coronation\\Porcelain.dds";
static constexpr auto trace="[PSQ-ROSE]";
static bool installed{},gentle{},silent{};
static bool dynamicCover{};
static std::array<RE::BGSSoundDescriptorForm*,std::size(rc::cues)> sounds{};
static Ref<RE::NiTexture> white,transfer;
static Ref<Node> reference;
static bool ready{},returnReady{},privateTree{};
#include "atelier/MeshRead.inc"
static double ms(Clock::time_point t){return std::chrono::duration<double,std::milli>(Clock::now()-t).count();}
static bool field(const ScriptObject& o,const char* name){
    auto* f=o?AutoField(o,name):nullptr;return f&&f->IsBool()&&f->GetBool();
}
static void scan(){
    installed=external33::HasResource("Data/SKSE/Plugins/PSQ/RoseCoronation.enabled");
    if(!installed)return;
    // Presence is enough for conservative treatment of custom slots. Read
    // once at DataLoaded. No extra DLL import, ini access, calls or hooks.
    dynamicCover=REX::W32::GetModuleHandleA("DynamicClippingFix.dll")!=nullptr;
    gentle=external33::HasResource("Data/SKSE/Plugins/PSQ/RoseCoronation.LowFlash");
    silent=external33::HasResource("Data/SKSE/Plugins/PSQ/RoseCoronation.Mute");
    auto* data=RE::TESDataHandler::GetSingleton();
    unsigned found=0;
    if(!silent && data && (data->LookupLoadedModByName(esp)||data->LookupLoadedLightModByName(esp))){
        for(size_t i=0;i<sounds.size();i++){
            const auto base=std::string("Data/sound/fx/psq/coronation/Rose")+rc::cues[i].name;
            if(!external33::HasResource((base+".wav").c_str())&&!external33::HasResource((base+".xwm").c_str()))continue;
            sounds[i]=data->LookupForm<RE::BGSSoundDescriptorForm>(0xF020u + (rc::cues[i].form - 0x800u),esp);
            if(sounds[i])++found;
        }
    }
    SKSE::log::info("{} installed lowFlash={} mute={} cues={}/18",trace,gentle,silent,found);
}
// Prime only PSQ's own cold-start resources once, during the existing
// DataLoaded task. A short file is valid. Neither an audio handle nor a
// foreign animation graph is created here, and no cast waits on a loader.
static unsigned readAhead(const char* relative,unsigned blocks) noexcept {
    try{
        RE::BSResourceNiBinaryStream stream(relative);
        if(!stream.good())return 0;
        std::array<char,8192> data;
        unsigned done=0;
        while(done<blocks&&stream.read(data.data(),std::uint32_t(data.size())))++done;
        return done;
    }catch(...){return 0;}
}
// Keep one exclusive, detached performance tree. Only the original fallback is cloned.
static void warm() try {
    if(!installed||ready)return;
    if(!external33::HasResource("Data/meshes/PSQ/FX/Coronation/Rosette.nif")||
       !external33::HasResource("Data/textures/PSQ/Coronation/Vellum.dds")||
       !external33::HasResource("Data/textures/PSQ/Coronation/Porcelain.dds")||
       !external33::HasResource("Data/meshes/actors/character/animations/psqhenshinanim/psqhenshinchu.hkx")){
        SKSE::log::warn("{} incomplete package, using short entry",trace);return;
    }
    auto start=Clock::now();
    RE::BSShaderManager::GetTexture(porcelain,true,white,false);
    if(external33::HasResource("Data/textures/PSQ/Coronation/Afterglow.dds"))
        RE::BSShaderManager::GetTexture("textures\\PSQ\\Coronation\\Afterglow.dds",true,transfer,false);
    SKSE::log::info("{} director=Atelier-52.4 projection={} duration=6200 return=2500 wardrobe=live-worn",trace,bool(transfer));
    // A single referenced, unparented graph is reserved for the player's cast.
    // No magic effect, NPC armor or other PSQ version requests this path.
    privateTree=white&&external33::HasResource("Data/meshes/PSQ/FX/Coronation/Atelier52.nif")&&
        RE::BSModelDB::Demand("PSQ\\FX\\Coronation\\Atelier52.nif",reference,{})==RE::BSResource::ErrorCode::kNone&&
        reference&&reference->GetObjectByName(Name("PSQ_AtelierStage"));
    if(privateTree)SKSE::log::info("{} private drawing graph=Atelier52",trace);
    if(!white||(!privateTree&&RE::BSModelDB::Demand(filename,reference,{})!=RE::BSResource::ErrorCode::kNone)||!reference){
        SKSE::log::warn("{} missing white texture or NIF, using short entry",trace);return;
    }
    ready=true;
    returnReady=external33::HasResource("Data/meshes/actors/character/animations/psqhenshinanim/psqdishenshinchu.hkx");
    if(!returnReady)SKSE::log::warn("{} missing return clip, using regular restoration",trace);
    const auto begin=Clock::now();
    const auto entry=readAhead("meshes\\actors\\character\\animations\\PSQHenshinAnim\\PSQHenshinchu.hkx",16);
    const auto back=returnReady?readAhead("meshes\\actors\\character\\animations\\PSQHenshinAnim\\PSQDisHenshinchu.hkx",8):0;
    unsigned audio=0;
    if(sounds[0])audio+=readAhead("sound\\fx\\psq\\coronation\\RoseOath.wav",8);
    if(sounds[1])audio+=readAhead("sound\\fx\\psq\\coronation\\RoseVeil.wav",8);
    SKSE::log::info("{} readAhead blocks8K entry={} return={} intro={} ms={:.2f}",trace,entry,back,audio,ms(begin));
    SKSE::log::info("{} template ready in {:.3f}ms",trace,ms(start));
}catch(const std::exception& problem){
    ready=returnReady=false;
    SKSE::log::warn("{} optional warmup declined: {}",trace,problem.what());
}
struct Audio {
    std::array<RE::BSSoundHandle,std::size(rc::cues)> handles;
    std::array<bool,std::size(rc::cues)> started{},pausedByUs{};
    void play(Player* actor,unsigned index,const rc::Cue& cue,unsigned groups){
        if(!actor||index>=sounds.size()||!sounds[index]||started[index])return;
        auto* root=actor->Get3D(false);
        if(!root||!std::isfinite(root->world.translate.Length()))return;
        // Keep the ESP's native mono spatial attenuation and room reverb.
        // Bind to skeleton sockets, never a transient SMP/equipment clone.
        constexpr std::array bones{"NPC Head [Head]","NPC Spine1 [Spn1]","NPC Spine2 [Spn2]",
            "NPC R Hand [RHnd]","NPC Pelvis [Pelv]","NPC R Foot [Rft ]"};
        auto group=static_cast<unsigned>(std::countr_zero(cue.required));
        if(cue.form==0x809)group=rc::boots;
        auto* anchor=group<bones.size()?root->GetObjectByName(Name(bones[group])):nullptr;
        const auto span=anchor?(anchor->world.translate-root->world.translate).Length():-1.f;
        if(!(span>=0.f&&span<=420.f))anchor=root;
        auto* engine=RE::BSAudioManager::GetSingleton();
        auto& h=handles[index];
        if(!engine||!engine->GetSoundHandle(h,sounds[index]))return;
        h.SetPosition(anchor->world.translate);
        h.SetObjectToFollow(anchor);
        // Keep overlap headroom for staggered starts at low frame rates.
        h.SetVolume(cue.gain*((!(groups&rc::nth(rc::wing))&&cue.form==0x80c)?1.f:.80f));
        started[index]=h.Play();
    }
    void pause(bool value){
        for(size_t i=0;i<handles.size();i++)if(started[i]&&handles[i].IsValid()){
            if(value){
                if(!pausedByUs[i])pausedByUs[i]=handles[i].IsPlaying()&&handles[i].Pause();
            }
            else if(pausedByUs[i]){
                if(!handles[i].IsPlaying())handles[i].Play();
                pausedByUs[i]=false;
            }
        }
    }
    void detach(){
        for(size_t i=0;i<handles.size();i++)if(started[i]&&handles[i].IsValid()){
            if(!handles[i].FadeOutAndRelease(48))handles[i].Stop();
            started[i]=pausedByUs[i]=false;
        }
    }
};
static void move(AV* shape,const rc::Draw& x){
    auto& m=shape->local;
    m.translate={x.offset.x,x.offset.y,x.offset.z};m.scale=x.s;
    auto& r=m.rotate.entry;
    r[0][0]=x.x.x;r[0][1]=x.y.x;r[0][2]=x.z.x;
    r[1][0]=x.x.y;r[1][1]=x.y.y;r[1][2]=x.z.y;
    r[2][0]=x.x.z;r[2][1]=x.y.z;r[2][2]=x.z.z;
}
#include "atelier/Canvas.inc"
static bool sensitive(Geo*,Property*);
#include "Aura51.inc"
struct Rosette : rc::adapter::Fit {
    Aura51 aura;
    Canvas52 canvas;
    Ref<Node> art;
    rc::adapter::Contacts contacts;
    struct Layer {Ref<Geo> g;const void* shader{};const void* material{};};
    std::array<Layer,rc::count> layers{};

#if defined(PSQ_B04_GAME)
    std::array<psq::bone04::Route,12> routes{};
#endif
    std::array<Name,12> bones{"NPC Head [Head]","NPC Spine1 [Spn1]","NPC Spine2 [Spn2]","NPC L Hand [LHnd]","NPC R Hand [RHnd]",
        "NPC Pelvis [Pelv]","NPC L Foot [Lft ]","NPC R Foot [Rft ]","NPC L Calf [LClf]","NPC R Calf [RClf]",
        "NPC L UpperArm [LUar]","NPC R UpperArm [RUar]"};
    bool prepare(){
        if(!reference)return false;
        if(privateTree){
            if(reference->parent)return false;
            art=reference;
        }else{
            Ref<RE::NiObject> clone(reference->Clone());
            if(!clone||clone.get()==reference.get()||!clone->AsNode())return false;
            art.reset(clone->AsNode());
        }
        art->SetAppCulled(true);
        unsigned shared=0,missing=0,seal=0;
        for(unsigned i=0;i<rc::count;i++){
            Name name(rc::nodeNames[i]);auto* src=reference->GetObjectByName(name);auto* n=art->GetObjectByName(name);
            // A shared object cannot be animated in a private performance.
            // A missing petal, ray or dust layer need not disable all others.
            if(!privateTree&&src&&src==n)return false;
            if(!n){++missing;continue;}
            if(!src||!src->AsGeometry()||!n->AsGeometry())return false;
            auto* property=n->AsGeometry()->GetGeometryRuntimeData().shaderProperty.get();
            auto* original=src->AsGeometry()->GetGeometryRuntimeData().shaderProperty.get();
            n->SetAppCulled(true);
            if(!property||!property->material){++missing;continue;}
            auto& l=layers[i];l.g.reset(n->AsGeometry());
            if(privateTree||(original&&original!=property&&original->material!=property->material)){
                l.shader=property;l.material=property->material;
            }else ++shared;
            if(i<6)++seal;
        }
        if(missing)SKSE::log::warn("{} optional layers missing={} ring={}/6",trace,missing,seal);
        if(shared)SKSE::log::info("{} {} shared NIF materials left intact",trace,shared);
        return seal>0;
    }
    void detach(){
        aura.release();if(!art)return;
        canvas.stop();
        art->SetAppCulled(true);
        if(auto* p=art->parent)p->DetachChild(art.get());
    }
    bool mount(Node* host){
        if(!host||!art)return false;
        if(art->parent==host){if(!canvas.armed&&privateTree)canvas.open(art.get());return true;}
        // Preserve the last reliable fit during an asynchronous root swap.
        // A fresh Rosette has no observations yet.
        detach();
        host->AttachChild(art.get(),true);
        if(art->parent!=host)return false;
        canvas.open(art.get());
        art->SetAppCulled(false);
        return true;
    }
    unsigned drawn{};
    std::array<float,6> aimZ{};
    float drawZ{},wristSpan{-1.f},wristHeight{};
    void draw(Player* p,Node* root,float t,unsigned mask,unsigned rank,unsigned visible,auto& suit){
        drawn=0;wristSpan=-1.f;
        rc::Targets poses=rc::fallback();
        if(!p||!root||!art)return;
        if(!std::isfinite(root->world.scale)||root->world.scale<.001f){art->SetAppCulled(true);return;}
        art->SetAppCulled(false);
        auto xf=root->world.Invert();
        // Avoid scanning the whole graph twice for symmetric targets. Lookups
        // last one draw only; no skeleton pointer survives a mesh replacement.
        std::array<AV*,12> found{};
        unsigned asked=0;
        auto locate=[&](unsigned i){
            if(!(asked&rc::nth(i))){
                asked|=rc::nth(i);
#if defined(PSQ_B04_GAME)
                found[i]=routes[i].find<AV>(root,bones[i]);
#else
                found[i]=root->GetObjectByName(bones[i]);
#endif
            }
            return found[i];
        };
        // Measure only in the authored prayer pose. Body Change, high heels and
        // NiOverride can replace or rescale the skeleton without a new root.
        const bool reverse=suit.director.reverse;
        if(rc::PoseSync::window(t,reverse)){
            auto* a=locate(10);auto* b=locate(11);auto* l=locate(3);auto* r=locate(4);
            if(a&&b&&l&&r){
                const auto left=xf*l->world.translate,right=xf*r->world.translate;
                const auto u=xf*a->world.translate,v=xf*b->world.translate;
                const float width=(v-u).Length();
                if(std::isfinite(width)&&width>10.f&&width<70.f){
                    wristSpan=(right-left).Length()/width;
                    wristHeight=.5f*(left.z+right.z-u.z-v.z)/width;
                }
            }
        }
        if(t>=(reverse?0.f:.77f)&&t<=rc::land){
            auto* head=locate(0);
            auto* l=locate(10);auto* r=locate(11);
            if(head){
                const float span=l&&r?(xf*r->world.translate-xf*l->world.translate).Length():27.4f;
                sample(t,(xf*head->world.translate).z,span,(xf*p->GetPosition()).z,reverse);
            }
        }
        auto bone=[&](unsigned idx,rc::P fallback,rc::P v){
            auto* n=locate(idx);
            if(!n)return fallback;
            auto x=xf*n->world.translate;
            auto pos=rc::P{x.x/fit,x.y/fit,(x.z-floor)/fit}+v;
            if(!std::isfinite(pos.x+pos.y+pos.z)||pos.length()>340||pos.z< -40)return fallback;
            return pos;
        };
        for(unsigned j=0;j<2;j++){
            float d=j?1.f:-1.f;
            poses[3][j]=bone(3+j,poses[3][j],{1.15f*d,1,-.7f});
            if(t<=0.f&&!reverse)continue;
            poses[0][j]=bone(0,poses[0][j],{d*5.44f,3.45f,7.8f});
            poses[1][j]=bone(1,poses[1][j],{d*6.5f,-6.f,5.f});
            poses[2][j]=bone(2,poses[2][j],{d*5.32f,12.8f,1.8f});
            poses[4][j]=bone(5,poses[4][j],{11.5f*d,1.4f,7.8f});
            poses[5][j]=bone(6+j,poses[5][j],{})*.57f+bone(8+j,poses[5][j],{})*.43f+rc::P{1.64f*d,1.66f,0};
        }
        if(t>=1.18f||reverse){
            contacts.begin();
            for(const auto& part:suit.leases){
                // On return the first target is the outgoing succubus suit.
                // Once human gear reappears its own bounds steer the gathering.
                if(part.original!=(reverse&&!suit.stripIssued)||part.retired||part.group>=rc::none||!part.geom)continue;
                const auto& sphere=part.geom->worldBound;
                auto v=xf*sphere.center;
                contacts.offer(poses,part.group,{v.x/fit,v.y/fit,(v.z-floor)/fit},
                    sphere.radius/(fit*root->world.scale));
            }
            contacts.resolve(poses,t);
        }
        canvas.observe(poses,fit,floor);
        rc::Frame frame{};
        auto& wave=suit.director.wave;
        if(!wave.calibrated&&t>=0.f&&(reverse||t>=1.30f)){
            std::array<float,6> height{};
            for(unsigned k=0;k<rc::none;++k)height[k]=.5f*(poses[k][0].z+poses[k][1].z);
            wave.calibrate(height);
            if(!reverse)suit.dressing.alignPending(suit.director,t);
        }
        if(suit.director.reverse)rc::sampleReturn(frame,t,mask,poses,gentle?.47f:1.f,rank,&wave,visible);
        else rc::sample(frame,t,mask,poses,0.f,gentle?.47f:1.f,rank,visible,&suit.director);
        frame[103]={};
        aura.draw(p,root,t,suit,frame,poses,fit,floor);
        drawZ=frame[0].offset.z;
        if(canvas.cast(root,t,mask,suit.director,poses,frame,drawn))drawZ=canvas.crown.z;
        for(unsigned k=0;k<rc::none;++k)aimZ[k]=.5f*(poses[k][0].z+poses[k][1].z);
        for(unsigned i=0;i<rc::count;i++){
            auto& l=layers[i];auto& d=frame[i];auto* n=l.g.get();
            if(!n)continue;
            if(!d.enabled()){if(!n->GetAppCulled())n->SetAppCulled(true);continue;}
            auto* shader=n->GetGeometryRuntimeData().shaderProperty.get();
            if(!shader||!shader->material){n->SetAppCulled(true);continue;}
            // Optional art may have been retextured in place since cloning.
            // A replacement shader is no longer ours to fade.
            if(shader==l.shader&&shader->material==l.material)shader->SetMaterialAlpha(d.alpha);
            d.offset=d.offset*fit+rc::P{0,0,floor};d.s*=fit;
            move(n,d);if(n->GetAppCulled())n->SetAppCulled(false);
            if(i>=19&&i<103&&((i-19)%7)>=3)drawn|=rc::nth((i-19)/14);
        }
        RE::NiUpdateData update{};art->Update(update);
    }
};
}
