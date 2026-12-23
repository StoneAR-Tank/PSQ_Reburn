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
    std::array<Ref<RE::NiTexture>,7> tex;
    std::array<std::string,5> names;
    RE::BSSoundHandle sound[2];
    bool started[2]{},paused[2]{},attempted[2]{},armed{},reverse{};
    bool inkFlow{};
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
        if(interrupted)for(int i=0;i<2;++i)if(started[i]&&sound[i].IsValid())
            if(!sound[i].FadeOutAndRelease(48))sound[i].Stop();
        SKSE::log::info("[PSQ-AURA51] return={} interrupted={} inkMask={:02X} wing={} frames={} trails={} inkSound={} wingSound={}",
            reverse,interrupted,inkSeen,kind,wingFrames,traces,started[0],started[1]);
    }
    ~Aura51(){stop(true);}
    void configure(Job& j,int rank,bool out){
        armed=true;reverse=out;
        auto* npc=j.actor->GetActorBase();
        int family=IsUBEActor(nullptr,j.actor);
        if(!npc||family<0)return;
        int mask=scarlet::get().validMask(j.flag("HenshinTattoo"));
        int choice=j.integer("SuccubusTattooSelection");
        const bool v5=choice==psq::scarlet::inkV5 && j.flag("EnableDragonbornSuccubusTattoo");
        if(v5){
            if(family==1 || int(npc->GetSex())!=1)return;
            inkFlow=tattooVisibility42::flowOn.load();
            mask=psq::scarlet::inkMaskV5(rank);
        }
        auto [body,mark]=psq::tattoo::layers(true,true,family==1,int(npc->GetSex())==1,mask!=0,
            j.flag("EnableDragonbornSuccubusTattoo")&&psq::scarlet::validMark(choice));
        auto read=[&](int i,const std::string& path){
            std::string file="textures\\"+path;
            if(external33::HasResource(("Data\\"+file).c_str()))RE::BSShaderManager::GetTexture(file.c_str(),true,tex[i],false);
        };
        if(mark)names[0]=TattooCatalogPath(choice,rank,family==1);
        static constexpr const char* region[]={"body","hand","feet","face"};
        for(int i=0;i<4;i++)if(body&&(mask&(1<<i)))names[i+1]=v5?InkRegionV5(i,rank):std::string("PSQ\\Overlays\\")+region[i]+"_0.dds";
        for(int i=0;i<5;i++)if(!names[i].empty()){
            if(!external33::HasResource(("Data\\textures\\"+names[i]).c_str()))continue;
            if(v5){
                if(!i)read(0,std::format(R"(PSQ\Aura51\InkV5\N_Rank{:02}.dds)",std::clamp(rank,1,10)));
                if(!tex[i])read(i,names[i]);
                continue;
            }
            auto stem=std::filesystem::path(names[i]).stem().string();
            read(i,std::string("PSQ\\Aura51\\")+(family==1?"U_":"N_")+stem+".dds");
            if(!tex[i])read(i,names[i]);
        }
        if(tex[1]){
            std::string stem=tex[0]?std::filesystem::path(names[0]).stem().string():"";
            read(5,"PSQ\\Aura51\\"+stem+"Arms.dds");
            if(tex[0])read(6,"PSQ\\Aura51\\"+stem+"All.dds");
        }
        SKSE::log::info("[PSQ-AURA51] choice={} rank={} family={} mask={} abdomen={} body={} composite={}",choice,rank,family,mask,bool(tex[0]),bool(tex[1]),bool(tex[6]));
    }
    template<class F> static void walk(AV* n,F& action,int depth=0){
        if(!n||depth>20||n->GetAppCulled())return;
        if(auto* g=n->AsGeometry())action(g);
        else if(auto* b=n->AsNode())for(auto& c:b->GetChildren())walk(c.get(),action,depth+1);
    }
    bool light(Geo* g,const Ref<RE::NiTexture>& texture,float value,bool wing){
        if(!texture||value<.002f||!g||g->GetAppCulled())return false;
        auto* p=g->GetGeometryRuntimeData().shaderProperty.get();
        if(!p||!p->material||!p->AcceptsEffectData()||ownership.Contains(g))return false;
        auto it=std::find_if(effects.begin(),effects.end(),[&](auto& b){return b.prop.get()==p;});
        if(it==effects.end()){
            if(p->effectData||p->GetRefCount()!=1)return false;
            effects.push_back({Ref<Property>(p),RE::make_smart<RE::BSEffectShaderData>(),p->material});
            it=effects.end()-1;
        }else if(it->material!=p->material||it->layer.get()!=p->effectData.get())return false;
        auto& s=it->layer;
        bool changed=s->baseTexture.get()!=texture.get();s->baseTexture=texture;s->ignoreTextureAlpha=wing;s->ignoreBaseGeomTexAlpha=!wing;
        s->zTestFunc=wing?RE::BSGraphics::DepthStencilDepthMode::kTest:RE::BSGraphics::DepthStencilDepthMode::kDisabled;
        s->textureClampMode=RE::BSGraphics::TextureAddressMode::kClampSClampT;
        s->fillColor=RE::NiColorA(1.f,.21f+.24f*value,.56f,1.f);
        s->rimColor=RE::NiColorA(1.f,.42f,.70f,1.f);s->edgeExponent=2.f;
        s->baseFillAlpha=value*(gentle?.43f:1.f);s->baseRimAlpha=wing?s->baseFillAlpha:0.f;
        s->baseFillScale=wing?1.4f:2.25f;
        if(!p->effectData||changed)p->SetEffectShaderData(s);
        it->used=true;
        return true;
    }
    void paint(Player* p,Node* root,float t){
        if(appearance22::inkCycle.epoch.load()&1)return;
        std::array<Name,5> nodes{};
        {
            std::scoped_lock lock(appearance22::inkNative::mutex);
            for(auto& [_,entry]:appearance22::inkNative::leases)
                for(int i=0;i<5;i++)if(tex[i]&&psq::tattoo::sameTexture(names[i],entry.expected[0].path))nodes[i]=Name(entry.node);
        }
        const int flowFrame=inkPulse::flow::frameNumber();
        unsigned done=0;
        float a=light51::ink(t,reverse,0),b=light51::ink(t,reverse,1),c=light51::ink(t,reverse,2);
        bool arms=reverse?t>1.80f:t<.83f;
        auto biped=p->GetBiped(false);
        for(int i=0;i<5;i++){
            if(!tex[i]||(done&(1u<<i)))continue;
            float gain=i==0?a:(i==2||(i==1&&arms))?b:c;
            if(gain<=.002f)continue;
            auto texture=i==1&&arms?tex[5]:tex[i];
            if(inkFlow && tattooVisibility42::flowOn && (i==0||i==2||i==4)){
                auto& track=inkPulse::flow::tracks[i/2];
                if(track.path.empty()||psq::tattoo::sameTexture(track.path,names[i])){
                    auto ripple=track.fetch(std::filesystem::path(names[i]).stem().string(),flowFrame);
                    if(ripple)texture=ripple;
                }
            }
            if(!nodes[i].empty()&&!(i==1&&arms&&tex[0])&&!(i==0&&arms&&tex[1]&&b>.01f)){
                auto* n=root->GetObjectByName(nodes[i]);
                auto* g=n?n->AsGeometry():nullptr;
                auto* prop=g?g->GetGeometryRuntimeData().shaderProperty.get():nullptr;
                auto* base=prop&&prop->material?prop->GetBaseTexture():nullptr;
                if(base&&base->name.c_str()&&psq::tattoo::sameTexture(base->name.c_str(),names[i])&&light(g,texture,gain,false)){
                    done|=1u<<i;continue;
                }
            }
            if(!biped)continue;
            int slot=i<2?2:i==2?3:i==3?7:0;
            bool combined=i==0&&tex[1]&&b>.01f&&tex[arms?5:6];
            if(combined)texture=tex[arms?5:6];
            auto attach=[&](Geo* g){
                auto* shader=g->GetGeometryRuntimeData().shaderProperty.get();
                if(!shader||!shader->material||shader->material->GetType()!=RE::BSShaderMaterial::Type::kLighting)return;
                auto* base=shader->GetBaseTexture();
                if(!base||!base->name.c_str())return;
                const char* part=i<2?"body":i==2?"hand":i==3?"feet":"head";
                const char* path=base->name.c_str();
                if(!_strnicmp(path,"textures\\psq\\overlays",21))return;
                if(!contains(path,part)||(!contains(path,"male")&&!contains(path,"ube")))return;
                if(light(g,texture,gain,false))done|=combined?3u:1u<<i;
            };
            walk(biped->objects[slot].partClone.get(),attach);
        }
        inkSeen|=done;
    }
    static bool contains(const char* path,const char* word){
        for(;path&&*path;++path)if(!_strnicmp(path,word,std::strlen(word)))return true;
        return false;
    }
    void draw(Player* player,Node* root,float t,auto& suit,rc::Frame& f,const rc::Targets& poses,float fit,float floor){
        if(!armed||t<0)return;
        for(auto& e:effects)e.used=false;
        if(std::any_of(tex.begin(),tex.begin()+5,[](auto& x){return bool(x);})){
            play(player,0,"Ink");
            paint(player,root,t);
        }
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
            if(light(g,white,energy*.62f,true))lit=true;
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


