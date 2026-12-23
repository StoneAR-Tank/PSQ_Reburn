namespace satiety29 {
using Job = appearance22::Job;

// Inspect the live spells as well as the quest receipts. A save load, a dispel,
// a changed MCM choice or a level-up must not be hidden by an old receipt.
bool ShoutCurrent(Job& j, int rank) {
    if (!j.flag("RankShoutAbilityMigrated")) return false;
    auto* a = j.prop<RE::SpellItem>("RankShoutAbilityA");
    auto* b = j.prop<RE::SpellItem>("RankShoutAbilityB");
    if (!a || !b) return false;
    const float desired = j.flag("EnableRankShoutCooldownBonus") ? psq::rules::ShoutReduction(rank) : 0.f;
    const bool hasA = j.actor->HasSpell(a), hasB = j.actor->HasSpell(b);
    return j.field("AppliedRankShoutCooldownReduction").GetFloat() == desired &&
        (desired > 0.f ? hasA != hasB : !hasA && !hasB);
}

bool DisplayCurrent(Job& j, float percent) {
    auto* a = j.prop<RE::SpellItem>("EnergyDisplayAbilityA");
    auto* b = j.prop<RE::SpellItem>("EnergyDisplayAbilityB");
    return a && b && j.field("AppliedEnergyDisplayPercent").GetFloat() == percent &&
        j.actor->HasSpell(a) != j.actor->HasSpell(b);
}

bool LegacySatiation(Job& j) {
    for (const char* field : {"SuccubusSatiatySpellA", "SuccubusSatiatySpellB", "SuccubusSatiatySpellC"}) {
        auto* spell = j.prop<RE::SpellItem>(field);
        if (spell && j.actor->HasSpell(spell)) return true;
    }
    return false;
}

bool WingCurrent(Job& j) {
    if (j.flag("PSQJumpHeightOwned") || j.flag("PSQJumpHeightYielded")) return false;
    if (!j.flag("WingflightBridgeReady")) return true;
    // At both finish stages the appearance still owns the actor. The normal
    // unlock path publishes the idle policy after it releases that ownership.
    const int policy = j.flag("UninstallPrepared") ? 0 : 1;
    if (!j.flag("AppearanceEditBusy") || j.integer("WingflightPublishedPolicy") != policy ||
        j.integer("WingflightPublishedKey") != 0) return false;
    auto* settings = RE::GameSettingCollection::GetSingleton();
    auto* height = settings ? settings->GetSetting("fJumpHeightMin") : nullptr;
    if (!height || height->GetType() != RE::Setting::Type::kFloat) return false;
    const float base = height->GetFloat();
    const float ratio = std::clamp(j.field("WingMaxJumpHeight").GetFloat() / (base > 0.f ? base : 76.f), 0.1f, 10.f);
    return std::abs(ratio - j.field("WingflightPublishedJump").GetFloat()) < 0.001f;
}

struct Timer {
    using Clock = std::chrono::steady_clock;
    bool enabled;
    Clock::time_point previous;
    explicit Timer(bool on) : enabled(on), previous(on ? Clock::now() : Clock::time_point{}) {}
    double lap() {
        if (!enabled) return 0;
        const auto now = Clock::now();
        const double elapsed = std::chrono::duration<double, std::milli>(now - previous).count();
        previous = now;
        return elapsed;
    }
};
}

