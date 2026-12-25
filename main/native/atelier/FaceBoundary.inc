// Snapshot plain values only. This object is owned by the current visual
// session. No extra update loop, saved state, expression or slider writes.
// SE 1.5.97 and AE 1.6.1170 IDs checked against SKSE GameData.h/.cpp.
struct FaceBoundary52 {
    using Part=RE::BGSHeadPart::HeadPartType;
    using Fod=RE::BSFaceGenBaseMorphExtraData;
    using Point=RE::NiPoint3;
    using Key52=psq::atelier::FaceKey;
    struct Source {
        Key52 key{};
        RE::BSDynamicTriShape* mesh{};
        Fod* neutral{};
        std::span<const Point> values()const{
            return neutral?std::span<const Point>(neutral->vertexData,key.count):std::span<const Point>{};
        }
    };
    struct Record {
        Key52 key{};
        std::vector<Point> saved;
        uintptr_t shape{},tint{};
    };
    static constexpr std::array parts{Part::kFace,Part::kEyes,Part::kEyebrows,Part::kMisc};
    std::array<Record,parts.size()> saved{};
    unsigned snapshots{},checked{},repaired{},repainted{},ignored{};
    std::uint64_t edit{};
    bool armed{};
    void discard(){
        armed=false;settleAt=-1.f;
        saved={};snapshots=checked=repaired=repainted=ignored=0;
    }
    float settleAt{-1.f};
    static bool allowed(Player* p){
        if(!p||p!=Player::GetSingleton()||p->IsDead()||!p->Is3DLoaded()||!p->Get3D(false)||
           !p->GetFaceNodeSkinned()||!p->GetActorBase()||!p->GetRace())return false;
        auto* ui=RE::UI::GetSingleton();
        return ui&&!ui->IsMenuOpen(RE::RaceSexMenu::MENU_NAME);
    }
    static Source source(Player* p,Part part){
        auto* base=p->GetActorBase();
        auto* head=base->GetCurrentHeadPartByType(part);
        if(!head||head->type!=part||head->formEditorID.empty())return {};
        auto* g=p->GetHeadPartObject(part);
        auto* tri=g?g->AsDynamicTriShape():nullptr;
        // A body or overlay named FemaleHead must never become the reference head.
        if(part==Part::kFace&&(!tri||tri->name!=head->formEditorID)){
            auto* node=p->GetFaceNodeSkinned();
            auto* actual=node?node->GetObjectByName(head->formEditorID):nullptr;
            auto* geo=actual?actual->AsGeometry():nullptr;
            tri=geo?geo->AsDynamicTriShape():nullptr;
        }
        if(!tri||tri->name!=head->formEditorID||ownership.Contains(tri))return {};
        if(part==Part::kMisc&&!Aura51::contains(tri->name.c_str(),"mouth"))return {};
        auto* shader=tri->GetGeometryRuntimeData().shaderProperty.get();
        if(!shader||!shader->material||shader->material->GetType()!=RE::BSShaderMaterial::Type::kLighting)return {};
        if(part==Part::kFace&&shader->material->GetFeature()!=RE::BSShaderMaterial::Feature::kFaceGen)return {};
        auto count=unsigned(tri->GetTrishapeRuntimeData().vertexCount);
        Key52 key{base->GetFormID(),p->GetRace()->GetFormID(),head->GetFormID(),count,int(base->GetSex()),base->weight};
        if(!key.valid())return {};
        Source result{key,tri,nullptr};
        auto* extra=tri->GetExtraData(Name("FOD"));
        auto* fod=extra?netimmerse_cast<Fod*>(extra):nullptr;
        // The two counts have different meanings. Require exact agreement.
        if(fod&&fod->modelVertexCount==count&&fod->vertexCount==count&&fod->vertexData&&
           readable52(fod->vertexData,count*sizeof(Point)))result.neutral=fod;
        return result;
    }
    static uintptr_t tint(const Source& s){
        if(!s.mesh)return 0;
        auto* prop=s.mesh->GetGeometryRuntimeData().shaderProperty.get();
        if(!prop||!prop->material||prop->material->GetFeature()!=RE::BSShaderMaterial::Feature::kFaceGen)return 0;
        return reinterpret_cast<uintptr_t>(static_cast<RE::BSLightingShaderMaterialFacegen*>(prop->material)->tintTexture.get());
    }
    static void redraw(RE::NiAVObject* object){
        using Fn=std::uint32_t(*)(RE::NiAVObject*);
        static REL::Relocation<Fn> update{REL::RelocationID(26458,27044)};
        update(object);
    }
    static void tints(){
        using Fn=std::uint32_t(*)();
        static REL::Relocation<Fn> update{REL::RelocationID(51521,52396)};
        update();
    }
    bool take(Player* p){
        const auto stamp=appearance22::inkCycle.epoch.load();
        if(armed&&art52::sameFaceEdit(edit,stamp)&&allowed(p))return true;
        discard();
        if((stamp&1u)||!allowed(p))return false;
        edit=stamp;
        for(size_t i=0;i<parts.size();++i){
            auto row=source(p,parts[i]);
            if(!row.mesh)continue;
            auto& dst=saved[i];dst.key=row.key;
            dst.shape=reinterpret_cast<uintptr_t>(row.mesh);
            if(!i)dst.tint=tint(row);
            if(!row.neutral)continue;
            auto a=row.values();
            dst.saved.assign(a.begin(),a.end());snapshots|=1u<<i;
        }
        return armed=saved[0].key.valid()&&art52::sameFaceEdit(edit,appearance22::inkCycle.epoch.load());
    }
    // Only the very short window of our hair change is allowed to restore
    // unshared neutral data. A provider checkpoint only verifies and re-tints.
    void inspect(Player* p,Key k,const char* operation,bool hair,bool refresh){
        if(!armed)return;
        if(!allowed(p)||!art52::sameFaceEdit(edit,appearance22::inkCycle.epoch.load())){discard();return;}
        auto primary=source(p,parts[0]);
        if(!primary.mesh||primary.key!=saved[0].key){armed=false;return;}
        unsigned delta=0,restored=0,swapped=0;
        bool tintChanged=tint(primary)!=saved[0].tint;
        for(size_t i=0;i<parts.size();++i){
            auto& before=saved[i];
            if(before.saved.empty())continue;
            auto now=i?source(p,parts[i]):primary;
            const auto bit=1u<<i;
            auto difference=art52::compareFace<Point>(before.key,now.key,before.saved,now.values());
            if(difference==art52::FaceDiff::Unknown){ignored|=bit;continue;}
            checked|=bit;
            const bool reattached=reinterpret_cast<uintptr_t>(now.mesh)!=before.shape;
            if(reattached)swapped|=bit;
            if(difference==art52::FaceDiff::Changed){
                delta|=bit;
                if(!hair||!art52::sameFaceEdit(edit,appearance22::inkCycle.epoch.load())||now.neutral->GetRefCount()!=1||
                   !readable52(now.neutral->vertexData,now.key.count*sizeof(Point),true)){ignored|=bit;continue;}
                std::copy(before.saved.begin(),before.saved.end(),now.neutral->vertexData);
                restored|=bit;
            }
            if((restored&bit)||(hair&&reattached))redraw(now.mesh);
            before.shape=reinterpret_cast<uintptr_t>(now.mesh);
        }
        repaired|=restored;
        if(restored||tintChanged||(refresh&&(swapped&1u))){
            tints();++repainted;
            if(allowed(p))saved[0].tint=tint(source(p,parts[0]));
        }
        SKSE::log::info("[PSQ-ATELIER] faceCheck owner={} epoch={} step={} part={:08X} neutral={:02X} compared={:02X} reattached={:02X} delta={:02X} restored={:02X} skipped={:02X} tints={}",
            k.owner,k.epoch,operation,saved[0].key.part,snapshots,checked,swapped,delta,restored,ignored,repainted);
    }
};
