#include "Arousal33.inc"
namespace external33 {
using Tag = RE::StaticFunctionTag;
using String = RE::BSFixedString;
using Value = RE::BSScript::Variable;

std::atomic_bool pluginRegistryReady40{false};

// MO2 plugin membership is fixed for a running game. Do not keep early answers.
template <class Probe>
int InstalledValue(std::string_view key, Probe probe) {
    if (!pluginRegistryReady40.load()) return probe();
    static std::mutex mutex;
    static std::map<std::string,int,std::less<>> results;
    std::scoped_lock lock(mutex);
    if (auto entry=results.find(key); entry!=results.end()) return entry->second;
    int value=probe();
    results.emplace(key,value);
    return value;
}
bool PluginLoaded(Tag*, String name) {
    auto* data=RE::TESDataHandler::GetSingleton();
    if (!data || name.empty()) return false;
    return InstalledValue(name.c_str(),[&] {
        return data->LookupLoadedModByName(name.c_str()) || data->LookupLoadedLightModByName(name.c_str());
    });
}
int PluginVersion(Tag*,String name) {
    if (name.empty()) return -1;
    return InstalledValue(name.c_str(),[&] {
        auto* info=SKSE::GetPluginInfo(name.c_str());
        return info ? static_cast<int>(info->version) : -1;
    });
}
int BodyBridgeLevel(int version) {
    switch (version) {
    case 16973937: return 1;
    case 16973938: return 2;
    case 16973939: return 3;
    case 16973953: return 4;
    default: return 0;
    }
}
bool HasResource(const char* path) {
    std::error_code ec;
    return std::filesystem::is_regular_file(path,ec);
}
// These markers ship with optional mods; generated BodySlide files still use HasResource.
bool InstalledResource(const char* path) {
    return InstalledValue(path,[&] { return HasResource(path); });
}
bool IsPPlus(Tag*) { return PluginVersion(nullptr,"SexLabUtil")>=0x02000000; }
bool HasNiOverride(Tag*) {
    return PluginVersion(nullptr,"skee")>=0 || PluginVersion(nullptr,"nioverride")>=0;
}
bool HasDragonWings(Tag*) {
    return InstalledResource("Data/meshes/[Anton] mods/Animated Dragon Wings/AnimatedDragonWings.nif") &&
        InstalledResource("Data/textures/[Anton] mods/Animated Dragon Wings/Dragon.dds");
}
bool HasFairyWings(Tag*) {
    return PluginLoaded(nullptr,"Animated Fairy Wings.esp") &&
        InstalledResource("Data/meshes/[Anton] mods/Animated Fairy Wings/AnimatedFairyWings.nif");
}
bool ExternalBodyInstalled(Tag*) {
    return PluginVersion(nullptr,"Body Change NG")>=0;
}
int BodyCandidate(Tag*) {
    int level=BodyBridgeLevel(PluginVersion(nullptr,"Body Change NG"));
    return level && ExternalBodyInstalled(nullptr) ? level : 0;
}
int OSLVersion(Tag*) {
    if (!PluginLoaded(nullptr,"OSLAroused.esp")) return -1;
    return PluginVersion(nullptr,"OSLAroused");
}
bool HeadAllowed(Tag*,RE::BGSHeadPart* part, RE::TESRace* race) {
    return part && race && part->validRaces && part->validRaces->HasForm(race);
}
bool Beast(RE::TESRace* race) {
    auto* data=RE::TESDataHandler::GetSingleton();
    return race && data && (race==data->LookupForm<RE::TESRace>(843140,"Skyrim.esm") ||
        race==data->LookupForm<RE::TESRace>(10298,"Dawnguard.esm"));
}
int Preserve(int kind,int mode,int family,bool vanilla,bool beast,bool female) {
    if (kind<0 || kind>2) return -1;
    if (mode==1 || (kind==2 && beast)) return 1;
    if (family<0) return -1;
    if (family==1) return kind==0 || (kind==2 && !female);
    return mode!=2 && !vanilla;
}
int RacePolicy(Tag*,RE::Actor* actor,int mode,int kind) {
    if (!actor) return 1;
    auto* race=actor->GetRace();
    auto* base=actor->GetActorBase();
    // Non-player/leveled actors require the saved script's leveled base lookup.
    if (!IsReady(nullptr) || !race || !base || actor!=RE::PlayerCharacter::GetSingleton() ||
        actor->extraList.GetByType<RE::ExtraLeveledCreature>()) return -1;
    return Preserve(kind,mode,IsUBEActor(nullptr,actor),outfitPolicy29::VanillaRace(race->GetFormID()),
        kind==2 && Beast(race),base->GetSex()==RE::SEX::kFemale);
}
bool WingSend(Tag*,RE::Actor* actor,String command,float amount) {
    if (!actor || actor!=RE::PlayerCharacter::GetSingleton() || command.empty() || PluginVersion(nullptr,"Wingflight")<0) return false;
    auto* source=SKSE::GetModCallbackEventSource();
    if (!source) return false;
    SKSE::ModCallbackEvent event{"PSQ_WingflightRequest",command,amount,actor};
    source->SendEvent(&event);
    return true;
}
int FlightPolicy(bool uninstall,bool busy,bool succubus,bool enabled,int rank,int threshold) {
    if (uninstall) return 0;
    if (busy) return 1;
    return succubus ? (enabled && rank>=threshold ? 2 : 1) : 0;
}
float JumpRatio(float height,float base) {
    if (base<=0.f || !std::isfinite(base)) base=76.f;
    return std::clamp(height/base,0.1f,10.f);
}
bool SyncFlight(Tag*,RE::TESQuest* quest) {
    appearance22::Job j;
    j.q=GameplayQuest(quest);
    if (!j.q) return false;
    try {
        auto* player=j.prop<RE::Actor>("PlayerRef");
        if (!player || !j.flag("WingflightBridgeReady")) return true;
        auto* active=j.prop<RE::TESGlobal>("PlayerIsSuccubus");
        auto* rank=j.prop<RE::TESGlobal>("SuccubusRank");
        const bool busy=j.flag("AppearanceEditBusy") || j.flag("IsHenshinchu") || j.flag("BodySelectionRefreshBusy") ||
            j.flag("AppearanceRecoveryPending") || j.flag("AppearanceRecoveryRequested") || j.flag("UninstallCleanupBusy");
        int desired=FlightPolicy(j.flag("UninstallPrepared"),busy,active && int(active->value)==1,
            j.flag("EnableAutoAddFlying"),rank?int(rank->value):0,j.integer("CanFlyingLevel"));
        auto* settings=RE::GameSettingCollection::GetSingleton();
        auto* height=settings?settings->GetSetting("fJumpHeightMin"):nullptr;
        float ratio=JumpRatio(j.field("WingMaxJumpHeight").GetFloat(),height?height->GetFloat():76.f);
        auto& policy=j.field("WingflightPublishedPolicy");
        auto& jump=j.field("WingflightPublishedJump");
        auto& key=j.field("WingflightPublishedKey");
        if (policy.GetSInt()!=desired && WingSend(nullptr,player,"policy",float(desired))) policy.SetSInt(desired);
        if (std::abs(jump.GetFloat()-ratio)>=0.001f && WingSend(nullptr,player,"jump-height",ratio)) jump.SetFloat(ratio);
        if (key.GetSInt()!=0 && WingSend(nullptr,player,"hotkey",0.f)) key.SetSInt(0);
        return true;
    } catch (const std::exception& err) {
        SKSE::log::warn("Wingflight policy adapter: {}",err.what());
        return false;
    }
}
int Airborne(Tag*,RE::TESQuest* quest) {
    appearance22::Job j;
    j.q=GameplayQuest(quest);
    if (!j.q) return -1;
    try {
        auto* player=j.prop<RE::Actor>("PlayerRef");
        if (!player || !player->Is3DLoaded() || PluginVersion(nullptr,"Wingflight")<0) return 0;
        auto read=[player](const char* name){bool b=false;return player->GetGraphVariableBool(name,b) && b;};
        return read("bInJumpState") ||
            (j.flag("WingflightHasFlyingVar") && read("Wingflight_IsFlying")) ||
            (j.flag("WingflightHasHoverVar") && read("Wingflight_GroundHover")) ||
            (j.flag("WingflightHasTakeoffVar") && read("Wingflight_LocalTakeoff")) ||
            (j.flag("WingflightHasLandingVar") && read("Wingflight_LocalLanding")) ||
            (j.flag("WingflightHasPSQVar") && read("PSQ_WingflightAirborne"));
    } catch (const std::exception&) { return -1; }
}
void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("SexLabPPlus33","PSQAppearance",IsPPlus,true);
    vm->RegisterFunction("HasNiOverride33","PSQAppearance",HasNiOverride,true);
    vm->RegisterFunction("HasDragonWingAssets33","PSQAppearance",HasDragonWings);
    vm->RegisterFunction("HasFairyWingAssets33","PSQAppearance",HasFairyWings);
    vm->RegisterFunction("ReadNGArousal33","PSQAppearance",arousal33::ReadNG);
    vm->RegisterFunction("ExternalPluginLoaded33","PSQAppearance",PluginLoaded,true);
    vm->RegisterFunction("ExternalPluginVersion33","PSQAppearance",PluginVersion,true);
    vm->RegisterFunction("BodyProviderInstalled33","PSQAppearance",ExternalBodyInstalled);
    vm->RegisterFunction("BodyBridgeCandidate33","PSQAppearance",BodyCandidate);
    vm->RegisterFunction("OSLVersion33","PSQAppearance",OSLVersion,true);
    vm->RegisterFunction("RacePolicy33","PSQAppearance",RacePolicy);
    vm->RegisterFunction("HeadPartAllowed33","PSQAppearance",HeadAllowed);
    vm->RegisterFunction("SendFlightCommand33","PSQAppearance",WingSend);
    vm->RegisterFunction("SyncFlightPolicy33","PSQAppearance",SyncFlight);
    vm->RegisterFunction("FlightAirborne33","PSQAppearance",Airborne);
}
}
