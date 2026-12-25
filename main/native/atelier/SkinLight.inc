// Prefer the exact equipped pigment. Until final paint, a missing V5 region
    // may borrow a verified, unoccupied skin effect channel for the mask only.
    static Geo* surface54(Player*,Node*,unsigned,float);
    std::uint64_t edit54{};
    unsigned temporary54{},ready54{},blocked54{};
    std::array<std::string,3> masks54{};
    bool activeRank{},rankEligible{},female{},ube{};
    int level52{},choice52{-1};
    Form levelForm{};
    std::array<Ref<RE::NiTexture>,3> plates{};
    std::array<std::string,3> inkFiles{};
    unsigned seenSlots{},drawnSlots{},dailyYields{};
    void prime(int level){
        level52=std::clamp(level,1,10);
        auto rows=art52::rankRegions(choice52,level52);
        for(unsigned j=0;j<3;++j){
            if(!rows[j]){plates[j]=nullptr;inkFiles[j].clear();continue;}
            auto file=j==0?TattooCatalogPath(choice52,level52,ube):InkRegionV5(j==1?1:3,level52);
            if(file==inkFiles[j]&&plates[j])continue;
            inkFiles[j]=file;plates[j]=nullptr;masks54[j].clear();
            if(file.empty()||!external33::HasResource(("Data/textures/"+file).c_str()))continue;
            const char* part=j==0?"Rank":j==1?"Hand":"Face";
            if(choice52!=0&&file!=InkFileV5(part,rows[j]))continue;
            auto path=choice52==0?std::format(R"(textures\PSQ\Aura51\{}_Rank{:02}.dds)",ube?"U":"N",rows[j]):
                std::format(R"(textures\PSQ\Coronation\AtelierV5\{}{:02}.dds)",part,rows[j]);
            masks54[j]=path;
            if(external33::HasResource(("Data/"+path).c_str()))
                RE::BSShaderManager::GetTexture(path.c_str(),true,plates[j],false);
        }
        SKSE::log::info("[PSQ-ATELIER] steadyInk catalog={} rank={} body={} hands={} face={}",
            choice52,level52,bool(plates[0]),bool(plates[1]),bool(plates[2]));
    }
    void configure(Job& j,int rank,bool out){
        armed=true;reverse=out;
        if(out)return;
        auto* npc=j.actor?j.actor->GetActorBase():nullptr;
        if(!npc)return;
        int family=IsUBEActor(nullptr,j.actor);
        choice52=tattooVisibility42::effective(j.actor,j.integer("SuccubusTattooSelection"));
        rankEligible=art52::tattooCompatible(choice52,family,int(npc->GetSex()),j.flag("EnableDragonbornSuccubusTattoo"));
        if(!rankEligible)return;
        female=int(npc->GetSex())==1;ube=family==1;
        if(auto* level=j.prop<RE::TESGlobal>("SuccubusRank"))levelForm=level->GetFormID();
        edit54=appearance22::inkCycle.epoch.load();
        activeRank=true;prime(rank);
    }
    void validateInk(const ScriptObject& object){
        if(!armed||reverse||!rankEligible)return;
        auto* value=object?AutoField(object,"SuccubusTattooSelection"):nullptr;
        activeRank=value&&value->IsInt()&&psq::inkChoice::resolve(value->GetSInt(),female&&!ube,tattooVisibility42::preferBelly.load())==choice52&&field(object,"EnableDragonbornSuccubusTattoo");
        auto* rank=levelForm?RE::TESForm::LookupByID<RE::TESGlobal>(levelForm):nullptr;
        if(!rank||!std::isfinite(rank->value)){activeRank=false;return;}
        int now=int(std::clamp(rank->value,1.f,10.f));
        if(activeRank&&level52!=now)prime(now);
    }
    using VerifiedInk=std::array<Geo*,3>;
    unsigned ownedInk(Player* p,Node* root,VerifiedInk& verified){
        auto stamp=appearance22::inkCycle.epoch.load();
        if(stamp&1)return 0;
        std::array<Name,3> nodes{};
        constexpr const char* owners[]{"PSQ_PlayerTattoo","PSQ_BuiltinHands","PSQ_BuiltinFace"};
        {
            std::scoped_lock lock(appearance22::inkNative::mutex);
            auto& leases=appearance22::inkNative::leases;
            for(unsigned j=0;j<3;++j){
                if(!plates[j])continue;
                auto pos=leases.find(owners[j]);
                if(pos==leases.end())continue;
                const auto& entry=pos->second;
                if(entry.female==female&&!entry.node.empty()&&psq::tattoo::sameTexture(inkFiles[j],entry.expected[0].path))
                    nodes[j]=Name(entry.node);
            }
        }
        unsigned result=0;
        for(unsigned j=0;j<3;++j){
            if(nodes[j].empty())continue;
            // Never bind to the head itself, including when a foreign plugin
            // has changed the node recorded on the lease.
            if(!psq::inkChoice::overlay(j,nodes[j].c_str()))continue;
            auto* n=root->GetObjectByName(nodes[j]);
            if(!n&&j==2)if(auto* face=p->GetFaceNodeSkinned())n=face->GetObjectByName(nodes[j]);
            auto* g=n?n->AsGeometry():nullptr;
            if(!g||g->GetAppCulled()||ownership.Contains(g))continue;
            auto* prop=g->GetGeometryRuntimeData().shaderProperty.get();
            auto* tex=prop&&prop->material?prop->GetBaseTexture():nullptr;
            if(!tex||!tex->name.c_str()||!psq::tattoo::sameTexture(inkFiles[j],tex->name.c_str())||
               !prop->AcceptsEffectData())continue;
            verified[j]=g;result|=1u<<j;
        }
        if(stamp!=appearance22::inkCycle.epoch.load())return 0;
        return result;
    }
    bool accent(Geo* g,unsigned j,float gain){
        if(!g||!plates[j]||gain<=.002f)return false;
        auto* prop=g->GetGeometryRuntimeData().shaderProperty.get();
        if(!prop||!prop->material)return false;
        auto it=std::find_if(effects.begin(),effects.end(),[&](auto& b){return b.prop.get()==prop;});
        auto& daily=inkPulse::flow::tracks[j];
        auto& pulse=inkPulse::current;
        const bool livePulse=pulse&&pulse->property.get()==prop;
        const bool breathing=std::any_of(inkPulse::breathing.begin(),inkPulse::breathing.end(),
            [prop](const auto& item){return item.second.prop.get()==prop;});
        const bool moving=prop->effectData&&daily.layer.get()==prop->effectData.get()&&daily.prop.get()==prop&&
            daily.material==prop->material&&daily.node==g->name.c_str()&&psq::tattoo::sameTexture(inkFiles[j],daily.path);
        if(!art52::ownInkReferences(prop->GetRefCount(),breathing,livePulse,moving,it!=effects.end()))return false;
        if(it==effects.end()){
            // Only our own matching daily track may lend its effect channel.
            // Keep the clock, cache, alpha and node intact. The next ordinary
            // flow tick resumes at current time after this layer is released.
            if(moving){daily.detach();++dailyYields;}
            if(prop->effectData||!art52::ownInkReferences(prop->GetRefCount(),breathing,livePulse,false,false))return false;
            effects.push_back({Ref<Property>(prop),RE::make_smart<RE::BSEffectShaderData>(),prop->material});
            it=effects.end()-1;
        }else if(it->material!=prop->material||prop->effectData.get()!=it->layer.get()||it->used)return false;
        auto& s=it->layer;
        if(!s)return false;
        bool changed=s->baseTexture.get()!=plates[j].get();
        s->baseTexture=plates[j];s->baseTextureProjectedUVs=false;
        s->ignoreTextureAlpha=false;s->ignoreBaseGeomTexAlpha=false;
        s->zTestFunc=RE::BSGraphics::DepthStencilDepthMode::kTest;
        s->textureClampMode=RE::BSGraphics::TextureAddressMode::kClampSClampT;
        s->uScale=1;s->vScale=1;s->uOffset=0;s->vOffset=0;
        s->fillColor=RE::NiColorA(1.f,.64f,.19f,1.f);
        s->rimColor=RE::NiColorA(0.f,0.f,0.f,0.f);
        s->baseFillAlpha=(gentle?.55f:1.f)*gain;
        s->baseRimAlpha=0.f;s->baseFillScale=2.82f;
        if(!prop->effectData||changed)prop->SetEffectShaderData(s);
        it->used=prop->effectData.get()==s.get();
        return it->used;
    }
    void highlight(Player* p,Node* root,float t){
        if(!activeRank||!rankEligible||reverse||!p||!root||t<=0)return;
        VerifiedInk verified{};
        const unsigned liveMask=ownedInk(p,root,verified);
        seenSlots|=liveMask;
        const auto edit=appearance22::inkCycle.epoch.load();
        if(edit!=edit54||(edit&1))return;
        unsigned available=0;
        for(unsigned j=0;j<3;++j){
            auto* mask=plates[j].get();
            if(!mask||mask==white.get()||masks54[j].empty())continue;
            const char* file=mask->name.c_str();
            if(file&&*file&&psq::tattoo::sameTexture(file,masks54[j]))available|=1u<<j;
        }
        ready54|=available;
        const auto pending=art52::pendingInk54(choice52,level52,liveMask,available,edit54,edit,!reverse);
        if(!(liveMask|pending))return;
        const auto f=art52::sample(art52::Direction::Enter,t);
        const auto high=art52::rankAccent(f,choice52,level52,liveMask|pending);
        for(unsigned j=0;j<3;++j){
            auto bit=1u<<j;
            if(high.at(j)<=.002f)continue;
            auto* target=(pending&bit)?surface54(p,root,j,t):verified[j];
            if(!target||!accent(target,j,high.at(j))){blocked54|=bit;continue;}
            if(pending&bit)temporary54|=bit;
            drawnSlots|=bit;
            inkSeen|=1u<<(j*2);
            if(!attempted[0])play(p,0,"Ink");
        }
    }
