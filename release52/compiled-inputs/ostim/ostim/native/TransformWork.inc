// Inspection and actor writes run in ordinary game-thread Papyrus natives.
// The caller retains the saved equipment ledger and the canonical quest state.
RE::BGSHeadPart* ReadTransformHead(RE::StaticFunctionTag*, RE::TESNPC* base, bool hair) {
    if (!base || !IsReady(nullptr)) return nullptr;
    const bool overlay = base->HasOverlays();
    auto** parts = overlay ? base->GetBaseOverlays() : base->headParts;
    const auto count = overlay ? base->GetNumBaseOverlays() : unsigned((std::max)(0, int(base->numHeadParts)));
    for (unsigned i = 0; parts && i < count; ++i) {
        auto* part = parts[i];
        if (part && part->type.underlying() == (hair ? 3u : 2u) && !part->IsExtraPart())
            return part;
    }
    return nullptr;
}

// Return -1 on stale owner, 0 for the existing instance-aware equip path,
// 1 for already worn or submitted. Never add an untracked inventory copy.
int SubmitCheckedArmor55(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESObjectARMO* armor,
    RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch, bool busy, bool original, const std::vector<int>* observed) {
    if (!actor || actor != RE::PlayerCharacter::GetSingleton() || !armor || !quest || !IsReady(tag)) return 0;
    auto state = GuardTransformWrite(actor, quest, race, owner, epoch, busy);
    if (state != 1) return state;
    auto* manager = RE::ActorEquipManager::GetSingleton();
    if (!manager) return 0;
    const auto fresh = observed ? std::vector<int>{} : ReadExitArmorState(tag, actor, armor, race, original);
    const auto& live = observed ? *observed : fresh;
    if (live.size() != 2) return 0;
    if (live[0] < 0 || (original && live[1] == 2)) return -1;
    if (live[1] == 1 || (original && live[0] == 0)) return 2;
    if (live[0] != 1) return 0;
    // Enchantments, tempering and custom names may select a specific instance
    // in SKSE's EquipItemEx. Let SKSE handle such originals exactly as before.
    if (original) {
        auto* inv = actor->GetInventoryChanges(true);
        if (!inv || !inv->entryList) return 0;
        for (auto* entry : *inv->entryList) {
            if (!entry || entry->object != armor || !entry->extraLists) continue;
            // live[0] == 1 above. Pass the one actual instance to the equip manager.
            // Multiple or unresolved lists still require the instance-aware fallback.
            RE::ExtraDataList* instance = nullptr;
            for (auto* list : *entry->extraLists) {
                if (!list || instance) return 0;
                instance = list;
            }
            // Empty extraLists denotes a plain copy. EquipObject accepts nullptr.
            manager->EquipObject(actor, armor, instance, 1, nullptr, true, false, false);
            return 1;
        }
    }
    manager->EquipObject(actor, armor, nullptr, 1, nullptr, true, !original, false);
    return 1;
}

int SubmitArmor(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESObjectARMO* armor,
    RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch, bool busy, bool original) {
    return SubmitCheckedArmor55(tag,actor,armor,quest,race,owner,epoch,busy,original,nullptr);
}

// API 9 combines the resolved and submitted results.
int EquipTransformArmor(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESObjectARMO* item,
    RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch, bool busy, bool original) {
    const int result = SubmitArmor(tag, actor, item, quest, race, owner, epoch, busy, original);
    return result == 2 ? 1 : result;
}
int SubmitOriginalArmor(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESObjectARMO* item,
    RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch, bool busy) {
    return SubmitArmor(tag, actor, item, quest, race, owner, epoch, busy, true);
}

