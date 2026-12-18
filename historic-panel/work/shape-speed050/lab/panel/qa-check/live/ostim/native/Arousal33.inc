// SexlabArousedNG's published C ABI. The installed SKSE plugin owns the actor store.
// Resolve only in the NG route; a separate OSL install must never select this by itself.
namespace arousal33 {
using Version = uint32_t (*)();
using Read = float (*)(RE::Actor*);
struct Interface {Version version{}; Read read{};};
std::vector<float> TryRead(const Interface& api,RE::Actor* actor) {
    if (!actor || !api.version || !api.read || api.version()<10000u) return {};
    // Empty means unavailable. A legitimate negative value and zero must survive.
    return {api.read(actor)};
}
std::vector<float> ReadNG(RE::StaticFunctionTag*,RE::Actor* actor) {
    auto module=REX::W32::GetModuleHandleA("SexlabArousedNG.dll");
    if (!module) return {};
    Interface api{reinterpret_cast<Version>(REX::W32::GetProcAddress(module,"SLA_GetInterfaceVersion")),
        reinterpret_cast<Read>(REX::W32::GetProcAddress(module,"SLA_GetArousal"))};
    return TryRead(api,actor);
}
}
