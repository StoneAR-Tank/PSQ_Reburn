namespace ritual039 {
bool PlayEntry(RE::StaticFunctionTag*, RE::Actor* actor, RE::TESIdleForm* idle) {
    auto* process = actor ? actor->GetActorRuntimeData().currentProcess : nullptr;
    if (!idle || !process || !process->PlayIdle(actor, idle, nullptr)) return false;
    if (actor == RE::PlayerCharacter::GetSingleton() && actor->GetParentCell() && actor->Is3DLoaded()) {
        // Both timelines start at the accepted idle. The burst mesh peaks at its release pose.
        const RE::NiPoint3 rotation{0.f, 0.f, actor->GetAngleZ()};
        auto* fx = RE::BSTempEffectParticle::Spawn(actor->GetParentCell(), 2.30f,
            "PSQ\\FX\\Prototype\\PSQFX_EntryRelease.nif", rotation, actor->GetPosition(), 1.f, 0, nullptr);
        SKSE::log::info("[PSQ-VISUAL] entry idle accepted; releaseFx={} peakFrame=20", fx != nullptr);
    }
    return true;
}
}
