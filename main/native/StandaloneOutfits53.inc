namespace standalone53 {
using Armor = RE::TESObjectARMO;
using Addon = RE::TESObjectARMA;
using Mapping = psq::outfit53::PartitionMap;
constexpr auto female = RE::SEXES::kFemale;
constexpr auto core = "PSQ PlayerSuccubusQuest.esm";
struct AddonSpec {
    unsigned owned, id;
    const char* plugin;
    const char* edid;
    unsigned slots;
    int weight;
    const char* model;
    const char* first;
    std::vector<Mapping> remap;
};
struct ArmorSpec {
    unsigned id;
    const char* edid;
    unsigned slots;
    std::vector<AddonSpec> addons;
};
struct Group { bool required; std::vector<ArmorSpec> alternatives; };
struct PrivateSpec {
    unsigned id, slots;
    int weight;
    const char* model;
    const char* first;
};
struct PartSpec {
    int part;
    unsigned armor;
    bool disabled;
    std::vector<PrivateSpec> built;
    std::vector<Group> groups;
};
struct SetSpec {
    int selection;
    const char* plugin;
    const char* folder;
    std::vector<PartSpec> parts;
};
#include "StandaloneCatalog53.inc"
std::array<std::array<Armor*,6>,9> available{};
std::atomic_bool initialized{false};
std::unordered_map<std::string,bool> modelKinds;

bool Handles(int set) { return (set>=1 && set<=8) || set==100 || set==101; }
Armor* Part(int set,int part) {
    if (!initialized.load() || !Handles(set) || part<0 || part>=6) return nullptr;
    if(set==101)return weilong::part(part);
    return available[set==100 ? 8 : set-1][part];
}
bool AnyPart(int set) {
    for (int p=0;p<6;++p) if (Part(set,p)) return true;
    return false;
}
bool Equal(const char* a,const char* b) { return a && b && !_stricmp(a,b); }
bool StandardPath(const char* path) {
    if (!path || !*path) return false;
    std::string lower(path);
    std::transform(lower.begin(),lower.end(),lower.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
    return lower.find("softbody")==std::string::npos && lower.find("ube")==std::string::npos;
}
bool SameFilename(const char* a,const char* b) {
    return a && *a && b && *b && Equal(std::filesystem::path(a).filename().string().c_str(),
                                      std::filesystem::path(b).filename().string().c_str());
}
bool HasSoftbodyBone(std::string_view data) {
    for (auto pos=data.find("soft_");pos!=data.npos;pos=data.find("soft_",pos+5)) {
        if (pos<4 || pos+6>=data.size() || (data[pos+5]!='l' && data[pos+5]!='r')) continue;
        auto end=pos+6;
        while (end<data.size() && data[end]>='0' && data[end]<='9') ++end;
        // NIF strings carry their byte length immediately before the name.
        std::uint32_t length{};
        std::memcpy(&length,data.data()+pos-4,sizeof(length));
        if (end>pos+6 && length==end-pos) return true;
    }
    return false;
}
using MeshBytes = std::vector<unsigned char>;
#include "Physics049.inc"
using MeshCache = std::map<std::string,MeshBytes,std::less<>>;
const MeshBytes& RawModel(MeshCache& cache,std::string_view model) {
    auto [entry,added]=cache.try_emplace(std::string(model));
    if (added) entry->second=dxOutfit52::Read(model);
    return entry->second;
}
bool StandardModel(std::string_view model,MeshCache* cache=nullptr) {
    if (model.empty()) return false;
    const std::string key(model);
    if (auto found=modelKinds.find(key);found!=modelKinds.end()) return found->second;
    auto bytes=cache?MeshBytes(RawModel(*cache,model)):dxOutfit52::Read(model);
    auto physics=physics049::inspect(key,bytes);
    std::transform(bytes.begin(),bytes.end(),bytes.begin(),[](unsigned char c){
        return static_cast<unsigned char>(c>='A' && c<='Z'?c+32:c);
    });
    const std::string_view data(reinterpret_cast<const char*>(bytes.data()),bytes.size());
    const bool supported=!bytes.empty() && (physics.gt || (data.find("softbody")==std::string_view::npos && !HasSoftbodyBone(data))) &&
        data.find("!ube\\")==std::string_view::npos && data.find("!ube/")==std::string_view::npos ;
    modelKinds.emplace(key,supported);
    return supported;
}
bool HasModels(std::string_view model,int flags,MeshCache* cache=nullptr) {
    if (!StandardModel(model,cache)) return false;
    if (!(flags&2) || model.size()<6 || !Equal(model.data()+model.size()-6,"_1.nif")) return true;
    std::string low(model);
    low[low.size()-5]='0';
    return StandardModel(low,cache);
}
enum class Match { none, filename, path, addonId, armorId };
Match AddonMatch(Addon* addon,const AddonSpec& spec,const RE::TESFile* file) {
    if (!addon || !file || !file->IsFormInMod(addon->GetFormID())) return Match::none;
    if (*spec.edid && Equal(addon->GetFormEditorID(),spec.edid)) return Match::addonId;
    const char* path=addon->bipedModels[female].GetModel();
    if (!path || !*path) return Match::none;
    if (!_stricmp(std::filesystem::path(path).generic_string().c_str(),
                  std::filesystem::path(spec.model).generic_string().c_str())) return Match::path;
    return SameFilename(path,spec.model)?Match::filename:Match::none;
}
Match ArmorMatch(Armor* item,const ArmorSpec& spec,RE::TESDataHandler& data) {
    if (!item) return Match::none;
    if (*spec.edid && Equal(item->GetFormEditorID(),spec.edid)) return Match::armorId;
    Match best=Match::none;
    for (const auto& expected:spec.addons) {
        auto* file=data.LookupModByName(expected.plugin);
        for (auto* addon:item->armorAddons)
            best=(std::max)(best,AddonMatch(addon,expected,file));
    }
    return best;
}
template<class T,class Range,class Score>
T* BestMatch(const Range& candidates,T* preferred,Score score) {
    T* selected=nullptr;
    Match best=Match::none;
    bool tied=false;
    for (auto* candidate:candidates) {
        const auto rank=score(candidate);
        if (rank==Match::none || rank<best) continue;
        if (rank>best) {best=rank;selected=candidate;tied=false;}
        else if (candidate!=selected) {
            tied=true;
            if (candidate==preferred) selected=candidate;
        }
    }
    return tied && (best==Match::filename || selected!=preferred)?nullptr:selected;
}
struct ArmorFallback {
    const RE::TESFile* file;
    std::optional<std::vector<Armor*>> records;
    const std::vector<Armor*>& Get(RE::TESDataHandler& data) {
        if (!records) {
            records.emplace();
            for (auto* armor:data.GetFormArray<Armor>())
                if (armor && file->IsFormInMod(armor->GetFormID())) records->push_back(armor);
        }
        return *records;
    }
};
Armor* ResolveArmor(RE::TESDataHandler& data,const SetSpec& set,const ArmorSpec& spec,
                    ArmorFallback& fallback) {
    auto* item=data.LookupForm<Armor>(spec.id,set.plugin);
    if (item && *spec.edid && Equal(item->GetFormEditorID(),spec.edid)) return item;
    return BestMatch(fallback.Get(data),item,[&](Armor* a){return ArmorMatch(a,spec,data);});
}
Addon* ResolveAddon(RE::TESDataHandler& data,Armor& item,const AddonSpec& spec) {
    auto* known=data.LookupForm<Addon>(spec.id,spec.plugin);
    auto* file=data.LookupModByName(spec.plugin);
    return BestMatch(item.armorAddons,known,[&](Addon* a){return AddonMatch(a,spec,file);});
}
unsigned MappedMask(unsigned mask,const std::vector<Mapping>& remap) {
    unsigned result=mask;
    for (auto [from,to]:remap) if (from>=30 && from<=61 && to>=30 && to<=61 && (mask&(1u<<(from-30)))) {
        result&=~(1u<<(from-30));
        result|=1u<<(to-30);
    }
    return result;
}
std::string CompatibleModel(const char* model,int weight,const std::vector<Mapping>& remap,
                            const SetSpec& set,unsigned owned,bool first,MeshCache* cache) {
    if (!HasModels(model,weight,cache)) return {};
    if (remap.empty()) return model;
    const std::size_t size=std::strlen(model);
    const bool paired=(weight&2) && size>=6 && Equal(model+size-6,"_1.nif");
    std::array<std::vector<unsigned char>,2> bytes;
    std::uint64_t hash=14695981039346656037ull;
    bool changed=false;
    for (int i=paired?0:1;i<=1;++i) {
        std::string source(model);
        if (paired) source[source.size()-5]=static_cast<char>('0'+i);
        bytes[i]=RawModel(*cache,source);
        psq::outfit53::PartitionReport report;
        if (bytes[i].empty() || !psq::outfit53::Remap(bytes[i],remap,&report)) return {};
        changed=changed || report.changed!=0;

    }
    if (!changed) return model;
    for (const auto& mesh:bytes) for (auto b:mesh) { hash^=b; hash*=1099511628211ull; }
    const auto stem=std::format("PSQ\\Runtime\\{}\\{:016x}\\{}{}",set.folder,hash,owned,first?"fp":"");
    for (int i=paired?0:1;i<=1;++i)
        if (!dxOutfit52::Publish(stem+(paired?(i?"_1.nif":"_0.nif"):".nif"),bytes[i])) return {};
    return stem+(paired?"_1.nif":".nif");
}
void CopyAddon(Addon& destination,Addon& source,const AddonSpec& spec,
               const std::string& model,const std::string& first) {
    destination.data=source.data;
    if (spec.weight>=0) destination.data.modelRange[female]=static_cast<std::int8_t>(spec.weight);
    destination.race=source.race;
    destination.additionalRaces=source.additionalRaces;
    destination.footstepSet=source.footstepSet;
    destination.artObject=source.artObject;
    for (unsigned sex=0;sex<2;++sex) {
        destination.skinTextures[sex]=source.skinTextures[sex];
        destination.skinTextureSwapLists[sex]=source.skinTextureSwapLists[sex];
    }
    destination.bipedModels[female].CopyComponent(&source.bipedModels[female]);
    destination.bipedModel1stPersons[female].CopyComponent(&source.bipedModel1stPersons[female]);
    destination.bipedModels[female].SetModel(model.c_str());
    destination.bipedModel1stPersons[female].SetModel(first.c_str());
    destination.SetSlotMask(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(MappedMask(spec.slots,spec.remap)));
}
struct Rendering { std::vector<Addon*> addons; unsigned slots{}; };
bool Eligible(const char* model,int weight,MeshCache* cache=nullptr) {
    if(!model || !*model)return false;
    const auto path=physics049::key(model);
    if(!StandardPath(model) && !(path.starts_with("3ba gt softbody\\") && physics049::pair(path,weight)==physics049::dynamicMesh && physics049::one(path).gt))return false;
    return HasModels(model,weight,cache);
}
// Compare before changing any owned ARMA. Don't trade a complete fitted
// multi-piece outfit for an unrelated optional accessory.
bool PreferSource(RE::TESDataHandler& data,const SetSpec& set,const PartSpec& part,ArmorFallback& fallback) {
    if(part.built.size()!=1 || part.groups.empty() || !part.groups.front().required)return false;
    const auto& fit=part.built.front();
    auto* owned=data.LookupForm<Addon>(fit.id,core);
    if(!owned)return false;
    const int flags=fit.weight<0?owned->data.modelRange[female]:fit.weight;
    if(!HasModels(fit.model,flags) || physics049::pair(fit.model,flags)==physics049::dynamicMesh)return false;
    for(const auto& alt:part.groups.front().alternatives) {
        auto* item=ResolveArmor(data,set,alt,fallback);
        if(!item)continue;
        for(const auto& spec:alt.addons) {
            auto* source=ResolveAddon(data,*item,spec);
            if(!source)continue;
            const int weight=spec.weight<0?source->data.modelRange[female]:spec.weight;
            auto* model=source->bipedModels[female].GetModel();
            if(Eligible(model,weight) && physics049::pair(model,weight)==physics049::dynamicMesh)return true;
            if(Eligible(spec.model,weight) && physics049::pair(spec.model,weight)==physics049::dynamicMesh)return true;
        }
    }
    return false;
}
Rendering Original(RE::TESDataHandler& data,const SetSpec& set,std::span<const Group> groups,
                   ArmorFallback& fallback) {
    Rendering result;
    for (const auto& group:groups) {
        Rendering selected;
        for (const auto& alternative:group.alternatives) {
            auto* item=ResolveArmor(data,set,alternative,fallback);
            if (!item) continue;
            for (const auto& spec:alternative.addons) {
                auto* source=ResolveAddon(data,*item,spec);
                auto* owned=data.LookupForm<Addon>(spec.owned,core);
                if (!source || !owned) continue;
                const int weight=spec.weight<0?source->data.modelRange[female]:spec.weight;
                MeshCache raw;
                auto* cache=spec.remap.empty()?nullptr:&raw;
                const char* current=source->bipedModels[female].GetModel();
                const char* model=Eligible(current,weight,cache)?current:spec.model;
                if(!Equal(model,spec.model) && physics049::pair(model,weight)!=physics049::dynamicMesh &&
                    Eligible(spec.model,weight,cache) && physics049::pair(spec.model,weight)==physics049::dynamicMesh)model=spec.model;
                auto path=CompatibleModel(model,weight,spec.remap,set,spec.owned,false,cache);
                if (path.empty()) continue;
                const char* fp=Equal(current,model)?source->bipedModel1stPersons[female].GetModel():spec.first;
                if (!StandardPath(fp) || !HasModels(fp,weight,cache)) fp=spec.first;
                auto first=*fp?CompatibleModel(fp,weight,spec.remap,set,spec.owned,true,cache):std::string{};
                CopyAddon(*owned,*source,spec,path,first);
                selected.addons.push_back(owned);
                selected.slots|=MappedMask(alternative.slots,spec.remap);
            }
            if (!selected.addons.empty()) break;
        }
        if (selected.addons.empty() && group.required) return {};
        result.addons.insert(result.addons.end(),selected.addons.begin(),selected.addons.end());
        result.slots|=selected.slots;
    }
    return result;
}
Rendering Built(RE::TESDataHandler& data,const SetSpec& set,const PartSpec& part,
                ArmorFallback& fallback,bool& usedOriginal) {
    Rendering result;
    for (unsigned i=0;i<part.built.size();++i) {
        const auto& spec=part.built[i];
        auto* addon=data.LookupForm<Addon>(spec.id,core);
        if (!addon && i==0) return {};
        if (!addon) continue;
        const int weight=spec.weight<0?addon->data.modelRange[female]:spec.weight;
        if (!HasModels(spec.model,weight)) {
            if (i==0) return {};
            // Harry keeps one independently built mesh per accessory. Fill a
            // missing one from its own source, leaving the fitted main piece intact.
            if (set.selection==100 && part.built.size()==part.groups.size()) {
                auto extra=Original(data,set,std::span<const Group>(&part.groups[i],1),fallback);
                if (!extra.addons.empty()) {
                    result.addons.insert(result.addons.end(),extra.addons.begin(),extra.addons.end());
                    result.slots|=extra.slots;
                    usedOriginal=true;
                }
            }
            continue;
        }
        addon->bipedModels[female].SetModel(spec.model);
        addon->bipedModel1stPersons[female].SetModel(*spec.first && HasModels(spec.first,weight)?spec.first:"");
        result.addons.push_back(addon);
        result.slots|=spec.slots;
    }
    return result;
}
void Commit(Armor& proxy,const Rendering& render) {
    proxy.armorAddons.reserve(static_cast<std::uint32_t>(render.addons.size()));
    proxy.armorAddons.clear();
    for (auto* addon:render.addons) proxy.armorAddons.push_back(addon);
    proxy.SetSlotMask(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(render.slots));
}
void Configure() {
    if (initialized.load()) return;
    auto* data=RE::TESDataHandler::GetSingleton();
    if (!data) return;
    const auto start=std::chrono::steady_clock::now();
    unsigned fallbackScans=0;
    for (const auto& set:catalog) {
        auto* file=data->LookupModByName(set.plugin);
        if (!file || file->compileIndex==0xff) continue;
        ArmorFallback records{file,{}};
        bool gtHelena=false;
        for (const auto& part:set.parts) {
            if (part.disabled) continue;
            auto* proxy=data->LookupForm<Armor>(part.armor,core);
            if (!proxy) continue;
            bool usedOriginal=false;
            const bool prefer=PreferSource(*data,set,part,records);
            auto render=prefer?Rendering{}:Built(*data,set,part,records,usedOriginal);
            bool built=!render.addons.empty();
            if (!built) render=Original(*data,set,part.groups,records);
            if(prefer && render.addons.empty()) {
                render=Built(*data,set,part,records,usedOriginal);
                built=!render.addons.empty();
            }
            if(set.selection==2 && !render.addons.empty()){
                // Source and fitted items can come from different MO2 providers.
                // Match only the isolated, weighted PSQ boots to the GT torso.
                auto* piece=render.addons.front();
                auto& model=piece->bipedModels[female];
                const char* raw=model.GetModel();
                if(part.part==0&&raw&&psq::fit04::path(raw,psq::fit04::torso))
                    gtHelena=physics049::pair(raw,2)==physics049::dynamicMesh&&physics049::one(raw).gt;
                if(gtHelena&&part.part==1&&render.addons.size()==1&&raw){
                    const bool owned=piece==data->LookupForm<Addon>(40848,core);
                    const auto flags=piece->data.modelRange[female];
                    const bool plain=physics049::pair(raw,flags)==physics049::plain;
                    const bool matched=psq::fit04::companion(set.selection,part.part,gtHelena,owned,
                        render.slots,flags,raw,plain,[](const char* fileName){return dxOutfit52::Read(fileName);});
                    if(matched)model.SetModel(psq::fit04::upper);
                    SKSE::log::info("[PSQ-FIT] Helena paired={} weighted={} stockPlain={} owned={}",matched,bool(flags&2),plain,owned);
                }
            }
            for(auto* piece:render.addons)
                SKSE::log::info("PSQ physics049 set={} part={} model={} preferSource={}",set.selection,part.part,piece->bipedModels[female].GetModel(),prefer);
            if (render.addons.empty()) {
                SKSE::log::info("PSQ source53 set={} part={} unavailable",set.selection,part.part);
                continue;
            }
            Commit(*proxy,render);
            available[set.selection==100?8:set.selection-1][part.part]=proxy;
            SKSE::log::info("PSQ source53 set={} part={} route={} pieces={} slots={:08X}",set.selection,part.part,
                           built?(usedOriginal?"PSQ-built+original":"PSQ-built"):"original",render.addons.size(),render.slots);
        }
        if (records.records) ++fallbackScans;
    }
    // Old saves can still refer to the original three Ageha items.
    constexpr std::array<int,3> legacyParts{1,0,2};
    for (unsigned i=0;i<legacyParts.size();++i) {
        auto* chosen=available[3][legacyParts[i]];
        auto* legacy=data->LookupForm<Armor>(3461+i,core);
        if (chosen && legacy) {
            Rendering render;
            render.slots=chosen->GetSlotMask().underlying();
            for (auto* addon:chosen->armorAddons) render.addons.push_back(addon);
            Commit(*legacy,render);
        }
    }
    physics049::ube(*data);
    physics049::files.clear();
    physics049::xml.clear();
    modelKinds.clear();
    initialized=true;
    SKSE::log::info("PSQ source53 initialized in {:.3f} ms, fallback armor scans={}",
        std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count(),fallbackScans);
}
}
