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
    {
        std::scoped_lock lock(mutex);
        if(auto entry=results.find(key);entry!=results.end())return entry->second;
    }
    // Resource lookup may enter other providers. No lock across I/O or callbacks.
    const int value=probe();
    std::scoped_lock lock(mutex);
    return results.emplace(key,value).first->second;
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
    return psq::resources::exists(path, pluginRegistryReady40.load(), [](const std::string& relative) {
        RE::BSResourceNiBinaryStream stream(relative);
        return stream.good();
    });
}
// These markers ship with optional mods; generated BodySlide files still use HasResource.
bool HasResource33(Tag*, String path) { return !path.empty() && HasResource(path.c_str()); }

bool InstalledResource(const char* path) {
    if (!path || !*path) return false;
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
#if defined(PSQ_PROVIDER_OBSKIN)
    return PluginLoaded(nullptr,"OBody.esp") &&
        PluginVersion(nullptr,"OBody")>=0x05030020 &&
        PluginVersion(nullptr,"OSkin")>=0x01030000;
#else // PSQ_PROVIDER_OBSKIN
    return PluginVersion(nullptr,"Body Change NG")>=0;
#endif // PSQ_PROVIDER_OBSKIN
}
int BodyCandidate(Tag*) {
#if defined(PSQ_PROVIDER_OBSKIN)
    return ExternalBodyInstalled(nullptr) ? 4 : 0;
#else // PSQ_PROVIDER_OBSKIN
    return BodyBridgeLevel(PluginVersion(nullptr,"Body Change NG"));
#endif // PSQ_PROVIDER_OBSKIN
}
int OSLVersion(Tag*) {
    if (!PluginLoaded(nullptr,"OSLAroused.esp")) return -1;
    return PluginVersion(nullptr,"OSLAroused");
}
bool HeadAllowed(Tag*,RE::BGSHeadPart* part, RE::TESRace* race) {
    return part && race && part->validRaces && part->validRaces->HasForm(race);
}
bool Beast(RE::TESRace* race) {
    return externalFormCompat::IsExternalTransformRace(race);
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
    if (kind < 0 || kind > 2) return -1;
    if (mode == 1 || (kind == 2 && Beast(race))) return 1;
    if(dsr52::active(actor))return psq::seducer::preserve(kind,mode,dsr52::dual(actor),dsr52::preserveBody(actor),
        dsr52::customSkin(actor),IsUBEActor(nullptr,actor)!=0);
    return Preserve(kind,mode,IsUBEActor(nullptr,actor),outfitPolicy29::VanillaRace(race->GetFormID()),
        false,base->GetSex()==RE::SEX::kFemale);
}
bool WingSend(Tag*,RE::Actor* actor,String command,float amount) {
    if (!actor || actor!=RE::PlayerCharacter::GetSingleton() || command.empty() || PluginVersion(nullptr,"Wingflight")<0) return false;
    if (command=="query") {
        const auto backend=psq::flight::installed.load().backend;
        if (backend==psq::flight::FlightBackend::WingFlight045 || backend==psq::flight::FlightBackend::OSYRN)
            return false; // Old saved VM frames can still call the retired handshake.
    }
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
    if (!std::isfinite(height)) return 1.f;
    if (base<=0.f || !std::isfinite(base)) base=76.f;
    return std::clamp(height/base,0.1f,10.f);
}
bool SyncFlight(Tag*,RE::TESQuest* quest) {
    externalFormCompat::ObserveCurrentState(quest);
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
int FlightBackend33(Tag*) {return static_cast<int>(psq::flight::installed.load().backend);}
bool FlightMixedWarning33(Tag*) {return psq::flight::installed.load().mixed;}
bool FlightReady33(Tag*) {return psq::flight::readyGraph(RE::PlayerCharacter::GetSingleton());}
String FlightStatus33(Tag*,int awu) {
    auto info=psq::flight::installed.load();
    std::string text=psq::flight::title(info.backend);
    if (info.backend!=psq::flight::FlightBackend::None) {
        text += " · ";
        text += psq::flight::status(info.backend,FlightReady33(nullptr),awu>0);
    }
    if (info.mixed) {text += " · "; text += psq::flight::warning();}
    return String(text.c_str());
}
int Airborne(Tag*,RE::TESQuest*) {
    auto* player=RE::PlayerCharacter::GetSingleton();
    if (!player || !player->Is3DLoaded() || !player->GetCharController()) return -1;
    if(dsr52::playerRace(player)&&dsr52::flying())return 1;
    return psq::flight::inAir(player);
}
void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("SexLabPPlus33","PSQAppearance",IsPPlus,true);
    vm->RegisterFunction("HasNiOverride33","PSQAppearance",HasNiOverride,true);
    vm->RegisterFunction("HasResource33","PSQAppearance",HasResource33);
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
    vm->RegisterFunction("FlightBackend33","PSQFlight47",FlightBackend33);
    vm->RegisterFunction("FlightReady33","PSQFlight47",FlightReady33);
    vm->RegisterFunction("FlightMixedWarning33","PSQFlight47",FlightMixedWarning33);
    vm->RegisterFunction("FlightStatus33","PSQFlight47",FlightStatus33);
    vm->RegisterFunction("FlightAirborne33","PSQAppearance",Airborne);
}
}
