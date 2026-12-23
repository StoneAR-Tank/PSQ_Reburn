#pragma once

namespace psq::flight {
enum class FlightBackend { None, WingFlight045, OSYRN, WingFlightLegacy };
struct Detection {
    FlightBackend backend{};
    bool mixed{};
};

// SKSEPlugin_Version uses REL::Version::pack(), including four revision bits.
constexpr Detection classify(int version, bool forkFiles, bool officialFiles) {
    if (version < 0) return {FlightBackend::None, forkFiles && officialFiles};
    if (version >= 0x00040050) return {FlightBackend::WingFlight045, forkFiles};
    if (version == 0x00040021 || (version == 0 && forkFiles)) return {FlightBackend::OSYRN, officialFiles};
    return {FlightBackend::WingFlightLegacy, officialFiles || forkFiles};
}

template<class Flag>
bool airborne(FlightBackend backend, bool physicalAir, Flag read) {
    if (physicalAir || read("bInJumpState")) return true;
    if (backend == FlightBackend::None) return false;
    if (read("Wingflight_IsFlying") || read("PSQ_WingflightAirborne")) return true;
    if (backend == FlightBackend::WingFlight045) return read("Wingflight_UsePose");
    return backend == FlightBackend::OSYRN &&
        (read("Wingflight_GroundHover") || read("Wingflight_LocalTakeoff") || read("Wingflight_LocalLanding"));
}
template<class Has>
bool graphReady(FlightBackend backend, Has has) {
    return backend != FlightBackend::None && has("Wingflight_IsFlying") &&
        (backend != FlightBackend::OSYRN || has("Wingflight_GroundHover"));
}
}
