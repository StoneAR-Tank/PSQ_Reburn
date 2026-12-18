// The list from Papyrus Extender retains its original enumeration order. When
// it is empty or unavailable the original script enumerates slots 30..61.
std::vector<RE::TESForm*> BuildOutfitSnapshot(bool partial, RE::Actor* actor,
    std::vector<RE::TESForm*> worn, std::vector<RE::TESForm*> protectedItems, RE::TESObjectARMO* discarded) {
    if (!IsReady(nullptr) || !actor || actor != RE::PlayerCharacter::GetSingleton()) return {};
    auto* changes = actor->GetInventoryChanges(true);
    if (!changes || !changes->entryList) return {};
    std::array<RE::TESForm*, 32> slots{};
    std::array<bool, 32> ambiguous{};
    for (auto* entry : *changes->entryList) {
        if (!entry || !entry->object || !entry->IsWorn()) continue;
        auto* armor = entry->object->As<RE::TESObjectARMO>();
        if (!armor) continue;
        auto mask = armor->GetSlotMask().underlying();
        while (mask) {
            auto& slot = slots[std::countr_zero(mask)];
            if (slot && slot != armor) {
                if (!partial || worn.empty()) return {};
                ambiguous[std::countr_zero(mask)] = true;
            } // ambiguous stack: use SKSE's exact legacy lookup
            slot = armor;
            mask &= mask - 1;
        }
    }
    std::vector<RE::TESForm*> snapshot;
    for (auto i : {7, 2, 3, 14, 15, 10, 22}) snapshot.push_back(ambiguous[i] ? static_cast<RE::TESForm*>(actor) : slots[i]);
    if (worn.empty()) worn.assign(slots.begin(), slots.end());
    auto seen = Convert(protectedItems);
    if (discarded) seen.insert(discarded->GetFormID());
    for (auto* form : worn) {
        if (form && form->IsArmor() && seen.insert(form->GetFormID()).second)
            snapshot.push_back(form);
    }
    return snapshot;
}

std::vector<RE::TESForm*> ReadOutfitSnapshot(RE::StaticFunctionTag*, RE::Actor* actor, std::vector<RE::TESForm*> worn,
    std::vector<RE::TESForm*> protection, RE::TESObjectARMO* tail) {
    return BuildOutfitSnapshot(false, actor, std::move(worn), std::move(protection), tail);
}

std::vector<RE::TESForm*> ReadTransformSnapshot(RE::StaticFunctionTag*, RE::Actor* actor, std::vector<RE::TESForm*> worn,
    std::vector<RE::TESForm*> protection, RE::TESObjectARMO* tail) {
    return BuildOutfitSnapshot(true, actor, std::move(worn), std::move(protection), tail);
}

psq::equipment::Item DescribeArmor(RE::TESObjectARMO* armor) {
    if (!armor) return {};
    return {armor->GetFormID(), armor->GetSlotMask().underlying(), armor->IsLightArmor() || armor->IsHeavyArmor()};
}

std::vector<std::int32_t> PlanOutfitDifference(RE::StaticFunctionTag*, std::vector<RE::TESObjectARMO*> parts,
    std::vector<bool> enabled, std::vector<RE::TESForm*> originals, std::vector<RE::TESForm*> protectedItems,
    bool replaceHead, bool hideAccessories, bool diagnostics) {
    if (!IsReady(nullptr) || (parts.size() != 6 && parts.size() != 7 && !(parts.size()==8 && dsr52::active(RE::PlayerCharacter::GetSingleton()))) || enabled.size() != parts.size()) return {};
    std::vector<psq::equipment::Item> selected(parts.size());
    for (std::size_t i = 0; i < selected.size(); ++i)
        if (enabled[i]) selected[i] = DescribeArmor(parts[i]);
    std::vector<psq::equipment::Item> items;
    items.reserve(originals.size());
    for (auto* form : originals) items.push_back(DescribeArmor(form ? form->As<RE::TESObjectARMO>() : nullptr));
    std::vector<std::uint32_t> protection;
    for (auto* form : protectedItems) if (form) protection.push_back(form->GetFormID());
    return psq::equipment::Plan(selected, items, protection, enabled[1], replaceHead, hideAccessories, diagnostics);
}
