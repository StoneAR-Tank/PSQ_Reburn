namespace catalog38 {
using Tag = RE::StaticFunctionTag;
using Quest = RE::TESQuest;
using Armor = RE::TESObjectARMO;
using String = RE::BSFixedString;
using Value = RE::BSScript::Variable;
constexpr int hornLimit = 119;

RE::BGSHeadPart* HairChoice(Tag*,Quest* quest,int choice,int owner,bool busy) {
    auto q=quest ? GameplayQuest(quest) : nullptr;
    auto* active=q ? q->GetVariable("AppearanceOperationId") : nullptr;
    auto* edit=q ? AutoField(q,"AppearanceEditBusy") : nullptr;
    if (!edit && q) edit=q->GetVariable("AppearanceEditBusy");
    if (!active && q) active=AutoField(q,"AppearanceOperationId");
    if (!active || !active->IsInt() || !edit || !edit->IsBool()) return nullptr;
    // Accept an unowned menu read. An owned request must match the active edit.
    if (owner>=0 && (owner!=active->GetSInt() || (busy && !edit->GetBool()))) return nullptr;
    return ResolveHairChoice(nullptr,choice);
}

bool Building(const ScriptObject& q,int revision,int epoch) {
    if (!q) return false;
    auto* ready=q->GetVariable("OptionalHornCatalogReady");
    auto* rev=q->GetVariable("AppearanceCacheRevision");
    auto* load=q->GetVariable("PSQLoadEpoch");
    return ready && ready->IsBool() && !ready->GetBool() && rev && rev->IsInt() &&
        rev->GetSInt()==revision && load && load->IsInt() && load->GetSInt()==epoch;
}

String HornFile(Tag*,Quest* quest,int revision,int epoch,std::vector<String> files,int index,int used) {
    if (!quest || index<0 || index>=hornLimit || size_t(index)>=files.size() ||
        used<0 || used>=hornLimit || !Building(GameplayQuest(quest),revision,epoch)) return {};
    constexpr std::string_view prefix="PSQ/HornOptions/";
    std::string_view file=files[index];
    if (file.size()>=prefix.size() && _strnicmp(file.data(),prefix.data(),prefix.size())==0) return files[index];
    return String(std::string(prefix)+std::string(file));
}

int HornRows(Tag*,int names,int plugins,int forms) {
    return names>0 && names==plugins && names==forms ? (std::min)(names,hornLimit) : 0;
}

Armor* FindHorn(RE::TESDataHandler* data,int id,std::string_view plugin) {
    if (plugin.empty() || id<=0 || id>0xffffff) return nullptr;
    if (id>0xfff) {
        // Prevent a bad local ID from spilling into the next light plugin.
        auto* source=data->LookupModByName(plugin);
        if (!source || source->IsLight()) return nullptr;
    }
    return data->LookupForm<Armor>(id,plugin);
}

int CollectHorns(Tag*,int rows,std::vector<String> names,std::vector<String> plugins,std::vector<int> ids,
                 int used,RE::reference_array<String> outNames,RE::reference_array<String> outKeys) {
    if (rows<0 || rows>hornLimit || used<0 || used>hornLimit ||
        names.size()<size_t(rows) || plugins.size()<size_t(rows) || ids.size()<size_t(rows) ||
        outNames.size()!=hornLimit || outKeys.size()!=hornLimit) return -1;
    auto* data=RE::TESDataHandler::GetSingleton();
    if (!data) return -1;
    for(int i=0;i<rows && used<hornLimit;++i) {
        if (names[i].empty() || !FindHorn(data,ids[i],std::string_view(plugins[i]))) continue;
        auto key=std::format("{}|{}",std::string_view(plugins[i]),ids[i]);
        bool duplicate=std::any_of(outKeys.begin(),outKeys.begin()+used,[&](const String& prior){
            return _stricmp(prior.c_str(),key.c_str())==0;
        });
        if (duplicate) continue;
        outNames[used]=names[i];
        outKeys[used]=String(key);
        ++used;
    }
    return used;
}

bool CommitHorns(Tag*,Quest* quest,int revision,int epoch,int used,std::vector<String> names,std::vector<String> keys) {
    auto q=quest ? GameplayQuest(quest) : nullptr;
    if (!Building(q,revision,epoch) || used<0 || used>hornLimit ||
        names.size()!=hornLimit || keys.size()!=hornLimit) return false;
    auto* data=RE::TESDataHandler::GetSingleton();
    if (!data) return false;
    auto* nameField=q->GetVariable("OptionalHornNames");
    auto* keyField=q->GetVariable("OptionalHornKeys");
    auto* armorField=q->GetVariable("OptionalHornArmors");
    auto* count=q->GetVariable("OptionalHornCount");
    if (!nameField || !keyField || !armorField || !count || !count->IsInt()) return false;
    std::vector<Armor*> armors(hornLimit,nullptr);
    for (int i=0;i<used;++i) {
        // Re-resolve stable identities after provider callbacks. A frame saved
        // while reading files contains no transient absolute load-order ID.
        std::string_view key=keys[i];
        auto split=key.rfind('|');
        if (split==std::string_view::npos || !split || split+1>=key.size() || names[i].empty()) return false;
        int id=0;
        for (char c:key.substr(split+1)) {
            if (c<'0' || c>'9' || id>0xffffff/10) return false;
            id=id*10+c-'0';
        }
        const std::string plugin(key.substr(0,split));
        if (!(armors[i]=FindHorn(data,id,plugin))) return false;
    }
    Value stagedNames,stagedKeys,stagedArmor;
    stagedNames.Pack(names); stagedKeys.Pack(keys); stagedArmor.Pack(armors);
    if (!stagedNames.IsArray() || !stagedKeys.IsArray() || !stagedArmor.IsArray() ||
        !stagedNames.GetArray() || !stagedKeys.GetArray() || !stagedArmor.GetArray()) return false;
    auto array=stagedArmor.GetArray();
    for (int i=0;i<used;++i) {
        auto& v=(*array)[i];
        if (!v.IsObject() || v.Unpack<Armor*>()!=armors[i]) return false;
    }
    if (!Building(q,revision,epoch)) return false;
    *nameField=std::move(stagedNames);
    *keyField=std::move(stagedKeys);
    *armorField=std::move(stagedArmor);
    count->SetSInt(used);
    q->GetVariable("OptionalHornCatalogReady")->SetBool(true);
    return true;
}

int HornCount(Tag*,Quest* quest) {
    auto q=quest ? GameplayQuest(quest) : nullptr;
    auto* ready=q ? q->GetVariable("OptionalHornCatalogReady") : nullptr;
    auto* count=q ? q->GetVariable("OptionalHornCount") : nullptr;
    return ready && ready->IsBool() && ready->GetBool() && count && count->IsInt() ?
        std::clamp(count->GetSInt(),0,hornLimit) : 0;
}
String PartName(Tag*,Quest* quest,int part,int choice) {
    if (choice==100) return String("$PSQ_OutfitHarryTERA");
    if (part==3 && choice>8) {
        int i=choice-9;
        if (i<HornCount(nullptr,quest)) {
            auto names=outfitPlanner28::ArrayField(GameplayQuest(quest),"OptionalHornNames");
            if (names && size_t(i)<names->size() && (*names)[i].IsString()) return String((*names)[i].GetString());
        }
        return String("$PSQ_OutfitUnavailable");
    }
    return String(std::format("$PSQ_OutfitName{}",choice>=1 && choice<=8 ? choice : 4));
}
void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("HairChoice38","PSQAppearance",HairChoice);
    vm->RegisterFunction("HornFile38","PSQAppearance",HornFile);
    vm->RegisterFunction("HornRows38","PSQAppearance",HornRows);
    vm->RegisterFunction("CollectHorns38","PSQAppearance",CollectHorns);
    vm->RegisterFunction("CommitHorns38","PSQAppearance",CommitHorns);
    vm->RegisterFunction("PartName38","PSQAppearance",PartName);
}
}
