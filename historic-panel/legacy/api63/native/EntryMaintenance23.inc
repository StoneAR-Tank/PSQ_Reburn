namespace entry23 {
enum MaintenanceFlags { continuousMaintenance = 1, legacySatiationMaintenance = 2, movementMaintenance = 4 };

// Called with the appearance and pool edit owned by the current entry. Checking
// does not consume pending work. The owning subsystem consumes its own flags.
int MaintenanceMask(RE::Actor* actor, const ScriptObject& q) {
    if (!actor || !q) return -1;
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!data) return -1;
    auto get = [&](const char* name) {
        auto* field = q->GetVariable(name);
        return field ? field : AutoField(q, name);
    };
    auto spell = [&](const char* name) -> RE::SpellItem* {
        auto* field = get(name);
        return field && field->IsObject() ? field->Unpack<RE::SpellItem*>() : nullptr;
    };
    auto* level = get("SuccubusRank");
    auto* rankGlobal = level && level->IsObject() ? level->Unpack<RE::TESGlobal*>() : nullptr;
    auto* configMode = get("ContinuousAbilityMode");
    auto* cachedMode = get("StableAppliedContinuousMode");
    auto* cachedRank = get("StableAppliedContinuousRank");
    auto* pending = get("ContinuousSyncPending");
    auto* records = get("ContinuousRecordSyncPending");
    auto* carry = get("ReviewContinuousCarry");
    auto* choices = get("ManualContinuousChoices");
    if (!rankGlobal || !std::isfinite(rankGlobal->value) || !configMode || !cachedMode ||
        !cachedRank || !pending || !records || !carry || !choices) return -1;
    const int rank = static_cast<int>(std::clamp(rankGlobal->value, 1.f, 10.f));
    const int mode = configMode->GetSInt();
    auto manual = choices->IsArray() ? choices->GetArray() : nullptr;
    bool changed = pending->GetBool() || mode < 0 || mode > 2 || cachedMode->GetSInt() != mode ||
                   (mode != 0 && cachedRank->GetSInt() != rank) || !manual || manual->size() != 14;
    if (!changed) {
        const bool storage = rank >= 3 && (mode == 1 || (mode == 2 && (*manual)[5].GetBool()));
        auto* storageSpell = spell("SuccubusStorageSpell");
        changed = !storageSpell || actor->HasSpell(storageSpell) != storage;
    }
    constexpr auto master = "PSQ PlayerSuccubusQuest.esm";
    if (mode == 1 && !changed) {
        auto* ability = data->LookupForm<RE::SpellItem>(41656,master);
        auto* perk = data->LookupForm<RE::BGSPerk>(41657,master);
        changed = records->GetBool() || carry->GetBool() || !ability ||
                  !actor->HasSpell(ability) || !perk || !actor->HasPerk(perk);
        constexpr std::pair<const char*,RE::ActorValue> bases[]{
            {"StableAppliedContinuousHealth",RE::ActorValue::kHealth},
            {"StableAppliedContinuousMagicka",RE::ActorValue::kMagicka},
            {"StableAppliedContinuousStamina",RE::ActorValue::kStamina},
            {"StableAppliedContinuousCarry",RE::ActorValue::kCarryWeight},
            {"StableAppliedContinuousUnarmed",RE::ActorValue::kUnarmedDamage}
        };
        for (const auto& [field,av] : bases) {
            auto* cached = get(field);
            if (!cached || cached->GetFloat() != actor->AsActorValueOwner()->GetBaseActorValue(av)) {
                changed = true;
                break;
            }
        }
    }
    int mask = changed ? continuousMaintenance : 0;
    for (const char* name : {"SuccubusSatiatySpellA", "SuccubusSatiatySpellB", "SuccubusSatiatySpellC"}) {
        if (auto* s = spell(name); s && actor->HasSpell(s)) {
            mask |= legacySatiationMaintenance;
            break;
        }
    }
    auto* movement = data->LookupForm<RE::SpellItem>(41647,master);
    auto* enableSpeed = get("EnableRankSpeedBonus");
    auto* valid = get("AppliedMovementValid");
    auto* applied = get("AppliedMovementBonus");
    auto* succubus = get("PlayerIsSuccubus");
    auto* succubusFlag = succubus && succubus->IsObject() ? succubus->Unpack<RE::TESGlobal*>() : nullptr;
    if (!enableSpeed || !valid || !applied || !succubusFlag || !std::isfinite(succubusFlag->value)) return -1;
    const float speed = enableSpeed->GetBool() && succubusFlag->value>=1.f && succubusFlag->value<2.f ?
        psq::rules::RankSpeed(rank,true) : 0.f;
    if (movement && (!valid->GetBool() || applied->GetFloat() != speed ||
        actor->HasSpell(movement) != (speed != 0.f))) mask |= movementMaintenance;
    return mask;
}
}

namespace appearance22 {
Task MaintainEntryStats(Job& j, int mask, int poolEpoch) {
    auto current = [&] {
        return CheckPoolWriter(nullptr,j.actor,j.quest,j.owner,j.epoch,poolEpoch,j.busy,j.race)==1;
    };
    if (mask < 0 || !current()) co_return -1;
    if (mask & entry23::continuousMaintenance) {
        if (j.flag("ContinuousSyncBusy")) co_return -1;
        const bool force = j.flag("ContinuousSyncPending");
        j.field("ContinuousSyncPending").SetBool(false);
        try {
            co_await j.method(j.q,"SyncContinuousAbilitiesCore",force,j.owner,poolEpoch);
        } catch (...) {
            if (current()) j.field("ContinuousSyncPending").SetBool(true);
            throw;
        }
        if (!current()) co_return -1;
        j.field("ContinuousSyncBusy").SetBool(false);
    }
    if (mask & entry23::legacySatiationMaintenance) {
        if (j.flag("SatiationRefreshBusy")) co_return -1;
        // Retire any queued refresh for the old tier before its spells migrate.
        const int generation=j.integer("SatiationTimedRefreshEpoch");
        j.field("SatiationTimedRefreshEpoch").SetSInt(generation==INT_MAX?0:generation+1);
        j.field("SatiationTimedRefreshQueued").SetBool(false);
        j.field("SatiationLastAttributeRefresh").SetFloat(-10.f);
        co_await j.method(j.q,"RefreshSatiationAttributesCore",0.f,j.owner,poolEpoch);
        if (!current()) co_return -1;
        j.field("SatiationRefreshBusy").SetBool(false);
        // The legacy migration can itself refresh managed movement.
        mask=entry23::MaintenanceMask(j.actor,j.q);
        if (mask<0) co_return -1;
    }
    if (mask & entry23::movementMaintenance) {
        auto* level=j.prop<RE::TESGlobal>("SuccubusRank");
        auto* active=j.prop<RE::TESGlobal>("PlayerIsSuccubus");
        if (!level || !active || !std::isfinite(level->value) || !std::isfinite(active->value)) co_return -1;
        const int rank=static_cast<int>(std::clamp(level->value,1.f,10.f));
        const float speed=j.flag("EnableRankSpeedBonus") && active->value>=1.f && active->value<2.f ?
            psq::rules::RankSpeed(rank,true):0.f;
        co_await j.method(j.q,"RefreshManagedMovement",speed);
        if (!current()) co_return -1;
    }
    co_return 1;
}
}
