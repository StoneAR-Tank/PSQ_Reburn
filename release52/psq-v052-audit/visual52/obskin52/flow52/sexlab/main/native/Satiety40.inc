namespace satiety40 {
using Job = appearance22::Job;
using Actor = RE::Actor;
using Tag = RE::StaticFunctionTag;

// Only contains transient ordering information. Old and new saves continue
// to own their tier and real-time timestamp in the same two StorageUtil keys.
int SessionSeed() {
    return static_cast<int>(std::chrono::steady_clock::now().time_since_epoch().count() & 0x3fffffff);
}
struct Requests {
    int issued{SessionSeed()};
    int invalidThrough{issued};
    int writer{};
    int wanted{1};
    int perkTicket{};
    int modeRequest{};
    int next() {
        if (issued == (std::numeric_limits<int>::max)()) {
            issued = 0;
            reset();
        }
        return ++issued;
    }
    void reset() { invalidThrough = issued; writer = perkTicket = modeRequest = 0; wanted = 1; }
    bool live(int id) const { return id > invalidThrough && id <= issued; }
};
std::mutex requestMutex;
// A saved Papyrus stack can predate this process. Seed request numbers from
// the clock, and invalidate outstanding work on every game/load transition.
Requests requests;

void Reset() {
    std::scoped_lock guard(requestMutex);
    requests.reset();
}
bool Eligible(Job& j, Actor* subject, int epoch) {
    return subject && subject == j.prop<Actor>("PlayerRef") && epoch == j.integer("PSQLoadEpoch") &&
        runtime34::XPEnabled(j);
}
int Begin(Job& j, Actor* subject, int epoch) {
    if (!Eligible(j, subject, epoch)) return 0;
    std::scoped_lock guard(requestMutex);
    return requests.modeRequest ? 0 : requests.next();
}
// The first element is the tier for this caller. The second authorizes a
// provider write. Even an unchanged tier is reconciled when the clock expires.
std::vector<int> Plan(Job& j, Actor* subject, int epoch, int id, int saved, float now, float last) {
    if (!Eligible(j, subject, epoch) || !std::isfinite(now)) return {1, 0};
    std::scoped_lock guard(requestMutex);
    if (!requests.live(id)) return {1, 0};
    if (id < requests.writer) return {requests.wanted, 0};
    // StorageUtil versions which erase integer zero have no physical key for
    // a low tier. A completed timestamp and its live perk identify that case.
    if (saved == -1 && last >= 0.f) {
        auto* data = RE::TESDataHandler::GetSingleton();
        auto* low = data ? data->LookupForm<RE::BGSPerk>(45082, outfitPerks38::core) : nullptr;
        if (low && subject->HasPerk(low)) saved = 0;
    }
    const int fresh = runtime34::RefreshXPTier(j, saved, now, last);
    if (fresh < 0) return {saved, 0};
    requests.writer = id;
    requests.wanted = fresh;
    requests.perkTicket = outfitPerks38::BeginSatiety(nullptr, fresh);
    return {fresh, 1};
}
bool Owns(Job& j, Actor* subject, int epoch, int id) {
    if (!Eligible(j, subject, epoch)) return false;
    std::scoped_lock guard(requestMutex);
    return requests.live(id) && id == requests.writer;
}
bool Apply(Job& j, Actor* subject, int epoch, int id, int written, int persisted) {
    if (!Eligible(j, subject, epoch)) return false;
    std::scoped_lock guard(requestMutex);
    if (!requests.live(id) || id != requests.writer || written != requests.wanted || !requests.perkTicket)
        return false;
    if (persisted == -1 && written == 0) persisted = 0;
    if (persisted != requests.wanted) return false;
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!data) return false;
    auto* hungry = data->LookupForm<RE::BGSPerk>(45082, outfitPerks38::core);
    auto* full = data->LookupForm<RE::BGSPerk>(45083, outfitPerks38::core);
    if (!hungry || !full) return false;
    const int ticket = std::exchange(requests.perkTicket, 0);
    if (!outfitPerks38::AcceptSatiety(requests.wanted, ticket, persisted)) return false;
    outfitPerks38::SyncPair(*subject, hungry, full, persisted, true);
    return true;
}
float Result(Job& j, Actor* subject, int epoch, int id, int tier) {
    if (!Eligible(j, subject, epoch)) return 1.f;
    std::scoped_lock guard(requestMutex);
    if (!requests.live(id)) return 1.f;
    return runtime34::XPMultiplier(nullptr, id < requests.writer ? requests.wanted : tier);
}
float PublicResult(Tag* tag, RE::TESQuest* quest, Actor* subject, int epoch, int id, int tier) {
    // Bind returns a default-constructed value if the saved quest disappeared
    // between calls. A failed binding must still award normal experience.
    const float result = runtime34::Bind<Result>::Call(tag, quest, subject, epoch, id, tier);
    return result > 0.f ? result : 1.f;
}
// Transformation already owns a native job. Dispatch just the external
// provider operations; the job runner revalidates ownership after each one.
appearance22::Task Refresh(Job& j) {
    auto* subject = j.actor;
    const int id = Begin(j, subject, j.epoch);
    if (!id) co_return 1;
    const appearance22::String tierKey("PSQ_SatiationXPTier"), clockKey("PSQ_SatiationXPCheck");
    try {
        appearance22::TideBatch inputs;
        inputs.add(j.global("StorageUtil", "GetIntValue", j.form(), tierKey, -1));
        inputs.add(j.global("Utility", "GetCurrentRealTime"));
        inputs.add(j.global("StorageUtil", "GetFloatValue", j.form(), clockKey, -10.f));
        auto snapshot=inputs.issue(j);snapshot.provider=appearance22::String("satiety.inputs");
        co_await snapshot;
        const auto& saved=inputs[0];const auto& time=inputs[1];const auto& last=inputs[2];
        if (!j.current()||!inputs.ok()||!saved.IsInt() || !time.IsFloat() || !last.IsFloat()) co_return 1;
        auto plan = Plan(j, subject, j.epoch, id, saved.GetSInt(), time.GetFloat(), last.GetFloat());
        if (!plan[1] || !Owns(j, subject, j.epoch, id)) co_return 1;
        auto written = co_await j.global("StorageUtil", "SetIntValue", j.form(), tierKey, plan[0]);
        if (!written.IsInt() || !Owns(j, subject, j.epoch, id)) co_return 1;
        auto stored = co_await j.global("StorageUtil", "GetIntValue", j.form(), tierKey, -1);
        if (stored.IsInt() && Apply(j, subject, j.epoch, id, written.GetSInt(), stored.GetSInt()))
            co_await j.global("StorageUtil", "SetFloatValue", j.form(), clockKey, time.GetFloat());
    } catch (const std::exception& e) {
        SKSE::log::warn("PSQ satiety refresh skipped: {}", e.what());
    }
    co_return 1;
}
// Called before changing or clearing either saved key. Invalidates even a
// same-mode re-selection, which also resets the XP cache in older versions.
int SetMode(Job& j, Actor* subject, int epoch, int mode) {
    if (epoch != j.integer("PSQLoadEpoch") || subject != j.prop<Actor>("PlayerRef")) return 0;
    if (ChangeGameplayMode(nullptr, j.quest, 0, mode) < 0) return 0;
    std::scoped_lock guard(requestMutex);
    requests.reset();
    requests.modeRequest = requests.next();
    return requests.modeRequest;
}
bool ModeStep(Job& j, Actor* subject, int epoch, int id, bool finish) {
    if (epoch != j.integer("PSQLoadEpoch") || subject != j.prop<Actor>("PlayerRef")) return false;
    std::scoped_lock guard(requestMutex);
    if (!requests.live(id) || requests.modeRequest != id) return false;
    if (finish) {
        if (!runtime34::SatietyMode(j) && subject) {
            const int ticket = outfitPerks38::BeginSatiety(nullptr, 1);
            outfitPerks38::SyncPerks(j, subject, 1, -1, epoch, ticket);
        }
        j.field("SatiationLastAttributeRefresh").SetFloat(-10.f);
        requests.modeRequest = 0;
    }
    return true;
}
void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("BeginSatietyXP40", "PSQAppearance", runtime34::Bind<Begin>::Call);
    vm->RegisterFunction("PlanSatietyXP40", "PSQAppearance", runtime34::Bind<Plan>::Call);
    vm->RegisterFunction("OwnsSatietyXP40", "PSQAppearance", runtime34::Bind<Owns>::Call);
    vm->RegisterFunction("ApplySatietyXP40", "PSQAppearance", runtime34::Bind<Apply>::Call);
    vm->RegisterFunction("SatietyXPResult40", "PSQAppearance", PublicResult);
    vm->RegisterFunction("SetSatietyMode40", "PSQAppearance", runtime34::Bind<SetMode>::Call);
    vm->RegisterFunction("StepSatietyMode40", "PSQAppearance", runtime34::Bind<ModeStep>::Call);
}
}
