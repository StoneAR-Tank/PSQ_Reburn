namespace transformBreastScale {
constexpr std::array names{"NPC L PreBreast", "NPC R PreBreast"};
std::atomic<int> percent{100};
constexpr auto settingPath="Data/SKSE/Plugins/PSQ/TransformBreastScale.txt";

bool Store(double value) {
    if(!std::isfinite(value)||value<50.||value>200.)return false;
    const int rounded=int(std::round(value));
    std::ofstream stream(settingPath,std::ios::trunc);
    if(!stream)return false;
    stream<<rounded<<'\n';
    stream.close();
    if(!stream)return false;
    percent.store(rounded);
    return true;
}

void Configure() {
    std::ifstream file(settingPath);
    int configured = 100;
    if (file >> configured && configured >= 50 && configured <= 200)
        percent = configured;
    SKSE::log::info("[PSQ-BREAST] configured {}%", percent.load());
}
}

Task TransformBreastScale(Job& j, bool entering, bool confirmLive=false) {
    using namespace transformBreastScale;
    const String key("PSQ_TransformBreastScale");
    const auto* base = j.actor->GetActorBase();
    const int configured=percent.load();
    const bool apply = entering && configured != 100 && base && base->GetSex() == RE::SEX::kFemale;
    const float factor = configured / 100.f;
    unsigned visible = 0, updated = 0, verified = 0;
    for (unsigned side = 0; side < names.size(); ++side) {
        const String node(names[side]);
        for (bool first : {false, true}) {
            const auto bit = 1u << (side * 2 + first);
            auto* root = j.actor->Get3D(first);
            if (root && root->GetObjectByName(node)) visible |= bit;
            if (apply) {
                // Store both views so RaceMenu can reapply the scale when it rebuilds 3D.
                co_await j.global("NiOverride", "AddNodeTransformScale", j.ref(), first, true, node, key, factor);
                co_await j.global("NiOverride", "UpdateNodeTransform", j.ref(), first, true, node);
                updated |= bit;
                if (j.diagnostics || (confirmLive && !first)) {
                    const auto value = co_await j.global("NiOverride", "GetNodeTransformScale", j.ref(), first, true, node, key);
                    if (value.IsFloat() && std::abs(value.GetFloat() - factor) < 0.0001f) verified |= bit;
                }
            } else {
                // Other RaceMenu, Body Change and physics keys are owned by their respective providers.
                const auto removed = co_await j.global("NiOverride", "RemoveNodeTransformScale", j.ref(), first, true, node, key);
                if (removed.IsBool() && removed.GetBool()) {
                    co_await j.global("NiOverride", "UpdateNodeTransform", j.ref(), first, true, node);
                    updated |= bit;
                }
                if (j.diagnostics || (confirmLive && !first)) {
                    const auto present = co_await j.global("NiOverride", "HasNodeTransformScale", j.ref(), first, true, node, key);
                    if (present.IsBool() && !present.GetBool()) verified |= bit;
                }
            }
        }
    }
    if (confirmLive || j.diagnostics || (apply && (visible & 0x5) != 0x5))
        SKSE::log::info("[PSQ-BREAST] phase={} race={:08X} factor={:.2f} visible={:#x} updated={:#x} verified={:#x}",
            confirmLive ? "menu" : entering ? "enter" : "exit", j.actor->GetRace() ? j.actor->GetRace()->GetFormID() : 0,
            apply ? factor : 1.f, visible, updated, verified);
    // For a live menu edit, require read-back from both third-person bones.
    co_return !confirmLive || (verified & 0x5)==0x5 ? 1 : 0;
}

Task MenuBreastScale04(Job& j) {
    if(!j.flag("IsHenshined") || !external33::HasNiOverride(nullptr))co_return 0;
    const auto* base=j.actor->GetActorBase();
    if(!base || base->GetSex()!=RE::SEX::kFemale)co_return 0;
    if(transformBreastScale::percent.load()!=100){
        auto* root=j.actor->Get3D(false);
        if(!root)co_return 0;
        for(const auto* name:transformBreastScale::names)
            if(!root->GetObjectByName(String(name)))co_return 0;
    }
    co_return co_await TransformBreastScale(j,true,true);
}
