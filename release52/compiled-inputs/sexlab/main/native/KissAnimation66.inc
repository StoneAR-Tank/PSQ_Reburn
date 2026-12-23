namespace kissAnimation66 {
using Tag = RE::StaticFunctionTag;
using VM = RE::BSScript::Internal::VirtualMachine;
using Latent = RE::BSScript::LatentStatus;

bool FirstPerson(Tag*) {
    auto* camera = RE::PlayerCamera::GetSingleton();
    return camera && camera->IsInFirstPerson();
}

Latent PlayPair(VM* vm, RE::VMStackID stack, Tag*, RE::Actor* player, RE::Actor* target,
                RE::BSFixedString playerEvent, RE::BSFixedString targetEvent) {
    auto* tasks = SKSE::GetTaskInterface();
    if (!vm || !tasks || !player || player != RE::PlayerCharacter::GetSingleton() ||
        !target || target == player || playerEvent.empty() || targetEvent.empty()) return Latent::kFailed;
    tasks->AddTask([stack, playerHandle=player->GetHandle(), targetHandle=target->GetHandle(), playerEvent, targetEvent] {
        auto* vm = VM::GetSingleton();
        if (!vm) return;
        auto player = playerHandle.get();
        auto target = targetHandle.get();
        bool targetAccepted = false, playerAccepted = false;
        if (player && target && player.get() == RE::PlayerCharacter::GetSingleton() &&
            player->Is3DLoaded() && target->Is3DLoaded() && !player->IsDead() && !target->IsDead() &&
            !player->IsInCombat() && !target->IsInCombat() &&
            (player->GetPosition() - target->GetPosition()).Length() <= 256.f) {
            targetAccepted = target->NotifyAnimationGraph(targetEvent);
            if (targetAccepted) {
                playerAccepted = player->NotifyAnimationGraph(playerEvent);
                if (!playerAccepted) target->NotifyAnimationGraph("IdleForceDefaultState");
            }
            SKSE::log::info("[PSQ-KISS] player={} target={} playerAccepted={} targetAccepted={}",
                playerEvent.c_str(),targetEvent.c_str(),playerAccepted,targetAccepted);
        }
        vm->ReturnLatentResult(stack,playerAccepted && targetAccepted);
    });
    return Latent::kStarted;
}

std::vector<float> DrainTick(Tag*, RE::TESQuest* psqQuest, RE::Actor* target, float availableEnergy) {
    // KissDrain invokes legacy damage when the reply length is not three.
    // Return an explicit no-op for a declined tick to keep that fallback out.
    auto decline=[availableEnergy]{
        return std::vector<float>{std::isfinite(availableEnergy)?availableEnergy:0.f,0.f,0.f};
    };
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!psqQuest || !target || !player || target==player || !std::isfinite(availableEnergy) ||
        player->IsDead() || !player->Is3DLoaded() || target->IsDeleted() || target->IsDisabled() ||
        target->IsDead() || !target->Is3DLoaded() || target->IsChild())return decline();
    runtime34::Job j;
    j.quest = psqQuest;
    j.q = GameplayQuest(psqQuest);
    if (!j.q) return decline();
    try {
        if(j.flag("UninstallPrepared") || j.flag("UninstallCleanupBusy"))return decline();
        const float rank = runtime34::Global(j, "SuccubusRank");
        auto& multiplier=j.field("DrainValueMultipliers");
        if(!multiplier.IsFloat() || !std::isfinite(rank) || rank<=0.f)return decline();
        const float mult=psq::drain::syncCachedMultiplier(multiplier.GetFloat());
        const bool allowKill=CanDrainKill50(target,rank>=psq::drain::minKissKillRank && j.flag("AllowKill"));
        auto* targetValues = target->AsActorValueOwner();
        auto* playerValues = player->AsActorValueOwner();
        if (!targetValues || !playerValues) return decline();
        const float currentHp = targetValues->GetActorValue(RE::ActorValue::kHealth);
        if(!std::isfinite(currentHp) || currentHp<=0.f)return decline();
        const float maxHp = target->GetActorValueMax(RE::ActorValue::kHealth);
        // Engine and relationship gates were both folded into allowKill.
        const auto tick = psq::drain::computeKissTick(
            currentHp,maxHp,availableEnergy,rank,mult,allowKill,false,false);
        if(!std::isfinite(tick.healthDamage) || !std::isfinite(tick.staminaDamage) ||
           !std::isfinite(tick.satietyGain) || !std::isfinite(tick.magickaRestore))return decline();
        if (tick.healthDamage > 0.f) targetValues->DamageActorValue(RE::ActorValue::kHealth, tick.healthDamage);
        if (tick.staminaDamage > 0.f) targetValues->DamageActorValue(RE::ActorValue::kStamina, tick.staminaDamage);
        if (tick.magickaRestore > 0.f) playerValues->RestoreActorValue(RE::ActorValue::kMagicka, tick.magickaRestore);
        return {tick.energyRemaining, tick.satietyGain, tick.kill ? 1.f : 0.f};
    } catch (const std::exception&) {
        return decline();
    }
}

void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("FirstPerson","PSQKissAnimation66",FirstPerson);
    vm->RegisterLatentFunction<bool>("PlayPair","PSQKissAnimation66",PlayPair);
    vm->RegisterFunction("DrainTick","PSQKissAnimation66",DrainTick);
}
}
