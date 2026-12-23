int GuardTransformWrite(RE::Actor* actor, RE::TESQuest* quest, RE::TESRace* race,
    int owner, int epoch, bool busy, RE::BSTSmartPointer<RE::BSScript::Object>* bound = nullptr) {
    // Read-only callers can omit both the actor and the race. A required
    // race must never dereference an omitted or no longer active player.
    if (!quest || (race && (!actor || actor!=RE::PlayerCharacter::GetSingleton()))) return 0;
    auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
    auto* handles = vm ? vm->GetObjectHandlePolicy() : nullptr;
    RE::BSTSmartPointer<RE::BSScript::Object> script;
    if (!handles || !vm->FindBoundObject(handles->GetHandleForObject(quest->GetFormType(), quest),
        "playersuccubusquestscript", script) || !script) return 0;
    auto* operation = script->GetVariable("::AppearanceOperationId_var");
    auto* load = script->GetVariable("PSQLoadEpoch");
    auto* editing = script->GetVariable("::AppearanceEditBusy_var");
    if (!operation || !operation->IsInt() || !load || !load->IsInt() || !editing || !editing->IsBool())
        return 0;
    if (operation->GetSInt() != owner || load->GetSInt() != epoch || (busy && !editing->GetBool())
        || (race && race != actor->GetRace())) return -1;

    if (bound) *bound = script;
    return 1;
}

enum class LedgerResult : std::int32_t {
    fallback = 0, temporary = 1, borrowed = 2, stale = -1
};

// Only a matching live quest operation may change player inventory. No pointer
// or work item survives the native call (including across save/load).
int ReleaseExitArmor(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESObjectARMO* armor,
    RE::TESRace* race, RE::TESQuest* quest, int owner, int epoch, bool busy, int baseline, int added) {
    using enum LedgerResult;
    if (!quest || !actor || actor != RE::PlayerCharacter::GetSingleton() || !armor || !IsReady(tag))
        return int(fallback);
    int valid = GuardTransformWrite(actor, quest, race, owner, epoch, busy);
    if (valid != 1) return valid;
    const auto before = ReadArmorState(tag, actor, armor);
    if (before.size() != 2) return int(fallback);
    if (baseline == 0 && added == 1) {
        if (before[0] == 0) return int(temporary);
        if (before[0] != 1) return int(fallback);
        actor->RemoveItem(armor, 1, RE::ITEM_REMOVE_REASON::kRemove, nullptr, nullptr);
        // Retire this claim on a confirmed removal. Never remove a replacement copy.
        auto after = ReadArmorState(tag, actor, armor);
        return after.size() == 2 && after[0] == 0 ? int(temporary) : 3;
    }
    if (baseline > 0 && added == 0) {
        if (!before[1]) return int(borrowed);
        auto* manager = RE::ActorEquipManager::GetSingleton();
        if (!manager || before[0] != 1) return int(fallback);
        manager->UnequipObject(actor, armor, nullptr, 1, nullptr, false, false, false, true);
        auto after = ReadArmorState(tag, actor, armor);
        return after.size() == 2 && !after[1] ? int(borrowed) : int(fallback);
    }
    return int(fallback);
}

// Check all submitted main pieces against the same post-equip inventory view.
// 1 = worn or no longer owned, 0 = retry, -1 = indeterminate. Empty = unavailable.
std::vector<int32_t> ConfirmExitMain(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESRace* race,
    std::vector<RE::TESForm*> pending) {
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton() ||
        (race && race != actor->GetRace()) || pending.empty() || pending.size() > 128) return {};
    auto* changes = actor->GetInventoryChanges(true);
    if (!changes || !changes->entryList || !actor->GetContainer()) return {};
    auto wanted = Convert(pending);
    auto items = actor->GetInventory([&](RE::TESBoundObject& obj) { return wanted.contains(obj.GetFormID()); }, true);
    std::vector<int32_t> result;
    result.reserve(pending.size());
    for (auto* form : pending) {
        auto* armor = form ? form->As<RE::TESObjectARMO>() : nullptr;
        auto it = items.find(armor);
        if (!armor || it == items.end()) { result.push_back(1); continue; }
        auto& [count, info] = it->second;
        if (!info || count < 0 || (!count && info->IsWorn())) result.push_back(-1);
        else result.push_back(count == 0 || info->IsWorn() ? 1 : 0);
    }
    return result;
}