int RestoreTransformPools(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest, RE::TESRace* race,
    int owner, int epoch, int poolEpoch, bool busy, std::vector<float> sample, std::vector<float> maxima) {
    if (!actor || actor != RE::PlayerCharacter::GetSingleton() || !IsReady(tag)
        || sample.size() != 6 || maxima.size() != 3) return 0;
    RE::BSTSmartPointer<RE::BSScript::Object> script;
    auto status = GuardTransformWrite(actor, quest, race, owner, epoch, busy, &script);
    if (status != 1) return status;
    auto* pool = script->GetVariable("StatPoolEditEpoch");
    auto* editing = script->GetVariable("StatPoolEditBusy");
    if (!pool || !pool->IsInt() || !editing || !editing->IsBool()) return 0;
    if (pool->GetSInt() != poolEpoch || !editing->GetBool() || actor->IsDead()) return -1;
    auto current = ReadPoolValues(tag, actor);
    if (current.size() != 6 || current[0] <= 0) return -1;
    for (size_t i = 0; i < 3; ++i)
        if (!std::isfinite(maxima[i]) || maxima[i] < 0 || current[i + 3] != sample[i + 3]) return -1;
    constexpr std::array pools{RE::ActorValue::kHealth, RE::ActorValue::kMagicka, RE::ActorValue::kStamina};
    for (size_t i = 0; i < pools.size(); ++i)
        if (maxima[i] > current[i])
            actor->AsActorValueOwner()->RestoreActorValue(pools[i], maxima[i] - current[i]);
    return 1;
}
bool FindBoosterEntries(RE::BGSPerk* perk, std::array<RE::BGSEntryPointFunctionDataOneValue*,7>& entries) {
    if (!perk || perk->perkEntries.size() < entries.size()) return false;
    for (size_t i = 0; i < entries.size(); ++i) {
        auto* entry = perk->perkEntries[i];
        if (!entry || entry->GetType() != RE::PERK_ENTRY_TYPE::kEntryPoint) return false;
        auto* data = static_cast<RE::BGSEntryPointFunctionData*>(entry->GetFunctionData());
        if (!data || data->GetType() != RE::BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA::kOneValue) return false;
        entries[i] = static_cast<RE::BGSEntryPointFunctionDataOneValue*>(data);
    }
    return true;
}
int ApplyTransformBooster(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
    RE::TESRace* race, int owner, int epoch, RE::BGSPerk* perk, float magnitude) {
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton() || !perk ||
        !std::isfinite(magnitude) || perk->perkEntries.size() < 7) return 0;
    const int guard = GuardTransformWrite(actor, quest, race, owner, epoch, true);
    if (guard != 1) return guard;
    std::array<RE::BGSEntryPointFunctionDataOneValue*,7> entries;
    if (!FindBoosterEntries(perk, entries)) return 0;
    for (auto* entry : entries) entry->data = magnitude;
    return 1;
}

// Only a negative inventory result is used as a shortcut. An actual legacy
// item follows the existing unequip/remove and SexLab ownership sequence.
bool NoLegacyArmor(RE::StaticFunctionTag* tag, RE::Actor* actor, std::vector<RE::TESObjectARMO*> retired) {
    if (!IsReady(tag) || !actor || !actor->GetContainer() || retired.size() != 5) return false;
    auto* changes=actor->GetInventoryChanges(true);
    if (!changes || !changes->entryList) return false;
    auto items=actor->GetInventory([&](RE::TESBoundObject& obj) {
        return std::find(retired.begin(),retired.end(),&obj) != retired.end();
    },true);
    for (const auto& [armor,state]:items) if (state.first != 0 || !state.second || state.second->IsWorn()) return false;
    return true;
}
std::vector<RE::TESForm*> ReadTransformArt(RE::StaticFunctionTag* tag, int rank) {
    auto* catalog = RE::TESDataHandler::GetSingleton();
    if (!catalog || !IsReady(tag) || rank < 1 || rank > 10) return {};
    const auto first = 41606u + 2u * (rank - 1);
    constexpr auto plugin = "PSQ PlayerSuccubusQuest.esm";
    return {catalog->LookupForm<RE::TESEffectShader>(first, plugin),
            catalog->LookupForm<RE::TESEffectShader>(first + 1, plugin),
            catalog->LookupForm<RE::TESEffectShader>(42017, plugin),
            catalog->LookupForm<RE::SpellItem>(41636u + rank - 1, plugin),
            catalog->LookupForm<RE::BGSReferenceEffect>(41997, plugin),
            catalog->LookupForm<RE::BGSReferenceEffect>(41998, plugin),
            catalog->LookupForm<RE::BGSReferenceEffect>(42006, plugin),
            catalog->LookupForm<RE::BGSReferenceEffect>(42010, plugin)};
}
