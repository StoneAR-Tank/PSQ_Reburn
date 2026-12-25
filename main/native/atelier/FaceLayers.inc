// Bounded main-thread follow-up for provider work that outlives Live.
// Keep only numeric identity, never a node, a VM object or an override.
struct FaceLayers52 {
    art52::FaceWindow window{};
    art52::FaceKey identity{};
    Key key{};
    Clock::time_point start{};
    uintptr_t root{};
    static bool absent(std::string_view path){
        auto relative=psq::tattoo::relativeTexture(path);
        if(relative.size()<5||relative.size()>240||relative.find("..")!=relative.npos||
           relative.find(':')!=relative.npos||!psq::tattoo::equalPathChars(relative.substr(relative.size()-4),".dds"))
            return false;
        std::string file="textures\\";
        file+=relative;
        std::replace(file.begin(),file.end(),'/','\\');
        // Resolve through the engine, including BSA files.
        RE::BSResourceNiBinaryStream stream(file.c_str());
        return !stream.good();
    }
    // OSkin can encounter a second skin geometry called FemaleHead. Never
    // hide a FaceGen part, a RaceMenu overlay, a PSQ page or a shared material.
    static void checkShell(Player* p,const FaceBoundary52::Source& face,Geo* g,Key k){
        auto* head=face.mesh;
        if(!head||!g||head==g||!head->name.c_str()||!g->name.c_str()||g->GetAppCulled())return;
        if(!psq::tattoo::equalPathChars(g->name.c_str(),"FemaleHead")||
           !Aura51::contains(head->name.c_str(),"klh_femalehead"))return;
        auto* prop=g->GetGeometryRuntimeData().shaderProperty.get();
        auto* source=head->GetGeometryRuntimeData().shaderProperty.get();
        if(!prop||!source||!prop->material||prop==source||prop->material==source->material||
           prop->material->GetType()!=RE::BSShaderMaterial::Type::kLighting||
           prop->material->GetFeature()!=RE::BSShaderMaterial::Feature::kFaceGenRGBTint)return;
        auto* m=static_cast<RE::BSLightingShaderMaterialBase*>(prop->material);
        const char* path=m->textureSet?m->textureSet->GetTexturePath(RE::BSTextureSet::Textures::kDiffuse):nullptr;
        if(!path||!*path||!m->diffuseTexture||!m->diffuseTexture->name.c_str())return;
        auto skin=[](std::string_view name){
            const auto pos=name.find_last_of("\\/");
            return psq::tattoo::equalPathChars(name.substr(pos==name.npos?0:pos+1),"femalehead.dds");
        };
        auto visible=[](AV* a){
            for(int depth=0;a&&depth<64;++depth,a=a->parent)if(a->GetAppCulled())return false;
            return !a;
        };
        auto* faceRoot=p->GetFaceNodeSkinned();
        const bool primary=faceRoot&&faceRoot->GetObjectByName(head->name)==head;
        const bool protectedPart=ownership.Contains(g)||g->GetExtraData(Name("FOD"))||
            p->GetHeadPartObject(FaceBoundary52::Part::kFace)==g;
        art52::ShellEvidence53 proof{primary,visible(head)&&visible(g),g!=head&&head->name!=g->name,
            g->name==Name("FemaleHead"),true,skin(path)&&skin(m->diffuseTexture->name.c_str()),protectedPart};
        if(!proof.hide())return;
        // The secondary shape belongs to this actor's live 3D only.
        // No slots, base forms, textures or preset data are changed.
        g->SetAppCulled(true);
        SKSE::log::info("[PSQ-ATELIER] extraHead owner={} primary={} secondary={} culled=true",k.owner,head->name.c_str(),g->name.c_str());
    }
    static void inspect(Player* p,const FaceBoundary52::Source& face,Key k,int ms){
        using namespace appearance22::inkNative;
        auto* head=face.mesh;
        auto* property=head->GetGeometryRuntimeData().shaderProperty.get();
        if(!property)return;
        auto* image=property->GetBaseTexture();
        auto* host=p->Get3D(false);
        if(!host)return;
        unsigned heads=0,layers=0,failed=0,quiet=0,seen=0;
        std::array<Geo*,64> overlay{};
        auto visit=[&](auto& self,AV* n,unsigned depth)->void{
            if(!n||depth>48||++seen>8192)return;
            if(auto* g=n->AsGeometry()){
                if(g->GetAppCulled())return;
                if(g!=head&&g->name==Name("FemaleHead"))checkShell(p,face,g,k);
                if(g->name==head->name)++heads;
                else if(layers<overlay.size()&&g->name.c_str()&&
                        psq::tattoo::overlaySlot(g->name.c_str(),"Face")>=0)
                    overlay[layers++]=g;
            }else if(auto* branch=n->AsNode())
                for(auto& c:branch->GetChildren())self(self,c.get(),depth+1);
        };
        visit(visit,host,0);
        if(seen>8192||layers>=overlay.size()||!image||!image->name.c_str()||!image->name.c_str()[0])return;
        for(unsigned i=0;i<layers;++i){
            auto* g=overlay[i];
            auto* prop=g->GetGeometryRuntimeData().shaderProperty.get();
            if(!prop||prop==property||!prop->material||prop->material==property->material||
               prop->material->GetType()!=RE::BSShaderMaterial::Type::kLighting||
               prop->material->GetFeature()!=RE::BSShaderMaterial::Feature::kFaceGenRGBTint)continue;
            auto* m=static_cast<RE::BSLightingShaderMaterialBase*>(prop->material);
            auto* loaded=m->diffuseTexture.get();
            auto* tex=m->textureSet?m->textureSet->GetTexturePath(RE::BSTextureSet::Textures::kDiffuse):nullptr;
            if(!loaded||!loaded->name.c_str()||!tex||!*tex||
               psq::tattoo::sameTexture(tex,loaded->name.c_str())||
               psq::tattoo::sameTexture(tex,image->name.c_str()))continue;
            bool fallback=psq::tattoo::equalPathChars(loaded->name.c_str(),"BSShader_DefNormalMap");
            bool skin=loaded==image||psq::tattoo::sameTexture(loaded->name.c_str(),image->name.c_str());
            if(!fallback&&!skin)continue;
            ++failed;
            if(!legacy&&!modern)continue;
            Entry e(face.key.sex==1,g->name.c_str());
            Access a{p,e,Name(e.node)};
            if(a.hasSet())continue;
            auto stored=a.read(0);
            bool match=stored.kind==Data::Type::String&&psq::tattoo::sameTexture(stored.path,tex);
            bool single=host->GetObjectByName(g->name)==g&&!ownership.Contains(g)&&!prop->effectData;
            for(unsigned j=0;j<layers;++j)if(i!=j){
                auto* other=overlay[j]->GetGeometryRuntimeData().shaderProperty.get();
                if(overlay[j]->name==g->name||other==prop||(other&&other->material==m))single=false;
            }
            const float alpha=m->materialAlpha;
            art52::LayerProof proof{true,single,match,match&&absent(tex),fallback,skin,alpha};
            if(!proof.suppress())continue;
            // Only the live alpha, like the invisible default overlay. Never
            // touch the texture, head, NiOverride database or player preset.
            m->materialAlpha=0.f;
            prop->lastRenderPassState=(std::numeric_limits<std::int32_t>::max)();
            ++quiet;
            SKSE::log::info("[PSQ-ATELIER] faceLayer owner={} slot={} missing={} alpha={:.3f} skin={}",
                k.owner,e.node,stored.path,alpha,skin);
        }
        SKSE::log::info("[PSQ-ATELIER] faceWatch owner={} epoch={} ms={} heads={} layers={} suspect={} suppressed={}",
            k.owner,k.epoch,ms,heads,layers,failed,quiet);
    }
    static void checkpoint(Player* p,Key k,const FaceBoundary52& captured) try {
        if(!captured.armed||!FaceBoundary52::allowed(p)||
            !art52::sameFaceEdit(captured.edit,appearance22::inkCycle.epoch.load()))return;
        auto current=FaceBoundary52::source(p,FaceBoundary52::parts[0]);
        if(current.mesh&&current.key==captured.saved[0].key)inspect(p,current,k,0);
    }catch(const std::exception&){}
    void begin(Key k,uint64_t id) try {
        window={};
        auto* p=Player::GetSingleton();
        if(!FaceBoundary52::allowed(p))return;
        auto face=FaceBoundary52::source(p,FaceBoundary52::parts[0]);
        if(!face.mesh){
            SKSE::log::info("[PSQ-ATELIER] faceWatch owner={} primary unavailable",k.owner);
            return;
        }
        window={id,appearance22::inkCycle.epoch.load(),0};
        if(!window.accepts(id,window.edit))return;
        identity=face.key;root=reinterpret_cast<uintptr_t>(p->Get3D(false));
        key=k;start=Clock::now();
        inspect(p,face,k,0);
        pulse().later(id,window.due[0]);
    }catch(const std::exception&){window={};}
    void follow(uint64_t id) try {
        if(!window.accepts(id,appearance22::inkCycle.epoch.load()))return;
        auto* p=Player::GetSingleton();
        if(!FaceBoundary52::allowed(p))return;
        auto face=FaceBoundary52::source(p,FaceBoundary52::parts[0]);
        if(!face.mesh||face.key!=identity)return;
        // A provider may replace the whole root. Reacquire the same actor,
        // race, head part, sex, topology and weight before inspecting it.
        root=reinterpret_cast<uintptr_t>(p->Get3D(false));
        int elapsed=int(std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now()-start).count());
        if(elapsed>30000)return;
        if(elapsed>=window.due[window.step])inspect(p,face,key,elapsed);
        if(auto delay=window.next(elapsed);delay>0&&id==serial)pulse().later(id,delay);
    }catch(const std::exception&){window={};}
};
static FaceLayers52 lateFace52;
