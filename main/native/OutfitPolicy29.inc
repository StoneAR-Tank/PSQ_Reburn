namespace outfitPolicy29 {
using Clock = std::chrono::steady_clock;

// These are the base-game race FormIDs used in PSQRaceCompatibility.IsVanillaRace.
// A custom race with the same local ID in a different plugin remains custom.
constexpr bool VanillaRace(RE::FormID id) {
    constexpr std::array<RE::FormID, 10> vampires{
        559162, 559164, 559165, 559168, 559172, 559173, 558996, 688825, 559174, 559236
    };
    return (id >= 79680 && id <= 79689) ||
           std::find(vampires.begin(), vampires.end(), id) != vampires.end();
}

std::vector<int> ReadOutfitPolicy29(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
        RE::TESRace* expected, RE::TESRace* planned, int owner, int epoch, bool busy, int mode) {
    const auto start = Clock::now();
    ScriptObject script;
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton() || !planned ||
        (expected && expected != planned) || GuardTransformWrite(actor, quest, planned, owner, epoch, busy, &script) != 1)
        return {};
    const auto checked = Clock::now();
    const int family = IsUBEActor(tag, actor);
    if (family < 0) return {};  // The compatibility script handles leveled actors and compacted UBE records.
    const bool managed=dsr52::active(actor);
    const bool preserveBody=family==1||mode==1||(mode!=2&&(managed?
        !dsr52::safeBase(actor):!VanillaRace(planned->GetFormID())));
    const bool preserveHead=mode==1||(managed?dsr52::dual(actor):(family==0&&preserveBody));
    if (outfitPlanner28::Diagnostics(script)) {
        const auto finished = Clock::now();
        SKSE::log::info("[PSQ-PERF] outfit.policy29 owner={} epoch={} family={} preserveBody={} preserveHead={} guardMs={:.3f} classificationMs={:.3f}",
            owner, epoch, family, preserveBody, preserveHead,
            std::chrono::duration<double, std::milli>(checked - start).count(),
            std::chrono::duration<double, std::milli>(finished - checked).count());
    }
    return {family, preserveBody, preserveHead};
}

bool IsOutfitPlanCurrent29(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
        RE::TESRace* expected, RE::TESRace* planned, int owner, int epoch, bool busy, int family) {
    // Called again after StorageUtil yields. No policy result or actor pointer is cached across calls.
    return IsReady(tag) && actor && actor == RE::PlayerCharacter::GetSingleton() && planned &&
           (family == 0 || family == 1) && (!expected || expected == planned) &&
           GuardTransformWrite(actor, quest, planned, owner, epoch, busy) == 1 && IsUBEActor(tag, actor) == family;
}
}
