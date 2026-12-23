// One local BodySlide build lacks its BODYTRI link. Never replace a game file,
// ARMA, actor root or a provider's own tag. The metadata lives only for the
// synchronous RaceMenu call on the player's verified third-person copy.
namespace royal50 {
inline constexpr auto label="BODYTRI";
inline constexpr auto curve="PSQ\\SmoothMorph\\RoyalCurve.tri";
static Ref<RE::NiExtraData> tag;
static void warm() try {
    if(tag || !morphRace50::api ||
       !external33::HasResource("Data/meshes/PSQ/SmoothMorph/RoyalCurve.tri") ||
       !external33::HasResource("Data/meshes/PSQ/SmoothMorph/RoyalTag.nif"))return;
    Ref<Node> data;
    if(RE::BSModelDB::Demand("PSQ\\SmoothMorph\\RoyalTag.nif",data,{})!=RE::BSResource::ErrorCode::kNone||!data)return;
    auto* extra=netimmerse_cast<RE::NiStringExtraData*>(data->GetExtraData(Name(label)));
    if(!extra||!extra->value||!m50::equal(extra->value,curve))return;
    tag.reset(extra);
    SKSE::log::info("[PSQ-MORPH] private Royal TRI ready (untagged matching player clones only)");
}catch(const std::exception& e){SKSE::log::warn("[PSQ-MORPH] optional Royal tag {}",e.what());}

struct Inspect {
    unsigned matches{},visited{};
    Name key{label};
    bool check(AV* object,unsigned depth=0) {
        if(!object||++visited>128||depth>12||object->HasExtraData(key))return false;
        if(auto* shape=object->AsTriShape()){
            const auto& geo=shape->GetTrishapeRuntimeData();
            auto bit=m50::royalPart(object->name.c_str(),geo.vertexCount,geo.triangleCount);
            if(!bit||(matches&bit))return false;
            matches|=bit;
        }else if(auto* node=object->AsNode()){
            for(const auto& child:node->GetChildren())
                if(child&&!check(child.get(),depth+1))return false;
        }
        return true;
    }
};
// Preflight is strictly read-only. Only a synchronous body draw may borrow
// the temporary metadata. Never call AddExtraData merely to test a clone.
static AV* candidate(Player* p){
        if(!p||!tag)return nullptr;
        const auto& rig=p->GetBiped(false);
        if(!rig)return nullptr;
        auto& part=rig->objects[2]; // body slot 32
        auto* av=part.partClone.get();
        if(!av||!part.item||part.item==p->GetSkin()||!part.item->As<RE::TESObjectARMO>()||
           !part.addon||av==p->Get3D(false)||!av->AsNode())return nullptr;
        auto* model=part.part?part.part->GetModel():nullptr;
        if(!model||!*model)model=part.addon->bipedModels[RE::SEXES::kFemale].GetModel();
        if(!m50::royalModel(model))return nullptr;
        Inspect scan;
        return scan.check(av)&&(scan.matches&15u)==15u ? av : nullptr;
}
struct Borrow {
    Ref<AV> clone;
    Borrow(const Borrow&)=delete;
    Borrow& operator=(const Borrow&)=delete;
    explicit Borrow(Player* p){
        auto* av=candidate(p);
        if(!av)return;
        if(av->AddExtraData(tag.get()))clone.reset(av);
    }
    ~Borrow(){
        if(!clone)return;
        // A rebind cannot make this operation touch the replacement clone.
        for(std::uint16_t i=0;i<clone->GetExtraDataSize();++i)
            if(clone->GetExtraDataAt(i)==tag.get()){clone->RemoveExtraDataAt(i);break;}
    }
};
}
