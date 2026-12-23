constexpr std::array transformPools{RE::ActorValue::kHealth, RE::ActorValue::kMagicka, RE::ActorValue::kStamina};

int CheckPoolWriter(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
    int owner, int load, int poolEpoch, bool busy, RE::TESRace* race = nullptr) {
    if (!actor || actor != RE::PlayerCharacter::GetSingleton() || !quest || !IsReady(tag)) return 0;
    RE::BSTSmartPointer<RE::BSScript::Object> bound;
    auto status = GuardTransformWrite(actor, quest, race, owner, load, busy, &bound);
    if (status != 1) return status;
    auto* pool = bound->GetVariable("StatPoolEditEpoch");
    auto* editing = bound->GetVariable("StatPoolEditBusy");
    if (!pool || !pool->IsInt() || !editing || !editing->IsBool()) return 0;
    return pool->GetSInt() == poolEpoch && editing->GetBool() ? 1 : -1;
}

// Percentages use the game's Papyrus GetActorValuePercentage. Skyrim's
// displayed maximum can differ from GetActorValueMax under other mods.
int FillTransformPools(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest, RE::TESRace* race,
    int owner, int load, int poolEpoch, bool busy, std::vector<float> sample, std::vector<float> percent) {
    auto guard = CheckPoolWriter(tag, actor, quest, owner, load, poolEpoch, busy, race);
    if (guard != 1) return guard;
    if (sample.size() != 6 || percent.size() != 3) return 0;
    auto live = ReadPoolValues(tag, actor);
    if (live.size() != 6 || live[0] <= 0 || actor->IsDead()) return -1;
    std::array<float,3> targets{};
    for (std::size_t i = 0; i < targets.size(); ++i) {
        if (live[i+3] != sample[i+3] || !std::isfinite(percent[i])) return -1;
        float cap = live[i+3];
        if (cap <= 0) cap = actor->AsActorValueOwner()->GetBaseActorValue(transformPools[i]);
        if (sample[i] > 0 && sample[i] >= cap - 0.01f && percent[i] > 0.0001f && percent[i] < 0.999f) {
            // A percentage from a different current value cannot infer a cap.
            if (live[i] != sample[i]) return -1;
            cap = (std::max)(cap, sample[i] / percent[i]);
        }
        if (!std::isfinite(cap)) return -1;
        targets[i] = (std::max)(0.0f, cap);
    }
    for (std::size_t i = 0; i < targets.size(); ++i)
        if (targets[i] > live[i])
            actor->AsActorValueOwner()->RestoreActorValue(transformPools[i], targets[i] - live[i]);
    return 1;
}

std::vector<float> TransformBonuses(RE::StaticFunctionTag* tag, RE::Actor* actor, int mode, int rank,
    float health, float magicka, float stamina, float carry) {
    auto values = ReadTransformBases(tag, actor);
    if (values.size() != 4) return {};
    const std::array rates{health, magicka, stamina, carry};
    for (std::size_t i = 0; i < rates.size(); ++i) {
        const float rate = mode == 1 ? rank * 10.0f : rates[i];
        if (!std::isfinite(rate)) return {};
        const float amount = values[i] * (std::max)(0.0f, rate) / 100.0f;
        if (!std::isfinite(amount)) return {};
        values[i] = (std::max)(0.0f, amount);
    }
    return values;
}

// Complete validation before the first shared magic record changes. A
// third-party record with a different layout keeps its original SKSE path.
int SyncTransformRecords(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest, int owner, int load,
    int poolEpoch, RE::SpellItem* spell, std::vector<float> magnitudes, RE::BGSPerk* perk, float multiplier) {
    if (!spell || (magnitudes.size() != 4 && magnitudes.size() != 8) ||
        (magnitudes.size() == 8) != (perk != nullptr) || spell->effects.size() < magnitudes.size()) return 0;
    for (std::size_t i = 0; i < magnitudes.size(); ++i)
        if (!spell->effects[i] || !spell->effects[i]->baseEffect || !std::isfinite(magnitudes[i])) return 0;
    std::array<RE::BGSEntryPointFunctionDataOneValue*,7> entries{};
    if (perk && (!std::isfinite(multiplier) || !FindBoosterEntries(perk, entries))) return 0;
    const int guard = CheckPoolWriter(tag, actor, quest, owner, load, poolEpoch, false);
    if (guard != 1) return guard;
    for (std::size_t i = 0; i < magnitudes.size(); ++i)
        spell->effects[i]->effectItem.magnitude = magnitudes[i];
    if (perk) for (auto* entry : entries) entry->data = multiplier;
    return 1;
}

// Preserve the values sampled before adding/removing an ability. Re-read
// current values after adjusting each pool, since other effects can react.
int PreserveTransformPools(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
    int owner, int load, int poolEpoch, float health, float magicka, float stamina) {
    const std::array before{health, magicka, stamina};
    const int guard = CheckPoolWriter(tag, actor, quest, owner, load, poolEpoch, false);
    if (guard != 1) return guard;
    auto values = ReadPoolValues(tag, actor);
    if (values.size() != 6 || !std::all_of(before.begin(), before.end(), [](float v){ return std::isfinite(v); }))
        return 0;
    auto* av = actor->AsActorValueOwner();
    for (std::size_t i = 0; i < transformPools.size(); ++i) {
        const auto pool = transformPools[i];
        const auto cap = actor->GetActorValueMax(pool);
        const auto current = av->GetActorValue(pool);
        if (!std::isfinite(cap) || !std::isfinite(current)) continue;
        const bool hp = i == 0;
        if (hp && (health <= 0 || cap < 1 || current <= 0 || actor->IsDead())) continue;
        const auto target = (std::max)(hp ? 1.0f : 0.0f, (std::min)(before[i], cap));
        if (target > current) av->RestoreActorValue(pool, target - current);
        else if (current > target) av->DamageActorValue(pool, current - target);
    }
    return 1;
}
