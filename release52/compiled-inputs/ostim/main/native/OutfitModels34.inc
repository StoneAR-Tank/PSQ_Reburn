struct OutfitSource {
    int id;
    const char* plugin;
    const char* folder;
    std::vector<uint32_t> forms;
    std::vector<const char*> physics;
};
struct ModelChange {
    uint32_t id;
    int outfit;
    const char* fallbackThird;
    const char* externalThird;
    const char* fallbackFirst;
    const char* externalFirst;
};
#include "OutfitData34.inc"
bool SourceReady(Tag*,int outfit) {
    if (standalone53::Handles(outfit)) return standalone53::AnyPart(outfit);
    auto* data=RE::TESDataHandler::GetSingleton();
    auto source=std::find_if(std::begin(outfitSources),std::end(outfitSources),[outfit](auto& s){return s.id==outfit;});
    if (!data || source==std::end(outfitSources) || !outfitPlanner28::Loaded(*data,source->plugin)) return false;
    for (auto id:source->forms) if (!data->LookupForm<RE::TESObjectARMO>(id,source->plugin)) return false;
    constexpr std::array ordinary{"cuirass","boots","gloves","horns","tail","wings"};
    constexpr std::array harry{"Corset","Collar","Garter","Panty","Boots","Stockings","Gauntlets","Tail"};
    auto check=[&](const char* part) {
        std::string stem=std::format("Data/meshes/PSQ/ExternalOutfits/{}/{}",source->folder,part);
        for (auto suffix:{"_0.nif","_1.nif",".tri"}) if (!external33::HasResource((stem+suffix).c_str())) return false;
        return true;
    };
    if (outfit==100) {
        for (auto part:harry) if (!check(part)) return false;
        for (unsigned id=45056;id<45062;++id)
            if (!data->LookupForm<RE::TESObjectARMO>(id,"PSQ PlayerSuccubusQuest.esm")) return false;
    } else {
        for (int part=0;part<int(ordinary.size());++part)
            if (!outfitPlanner28::MissingPart42(outfit,part) && !check(ordinary[part])) return false;
    }
    for (auto path:source->physics) if (!external33::HasResource(path)) return false;
    return true;
}
int AddonIndex(uint32_t id) {
    if (id>=3455 && id<=3457) return id-3455;
    if (id<40834 || id>40922) return -1;
    auto offset=id-40834,part=offset%12;
    return (part<=4 && part%2==0)?static_cast<int>(3+offset/12*3+part/2):-1;
}
using Addon=RE::TESObjectARMA;
auto AddonCache(Job& j) {
    auto cache=outfitPlanner28::ArrayField(j.q,"PSQOutfitAddonCache");
    if (!cache || cache->size()<27) {
        RE::BSScript::Variable packed;
        packed.Pack(std::vector<Addon*>(27,nullptr));
        if (!packed.IsArray() || !packed.GetArray() || packed.GetArray()->size()!=27) return decltype(cache){};
        auto fresh=packed.GetArray();
        if (cache) for (unsigned i=0;i<cache->size();++i) (*fresh)[i]=(*cache)[i];
        j.field("PSQOutfitAddonCache")=std::move(packed);
        cache=fresh;
    }
    return cache;
}
template<typename Cache>
void WriteModel(RE::TESDataHandler& data,Cache& cache,uint32_t id,int outfit,const char* third,const char* first) {
    // Standalone models and composed armatures are resolved from winning resources at
    // DataLoaded. Save normalization and legacy setters must not overwrite them.
    if (standalone53::Handles(outfit)) return;
    int index=AddonIndex(id);
    auto* slot=index>=0 ? &(*cache)[index] : nullptr;
    auto* addon=slot && slot->IsObject() && slot->GetObject()?slot->template Unpack<Addon*>():nullptr;
    if (!addon) {
        addon=data.LookupForm<Addon>(id,"PSQ PlayerSuccubusQuest.esm");
        if (!addon) return;
        if (slot) slot->Pack(addon);
    }
    auto update=[](auto& model,const char* path) {
        const char* old=model.GetModel();
        if (_stricmp(old?old:"",path)) model.SetModel(path);
    };
    update(addon->bipedModels[RE::SEXES::kFemale],third);
    if (first[0] || outfit==100) update(addon->bipedModel1stPersons[RE::SEXES::kFemale],first);
}
bool ModelOwner(Job& j,int owner,bool busy,int epoch) {
    return epoch==j.integer("PSQLoadEpoch") && owner==j.integer("AppearanceOperationId") && (!busy || j.flag("AppearanceEditBusy"));
}
bool NormalizeModels(Job& j,int owner,bool busy,int epoch,std::vector<bool> sources) {
    if (!ModelOwner(j,owner,busy,epoch) || j.flag("PSQOutfitModelsNormalized")) return true;
    auto* data=RE::TESDataHandler::GetSingleton();
    auto cache=AddonCache(j);
    if (!data || !cache || sources.size()!=9) return false;
    auto start=std::chrono::steady_clock::now();
    for (auto& row:modelChanges) {
        bool external=row.outfit==100?sources[8]:row.outfit!=8 && sources[row.outfit-1];
        WriteModel(*data,cache,row.id,row.outfit,external?row.externalThird:row.fallbackThird,
                   external?row.externalFirst:row.fallbackFirst);
    }
    j.field("PSQOutfitModelsNormalized").SetBool(true);
    SKSE::log::info("PSQ outfit model normalization: {} addon records, {:.3f} ms",std::size(modelChanges),
        std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
    return true;
}
bool SetModel(Job& j,int id,int outfit,String third,String first,int owner,bool busy,int epoch) {
    if (!ModelOwner(j,owner,busy,epoch)) return true;
    auto* data=RE::TESDataHandler::GetSingleton();
    auto cache=AddonCache(j);
    if (!data || !cache) return false;
    WriteModel(*data,cache,id,outfit,third.empty()?"":third.c_str(),first.empty()?"":first.c_str());
    return true;
}
