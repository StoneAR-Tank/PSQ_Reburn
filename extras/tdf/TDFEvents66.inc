namespace psqTdf66 {
using Actor = RE::Actor;
using Tag = RE::StaticFunctionTag;
constexpr float radius = 2048.0f; // BB_TDFEnhanced_ScannerInitQuest alias distance.
constexpr const char* eventName = "PSQTDFCandidatesChanged";
struct Snapshot {
    RE::FormID cell{};
    std::vector<RE::FormID> actors;
    bool operator==(const Snapshot&) const = default;
};

std::mutex stateMutex;
Snapshot roster;
std::unordered_map<RE::FormID, std::string> writtenNames;
std::atomic_bool listening{false};
std::atomic_uint expectedEvent{0};
std::atomic_uint nextEvent{0};

bool Nearby(Actor* actor, Actor* player) {
    return actor && player && actor != player && !actor->IsDead() &&
        !actor->IsDisabled() && actor->GetDistance(player) <= radius;
}

// This only decides when to ask the original quest to refill its aliases.
bool NeedsRefill(Tag*, bool force, bool rotate) {
    listening = true;
    auto* player = RE::PlayerCharacter::GetSingleton();
    auto* world = RE::TES::GetSingleton();
    auto* cell = player ? player->GetParentCell() : nullptr;
    if (!world || !cell || !player->Is3DLoaded()) return force;
    Snapshot current{cell->GetFormID(), {}};
    world->ForEachReferenceInRange(player, radius, [&](RE::TESObjectREFR* ref) {
        auto* actor = ref ? ref->As<Actor>() : nullptr;
        if (Nearby(actor, player)) current.actors.push_back(actor->GetFormID());
        return RE::BSContainer::ForEachResult::kContinue;
    });
    auto& ids = current.actors;
    std::sort(ids.begin(), ids.end());
    ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
    std::scoped_lock lock(stateMutex);
    const bool changed = force || roster != current || (rotate && ids.size() > 16);
    if (changed) roster = std::move(current);
    return changed;
}

std::string Name(Actor* actor) {
    const char* name = actor->GetDisplayFullName();
    return name ? name : "";
}
bool NameNeedsWrite(Actor* actor) {
    const auto name = Name(actor);
    std::scoped_lock lock(stateMutex);
    const auto it = writtenNames.find(actor->GetFormID());
    return it == writtenNames.end() || it->second != name;
}
void RememberName(Tag*, Actor* actor) {
    if (!actor) return;
    auto name = Name(actor);
    std::scoped_lock lock(stateMutex);
    if (writtenNames.size() >= 1024) writtenNames.clear();
    writtenNames.insert_or_assign(actor->GetFormID(), std::move(name));
}

void QueueEvent() {
    auto* tasks = SKSE::GetTaskInterface();
    if (!listening || !tasks || expectedEvent) return;
    unsigned free = 0;
    const auto ticket = ++nextEvent;
    if (!expectedEvent.compare_exchange_strong(free, ticket)) return;
    tasks->AddTask([ticket] {
        auto pending = ticket;
        if (!expectedEvent.compare_exchange_strong(pending, 0) || !listening) return;
        if (auto* events = SKSE::GetModCallbackEventSource()) {
            const SKSE::ModCallbackEvent update{eventName, "", 0.0f, nullptr};
            events->SendEvent(&update);
        }
    });
}

struct CandidateEvents : RE::BSTEventSink<RE::BGSActorCellEvent>, RE::BSTEventSink<RE::TESObjectLoadedEvent> {
    RE::BSEventNotifyControl ProcessEvent(const RE::BGSActorCellEvent* event,
        RE::BSTEventSource<RE::BGSActorCellEvent>*) override {
        if (event && event->flags == RE::BGSActorCellEvent::CellFlag::kEnter) QueueEvent();
        return RE::BSEventNotifyControl::kContinue;
    }
    RE::BSEventNotifyControl ProcessEvent(const RE::TESObjectLoadedEvent* event,
        RE::BSTEventSource<RE::TESObjectLoadedEvent>*) override {
        if (listening && event && event->loaded && !expectedEvent) {
            auto* actor = RE::TESForm::LookupByID<Actor>(event->formID);
            if (Nearby(actor, RE::PlayerCharacter::GetSingleton())) QueueEvent();
        }
        return RE::BSEventNotifyControl::kContinue;
    }
} candidateEvents;

void Listen(RE::ScriptEventSourceHolder* events) {
    events->AddEventSink<RE::TESObjectLoadedEvent>(&candidateEvents);
    if (auto* player = RE::PlayerCharacter::GetSingleton()) {
        player->AsBGSActorCellEventSource()->AddEventSink(&candidateEvents);
    }
}
void Reset() {
    listening = false;
    expectedEvent = 0;
    std::scoped_lock lock(stateMutex);
    roster = {};
    writtenNames.clear();
}
void StopListening(Tag*) { listening = false; expectedEvent = 0; }
void Bind(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("StopListening", "PSQTDFCompat039", StopListening);
    vm->RegisterFunction("NeedsRefill", "PSQTDFCompat039", NeedsRefill);
    vm->RegisterFunction("RememberName", "PSQTDFCompat039", RememberName);
}
}
