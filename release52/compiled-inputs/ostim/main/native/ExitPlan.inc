// Wire format: ordered originals, null separator, first accessory (or null),
// then the primary forms missing from the saved FormList. An empty return
// requests the existing script path, including its external tail resolver.
std::vector<RE::TESForm*> PlanOriginalRestore(RE::StaticFunctionTag* tag,
    std::vector<RE::TESObjectARMO*> primary, std::vector<RE::TESForm*> snapshot,
    std::vector<RE::TESForm*> protection) {
    if (!IsReady(tag) || primary.size() != 6 || snapshot.size() > 118) return {};
    const auto protectedIDs = Convert(protection);
    const auto saved = Convert(snapshot);
    IDs seen;
    std::vector<RE::TESForm*> plan, missing;
    std::size_t mains = 0;
    auto append = [&](RE::TESForm* form, bool fromPrimary) {
        if (!form || !seen.insert(form->GetFormID()).second) return true;
        auto* armor = form->As<RE::TESObjectARMO>();
        const auto mask = armor ? armor->GetSlotMask().underlying() : 0u;
        if (!fromPrimary && (mask & 1024u) && !protectedIDs.contains(form->GetFormID()))
            return false;
        plan.push_back(form);
        if (mask & 140u) std::swap(plan[mains++], plan.back());
        if (fromPrimary && !saved.contains(form->GetFormID())) missing.push_back(form);
        return true;
    };
    for (auto* item : primary) append(item, true);
    for (auto* item : snapshot) if (!append(item, false)) return {};
    if (plan.size() + missing.size() + 2 > 128) return {};
    auto* firstAccessory = mains < plan.size() ? plan[mains] : nullptr;
    plan.push_back(nullptr);
    plan.push_back(firstAccessory);
    plan.insert(plan.end(), missing.begin(), missing.end());
    return plan;
}

// Match the exact script slot queries when unambiguous. Never guess which
// overlapping armor SKSE would return or cache equipment across frames.
std::vector<RE::TESForm*> ReadProtectedBodySlots(RE::StaticFunctionTag* tag, RE::Actor* actor) {
    const int kind = IsUBEActor(tag, actor);
    if (kind < 0) return {};
    std::vector<RE::TESForm*> result(3, nullptr);
    if (kind == 0) return result;
    auto* changes = actor->GetInventoryChanges(true);
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!changes || !changes->entryList || !data) return {};
    if (const auto* file = data->LookupModByName("UBE_AllRace.esp"); file && file->compileIndex != 0xFF) {
        if (file->IsLight()) return {};
        result[0] = data->LookupForm<RE::TESForm>(500951, "UBE_AllRace.esp");
    }
    std::array<RE::TESObjectARMO*,2> slots{};
    constexpr std::array masks{8388608u, 4194304u};
    for (auto* entry : *changes->entryList) {
        if (!entry || !entry->object || !entry->IsWorn()) continue;
        auto* armor = entry->object->As<RE::TESObjectARMO>();
        if (!armor) continue;
        for (std::size_t i = 0; i < slots.size(); ++i) {
            if (!(armor->GetSlotMask().underlying() & masks[i])) continue;
            if (slots[i] && slots[i] != armor) return {};
            slots[i] = armor;
        }
    }
    for (std::size_t i = 0; i < slots.size(); ++i)
        if (UsesUBEModel(slots[i], false)) result[i + 1] = slots[i];
    return result;
}

// Valid results start with the actor, including the empty pending list.
// Only the caller's used prefix is authoritative. Preserve first-seen order.
std::vector<RE::TESForm*> ReadPendingOriginals(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESRace* race,
    std::vector<RE::TESForm*> previous, std::vector<RE::TESForm*> originals, int used,
    std::vector<RE::TESForm*> protection) {
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton() ||
        (race && actor->GetRace() != race) || used < 0 || static_cast<std::size_t>(used) > originals.size() ||
        previous.size() + used > 127 || !actor->GetContainer()) return {};
    auto* changes = actor->GetInventoryChanges(true);
    if (!changes || !changes->entryList) return {};
    previous.insert(previous.end(), originals.begin(), originals.begin() + used);
    auto wanted = Convert(previous);
    auto items = actor->GetInventory([&](RE::TESBoundObject& obj){ return wanted.contains(obj.GetFormID()); }, true);
    auto seen = Convert(protection);
    std::vector<RE::TESForm*> pending{actor};
    for (auto* form : previous) {
        auto* armor = form ? form->As<RE::TESObjectARMO>() : nullptr;
        if (!armor || !seen.insert(armor->GetFormID()).second) continue;
        auto it = items.find(armor);
        if (it == items.end()) continue;
        const auto& [count, info] = it->second;
        if (!info || count < 0 || (!count && info->IsWorn())) return {};
        if (count > 0 && !info->IsWorn()) pending.push_back(armor);
    }
    return pending;
}

bool PendingOriginalsMatch(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESRace* race,
    std::vector<RE::TESForm*> previous, std::vector<RE::TESForm*> originals, int used,
    std::vector<RE::TESForm*> protection, std::vector<RE::TESForm*> expected) {
    return !expected.empty() && expected.front() == actor &&
        expected == ReadPendingOriginals(tag, actor, race, std::move(previous),
            std::move(originals), used, std::move(protection));
}

// Convert the already-validated API 4 index plan to the exact arrays that
// StorageUtil persists. Both projections use the same published index layout.
std::vector<RE::TESForm*> ProjectPlanForms(RE::StaticFunctionTag* tag, std::vector<RE::TESObjectARMO*> parts,
    std::vector<RE::TESForm*> originals, std::vector<int32_t> plan, bool strip) {
    if (!IsReady(tag) || (parts.size() != 6 && parts.size() != 7) || plan.size() < 3 || plan[0] < 0 || size_t(plan[0]) > parts.size() ||
        plan[1] < 0 || static_cast<std::size_t>(plan[1]) > originals.size() ||
        plan.size() != 3u + plan[0] + plan[1]) return {};
    std::vector<RE::TESForm*> forms;
    const auto start = strip ? 3 + plan[0] : 3;
    const auto length = plan[strip ? 1 : 0];
    for (int i = 0; i < length; ++i) {
        const int index = plan[start + i];
        if (index < 0 || static_cast<std::size_t>(index) >= (strip ? originals.size() : parts.size())) return {};
        auto* form = strip ? originals[index] : static_cast<RE::TESForm*>(parts[index]);
        if (!form) return {};
        forms.push_back(form);
    }
    return forms;
}
