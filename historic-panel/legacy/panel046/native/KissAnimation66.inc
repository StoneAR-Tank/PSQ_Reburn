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

void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("FirstPerson","PSQKissAnimation66",FirstPerson);
    vm->RegisterLatentFunction<bool>("PlayPair","PSQKissAnimation66",PlayPair);
}
}
