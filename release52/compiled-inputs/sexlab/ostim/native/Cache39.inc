namespace cache39 {
using Job = appearance22::Job;
using Armor = RE::TESObjectARMO;

bool Current(Job& j, int owner, bool busy) {
    return owner < 0 || (owner == j.integer("AppearanceOperationId") &&
                         (!busy || j.flag("AppearanceEditBusy")));
}

// The quest handle requests the compatible provider path. None is a valid empty slot.
RE::TESForm* CachedPart(RE::StaticFunctionTag*, RE::TESQuest* quest, int selection,
                        int part, int owner, bool busy) {
    if (outfitPlanner28::MissingPart42(selection,part)) return nullptr;
    if (!quest || part < 0 || part >= 6) return nullptr;
    Job j;
    j.q = GameplayQuest(quest);
    if (!j.q) return quest;
    try {
        if (!Current(j,owner,busy)) return nullptr;
        auto* data = RE::TESDataHandler::GetSingleton();
        int family = IsUBEActor(nullptr,j.prop<RE::Actor>("PlayerRef"));
        if (!data || family < 0) return quest;
        if (!selection) selection = 4;
        if (family == 1)
            return outfitPlanner28::Lookup(*data,outfitPlanner28::catalog::Catalog(true,selection,part));
        if (standalone53::Handles(selection)) return standalone53::Part(selection,part);
        if (selection == 100)
            return part == 3 || part == 5 ? nullptr : data->LookupForm<Armor>(45056+part,outfitPerks38::core);
        if (part == 3 && selection > 8) {
            if (!j.flag("OptionalHornCatalogReady")) return quest;
            return outfitPlanner28::Choice(*data,j.q,false,selection,part);
        }
        if (selection < 1 || selection > 8) return nullptr;
        auto cache = outfitPlanner28::ArrayField(j.q,"TransformOutfitCache");
        if (!cache || cache->size() != 48) {
            appearance22::Value packed;
            packed.Pack(std::vector<Armor*>(48,nullptr));
            auto replacement = packed.IsArray() ? packed.GetArray() : nullptr;
            if (!replacement || replacement->size()!=48) return quest;
            if (cache) for (unsigned i=0;i<(std::min)(cache->size(),48u);++i)
                (*replacement)[i]=(*cache)[i];
            j.field("TransformOutfitCache") = std::move(packed);
            cache = replacement;
        }
        unsigned index = (selection-1)*6+part;
        auto& slot = (*cache)[index];
        if (auto* saved = outfitPlanner28::AsArmor(&slot)) return saved;
        auto* item = data->LookupForm<Armor>(40835+2*index,outfitPerks38::core);
        if (item) slot.Pack(item);
        return item;
    } catch (const std::exception&) { return quest; }
}

RE::TESForm* ResolvePart(RE::StaticFunctionTag*, RE::TESQuest* quest, Armor* item, int part, bool readSelection) {
    if (!quest) return nullptr;
    Job j;
    j.q=GameplayQuest(quest);
    if (!j.q) return quest;
    try {
        if (readSelection) {
            if (part<0 || part>=6) return nullptr;
            item=j.prop<Armor>(outfitPlanner28::pieceFields[part]);
        }
        if (item && (part==5 || part<0) && outfitPlanner28::IndependentWing(j.q,item)) return item;
        int family=IsUBEActor(nullptr,j.prop<RE::Actor>("PlayerRef"));
        auto* data=RE::TESDataHandler::GetSingleton();
        if (family<0 || !data) return quest;
        if (part<0) return family==0 ? item : nullptr;
        if (part>=6) return nullptr;
        if (!item && (!family || part>=5)) return nullptr;
        // Unknown external armor and missing masters keep the provider's own compatibility rules.
        if (item) {
            auto slot=outfitPlanner28::Identify(*data,item);
            if (!slot.selection) return quest;
            auto record=outfitPlanner28::catalog::Catalog(slot.ube,slot.selection,slot.part);
            if (!record.requiredPlugin.empty() && !outfitPlanner28::Loaded(*data,record.requiredPlugin)) return quest;
        }
        return outfitPlanner28::Normalize(*data,j.q,family==1,item,part,
            !item && runtime34::PartSelected(j,part),outfitPlanner28::ArrayField(j.q,"TransformPartSources"));
    } catch (const std::exception&) { return quest; }
}

bool Clear(Job& j, int owner, bool busy) {
    return !Current(j,owner,busy) || appearance22::ClearAppliedBody37(j.q);
}

bool Matches(Job& j, float weight, int owner, bool busy) {
    if (!Current(j,owner,busy) || !j.flag("AppliedTransformBodyValid") ||
        j.field("AppliedTransformBodyWeight").GetFloat()!=weight ||
        RE::BSFixedString(j.field("AppliedTransformBodyName").GetString())!=
        RE::BSFixedString(j.field("TransformPresetName").GetString())) return false;
    int revision = j.integer("AppearanceCacheRevision");
    if (j.integer("AppliedTransformBodyRevision")==revision) return true;
    constexpr std::array suffixes{"Sliders","Low","High","BaseLow","BaseHigh"};
    unsigned count=0;
    for (auto suffix:suffixes) {
        auto left = outfitPlanner28::ArrayField(j.q,(std::string("AppliedTransformBody")+suffix).c_str());
        auto right = outfitPlanner28::ArrayField(j.q,(std::string("TransformBody")+suffix).c_str());
        bool names = std::string_view(suffix)=="Sliders";
        if (!left || !right || right->empty()) return false;
        if (names) count=right->size();
        if (left->size()!=count || right->size()!=count) return false;
        for (unsigned i=0;i<count;++i) {
            const auto& a=(*left)[i]; const auto& b=(*right)[i];
            if (names) {
                if (!a.IsString() || !b.IsString() || RE::BSFixedString(a.GetString())!=RE::BSFixedString(b.GetString())) return false;
            } else if (!a.IsFloat() || !b.IsFloat() || a.GetFloat()!=b.GetFloat()) return false;
        }
    }
    j.field("AppliedTransformBodyRevision").SetSInt(revision);
    return true;
}
void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("CachedPart39","PSQAppearance",CachedPart);
    vm->RegisterFunction("ResolvePart39","PSQAppearance",ResolvePart);
    vm->RegisterFunction("ClearBodyReceipt39","PSQAppearance",runtime34::Bind<Clear>::Call);
    vm->RegisterFunction("BodyMatches39","PSQAppearance",runtime34::Bind<Matches>::Call);
}
}
