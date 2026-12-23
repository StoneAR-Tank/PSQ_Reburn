// Main-thread Papyrus queries. Inventory mutations and their saved ownership
// ledger stay with the quest. Unavailable/ambiguous results use the old path.
std::vector<float> ReadTransformBases(RE::StaticFunctionTag*, RE::Actor* actor) {
    if (!IsReady(nullptr) || !actor || actor != RE::PlayerCharacter::GetSingleton()) return {};
    std::vector<float> result;
    for (auto av : {RE::ActorValue::kHealth, RE::ActorValue::kMagicka, RE::ActorValue::kStamina, RE::ActorValue::kCarryWeight}) {
        const float base = actor->AsActorValueOwner()->GetBaseActorValue(av);
        if (!std::isfinite(base)) return {};
        result.push_back(base);
    }
    return result;
}

std::vector<int32_t> ReadArmorState(RE::StaticFunctionTag*, RE::Actor* actor, RE::TESObjectARMO* armor) {
    if (!IsReady(nullptr) || !actor || actor != RE::PlayerCharacter::GetSingleton() || !armor) return {};
    auto* inv = actor->GetInventoryChanges(true);
    if (!inv || !inv->entryList || !actor->GetContainer()) return {};
    auto items = actor->GetInventory([armor](RE::TESBoundObject& entry) { return &entry == armor; }, true);
    auto found = items.find(armor);
    if (found == items.end()) return {0, 0};
    const auto& [count, entry] = found->second;
    if (!entry || count < 0) return {};
    bool worn = entry->IsWorn();
    if (worn && count == 0) return {};
    return {count, worn ? 1 : 0};
}

// Diagnostics only. A token identifies one operation and one load. No game
// pointer survives a callback. No polling, waiting, or equipment requests.
class PrimaryEquipEvents final : public RE::BSTEventSink<RE::TESEquipEvent> {
    using Clock = std::chrono::steady_clock;
    struct Watch {
        RE::FormID item{};
        Clock::time_point start{};
        float sinceEntry{};
        float observed{-1.0f};
    };
    std::array<Watch, 2> slots{};
    std::mutex mutex;
    int32_t owner{-1}, load{-1};
public:
    void Clear() {
        std::scoped_lock guard(mutex);
        owner = load = -1;
        slots = {};
    }
    void Arm(int32_t operation, int32_t epoch, size_t slot, RE::FormID item, float elapsed) {
        std::scoped_lock guard(mutex);
        if(slot==0)timeline49::Watch(operation,epoch,item);
        if (owner != operation || load != epoch) {
            slots = {};
            owner = operation;
            load = epoch;
        }
        slots[slot] = {item, Clock::now(), elapsed, -1.0f};
    }
    RE::BSEventNotifyControl ProcessEvent(const RE::TESEquipEvent* event,
            RE::BSTEventSource<RE::TESEquipEvent>*) override {
        if(event && event->actor && event->actor.get()==RE::PlayerCharacter::GetSingleton() && RE::TESForm::LookupByID<RE::TESObjectARMO>(event->baseObject)){
            morph54::event(event->equipped,event->baseObject);
            appearance22::TattooGearChanged();
        }
        if (event && event->equipped && event->actor && event->actor.get() == RE::PlayerCharacter::GetSingleton()) {
            std::scoped_lock guard(mutex);
            timeline49::Equipped(event->baseObject);
            for (auto& slot : slots) {
                if (slot.item && slot.item == event->baseObject && slot.observed < 0.0f)
                    slot.observed = slot.sinceEntry + std::chrono::duration<float>(Clock::now() - slot.start).count();
            }
        }
        return RE::BSEventNotifyControl::kContinue;
    }
    std::vector<float> Finish(int32_t operation, int32_t epoch) {
        std::scoped_lock guard(mutex);
        if (operation != owner || epoch != load) return {};
        std::vector<float> result{slots[0].observed, slots[1].observed};
        slots = {};
        owner = load = -1;
        return result;
    }
};
PrimaryEquipEvents primaryEvents;
bool sinkRegistered{};
void WatchPrimaryEquip(RE::StaticFunctionTag*, int32_t owner, int32_t load, int32_t slot, RE::TESObjectARMO* item, float elapsed) {
    if (IsReady(nullptr) && sinkRegistered && item && slot >= 0 && slot < 2)
        primaryEvents.Arm(owner, load, static_cast<size_t>(slot), item->GetFormID(), elapsed);
}
std::vector<float> TakePrimaryEquipTimes(RE::StaticFunctionTag*, int32_t owner, int32_t load) {
    return primaryEvents.Finish(owner, load);
}
