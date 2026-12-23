namespace ubeFuta {
constexpr auto psq = "PSQ PlayerSuccubusQuest.esm";
constexpr auto ube = "UBE_AllRace.esp";
RE::TESObjectARMO* attachment = nullptr;
void Configure() {
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!data || !data->LookupModByName(ube)) return;
    auto* reference = data->LookupForm<RE::TESObjectARMA>(0x7A4D8, ube);
    auto* model = data->LookupForm<RE::TESObjectARMA>(0xCBF4, psq);
    auto* armor = data->LookupForm<RE::TESObjectARMO>(0xCBF5, psq);
    if (!reference || !reference->race || !model || !armor) return;
    model->race = reference->race;
    model->additionalRaces = reference->additionalRaces;
    attachment = armor;
}
RE::TESObjectARMO* Resolve(RE::StaticFunctionTag*, RE::Actor* actor) {
    if (!actor || !attachment || !actor->GetRace()) return nullptr;
    const auto& addons = attachment->armorAddons;
    if (addons.empty() || !addons[0] || !addons[0]->IsValidRace(actor->GetRace())) return nullptr;
    if (!external33::HasResource("Data/meshes/!UBE/SOS_Addon/ube_penis_0.nif") ||
        !external33::HasResource("Data/meshes/!UBE/SOS_Addon/ube_penis_1.nif")) return nullptr;
    return attachment;
}
}
