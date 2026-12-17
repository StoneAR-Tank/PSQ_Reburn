#include <algorithm>
#include <atomic>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>
#include <SKSE/Events.h>
#include "TDFEvents66.inc"
#include "TDFScan65.inc"

namespace {
constexpr auto version = REL::Version::unpack(0x01000042u);
static_assert(version.pack() == 0x01000042u);

bool Register(RE::BSScript::IVirtualMachine* vm) {
    psqTdf65::Bind(vm);
    psqTdf66::Bind(vm);
    return true;
}

void OnMessage(SKSE::MessagingInterface::Message* message) {
    if (message->type == SKSE::MessagingInterface::kDataLoaded) {
        auto* data = RE::TESDataHandler::GetSingleton();
        auto* events = RE::ScriptEventSourceHolder::GetSingleton();
        if (data && events && data->LookupForm<RE::TESQuest>(0x99B, psqTdf65::plugin)) {
            psqTdf66::Listen(events);
        }
    }
    if (message->type == SKSE::MessagingInterface::kPreLoadGame ||
        message->type == SKSE::MessagingInterface::kNewGame) {
        psqTdf66::Reset();
    }
}
}

SKSEPluginLoad(const SKSE::LoadInterface* skse) {
    SKSE::Init(skse);
    auto* papyrus = SKSE::GetPapyrusInterface();
    auto* messages = SKSE::GetMessagingInterface();
    return papyrus && messages && SKSE::GetTaskInterface() &&
        papyrus->Register(Register) && messages->RegisterListener(OnMessage);
}

SKSEPluginInfo(
    .Version = version,
    .Name = "PSQ TDF Compatibility",
    .Author = "PSQ Reburn contributors",
    .SupportEmail = "",
    .StructCompatibility = SKSE::StructCompatibility::Independent,
    .RuntimeCompatibility = SKSE::VersionIndependence::AddressLibrary
)
