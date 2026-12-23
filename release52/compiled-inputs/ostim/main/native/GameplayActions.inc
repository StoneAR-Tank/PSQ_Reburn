int SkillDrainAmount(RE::StaticFunctionTag*, int mode, int rank, float target, float player) {
    const int wanted = mode == 1 ? 1 : mode == 2 ? std::clamp(rank, 1, 10) : 0;
    if (!std::isfinite(target) || !std::isfinite(player)) return 0;
    return static_cast<int>(std::clamp((std::min)(target - 1.f, 100.f - player), 0.f, float(wanted)));
}
float DigestionRate(RE::StaticFunctionTag*, int rank, float increment) {
    return std::clamp(rank, 1, 10) * increment;
}
float ThrallSkillBonus(RE::StaticFunctionTag*, float current, float previous) {
    const float gain = current - previous;
    return gain > 0.0001f && current < 100.f ? (std::min)(gain * 0.5f, 100.f - current) : 0.f;
}
bool ToggleRankSpell(RE::StaticFunctionTag*, RE::Actor* player, RE::SpellItem* ability, int rank, int requiredRank) {
    if (!player || player != RE::PlayerCharacter::GetSingleton() || !ability) return false;
    if (player->HasSpell(ability)) return player->RemoveSpell(ability);
    return rank >= requiredRank && player->AddSpell(ability);
}
int PlayOwnedShader(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESEffectShader* shader, float duration,
                    RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch) {
    if (!IsReady(tag) || !player || player != RE::PlayerCharacter::GetSingleton() || !shader) return 0;
    int status = GuardTransformWrite(player, quest, race, owner, epoch, true);
    if (status != 1) return status;
    if (!player->Is3DLoaded() || player->IsDead()) return -1;
    return player->ApplyEffectShader(shader, duration) ? 1 : 0;
}

std::vector<float> NPCEnergyValues(RE::StaticFunctionTag*, float health, float factor, bool useMinimum,
    float minimum, float now, float last, float animalScale, float loverScale, bool thrall, float stored) {
    float capacity = health * factor;
    const bool raised = useMinimum && capacity < minimum;
    if (raised) capacity = minimum;
    const float scale = (std::min)(2.f, animalScale);
    capacity *= scale;
    float elapsed = (last == 0.f ? 1000.f : now - last) * scale * loverScale;
    if (thrall) {
        elapsed *= 1.5f;
        capacity *= 2.f;
    }
    float energy = stored + (raised ? minimum / 3.f : health) * elapsed;
    return {(std::min)(energy, capacity), capacity, now};
}
