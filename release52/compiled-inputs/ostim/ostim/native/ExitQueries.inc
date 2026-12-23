// Constructed inside one read-only confirmation pass, after its last equip.
// Never survives a write, a yield, or a retry. Keyed copies still use their receipts.
class ArmorConfirmation55 {
    RE::Actor* player;
    RE::TESRace* race;
    const std::vector<RE::TESForm*>& items;
    std::optional<RE::TESObjectREFR::InventoryItemMap> inventory;
public:
    ArmorConfirmation55(RE::Actor* actor, RE::TESRace* expected, const std::vector<RE::TESForm*>& plan)
        : player(actor), race(expected), items(plan) {}
    void invalidate() { inventory.reset(); }
    bool scanned() const { return inventory.has_value(); }
    std::vector<int> read(RE::TESObjectARMO* armor) {
        if (race && player->GetRace()!=race) return {-1,0};
        if (!inventory) {
            auto* changes=player->GetInventoryChanges(true);
            if (!changes || !changes->entryList || !player->GetContainer()) return {};
            std::unordered_set<RE::TESForm*> requested(items.begin(),items.end());
            inventory.emplace(player->GetInventory([&](RE::TESBoundObject& object){
                return requested.contains(&object);
            },true));
        }
        auto found=inventory->find(armor);
        if(found==inventory->end())return {0,0};
        const auto& [count,entry]=found->second;
        if(!entry || count<0)return {};
        const bool worn=entry->IsWorn();
        if(worn && !count)return {};
        return {count,worn?1:0};
    }
};
// Ordinary (main-thread) Papyrus native. No actor or inventory state is retained.
// A missing result requests the original Papyrus path. Negative count cancels
// an operation started for a different race. The second value describes wear.
std::vector<std::int32_t> ReadExitArmorState(RE::StaticFunctionTag* tag, RE::Actor* actor,
    RE::TESObjectARMO* armor, RE::TESRace* expectedRace, bool inspectSlots) {
    if (!actor || !armor || actor != RE::PlayerCharacter::GetSingleton() || !IsReady(tag)) return {};
    if (expectedRace && actor->GetRace() != expectedRace) return {-1, 0};
    auto state = ReadArmorState(tag, actor, armor);
    if (state.empty() || !inspectSlots || !state[0] || state[1]) return state;
    const auto mask = armor->GetSlotMask().underlying();
    auto* changes = actor->GetInventoryChanges(true);
    if (!changes || !changes->entryList) return {};
    for (auto* e : *changes->entryList) {
        if (!e || !e->object || !e->IsWorn()) continue;
        auto* other = e->object->As<RE::TESObjectARMO>();
        if (other == armor) return {}; // inconsistent entry: use engine lookups
        if (other && (other->GetSlotMask().underlying() & mask)) {
            state[1] = 2;
            break;
        }
    }
    return state;
}
