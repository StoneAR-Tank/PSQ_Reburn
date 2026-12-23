// No engine objects or C++ containers cross this DLL boundary.
#include "PSQExternalAPI.h"
namespace {
std::atomic_bool externalDataReady33{false};
int32_t ReadPublicState33(uint32_t controller,PSQ_PlayerStateV1* out) noexcept {
    if (!out || out->size<sizeof(PSQ_PlayerStateV1) || !controller) return -1;
    if (!externalDataReady33.load(std::memory_order_acquire)) return 0;
    auto* main=RE::Main::GetSingleton();
    if (!main || main->threadID!=REX::W32::GetCurrentThreadId()) return 0;
    try {
        auto* actor=RE::PlayerCharacter::GetSingleton();
        auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(controller);
        appearance22::Job j;
        j.q=GameplayQuest(quest);
        if (!j.q || !actor || j.prop<RE::Actor>("PlayerRef")!=actor) return 0;
        auto* energy=j.prop<RE::TESGlobal>("SuccubusEnergy");
        if (!energy) return 0;
        PSQ_PlayerStateV1 next{sizeof(PSQ_PlayerStateV1),j.flag("IsHenshined"),j.flag("IsHenshinchu"),
            j.flag("AppearanceEditBusy"),j.integer("AppearanceOperationId"),j.integer("PSQLoadEpoch"),
            IsUBEActor(nullptr,actor),energy->value,j.field("MaxEnergy").GetFloat()};
        *out=next;
        return 1;
    } catch (...) {return 0;}
}
}
extern "C" __declspec(dllexport) const PSQ_ExternalV1* PSQ_GetExternalAPI(uint32_t version) noexcept {
    static const PSQ_ExternalV1 api{sizeof(PSQ_ExternalV1),1,ReadPublicState33};
    return version==1 ? &api : nullptr;
}
