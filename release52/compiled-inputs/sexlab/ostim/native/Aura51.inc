namespace light51=psq::aura51;
static Form actualWing(Job&);
struct Aura51 {
    struct Binding {
        Ref<Property> prop;
        Glow layer;
        const void* material{};
        bool used{};
        void release(){
            if(prop&&layer&&prop->effectData.get()==layer.get())prop->SetEffectShaderData({});
        }
    };
    std::vector<Binding> effects;
    RE::BSSoundHandle sound[2];
    bool started[2]{},paused[2]{},attempted[2]{},armed{},reverse{};
    #include "atelier/SkinLight.inc"
    unsigned inkSeen{},wingFrames{},traces{};
    const char* kind="none";
    void pause(bool value){
        for(int i=0;i<2;++i)if(started[i]&&sound[i].IsValid()){
            if(value&&!paused[i])paused[i]=sound[i].IsPlaying()&&sound[i].Pause();
            if(!value&&paused[i]){sound[i].Play();paused[i]=false;}
        }
    }
    bool play(Player* p,int i,const char* name){
        if(attempted[i]||silent)return started[i];
        attempted[i]=true;
        auto* engine=RE::BSAudioManager::GetSingleton();
        auto* root=p->Get3D(false);
        auto path=std::string("sound\\fx\\psq\\aura51\\")+name+(reverse?"Out.wav":"In.wav");
        if(!engine||!root||!external33::HasResource(("Data\\"+path).c_str()))return false;
        RE::BSResource::ID id{};id.GenerateFromPath(path.c_str());
        auto& h=sound[i];engine->GetSoundHandleByFile(h,id,0x1A,128);
        if(!h.IsValid())return false;
        // Auxiliary stems never replace the original spatial score.
        h.SetPosition(root->world.translate);h.SetObjectToFollow(root);h.SetVolume(i?.20f:.14f);
        return started[i]=h.Play();
    }
    void release(){
        for(auto& b:effects)b.release();
        effects.clear();
    }
    void stop(bool interrupted){
        release();
        if(!armed)return;
        armed=false;
        if(!reverse&&rankEligible)SKSE::log::info("[PSQ-ATELIER] inkResult catalog={} rank={} verified={:02X} highlighted={:02X} dailyYield={}",
            choice52,level52,seenSlots,drawnSlots,dailyYields);
        if(interrupted)for(int i=0;i<2;++i)if(started[i]&&sound[i].IsValid())
            if(!sound[i].FadeOutAndRelease(48))sound[i].Stop();
        SKSE::log::info("[PSQ-AURA51] return={} interrupted={} inkMask={:02X} wing={} frames={} trails={} inkSound={} wingSound={}",
            reverse,interrupted,inkSeen,kind,wingFrames,traces,started[0],started[1]);
    }
    ~Aura51(){stop(true);}
    template<class F> static void walk(AV* n,F& action,int depth=0){
        if(!n||depth>20||n->GetAppCulled())return;
        if(auto* g=n->AsGeometry())action(g);
        else if(auto* b=n->AsNode())for(auto& c:b->GetChildren())walk(c.get(),action,depth+1);
    }
    bool lightWing(Geo* g,const Ref<RE::NiTexture>& texture,float value){
        if(!texture||value<.002f||!g||g->GetAppCulled())return false;
        auto* p=g->GetGeometryRuntimeData().shaderProperty.get();
        // A mod can pack an embedded body in the same ARMA as static wings.
        if(!p||!p->material||!p->AcceptsEffectData()||ownership.Contains(g)||sensitive(g,p))return false;
        auto it=std::find_if(effects.begin(),effects.end(),[&](auto& b){return b.prop.get()==p;});
        if(it==effects.end()){
            if(p->effectData||p->GetRefCount()!=1)return false;
            effects.push_back({Ref<Property>(p),RE::make_smart<RE::BSEffectShaderData>(),p->material});
            it=effects.end()-1;
        }else if(it->material!=p->material||it->layer.get()!=p->effectData.get())return false;
        auto& s=it->layer;
        bool changed=s->baseTexture.get()!=texture.get();s->baseTexture=texture;s->ignoreTextureAlpha=true;s->ignoreBaseGeomTexAlpha=false;
        s->zTestFunc=RE::BSGraphics::DepthStencilDepthMode::kTest;
        s->textureClampMode=RE::BSGraphics::TextureAddressMode::kClampSClampT;
        s->fillColor=RE::NiColorA(1.f,.21f+.24f*value,.56f,1.f);
        s->rimColor=RE::NiColorA(1.f,.42f,.70f,1.f);s->edgeExponent=2.f;
        s->baseFillAlpha=value*(gentle?.43f:1.f);s->baseRimAlpha=s->baseFillAlpha;
        s->baseFillScale=1.4f;
        if(!p->effectData||changed)p->SetEffectShaderData(s);
        it->used=true;
        return true;
    }
    static bool contains(const char* path,const char* word){
        for(;path&&*path;++path)if(!_strnicmp(path,word,std::strlen(word)))return true;
        return false;
    }
    void draw(Player* player,Node* root,float t,auto& suit,rc::Frame& f,const rc::Targets& poses,float fit,float floor){
        if(!armed||t<0)return;
        for(auto& e:effects)e.used=false;
        highlight(player,root,t);
        float energy=light51::wing(t,reverse);
        if(energy>0||(!reverse&&t>=4.58f&&t<4.59f))wings(player,root,t,suit,f,poses,fit,floor,energy);
        std::erase_if(effects,[](Binding& b){if(b.used)return false;b.release();return true;});
    }
    void wings(Player* player,Node* root,float t,auto& suit,rc::Frame& f,const rc::Targets& poses,float fit,float floor,float energy){
        auto* spell=suit.wingSpell?RE::TESForm::LookupByID<RE::SpellItem>(suit.wingSpell):nullptr;
        Ref<AV> model;
        if(spell&&player->HasSpell(spell)){
            auto* lists=RE::ProcessLists::GetSingleton();
            auto handle=player->GetHandle();
            for(auto* effect:spell->effects){
                auto* art=effect&&effect->baseEffect?effect->baseEffect->data.hitEffectArt:nullptr;
                if(!art||!lists)continue;
                lists->ForEachModelEffect([&](RE::ModelReferenceEffect* fx){
                    if(fx&&!fx->finished&&fx->target==handle&&fx->artObject==art&&fx->Get3D())model.reset(fx->Get3D());
                    return RE::BSContainer::ForEachResult::kContinue;
                });
                if(model){
                    kind=contains(art->GetModel(),"feather")?"Feather":"Bat";
                    break;
                }
            }
        }
        float extent=0;
        bool lit=false;
        auto shine=[&](Geo* g){
            extent=(std::max)(extent,g->worldBound.radius/(fit*root->world.scale));
            if(lightWing(g,white,energy*.62f))lit=true;
        };
        if(model&&model.get()!=root)walk(model.get(),shine);
        else {
            for(auto& leaf:suit.leases){
                if(leaf.retired||leaf.group!=rc::wing||!leaf.geom||leaf.original!=reverse)continue;
                if(!reverse&&(!suit.ids[rc::wing]||leaf.item!=suit.ids[rc::wing]))continue;
                if(reverse&&!suit.outgoingIDs.contains(leaf.item))continue;
                kind="Static";
                extent=(std::max)(extent,leaf.geom->worldBound.radius/(fit*root->world.scale));
                if(leaf.shell&&leaf.prop&&leaf.prop->effectData.get()==leaf.shell.get()){
                    auto& s=*leaf.shell.get();
                    s.baseFillAlpha=(std::max)(s.baseFillAlpha,energy*(gentle?.21f:.55f));
                    s.baseRimAlpha=(std::max)(s.baseRimAlpha,energy*(gentle?.43f:.94f));
                    lit=true;
                }else shine(leaf.geom.get());
            }
            if(!extent&&suit.ids[rc::wing]){
                auto b=player->GetBiped(false);
                if(b)for(int i=0;i<32;i++){
                    auto& obj=b->objects[i];
                    auto* a=obj.item?obj.item->As<RE::TESObjectARMO>():nullptr;
                    if(a&&a->GetFormID()==suit.ids[rc::wing]&&obj.partClone){
                        kind="Static";walk(obj.partClone.get(),shine);break;
                    }
                }
            }
        }
        if(!(extent>1&&std::isfinite(extent)))return;
        play(player,1,kind);
        wingFrames+=lit;
        auto xf=root->world.Invert();
        float u=light51::travel(t,reverse);
        for(int j=0;j<2;j++){
            float side=j?1.f:-1.f;
            auto a=poses[1][j];
            float r=std::clamp(extent,10.f,115.f);
            auto point=[&](const char* bone,rc::P fallback){
                auto* n=model?model->GetObjectByName(Name(bone)):nullptr;
                if(!n)return fallback;
                auto x=xf*n->world.translate;
                rc::P v{x.x/fit,x.y/fit,(x.z-floor)/fit};
                float d=(v-a).length();
                return d>2&&d<220?v:fallback;
            };
            auto b=point(j?"NPC RUpArm1":"NPC LUpArm1",a+rc::P{side*r*.24f,-r*.17f,r*.43f});
            auto c=point(j?"NPC RHand":"NPC LHand",a+rc::P{side*r*.63f,-r*.29f,r*.54f});
            auto d=point(j?"NPC RFinger12":"NPC LFinger12",a+rc::P{side*r*.86f,-r*.31f,r*.18f});
            float k=energy*(gentle?.38f:1.f);
            auto path=[&](float v){return rc::curve(a,b,c,d,std::clamp(v,0.f,1.f));};
            int idx=34+7*j;
            f[idx].place(path(u),.69f+.17f*std::sin(27*t),k,5*t);
            f[idx+1].place(path(u)+rc::P{0,0,3*std::sin(13*t)},.44f,k*.8f,-6*t);
            for(int i=0;i<4;i++){
                float step=reverse?.056f:-.056f;
                f[idx+i+2]={};
                f[idx+i+2].chord(path(u+i*step),path(u+(i+1)*step),k*(.84f-.19f*i));
            }
        }
        ++traces;
    }
};


