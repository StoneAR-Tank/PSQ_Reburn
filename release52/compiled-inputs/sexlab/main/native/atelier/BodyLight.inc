// Short-lived negative space repair. Never equip a skin, mutate a race,
// substitute a hard-coded body preset or write back to a player's NIF.
struct Cover52 {
    Ref<Node> model;
    Ref<Geo> reference;
    Ref<Geo> partial;
    Ref<AV> holder;
    ReadSurface52 source,actual;
    art52::SkinPatch patch;
    art52::SurfaceBasis basis;
    Ref<RE::BSLightingShaderProperty> neutral;
    const void* sourceShader{};
    const void* sourceTexture{};
    const void* sourceMaterial{};
    int pageIndex{-1};
    unsigned fallback{};
    struct Route {
        unsigned bone{};
        Ref<AV> target;
        RE::NiTransform correction;
    };
    std::vector<Route> joints;
    const void* actorRoot{};
    const void* topology{};
    Form skinID{};
    bool searched{},bound{},fitted{},emitted{};
    unsigned samples{},failures{};
    unsigned zone{};
    static bool skinPart(Geo* g,unsigned slot){
        auto* prop=g?g->GetGeometryRuntimeData().shaderProperty.get():nullptr;
        if(!prop||!prop->material||prop->material->GetType()!=RE::BSShaderMaterial::Type::kLighting)return false;
        const char* name=g->name.c_str();
        auto* tex=prop->GetBaseTexture();
        const char* path=tex?tex->name.c_str():nullptr;
        using F=RE::BSShaderMaterial::Feature;
        auto feature=prop->material->GetFeature();
        if(feature!=F::kFaceGenRGBTint&&feature!=F::kDefault)return false;
        auto has=[](const char* s,const char* word){return Aura51::contains(s,word);};
        if(has(name,"[ovl")||has(name,"[sovl")||has(name,"overlay")||has(path,"overlay")||
           has(path,"tattoo")||has(path,"slavetats")||has(path,"head")||has(path,"hair"))return false;
        if((has(path,"male")||has(path,"ube"))&&has(path,slot==2?"body":slot==3?"hand":"feet"))return true;
        if(feature!=F::kFaceGenRGBTint)return false;
        return slot==2?(has(name,"3ba")||has(name,"cbbe")||has(name,"body")):
            slot==3?has(name,"hand"):has(name,"feet")||has(name,"foot");
    }
    static unsigned count(Geo* g){
        auto* skin=g?g->GetGeometryRuntimeData().skinInstance.get():nullptr;
        return skin&&skin->skinPartition?skin->skinPartition->vertexCount:0;
    }
    static Geo* choose(AV* n,unsigned region,bool primary){
        if(!n)return nullptr;
        Geo* winner=nullptr;
        auto visit=[&](auto&& self,AV* item,unsigned depth)->void{
            if(!item||depth>25||(!primary&&(item->GetAppCulled()||ownership.Contains(item))))return;
            if(auto* leaf=item->AsGeometry()){
                if(!count(leaf)||count(leaf)<=count(winner))return;
                if(!skinPart(leaf,region))return;
                if(leaf->AsTriShape())winner=leaf;
            }else if(auto* branch=item->AsNode())for(auto& c:branch->GetChildren())self(self,c.get(),depth+1);
        };
        visit(visit,n,0);return winner;
    }
    void select(Player* actor,unsigned slot){
        auto* skin=actor->GetSkin();
        auto* race=actor->GetRace();auto* npc=actor->GetActorBase();
        if(!skin||!race||!npc||unsigned(npc->GetSex())>1)return;
        if(searched&&skinID==skin->GetFormID())return;
        skinID=skin->GetFormID();searched=true;
        zone=slot;
        reference=nullptr;model=nullptr;neutral=nullptr;
        bound=fitted=source.valid=actual.valid=false;joints.clear();
        source.detachedTemplate=true; // Detached ARMA partitions have no live visibility state.
        const unsigned sex=unsigned(npc->GetSex());
        for(auto* a:skin->armorAddons){
            if(!a||!(unsigned(a->GetSlotMask().underlying())&(1u<<slot))||
               (!a->IsValidRace(race)&&(!race->armorParentRace||!a->IsValidRace(race->armorParentRace))))continue;
            auto* filename52=a->bipedModels[sex].GetModel();
            if(!filename52||!*filename52)continue;
            std::string name(filename52);
            if(name.size()>256||name.find("..")!=std::string::npos)continue;
            if(name.size()>7&&_strnicmp(name.c_str(),"meshes\\",7)==0)name.erase(0,7);
            const auto base=name.size();
            // Use the nearer native weight endpoint for zapped regions; the
            // actually worn shape supplies the boundary and the live offsets.
            if(base>=6&&name[base-6]=='_'&&name[base-5]=='1'&&npc->weight<50){
                auto low=name;low[base-5]='0';
                if(external33::HasResource(("Data/meshes/"+low).c_str()))name=low;
            }
            Ref<Node> target;
            if(RE::BSModelDB::Demand(name.c_str(),target,{})!=RE::BSResource::ErrorCode::kNone||!target)continue;
            auto* shape=choose(target.get(),zone,true);
            if(!shape||count(shape)<=count(reference.get()))continue;
            reference.reset(shape);model=target;
        }
    }
    bool route(AV* root){
        if(bound&&actorRoot==root)return true;
        auto* skin=reference?reference->GetGeometryRuntimeData().skinInstance.get():nullptr;
        if(!skin||!skin->bones||!skin->skinData||skin->skinData->GetBoneCount()!=source.rig.size())return false;
        joints.clear();bound=false;
        for(auto id:source.usedBones){
            auto* base=skin->bones[id];auto* p=base;
            AV* liveNode=nullptr;
            for(int hop=0;p&&hop<12&&!liveNode;++hop,p=p->parent){
                if(p->name.empty())continue;
                liveNode=root->GetObjectByName(p->name);
                if(liveNode&&liveNode!=root&&liveNode!=p&&p->world.scale>.0001f){
                    auto rel=p==base?RE::NiTransform{}:p->world.Invert()*base->world;
                    joints.push_back({id,Ref<AV>(liveNode),rel*skin->skinData->GetBoneDataSkinToBone(id)});
                    break;
                }
                liveNode=nullptr;
            }
            if(!liveNode)return false;
        }
        actorRoot=root;bound=!joints.empty();return bound;
    }
    bool prepare(Player* actor,AV* root,AV* wearer,unsigned slot,Canvas52& painter,bool changed){
        if(holder.get()!=wearer)failures=0;
        if(failures>12)return false;
        if(!searched||changed||holder.get()!=wearer)select(actor,slot);
        if(!reference||!model)return false;
        if(holder.get()!=wearer||changed||!fitted||actorRoot!=root){
            holder.reset(wearer);
            auto* g=choose(wearer,zone,false);
            auto* skin=g?g->GetGeometryRuntimeData().skinInstance.get():nullptr;
            auto* liveData=skin?skin->skinPartition.get():nullptr;
            if(fitted&&actorRoot==root&&partial.get()==g&&topology==liveData)return true;
            partial.reset(g);topology=liveData;fitted=false;neutral=nullptr;
            actual.valid=false;
            // Fully embedded bodies are already shaded by the game. Skip
            // all vertex copies, the bone walk and every private draw.
            if(g&&count(g)>=count(reference.get())){
                patch.points.clear();patch.compact.clear();
                if(actorRoot!=root)bound=false;
                actorRoot=root;fitted=true;return true;
            }
            if(!source.valid&&!painter.capture(source,reference.get()))return false;
            if(!route(root)){++failures;return false;}
            bool has=g&&painter.capture(actual,g);
            if(g&&!has){
                // A failed read is not evidence of uncovered skin.
                if(!actual.waiting)++failures;
                return false;
            }
            fitted=patch.fit(source.mesh,has?&actual.mesh:nullptr);
            if(fitted&&!patch.compact.empty())fitted=basis.prepare(patch.points,patch.compact);
        }
        return fitted;
    }
    // Clone the actor's real lit material only. Never place an additive
    // shader, a solid-colour page or a tattoo projection behind a garment.
    bool lighting(int page){
        auto* shape=partial?partial.get():reference.get();
        if(!shape)return false;
        auto* p=shape->GetGeometryRuntimeData().shaderProperty.get();
        auto* tex=p&&p->material?p->GetBaseTexture():nullptr;
        if(!tex||!tex->name.c_str()||!skinPart(shape,zone))return false;
        if(neutral&&pageIndex==page&&p==sourceShader&&p->material==sourceMaterial&&tex==sourceTexture)return true;
        neutral=nullptr;
        Ref<RE::NiObject> copy(p->Clone());
        if(!copy||copy.get()==p)return false;
        auto* lit=netimmerse_cast<RE::BSLightingShaderProperty*>(copy.get());
        if(!lit||!lit->material||lit->material->GetType()!=RE::BSShaderMaterial::Type::kLighting||
           lit->GetBaseTexture()!=tex||lit->effectData||lit->GetRefCount()!=1)return false;
        // Positions are already in actor space. The material (including
        // skin tint, normal and specular maps) is read-only.
        using Flag=Property::EShaderPropertyFlag;
        lit->flags.reset(Flag::kSkinned,Flag::kVertexAlpha,Flag::kVertexColors,
            Flag::kOwnEmit,Flag::kExternalEmittance,Flag::kCastShadows);
        lit->flags.set(Flag::kZBufferTest,Flag::kZBufferWrite);
        lit->emissiveMult=0.f;
        lit->lastRenderPassState=(std::numeric_limits<std::int32_t>::max)();
        neutral.reset(lit);sourceShader=p;sourceMaterial=p->material;sourceTexture=tex;pageIndex=page;
        return true;
    }
    bool fill(Canvas52& painter){
        using namespace psq::atelier;
        const auto n=patch.points.size();
        if(!n||patch.compact.empty())return true;
        auto& cap=painter.budget;
        int page=cap.next(n,patch.compact.size()/3);
        if(page<0||n>PageBudget::limits(page).v||patch.compact.size()>3*PageBudget::limits(page).t||
           n!=basis.axes.size()||!lighting(page))return false;
        for(auto& j:joints){
            if(!j.target||!j.target->parent)return false;
            auto m=copy52((painter.inverse*j.target->world)*j.correction);
            if(!m.valid())return false;
            source.rig[j.bone]=m;
        }
        auto& stream=painter.scratch.upload;
        stream.clear();stream.indices=patch.compact;stream.vertices.reserve(n);
        for(size_t i=0;i<n;++i){
            auto& v=patch.points[i];
            auto pos=pose(v,source.rig.data());
            if(!usable(pos)||dot(pos,pos)>sq(460.f))return false;
            stream.vertices.push_back(SurfaceBasis::vertex(pos,v,basis.axes[i],source.rig.data()));
        }
        if(!painter.write(page,stream,nullptr,1.f,1.f,true,neutral.get()))return false;
        cap.used|=1ull<<page;
        ++samples;emitted=true;
        return true;
    }
};
struct Seams52 {
    std::array<Cover52,3> part{};
    template<class Slots,class Collection>
    void paint(Player* p,AV* root,const Slots& slots,Collection& leaves,
               Canvas52* canvas,bool changed){
        if(!canvas||!canvas->allow||!p||!root)return;
        constexpr unsigned order[]{2,3,7};
        for(unsigned i=0;i<3;++i){
            unsigned slot=order[i];
            auto& s=slots[slot];
            if(!s.model||!s.item||s.group>=rc::none||s.model->GetAppCulled()||ownership.Contains(s.model.get()))continue;
            bool cut=false,possible=false;
            for(auto& x:leaves)if(!x.retired&&x.item==s.item){
                possible=true;cut|=x.hidden;
            }
            if(!possible)continue;
            auto& seam=part[i];
            if(!cut&&(seam.fitted||canvas->clock.time<.06f+.085f*i||(!s.old&&canvas->clock.time>2)))continue;
            bool ready=seam.prepare(p,root,s.model.get(),slot,*canvas,changed);
            if(!cut)continue;
            if(ready&&seam.fill(*canvas))continue;
            if(ready)++seam.failures;
            // A malformed or unsupported race skin must never expose a hole.
            // Leave the actual garment in place until the normal biped swap.
            ++seam.fallback;
            for(auto& x:leaves)if(!x.retired&&x.item==s.item&&x.hidden&&x.bodyPart)x.reveal();
        }
    }
    void report(rc::Key k)const{
        SKSE::log::info("[PSQ-ATELIER] skinContinuity owner={} litFrames={}/{}/{} retained={}/{}/{}",
            k.owner,part[0].samples,part[1].samples,part[2].samples,part[0].fallback,part[1].fallback,part[2].fallback);
    }
};
