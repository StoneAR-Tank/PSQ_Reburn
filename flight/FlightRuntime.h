#pragma once
#include "FlightPolicy.h"
#include <atomic>
#include <filesystem>
#include <fstream>
#include <string>

namespace psq::flight {
inline std::atomic<Detection> installed{};
inline Detection detect() {
    const auto* plugin = SKSE::GetPluginInfo("Wingflight");
    const std::filesystem::path root = "Data/SKSE/Plugins";
    auto exists = [&](const char* path) {
        std::error_code ec;
        return std::filesystem::is_regular_file(root / path, ec);
    };
    std::ifstream file(root / "BehaviorDataInjector/Wingflight_BDI.json");
    const std::string defs{std::istreambuf_iterator<char>(file), {}};
    const bool fork = exists("WingflightGroundHover.ini") || exists("Wingflight/StaffTransitionPoses.wfp") ||
        defs.find("\"OSYRN_AutoHoverReady\"") != std::string::npos || defs.find("\"Wingflight_GroundHover\"") != std::string::npos;
    return classify(plugin ? static_cast<int>(plugin->version) : -1, fork, exists("BehaviorDataInjector/Wingflight_VampireLord_BDI.json"));
}
inline bool flag(RE::Actor* actor, const char* name) {
    bool value{};
    return actor->GetGraphVariableBool(name,value) && value;
}
inline bool inAir(RE::Actor* actor) {
    if (!actor) return false;
    const auto* state = actor->AsActorState();
    return airborne(installed.load().backend, actor->IsInMidair() || (state && state->IsFlying()),
        [actor](const char* name) { return flag(actor,name); });
}
inline bool readyGraph(RE::Actor* actor) {
    if (!actor || !actor->Is3DLoaded()) return false;
    return graphReady(installed.load().backend, [actor](const char* name) {
        bool ignored{};
        return actor->GetGraphVariableBool(name,ignored);
    });
}
}