namespace appearance22 {
Job::Request Await31(Job& j,int ticket);
Task RefreshTransformSatietyCore(Job& j) {
    auto* trace=j.fx ? j.fx->GetVariable("TraceStageTimings") : nullptr;
    const bool entryDetails=j.flag("IsHenshined") && (j.diagnostics ||
        (trace && trace->IsBool() && trace->GetBool()));
    satiety29::Timer timer(j.diagnostics || entryDetails);
    if (j.field("MaxEnergy").GetFloat() <= 0.f) {
        auto* experience=j.prop<RE::TESGlobal>("SuccubusEXP");
        if (experience && std::isfinite(experience->value)) {
            const float cap=EnergyCapacity(nullptr,experience->value);
            j.field("MaxEnergy").SetFloat(cap);
            j.field("EnergyConsumption").SetFloat(cap*j.field("EnergyConsumptionPerMax").GetFloat()/100.f);
        } else co_await j.method(j.q, "RefreshEnergyCapacity");
    }
    auto* active = j.prop<RE::TESGlobal>("PlayerIsSuccubus");
    auto* energy = j.prop<RE::TESGlobal>("SuccubusEnergy");
    auto* rankGlobal = j.prop<RE::TESGlobal>("SuccubusRank");
    const float capacity = j.field("MaxEnergy").GetFloat();
    if (!active || !energy || !rankGlobal || !std::isfinite(capacity) || capacity <= 0.f ||
        !std::isfinite(energy->value) || !std::isfinite(rankGlobal->value)) co_return -1;
    if (active->value != 1.f) co_return 1;
    const auto rank = [&] { return static_cast<int>(std::clamp(rankGlobal->value, 0.f, 10.f)); };
    const float clamped = std::clamp(energy->value, 0.f, capacity);
    // Use the existing engine writer for actual changes, including its save bookkeeping.
    if (energy->value != clamped) co_await j.engine(energy, "GlobalVariable", "SetValue", clamped);
    if (auto* hunger = j.prop<RE::SpellItem>("SuccubusStarvation")) {
        const bool want = energy->value <= 0 && j.flag("EnableStarvation");
        if (want && !j.actor->HasSpell(hunger)) j.actor->AddSpell(hunger);
        else if (!want && j.actor->HasSpell(hunger)) j.actor->RemoveSpell(hunger);
    }
    const double energyMs = timer.lap();

    // Keep the original pending/generation protocol. The owned final refill
    // consumes pending entry work and the exit path keeps current pool values.
    entry23::SyncBonus(nullptr, j.actor, j.quest, j.owner, j.epoch, -1, false, false, false);
    const double bonusMs = timer.lap();
    const bool shoutNeeded = !satiety29::ShoutCurrent(j, rank());
    if (shoutNeeded) co_await j.method(j.q, "UpdateRankShoutCooldownBonus");
    const double shoutMs = timer.lap();

    const float max = j.field("MaxEnergy").GetFloat();
    const float ratio = max > 0.f ? std::clamp(energy->value / max, 0.f, 1.f) : 0.f;
    const float percent = ratio * 100.f;
    const bool displayNeeded = !satiety29::DisplayCurrent(j, percent);
    if (displayNeeded && !RefreshDisplay37(j,percent)) co_await j.method(j.q, "UpdateEnergyDisplay", ratio);
    auto* anim = j.prop<RE::TESGlobal>("AnimationEnergyPercent");
    if (!anim) co_await j.method(j.q, "UpdateAnimationEnergyPercent", ratio);
    else if (anim->value != percent) co_await j.engine(anim,"GlobalVariable","SetValue",percent);
    const double displayMs = timer.lap();
    // One clamped ratio, with a single paint claim. Let the independent bar
    // and XP provider run while the paint is waiting for NiOverride. The
    // terminal receipt is consumed before applying movement or releasing edits.
    const auto paintEvent=TattooEventStamp();
    const bool detached18=j.current()&&j.flag("AppearanceEditBusy")&&!j.flag("AppearanceRecoveryPending")&&
        !j.flag("AppearanceRecoveryInProgress")&&!j.flag("UninstallPrepared")&&!j.flag("UninstallCleanupBusy");
    if(detached18)DeferTattooPaint(j.quest->GetFormID());
    const int ink=detached18?1:StartJob(nullptr,j.actor,j.quest,nullptr,j.owner,j.epoch,true,paint,false,ratio,{},false,0,j.fx,{},0,true);
    if(ink==-2)QueueSatietyPaint(nullptr,j.quest);
    if(!j.current())co_return -1;
    std::exception_ptr providerFailure;
    bool legacy=false;
    double widgetMs=0.,xpMs=0.;
    try {
        // The widget owns visibility, style and palette, even when the ratio is unchanged.
        auto& bar = j.field("SEBU");
        if(bar.IsObject()&&bar.GetObject()){
            auto update=j.method(bar.GetObject(),"UpdateEnergyBar",ratio);
            auto completion=std::make_shared<TideBatch::Results>();completion->pending=1;
            Callback cb{new TideBatch::Sink(completion,0)};
            if(!update.submit(cb))co_await j.method(bar.GetObject(),"UpdateEnergyBar",ratio);
        }
        widgetMs = timer.lap();
        legacy = satiety29::LegacySatiation(j);
        if (!legacy) {
            co_await satiety40::Refresh(j);
            // A compatibility callback may attach a legacy spell while the XP
            // provider runs; never clear a pending migration on its behalf.
            legacy = satiety29::LegacySatiation(j);
        }
        xpMs = timer.lap();
    } catch(const std::exception&) {providerFailure=std::current_exception();}
    int painted=(detached18||ink==-2)?1:-1;
    if(ink>=2){
        if(PendingForPump(ink,j.owner,j.epoch))co_await Await31(j,-ink);
        painted=Poll(nullptr,ink,j.quest,j.owner,j.epoch);
    }
    if(!j.current())co_return -1;
    if(painted<0){
        DeferAfterTattooDraw(j.quest->GetFormID(),paintEvent);
        KickSatietyPaint();
    }
    const double tattooMs=timer.lap(); // Remaining wait, not total painting cost.
    if(providerFailure)std::rethrow_exception(providerFailure);
    legacy=legacy||satiety29::LegacySatiation(j);
    bool movementNeeded=false;
    if (legacy) {
        co_await j.method(j.q, "RefreshSatiationAttributes", ratio);
    } else {
        j.field("SatiationRefreshPending").SetBool(false);
        const float speed = active->value == 1.f ?
            psq::rules::RankSpeed(rank(), j.flag("IsHenshined")) : 0.f;
        auto* data = RE::TESDataHandler::GetSingleton();
        auto* movement = data ? data->LookupForm<RE::SpellItem>(41647, "PSQ PlayerSuccubusQuest.esm") : nullptr;
        movementNeeded = !movement || j.flag("UninstallPrepared") || j.flag("UninstallCleanupBusy") ||
            !j.flag("AppliedMovementValid") || j.field("AppliedMovementBonus").GetFloat() != speed ||
            j.actor->HasSpell(movement) != (speed != 0.f);
        if (movementNeeded && !RefreshMovement37(j,movement,speed)) co_await j.method(j.q,"RefreshManagedMovement",speed);
    }
    const double attributesMs = timer.lap();
    const bool wingNeeded = !satiety29::WingCurrent(j);
    if (wingNeeded) runtime34::UpdateJump(j);
    const double flightMs = timer.lap();
    if (entryDetails)
        transformCaller::Report(std::format("[PSQ-PERF] enter.satiety36 owner={} epoch={} energyMs={:.1f} bonusMs={:.1f} shoutMs={:.1f} displayMs={:.1f} widgetMs={:.1f} paintWaitMs={:.1f} xpMs={:.1f} movementOrLegacyMs={:.1f} legacy={} flightMs={:.1f}",
            j.owner,j.epoch,energyMs,bonusMs,shoutMs,displayMs,widgetMs,tattooMs,xpMs,attributesMs,legacy,flightMs),0);
    if (j.diagnostics)
        SKSE::log::info("[PSQ-PERF] finish.satiety29 owner={} epoch={} stage={} energyMs={:.2f} bonusMs={:.2f} shoutMs={:.2f} displayMs={:.2f} widgetMs={:.2f} paintWaitMs={:.2f} xpMs={:.2f} legacyMs={:.2f} movementMs={:.2f} flightMs={:.2f} shoutRefresh={} displayRefresh={} legacy={} movementRefresh={} flightRefresh={}",
            j.owner, j.epoch, j.flag("IsHenshined") ? "entry" : "exit", energyMs, bonusMs, shoutMs,
            displayMs, widgetMs, tattooMs, xpMs, legacy ? attributesMs : 0., legacy ? 0. : attributesMs, flightMs,
            shoutNeeded, displayNeeded, legacy, movementNeeded, wingNeeded);
    co_return 1;
}

Task RefreshTransformSatiety(Job& j) {
    int result = -1;
    try {
        result = co_await RefreshTransformSatietyCore(j);
    } catch (const std::exception& error) {
        SKSE::log::warn("[PSQ-RECOVERY] finish.satiety29 owner={} epoch={} reason={}", j.owner, j.epoch, error.what());
    }
    if (result == 1 || !j.current()) co_return result;
    // All callers of this owner share one job with independently consumable
    // receipts. Only its producer may reconcile through the old zero-delta path.
    SKSE::log::warn("[PSQ-RECOVERY] finish.satiety29 owner={} epoch={} legacyRefresh", j.owner, j.epoch);
    co_await j.method(j.q, "Satiety", 0.f);
    co_return 1;
}
}
