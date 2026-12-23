#define PSQ_B04_GAME 1
#include "../../vendor/json.hpp"
#include <map>
#include <charconv>
#include "Daedra52.h"
#include "EnergySenseTier.h"
#include <condition_variable>
#include <thread>
#include <deque>
#include <coroutine>
#include <fstream>
#include "Localization33.h"
#include <optional>
#include <stdexcept>
#include <RE/Skyrim.h>
#include <RE/N/NativeLatentFunction.h>
#include <SKSE/SKSE.h>
#include <SKSE/Events.h>
#include <SKSE/InputMap.h>
#include <REX/W32/KERNEL32.h>
#include <algorithm>
#include <cmath>
#include <random>
#include <chrono>
#include <filesystem>
#include "GameResource.h"
#include "AddressGuard.h"
#include <mutex>
#include <unordered_set>
#include <vector>
#include "EquipmentPlan.h"
#include "OutfitCatalog28.h"
#include "VisibilityPolicy.h"
#include "OutfitGalleryPolicy.h"
#include "BodyQueryPolicy.h"
#include "EntryFlow.h"
#include "LoadPolicy.h"
#include "GameplayRules.h"
#include "ScarletPolicy.h"
#include "atelier/InkChoice.h"
static_assert(psq::inkChoice::full==psq::scarlet::inkV5 && psq::inkChoice::last==psq::scarlet::lastMark);
#include "Panel46.h"
#include "PanelRowChanges.h"
#include "PotionReserve.h"
#include "TattooVisibility42.h"
#include "InkRepair.h"
#include "InkABI.h"
#include "InkFeedback.h"
#include "ExternalFormCompat.h"
#include "DrainPolicy.h"
#include "DXPartitions52.h"
#include "OutfitPartitions53.h"
#include "MatchedBootB04.h"
#include <cctype>
#include "../../flight/FlightRuntime.h"
#include "atelier/core/EvolutionInk.h"
#include "atelier/core/Beam.h"
#include "atelier/Gpu.h"
#include "atelier/Corona.h"
#include "atelier/Radiance.h"
#include "atelier/PatchSkin.h"
#include "atelier/SurfaceBasis.h"
#include "atelier/FaceBoundary.h"
#include "atelier/SkinCue.h"
#include "atelier/Panels.h"
#include "atelier/Reserved.h"
#include "Rosette.h"
#include "Aura51.h"
#include <RE/I/ID.h>
#include "CoronationSlots.h"
#include "SmoothPose50.h"
#include "atelier/ProviderCurve.h"
#include "BoneRouteB04.h"
#include "RitualLanes.h"
#include "RoseModels.h"
#include "../../flight/FlightText.h"

namespace {
std::mutex lock;
std::uint64_t generation{};
std::atomic_bool ready{};
// Only game-thread tasks touch owned scene objects. No raw pointers survive
// a task and the references are released on exit/load/new game or replacement.
psq::visibility::Ownership<RE::NiPointer<RE::NiAVObject>> ownership;
void RestoreOwned() {
 ownership.Reset();
}
using IDs=std::unordered_set<RE::FormID>;
IDs Convert(const std::vector<RE::TESForm*>& forms) {
 IDs out;for(auto* form:forms)if(form)out.insert(form->GetFormID());return out;
}
#include "atelier/Reserved.inc"
namespace galleryCompat { extern std::atomic_bool installed; void select(bool); void record(const IDs&,const IDs&,const IDs&); }
namespace coronation { static void handover(RE::NiAVObject*); }
namespace weilong { static RE::TESObjectARMO* selectedHead(); }
namespace vis50 { void RecordModel(RE::Actor*,const IDs&); }
void Apply(RE::Actor* actor,const IDs& originals,const IDs& protectedItems,const IDs& selected,bool complete=true) {
 if(!actor || !actor->Is3DLoaded()){RestoreOwned();return;}
 std::vector<RE::NiPointer<RE::NiAVObject>> candidates;
 std::unordered_set<RE::NiAVObject*> blocked;
 auto* skin=actor->GetSkin();
 for(bool first:{false,true}) {
  if(auto* root=actor->Get3D(first))blocked.insert(root);
  const auto& biped=actor->GetBiped(first);if(!biped)continue;
  for(std::size_t slot{};slot<32U;++slot) {
   const auto& entry=biped->objects[slot];auto* node=entry.partClone.get();if(!node)continue;
   const auto* armor=entry.item?entry.item->As<RE::TESObjectARMO>():nullptr;
   const auto id=armor?armor->GetFormID():0U;
   if(armor && !reserved52::device(armor) && psq::visibility::Eligible(static_cast<std::uint32_t>(armor->GetSlotMask().underlying()),originals.contains(id),selected.contains(id),protectedItems.contains(id),armor==skin))candidates.push_back(entry.partClone);
   else blocked.insert(node);
  }
 }
 // Never cull a common parent containing any protected/new/skin part.
 auto protectedRoots=blocked;
 for(auto* node:protectedRoots) {
  auto* parent=node->parent;
  for(unsigned depth{};parent && depth<128U;++depth,parent=parent->parent)blocked.insert(parent);
 }
 for(const auto& node:candidates)
  if(node && !blocked.contains(node.get()))coronation::handover(node.get());
 ownership.Reconcile(candidates,blocked,complete);
 if(galleryCompat::installed && actor==RE::PlayerCharacter::GetSingleton()) galleryCompat::record(originals,protectedItems,selected);
 if(complete)vis50::RecordModel(actor,selected);
}
bool IsReady(RE::StaticFunctionTag*) {return ready && SKSE::GetTaskInterface()!=nullptr;}
int ClassifyLoadedAppearance(RE::StaticFunctionTag*, int direction, bool changing, bool transformed, bool pending) {
 return static_cast<int>(psq::load::classify(direction, changing, transformed, pending));
}
namespace dsr52 {bool mayStart(RE::Actor*); bool active(RE::Actor*); bool playerRace(RE::Actor*); void abort(int,int);}
constexpr std::uint16_t kAppearanceAPI = 69;
// Papyrus compares GetPluginVersion against 0x01000000 + the API number.
// CommonLib only allocates four bits to the final dotted component.
constexpr auto kSKSEVersion = REL::Version::unpack(0x01000000u + kAppearanceAPI);
static_assert(kSKSEVersion.pack() == 0x01000000u + kAppearanceAPI);
std::int32_t GetVersion(RE::StaticFunctionTag*) { return kAppearanceAPI; }
// These queries are ordinary main-thread Papyrus natives. Never register them
// as callable from tasklets: the actor and ARMA records can change at runtime.
bool UsesUBEModel(const RE::TESObjectARMO* armor, bool skin) {
 if(!armor)return false;
 return psq::body::HasModel(armor->armorAddons.size(),[&](std::size_t index)->std::string_view {
  const auto* addon=armor->armorAddons[static_cast<std::uint32_t>(index)];
  if(!addon)return {};
  const auto* path=addon->bipedModels[RE::SEXES::kFemale].GetModel();
  return path?std::string_view(path):std::string_view{};
 },skin);
}
// Only a master record is cached. The actor's current race, skin and model
// paths remain live inputs, including when Body Change changes the actor base.
struct UBEReference56 {
 bool active=false;
 bool compacted=false;
 RE::TESObjectARMO* skin=nullptr;
};
UBEReference56 ubeReference56;
UBEReference56 ReadUBEReference56(){
 auto* data=RE::TESDataHandler::GetSingleton();
 if(!data)return {};
 auto* plugin=data->LookupModByName("UBE_AllRace.esp");
 if(!plugin || plugin->compileIndex==0xFF)return {true,false,nullptr};
 if(plugin->IsLight())return {true,true,nullptr};
 return {true,false,data->LookupForm<RE::TESObjectARMO>(83175,"UBE_AllRace.esp")};
}
std::int32_t IsUBEActor(RE::StaticFunctionTag*,RE::Actor* actor) {
 if(!IsReady(nullptr) || !actor || actor!=RE::PlayerCharacter::GetSingleton())return -1;
 const auto* race=actor->GetRace();if(!race)return 0;
 // The player normally has no leveled-creature template. Leave any such
 // unusual case to the original GetLeveledActorBase Papyrus implementation.
 if(actor->extraList.GetByType<RE::ExtraLeveledCreature>())return -1;
 const auto reference=ubeReference56.active ? ubeReference56 : ReadUBEReference56();
 if(!reference.active || reference.compacted)return -1;
 auto* knownSkin=reference.skin;
 const auto* base=actor->GetActorBase();
 return psq::body::FromSkins(race->skin,knownSkin,base?base->skin:nullptr,
  [](const RE::TESObjectARMO* skin){return UsesUBEModel(skin,true);})?1:0;
}
std::int32_t IsUBEEquipment(RE::StaticFunctionTag*,RE::TESObjectARMO* armor) {
 if(!IsReady(nullptr))return -1;
 return UsesUBEModel(armor,false)?1:0;
}
bool SetHidden(RE::StaticFunctionTag*,RE::Actor* actor,std::vector<RE::TESForm*> originals,std::vector<RE::TESForm*> protectedItems,std::vector<RE::TESForm*> selected) {
 if(!IsReady(nullptr) || !actor || actor!=RE::PlayerCharacter::GetSingleton())return false;
 auto ids=Convert(originals),protection=Convert(protectedItems),parts=Convert(selected);
 const auto actorID=actor->GetFormID();std::uint64_t ticket;
 {std::scoped_lock guard(lock);ticket=++generation;}
 SKSE::GetTaskInterface()->AddTask([ticket,actorID,ids=std::move(ids),protection=std::move(protection),parts=std::move(parts)]() mutable {
  std::scoped_lock guard(lock);if(!psq::visibility::Current(ticket,generation))return;
  // Both legacy VM paths submit a six-element array. Resolve the seventh
  // selection on the game thread after the stale-generation guard.
  if(auto* head=weilong::selectedHead())parts.insert(head->GetFormID());
  Apply(RE::TESForm::LookupByID<RE::Actor>(actorID),ids,protection,parts);
 });return true;
}
namespace vis50 { void Stop(); }
bool Restore(RE::StaticFunctionTag*) {
 vis50::Stop();
 if(!IsReady(nullptr))return false;
 std::uint64_t ticket;{std::scoped_lock guard(lock);ticket=++generation;}
 SKSE::GetTaskInterface()->AddTask([ticket]{std::scoped_lock guard(lock);if(psq::visibility::Current(ticket,generation))RestoreOwned();});return true;
}
// API 3: ordinary main-thread read-only batches. Never restore values or
// mutate an actor from this helper; Papyrus retains transaction ownership.
std::vector<float> ReadPoolValues(RE::StaticFunctionTag*, RE::Actor* actor) {
 if(!IsReady(nullptr) || !actor)return {};
 std::vector<float> values(6);
 const RE::ActorValue names[]{RE::ActorValue::kHealth,RE::ActorValue::kMagicka,RE::ActorValue::kStamina};
 for(std::size_t i=0;i<3;++i) {
  values[i]=actor->AsActorValueOwner()->GetActorValue(names[i]);
  values[i+3]=actor->GetActorValueMax(names[i]);
  if(!std::isfinite(values[i]) || !std::isfinite(values[i+3]))return {};
 }
 return values;
}
std::int32_t CheckStatEffects(RE::StaticFunctionTag*, RE::Actor* actor, RE::SpellItem* ability, std::vector<float> magnitudes) {
 if(!IsReady(nullptr))return -1;
 if(!actor || !ability || !actor->HasSpell(ability) || ability->effects.size()<3)return 0;
 for(std::size_t i=0;i<3;++i) {
  const auto* effect=ability->effects[static_cast<std::uint32_t>(i)];
  if(!effect || !effect->baseEffect)return 0;
  const float magnitude=magnitudes.size()>=3?magnitudes[i]:effect->effectItem.magnitude;
  if(magnitude!=0.0f && !actor->AsMagicTarget()->HasMagicEffect(effect->baseEffect))return 0;
 }
 return 1;
}
std::int32_t CheckEquipmentContext(RE::StaticFunctionTag*, RE::Actor* actor, RE::TESRace* expected, RE::TESRace* planned, std::int32_t body) {
 if(!IsReady(nullptr) || !actor)return -1;
 const auto* race=actor->GetRace();
 if((expected && race!=expected) || race!=planned)return 0;
 const auto kind=IsUBEActor(nullptr,actor);
 if(kind<0)return -1;
 return body==kind?1:0;
}
#include "EquipmentQueries.inc"
namespace transformCaller { void Report(std::string, int); }
#include <deque>
#include "MorphTiming54.inc"
namespace appearance22 {void WakeDeferredTattoo(); void TattooGearChanged();}
namespace externalFormCompat {
bool IsExternalTransformRace(RE::TESRace* race);
void ObserveCurrentState(RE::TESQuest* quest = nullptr);
void OnClaimRecovery(RE::Actor* actor, RE::TESQuest* quest, int claimResult);
bool OnTransformDirectionOpened(int direction, int owner, int epoch, const RE::BSTSmartPointer<RE::BSScript::Object>& script);
bool ConsumeFreeCharge(int owner, int epoch);
void OnTransformFinished(int direction, int owner, int epoch, bool success);
void TryPumpResume(RE::TESQuest* quest = nullptr);
void RequestFastUpdate(RE::TESQuest* quest);
void Reset();
std::uint8_t CosaveValue();
void RestoreCosave(std::uint8_t value);
}
namespace appearance22 {void PostUnlock501(int,int,int);void ClearUnlock501();}
#include "Timeline49.inc"
#include "EntryQueries.inc"
#include "ExitQueries.inc"
#include "ExitRecovery.inc"
#include "TransformWork.inc"
#include "ExitPlan.inc"
#include "TransformStats.inc"
float EnergyCapacity(RE::StaticFunctionTag*, float experience) {
    return experience >= 10.f ? 250.f * std::sqrt(experience) : 60.f * (std::max)(0.f, experience) + 200.f;
}
int SenseTier(RE::StaticFunctionTag*, float energy, float capacity) {
    if (capacity <= 0.f || energy < 200.f || energy / capacity < 0.5f) return 0;
    if (energy / capacity >= 0.8f && energy >= 640.f) return energy >= 2000.f ? 3 : 2;
    return 1;
}
int SatiationTier(RE::StaticFunctionTag*, int previous, float ratio) {
    if ((previous == 0 && ratio < 0.35f) || ratio < 0.30f) return 0;
    if ((previous == 2 && ratio >= 0.75f) || ratio >= 0.80f) return 2;
    return 1;
}
#undef GetObject
#include "EquipmentLedger.inc"
#include "GameplayActions.inc"
namespace coronation { static void hairEdge52(RE::PlayerCharacter*,int,int,bool); }
#include "GameplayMigration.inc"
namespace potion42 { float Route(float amount, bool eligible); }
#include "GameplayFlow.inc"
float RankSpeed(RE::StaticFunctionTag*, int rank, bool transformed) {
    return psq::rules::RankSpeed(rank, transformed);
}
float ShoutReduction(RE::StaticFunctionTag*, int rank) {
    return psq::rules::ShoutReduction(rank);
}
int UnlockRank(RE::StaticFunctionTag*, int index) {
    return psq::rules::UnlockRank(index);
}
int DrainAmount(RE::StaticFunctionTag*, int rank) {
    return psq::rules::DrainAmount(rank);
}
int MagicReduction(RE::StaticFunctionTag*, int rank, bool transformed) {
    return psq::rules::MagicReduction(rank, transformed);
}
int ThrallCapacity(RE::StaticFunctionTag*, int rank) {
    return psq::rules::ThrallCapacity(rank);
}
float SatiationStep(RE::StaticFunctionTag*, float ratio) {
    return psq::rules::SatiationStep(ratio);
}
float SatiationScale(RE::StaticFunctionTag*, int rank) {
    return psq::rules::SatiationScale(rank);
}
int CheckAppearanceOwner(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
    RE::TESRace* race, int owner, int epoch, bool busy) {
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton()) return 0;
    return GuardTransformWrite(actor, quest, race, owner, epoch, busy);
}
// These three tasklet-safe functions manipulate integers only. Give each
// process a different starting ticket so a resumed VM stack cannot ordinarily
// match a freshly allocated ticket after restarting Skyrim.
std::mutex entryMutex;
psq::entry::Flow entryFlow(static_cast<std::int32_t>(
    std::chrono::steady_clock::now().time_since_epoch().count() & 0x3fffffff));
psq::entry::Flow exitFlow(static_cast<std::int32_t>(std::chrono::steady_clock::now().time_since_epoch().count() & 0x3fffffff));
std::int32_t BeginEntryFlow(RE::StaticFunctionTag*, std::int32_t owner, std::int32_t epoch) {
 std::scoped_lock guard(entryMutex);
 return entryFlow.Begin(owner, epoch);
}
std::int32_t AdvanceEntryFlow(RE::StaticFunctionTag*, std::int32_t ticket, std::int32_t owner,
                              std::int32_t epoch, std::int32_t completed) {
 std::scoped_lock guard(entryMutex);
 return entryFlow.Advance(ticket, owner, epoch, completed);
}
void CancelEntryFlow(RE::StaticFunctionTag*, std::int32_t ticket) {
 std::scoped_lock guard(entryMutex);
 entryFlow.Cancel(ticket);
}
std::int32_t BeginExitFlow(RE::StaticFunctionTag*, std::int32_t owner, std::int32_t epoch) {
 std::scoped_lock guard(entryMutex);
 return exitFlow.Begin(owner, epoch);
}
std::int32_t AdvanceExitFlow(RE::StaticFunctionTag*, std::int32_t ticket, std::int32_t owner,
                              std::int32_t epoch, std::int32_t completed) {
 std::scoped_lock guard(entryMutex);
 return exitFlow.Advance(ticket, owner, epoch, completed);
}
void CancelExitFlow(RE::StaticFunctionTag*, std::int32_t ticket) {
 std::scoped_lock guard(entryMutex);
 exitFlow.Cancel(ticket);
}
#include "ExitTiming29.inc"
#include "Look20.inc"
namespace coronation { static void cancel(int,int,const char*); }
#include "Flow20.inc"
#include "Thrall20.inc"
#include "Menu20.inc"
#include "Storage21.inc"
#include "TransformCaller.inc"
#include "DXOutfit52.inc"
#include "WeiLong.inc"
#include "StandaloneOutfits53.inc"
#include "WeiLongModel038.inc"
#include "ScarletWardrobe.inc"
#include "Daedra52.inc"
#include "OutfitPlanner28.inc"
#include "OutfitPolicy29.inc"
#include "AppearanceTasks22.inc"
#include "External33.inc"
#include "UBEFuta038.inc"
namespace potion42 { float Ratio(appearance22::Job& job); }
#include "atelier/SkinCue.inc"
#include "Runtime34.inc"
namespace tattooVisibility42 {
std::atomic_bool transformOnly{};
std::atomic_bool flowOn{true};
constexpr auto flowRecord='V5FL';
// A pre-upgrade zero cannot distinguish the old default from an explicit
// choice. Save the opt-out separately, never edit a quest just by opening UI.
constexpr auto bellyRecord='V5AB';
std::atomic_bool preferBelly{false};
static bool canUseFull(RE::Actor* actor){
    auto* base=actor?actor->GetActorBase():nullptr;
    return base && actor->GetRace() && psq::inkChoice::eligible(int(base->GetSex()),IsUBEActor(nullptr,actor));
}
static int effective(RE::Actor* actor,int id){
    return id==0 ? psq::inkChoice::resolve(id,canUseFull(actor),preferBelly.load()) : id;
}
constexpr auto record = 'TDSH';
}
#include "PotionPanel42.inc"
#include "ExternalFormCompat.inc"
#include "Lifecycle35.inc"
#include "NativePools23.inc"
#include "TransformBonus23.inc"
#include "EntryMaintenance23.inc"
#include "EntryStats23.inc"
#include "TransformVisual22.inc"
#include "EquipmentReads30.inc"
#include "EquipmentSnapshot22.inc"
#include "Accents.inc"
#include "InkPulse.inc"
#include "TideBatch.inc"
#include "TattooPaint22.inc"
#include "Daily51.inc"
#include "SatietyPaint039.inc"
#include "DaedraFaces52.inc"
#include "SceneRoles042.inc"
#include "TDFEvents66.inc"
#include "TDFScan65.inc"
#include "Refresh37.inc"
#include "OutfitPerks38.inc"
#include "Catalog38.inc"
#include "Satiety40.inc"
#include "Satiety29.inc"
#include "ExitLedger41.inc"
#include "NodeTiming41.inc"
#include "SlotProbe41.inc"
namespace coronation { static void scaleEdge50(const appearance22::Job&,bool); }
#include "ScalePass41.inc"
#include "Ritual039.inc"
#include "CoronationView.inc"
#include "CoronationRecipes.inc"
#include "CoronationCloth.inc"
#include "CoronationMarks.inc"
#include "TideReturn.inc"
#include "MorphRaceMenu50.inc"
#include "CoronationRun.inc"
#include "CoronationWings.inc"
#include "CoronationFast.inc"
#include "Execution21.inc"
#include "ReturnAndBody24.inc"
namespace vis50 { void HideRecorded(RE::Actor*,const ScriptObject&,const char*); }
#include "SightPolicyB03.inc"
#include "Handoff31.inc"
#include "Eyes38.inc"
#include "Cache39.inc"
#include "Recovery40.inc"
#include "Menu40.inc"
#include "Gameplay44.inc"
#include "GrowthMenu45.inc"
#include "ThrallMonitor50.inc"
#include "Settlement50.inc"
#include "Visibility50.inc"
#include "OutfitGalleryCompat.inc"
#include "Refresh50.inc"
#include "ReceiptB03.inc"
#include "FlowCheckB03.inc"
#include "Gameplay54.inc"
#include "KissAnimation66.inc"
bool Register(RE::BSScript::IVirtualMachine* vm) {
 if(!vm)return false;
 dsr52::Register(vm);
 gameplay54::Register(vm);
 vm->RegisterFunction("SightIsSet","PSQSettings59",SightIsSet59);
 vm->RegisterFunction("PermitSight","PSQSettings59",PermitSight59);
 vm->RegisterFunction("FinishSight","PSQSettings59",FinishSight59);
 vm->RegisterFunction("ApplyPool63","PSQSettings59",growth45::ApplyPool63);
 vm->RegisterFunction("CanBuy","PSQSettings59",growth45::CanBuy59);
 vm->RegisterFunction("Arm","PSQVis50",vis50::Arm);
 vm->RegisterFunction("Publish","PSQVis50",vis50::Publish);
 vm->RegisterFunction("Pending","PSQVis50",refresh50::Pending);
 vm->RegisterFunction("Merge","PSQVis50",refresh50::Merge);
 vm->RegisterFunction("Note","PSQVis50",refresh50::Note);
 vm->RegisterFunction("ObserveSkin","PSQFlow50",flow50::ObserveSkin);
 vm->RegisterFunction("SameWeight","PSQFlow50",flow50::SameWeight);
 vm->RegisterFunction("Covered","PSQFlow50",flow50::Covered);
 vm->RegisterFunction("ClearPath","PSQFlow50",flow50::ClearPath);
 vm->RegisterFunction("Prepare18","PSQFlow50",flow50::prepare18);
 vm->RegisterLatentFunction<bool>("Finish18","PSQFlow50",flow50::finish18);
 vm->RegisterFunction("NeedsDelay","PSQVis50",refresh50::NeedsDelay);
 vm->RegisterFunction("CanRetry","PSQVis50",refresh50::CanRetry);
 vm->RegisterFunction("Park","PSQVis50",refresh50::Park);
 vm->RegisterFunction("Due","PSQVis50",refresh50::Due);
 thrall50::Bind(vm);
 settlement50::Register(vm);
 growth45::Bind(vm);
 gameplay44::Register(vm);
 vm->RegisterFunction("LegacyScaleWrite41","PSQAppearance",exit41::Legacy);
 vm->RegisterFunction("StartScale41","PSQAppearance",appearance22::StartScale41);
 recovery40::Register(vm);
 menu40::Register(vm);
 satiety40::Register(vm);
 cache39::Register(vm);
 eyes38::Register(vm);
 outfitPerks38::Register(vm);
 catalog38::Register(vm);
 external33::Register(vm);
 runtime34::Register(vm);
 lifecycle35::Register(vm);
 vm->RegisterFunction("ReadProtectedArmor42","PSQAppearance",appearance22::ReadProtectedArmor42);
 vm->RegisterFunction("RefreshProtectedBodyCache36","PSQAppearance",appearance22::RefreshProtectedBodyCache36);
 vm->BindNativeMethod(new transformCaller::Native<2,decltype(appearance22::StartStages31)>(
     "StartStages31","PSQAppearance",appearance22::StartStages31));
 vm->RegisterFunction("StartMenuRetry31","PSQAppearance",appearance22::StartMenuRetry31);
 vm->RegisterFunction("EquipPublished31","PSQAppearance",appearance22::EquipPublished31);
 vm->RegisterFunction("PublishPlan31","PSQAppearance",appearance22::PublishPlan31);
 vm->RegisterFunction("ReadPlan31","PSQAppearance",appearance22::ReadPlan31);
 vm->RegisterFunction("InvalidatePlan31","PSQAppearance",appearance22::InvalidatePlan31);
 vm->RegisterFunction("ReadPlanState31","PSQAppearance",appearance22::ReadPlanState31);
 vm->RegisterFunction("ReadOutfitPolicy29","PSQAppearance",outfitPolicy29::ReadOutfitPolicy29);
 vm->RegisterFunction("IsOutfitPlanCurrent29","PSQAppearance",outfitPolicy29::IsOutfitPlanCurrent29);
 vm->RegisterFunction("ResolveOutfitChoices28","PSQAppearance",outfitPlanner28::ResolveOutfitChoices28);
 vm->RegisterFunction("EnsureEntryPartSources28","PSQAppearance",outfitPlanner28::EnsureEntryPartSources28);
 vm->RegisterFunction("CommitEntryOutfitChoices28","PSQAppearance",outfitPlanner28::CommitEntryOutfitChoices28);
 vm->RegisterFunction("PrepareOutfitPlan28","PSQAppearance",outfitPlanner28::PrepareOutfitPlan28);
 vm->RegisterFunction("OutfitPlanSection28","PSQAppearance",outfitPlanner28::OutfitPlanSection28);
 vm->RegisterFunction("PreserveTransformPools","PSQAppearance",PreserveTransformPools);
 vm->RegisterFunction("ProjectPlanForms","PSQAppearance",ProjectPlanForms);
 vm->RegisterFunction("PlanOriginalRestore","PSQAppearance",PlanOriginalRestore);
 vm->RegisterFunction("ReadProtectedBodySlots","PSQAppearance",ReadProtectedBodySlots);
 vm->RegisterFunction("ReadPendingOriginals","PSQAppearance",ReadPendingOriginals);
 vm->RegisterFunction("PendingOriginalsMatch","PSQAppearance",PendingOriginalsMatch);
 vm->RegisterFunction("SubmitOriginalArmor","PSQAppearance",SubmitOriginalArmor);
 vm->RegisterFunction("TransformBonuses","PSQAppearance",TransformBonuses);
 vm->RegisterFunction("FillTransformPools","PSQAppearance",FillTransformPools);
 vm->RegisterFunction("SyncTransformRecords","PSQAppearance",SyncTransformRecords);
 vm->RegisterFunction("BeginExitFlow","PSQAppearance",BeginExitFlow,true);
 vm->RegisterFunction("AdvanceExitFlow","PSQAppearance",AdvanceExitFlow,true);
 vm->RegisterFunction("CancelExitFlow","PSQAppearance",CancelExitFlow,true);
 vm->RegisterFunction("ReadTransformSnapshot","PSQAppearance",ReadTransformSnapshot);
 vm->RegisterFunction("ReadTransformHead","PSQAppearance",ReadTransformHead);
 vm->RegisterFunction("RestoreTransformPools","PSQAppearance",RestoreTransformPools);
 vm->RegisterFunction("EquipTransformArmor","PSQAppearance",EquipTransformArmor);
 vm->RegisterFunction("ApplyTransformBooster","PSQAppearance",ApplyTransformBooster);
 vm->RegisterFunction("NoLegacyArmor","PSQAppearance",NoLegacyArmor);
 vm->RegisterFunction("ReadTransformArt","PSQAppearance",ReadTransformArt);
 vm->RegisterFunction("BeginEntryFlow","PSQAppearance",BeginEntryFlow,true);
 vm->RegisterFunction("AdvanceEntryFlow","PSQAppearance",AdvanceEntryFlow,true);
 vm->RegisterFunction("CancelEntryFlow","PSQAppearance",CancelEntryFlow,true);
 vm->RegisterFunction("ReadTransformBases","PSQAppearance",ReadTransformBases);
 vm->RegisterFunction("ReleaseExitArmor","PSQAppearance",ReleaseExitArmor);
 vm->RegisterFunction("ConfirmExitMain","PSQAppearance",ConfirmExitMain);
 vm->RegisterFunction("ReadExitArmorState","PSQAppearance",ReadExitArmorState);
 vm->RegisterFunction("ReadArmorState","PSQAppearance",ReadArmorState);
 vm->RegisterFunction("WatchPrimaryEquip","PSQAppearance",WatchPrimaryEquip);
 vm->RegisterFunction("TakePrimaryEquipTimes","PSQAppearance",TakePrimaryEquipTimes);
 vm->RegisterFunction("ReadOutfitSnapshot","PSQAppearance",ReadOutfitSnapshot);
 vm->RegisterFunction("PlanOutfitDifference","PSQAppearance",PlanOutfitDifference);
 vm->RegisterFunction("CheckEquipmentContext","PSQAppearance",CheckEquipmentContext);
 vm->RegisterFunction("ReadPoolValues","PSQAppearance",ReadPoolValues);
 vm->RegisterFunction("CheckStatEffects","PSQAppearance",CheckStatEffects);
 vm->RegisterFunction("ClassifyLoadedAppearance","PSQAppearance",ClassifyLoadedAppearance,true);
 vm->RegisterFunction("RankSpeed","PSQAppearance",RankSpeed,true);
 vm->RegisterFunction("ShoutReduction","PSQAppearance",ShoutReduction,true);
 vm->RegisterFunction("UnlockRank","PSQAppearance",UnlockRank,true);
 vm->RegisterFunction("DrainAmount","PSQAppearance",DrainAmount,true);
 vm->RegisterFunction("MagicReduction","PSQAppearance",MagicReduction,true);
 vm->RegisterFunction("ThrallCapacity","PSQAppearance",ThrallCapacity,true);
 vm->RegisterFunction("SatiationStep","PSQAppearance",SatiationStep,true);
 vm->RegisterFunction("SatiationScale","PSQAppearance",SatiationScale,true);
 vm->RegisterFunction("CheckAppearanceOwner","PSQAppearance",CheckAppearanceOwner);
 vm->RegisterFunction("EquipLedgerPart","PSQAppearance",EquipLedgerPart);
 vm->RegisterFunction("ReleaseLedgerPart","PSQAppearance",ReleaseLedgerPart);
 vm->RegisterFunction("ClaimAppearanceRecovery","PSQAppearance",ClaimAppearanceRecovery);
 vm->RegisterFunction("CheckRecoveryRequest","PSQAppearance",CheckRecoveryRequest);
 vm->RegisterFunction("EnergyCapacity","PSQAppearance",EnergyCapacity,true);
 vm->RegisterFunction("SenseTier","PSQAppearance",SenseTier,true);
 vm->RegisterFunction("SatiationTier","PSQAppearance",SatiationTier,true);
 vm->RegisterFunction("SkillDrainAmount","PSQAppearance",SkillDrainAmount,true);
 vm->RegisterFunction("DigestionRate","PSQAppearance",DigestionRate,true);
 vm->RegisterFunction("ThrallSkillBonus","PSQAppearance",ThrallSkillBonus,true);
 vm->RegisterFunction("ToggleRankSpell","PSQAppearance",ToggleRankSpell);
 vm->RegisterFunction("PlayOwnedShader","PSQAppearance",PlayOwnedShader);
 vm->RegisterFunction("NPCEnergyValues","PSQAppearance",NPCEnergyValues,true);
 vm->RegisterFunction("CaptureOriginalCopies","PSQAppearance",CaptureOriginalCopies);
 vm->RegisterFunction("OriginalCopyAction","PSQAppearance",OriginalCopyAction);
 vm->RegisterFunction("DigestRemoved","PSQAppearance",DigestRemoved,true);
 vm->RegisterFunction("DrainSettlement","PSQAppearance",DrainSettlement,true);
 vm->RegisterFunction("InspectThralls","PSQAppearance",InspectThralls);
 vm->RegisterFunction("StopOwnedShader","PSQAppearance",StopOwnedShader);
 vm->RegisterFunction("SettingIndex","PSQAppearance",SettingIndex,true);
 vm->RegisterFunction("ChangeGameplayMode","PSQAppearance",ChangeGameplayMode);
 vm->RegisterFunction("SyncAbilityBook","PSQAppearance",SyncAbilityBook);
 vm->RegisterFunction("FHUReceipt","PSQAppearance",FHUReceipt);
 vm->RegisterFunction("CommitOutfitChoice","PSQAppearance",CommitOutfitChoice);
 vm->RegisterFunction("ChooseThrall","PSQAppearance",ChooseThrall);
 vm->RegisterFunction("Enabled","PSQSceneRoles042",sceneRoles42::Enabled);
 vm->RegisterFunction("WantedSlot","PSQSceneRoles042",sceneRoles42::WantedSlot,true);
 vm->RegisterFunction("ClaimGear","PSQSceneRoles042",sceneRoles42::ClaimGear);
 vm->RegisterFunction("ClaimStage","PSQSceneRoles042",sceneRoles42::ClaimStage);
 vm->RegisterFunction("PlayEntry","PSQRitualArt",ritual039::PlayEntry);
 vm->RegisterFunction("RitualMotion","PSQAppearance",RitualMotion);
 vm->RegisterFunction("ProtectedDrainTarget","PSQAppearance",ProtectedDrainTarget);
 vm->RegisterFunction("TransferAttribute","PSQAppearance",TransferAttribute);
 vm->RegisterFunction("DigestStep","PSQAppearance",DigestStep);
 vm->RegisterFunction("ContinuousEntry","PSQAppearance",ContinuousEntry);
 vm->RegisterFunction("FlushDrainDamage","PSQAppearance",FlushDrainDamage);
 vm->RegisterFunction("ThrallSkillTick","PSQAppearance",ThrallSkillTick);
 vm->RegisterFunction("WriteMenuSetting","PSQAppearance",WriteMenuSetting);
 vm->RegisterFunction("ApplyHairTint","PSQAppearance",ApplyHairTint);
 vm->RegisterFunction("DrainPotionCount","PSQAppearance",DrainPotionCount);
 vm->RegisterFunction("RetryOriginalBatch","PSQAppearance",RetryOriginalBatch);
 vm->RegisterFunction("ResolveHairChoice","PSQAppearance",ResolveHairChoice);
 vm->RegisterFunction("SwitchHead","PSQAppearance",SwitchHead);
 vm->RegisterFunction("TattooGradient","PSQAppearance",TattooGradient);
 psqTdf65::Bind(vm);
 kissAnimation66::Register(vm);
 psqTdf66::Bind(vm);
 vm->RegisterFunction("QueueSatietyPaint","PSQBackground039",appearance22::QueueSatietyPaint);
 vm->RegisterFunction("RestoreOutfitPhase","PSQAppearance",RestoreOutfitPhase);
 vm->RegisterFunction("RaceHasTrait","PSQAppearance",RaceHasTrait);
 vm->RegisterFunction("AcquireRacialTrait","PSQAppearance",AcquireRacialTrait);
 vm->RegisterFunction("FHURecoveryStep","PSQAppearance",FHURecoveryStep);
 vm->RegisterFunction("GetRosterActor","PSQAppearance",GetRosterActor);
 vm->RegisterFunction("BeginThrallRelease","PSQAppearance",BeginThrallRelease);
 vm->RegisterFunction("RecallRosterActor","PSQAppearance",RecallRosterActor);
 vm->RegisterFunction("ContinuousLoadout","PSQAppearance",ContinuousLoadout);
 vm->RegisterFunction("SelectDrainSkill","PSQAppearance",SelectDrainSkill);
 vm->RegisterFunction("SkinTintRequest","PSQAppearance",SkinTintRequest);
 vm->RegisterFunction("FinishSkinRestore","PSQAppearance",FinishSkinRestore);
 vm->RegisterFunction("RacialCollectionRows","PSQAppearance",RacialCollectionRows);
 vm->RegisterFunction("BeginDigestPool","PSQAppearance",BeginDigestPool);
 vm->RegisterFunction("EndDigestPool","PSQAppearance",EndDigestPool);
 vm->RegisterFunction("CarryRepairRequired","PSQAppearance",CarryRepairRequired);
 vm->RegisterFunction("UpdateCarrySpells","PSQAppearance",UpdateCarrySpells);
 vm->RegisterFunction("DrainRewardRoute","PSQAppearance",DrainRewardRoute);
 vm->RegisterFunction("DrainRoleAllowed","PSQAppearance",DrainRoleAllowed);
 vm->RegisterFunction("AdjustArousalDrain","PSQAppearance",AdjustArousalDrain);
 vm->RegisterFunction("BeginThrallConversion","PSQAppearance",BeginThrallConversion);
 vm->RegisterFunction("ThrallInitialSkills","PSQAppearance",ThrallInitialSkills);
 vm->RegisterFunction("TransformShaderPhase","PSQAppearance",TransformShaderPhase);
 vm->RegisterFunction("SpendDragonSoul","PSQAppearance",SpendDragonSoul);
 vm->RegisterFunction("DrainAttributesBatch","PSQAppearance",DrainAttributesBatch);
 vm->RegisterFunction("CommitOriginalLedger","PSQAppearance",CommitOriginalLedger);
 vm->RegisterFunction("TattooTexture","PSQAppearance",TattooTexture);
 vm->RegisterFunction("SameTexturePath46","PSQPaintReads44",SameTattooPath46);
 vm->RegisterFunction("OwnsTattooTexture","PSQAppearance",OwnsTattooTexture);
 vm->RegisterFunction("PromotionRank","PSQAppearance",PromotionRank);
 vm->RegisterFunction("ApplyPromotionAbilities","PSQAppearance",ApplyPromotionAbilities);
 vm->RegisterFunction("RecordBodyChange","PSQAppearance",RecordBodyChange);
 vm->RegisterFunction("SettleBodyChange","PSQAppearance",SettleBodyChange);
 vm->RegisterFunction("CountInflaterJobs","PSQAppearance",CountInflaterJobs);
 vm->RegisterFunction("TransformStage","PSQAppearance",TransformStage);
 vm->RegisterFunction("RestoreGearStep","PSQAppearance",RestoreGearStep);
 vm->RegisterFunction("GearRetryRequest","PSQAppearance",GearRetryRequest);
 vm->RegisterFunction("ClaimEditTicket","PSQAppearance",ClaimEditTicket);
 vm->RegisterFunction("Mark","PSQPerf49",timeline49::Mark,true);
 vm->RegisterFunction("CastClock","PSQPerf49",timeline49::CastClock,true);
 vm->RegisterFunction("Align","PSQPerf49",timeline49::Align,true);
 vm->BindNativeMethod(new transformCaller::Native<0,decltype(OpenTransformDirection)>(
     "OpenTransformDirection","PSQAppearance",OpenTransformDirection));
 vm->RegisterFunction("ReadTicket","PSQExternalForm046",externalFormCompat::ReadTicket);
 vm->RegisterFunction("CloseTicket","PSQExternalForm046",externalFormCompat::CloseTicket);
 vm->RegisterFunction("GearSubstage","PSQAppearance",GearSubstage);
 vm->RegisterFunction("ThrallOverlayPolicy","PSQAppearance",ThrallOverlayPolicy);
 vm->RegisterFunction("ThrallOverlayFree","PSQAppearance",ThrallOverlayFree);
 vm->RegisterFunction("ThrallOverlayFields","PSQAppearance",ThrallOverlayFields);
 vm->RegisterFunction("ThrallPropertyAction","PSQAppearance",ThrallPropertyAction);
 vm->RegisterFunction("ThrallBondAction","PSQAppearance",ThrallBondAction);
 vm->RegisterFunction("ThrallBondFinish","PSQAppearance",ThrallBondFinish);
 vm->RegisterFunction("ReserveThrallBond","PSQAppearance",ReserveThrallBond);
 vm->RegisterFunction("CheckThrallBond","PSQAppearance",CheckThrallBond);
 vm->RegisterFunction("MenuChoiceCommit","PSQAppearance",MenuChoiceCommit);
 vm->RegisterFunction("MenuWingCommit","PSQAppearance",MenuWingCommit);
 vm->RegisterFunction("MenuColorCommit","PSQAppearance",MenuColorCommit);
 vm->RegisterFunction("MenuGlowCommit","PSQAppearance",MenuGlowCommit);
 vm->RegisterFunction("MenuBodyStep","PSQAppearance",MenuBodyStep);
 vm->RegisterFunction("MenuFutaSize","PSQAppearance",MenuFutaSize);
 vm->RegisterFunction("MenuAppearanceLock","PSQAppearance",MenuAppearanceLock);
 vm->RegisterFunction("MenuNPCWing","PSQAppearance",MenuNPCWing);
 vm->RegisterFunction("MenuToggleAppearance","PSQAppearance",MenuToggleAppearance);
 vm->RegisterFunction("MenuShapeSlider","PSQAppearance",MenuShapeSlider);
 vm->RegisterFunction("MenuListChoice","PSQAppearance",MenuListChoice);
 vm->RegisterFunction("MenuBodyPageIDs","PSQAppearance",MenuBodyPageIDs);
 vm->RegisterFunction("MenuNPCKey","PSQAppearance",MenuNPCKey);
 vm->RegisterFunction("MenuNPCAction","PSQAppearance",MenuNPCAction);
 vm->RegisterFunction("AdvanceAppearanceLook","PSQAppearance",AdvanceAppearanceLook);
 vm->RegisterFunction("OutfitSelectionAllowed","PSQAppearance",OutfitSelectionAllowed);
 vm->RegisterFunction("SetOutfitSelection","PSQAppearance",SetOutfitSelection);
 vm->RegisterFunction("BodySkinSelection","PSQAppearance",BodySkinSelection);
 vm->RegisterFunction("AdvanceTransformFinish","PSQAppearance",AdvanceTransformFinish);
 vm->RegisterFunction("RunEntryStatsNow","PSQAppearance",entry23::Now);
 vm->RegisterFunction("FillOwnedEntryPools","PSQAppearance",entry23::FillLocked);
 vm->RegisterFunction("SyncTransformBonus","PSQAppearance",entry23::SyncBonus);
 vm->RegisterFunction("BeginPoolEdit","PSQAppearance",entry23::BeginEdit);
 vm->RegisterFunction("EndPoolEdit","PSQAppearance",entry23::EndEdit);
 vm->RegisterFunction("TransformationBoosterRate","PSQAppearance",TransformationBoosterRate);
 vm->BindNativeMethod(new transformCaller::Native<0,decltype(execution21::ExecuteTransform)>(
     "ExecuteTransform","PSQAppearance",execution21::ExecuteTransform));
 vm->RegisterFunction("EquipBatch","PSQAppearance",execution21::EquipBatch);
 vm->RegisterFunction("StripBatch","PSQAppearance",execution21::StripBatch);
 vm->RegisterFunction("ExecuteRestore","PSQAppearance",execution21::ExecuteRestore);
 vm->BindNativeMethod(new transformCaller::Native<2,decltype(appearance22::Start)>(
     "StartAppearanceTask","PSQAppearance",appearance22::Start));
 vm->RegisterFunction("ClearReturnedFields24","PSQAppearance",appearance22::ClearReturnedFields);
 vm->RegisterFunction("PeekAppearanceTask25","PSQAppearance",appearance22::Peek,true);
 vm->RegisterFunction("TransformPumpWait26","PSQAppearance",execution21::TransformPumpWait26,true);
 vm->RegisterFunction("JoinBodyRequest25","PSQAppearance",appearance22::JoinBody);
 vm->RegisterFunction("StartBodyRequest24","PSQAppearance",appearance22::StartBody);
 vm->RegisterFunction("SettleBodyRequest24","PSQAppearance",appearance22::SettleTimed);
 vm->RegisterFunction("PollAppearanceTask","PSQAppearance",appearance22::Poll);
 vm->RegisterFunction("GetVersion","PSQAppearance",GetVersion);
 vm->RegisterFunction("IsReady","PSQAppearance",IsReady);
 vm->RegisterFunction("Resolve","PSQUBEAttachment",ubeFuta::Resolve);
 vm->RegisterFunction("IsUBEActor","PSQAppearance",IsUBEActor);
 vm->RegisterFunction("IsUBEEquipment","PSQAppearance",IsUBEEquipment);
 vm->RegisterFunction("SetHidden","PSQAppearance",SetHidden);
 vm->RegisterFunction("Restore","PSQAppearance",Restore);return true;
}
extern std::atomic_bool externalDataReady33;
void OnMessage(SKSE::MessagingInterface::Message* message) {
 if(!message || !ready)return;
 if(ready && message->type==SKSE::MessagingInterface::kPostPostLoad)galleryCompat::capture();
 if(message->type==SKSE::MessagingInterface::kDataLoaded){
  auto* data=RE::TESDataHandler::GetSingleton();
  if(!data || !data->LookupForm<RE::TESQuest>(0xd62,"PSQ PlayerSuccubusQuest.esm")){
   ready=false;externalDataReady33=false;
   SKSE::log::warn("PSQ is missing its core quest. Appearance listeners disabled.");
   return;
  }
  if(!galleryCompat::before.empty())SKSE::GetTaskInterface()->AddTask(galleryCompat::install);
 }
 if(message->type==SKSE::MessagingInterface::kPreLoadGame || message->type==SKSE::MessagingInterface::kNewGame){galleryCompat::load(false);std::scoped_lock lock(appearance22::planLock31);flow50::clean18={};}
 if(message->type==SKSE::MessagingInterface::kPostLoadGame)galleryCompat::load(message->data!=nullptr);
 if(message->type==SKSE::MessagingInterface::kPreLoadGame) potion42::Loading(true);
 if(message->type==SKSE::MessagingInterface::kNewGame) {potion42::Revert(nullptr);potion42::Loading(false);}
 if(message->type==SKSE::MessagingInterface::kPostLoadGame) potion42::Loading(!message->data);
 if(message->type==SKSE::MessagingInterface::kDataLoaded) {
  dsr52::install();
  external33::pluginRegistryReady40=true;
  coronation::scan();
  morphRace50::connect();
  if(coronation::installed)SKSE::GetTaskInterface()->AddTask([]{ coronation::warm(); coronation::royal50::warm(); });
 }
 if(message->type==SKSE::MessagingInterface::kDataLoaded){standalone53::Configure();ubeReference56=ReadUBEReference56();ubeFuta::Configure();appearance22::transformBreastScale::Configure();}
 if(message->type==SKSE::MessagingInterface::kDataLoaded) growth45::RegisterMenu();
 if(message->type==SKSE::MessagingInterface::kPreLoadGame || message->type==SKSE::MessagingInterface::kNewGame) growth45::Reset();
 if(message->type==SKSE::MessagingInterface::kDataLoaded) {
  const auto detected=psq::flight::detect();
  psq::flight::installed.store(detected);
  SKSE::log::info("[PSQ-Flight] backend={}", psq::flight::title(detected.backend));
  if(detected.mixed) SKSE::log::warn("[PSQ-Flight] warning: mixed OSYRN + WingFlight files detected; using loaded DLL ({})",psq::flight::title(detected.backend));
 }
 if(message->type==SKSE::MessagingInterface::kPreLoadGame || message->type==SKSE::MessagingInterface::kNewGame) psqTdf66::Reset();
 if(message->type==SKSE::MessagingInterface::kPreLoadGame) externalDataReady33=false;
 if(message->type==SKSE::MessagingInterface::kDataLoaded || message->type==SKSE::MessagingInterface::kNewGame) externalDataReady33=ready.load();
 if(message->type==SKSE::MessagingInterface::kPostLoadGame) externalDataReady33=ready && message->data!=nullptr;
 if(message->type==SKSE::MessagingInterface::kDataLoaded && ready && !sinkRegistered) {
  scarlet::rememberProxies();
  if(auto* events=SKSE::GetModCallbackEventSource()){
#if !defined(PSQ_TARGET_OSTIM)
   events->AddEventSink(&sceneRoles42::events);
#endif // PSQ_TARGET_OSTIM
   events->AddEventSink(&appearance22::tattooEquipmentSettled);
  }
  if(auto* ui=RE::UI::GetSingleton())ui->AddEventSink(&appearance22::inkEditor);
  vis50::Listen();
  if(auto* controls=RE::ControlMap::GetSingleton())controls->AddEventSink(&timeline49::input);
  if(auto* nodes=SKSE::GetNiNodeUpdateEventSource())nodes->AddEventSink(&exit41::nodeTiming);
  if(auto* events=RE::ScriptEventSourceHolder::GetSingleton()) {
   if(auto* spell=weilong::form<RE::SpellItem>(0xdda))growth45::castTiming.spell=spell->GetFormID();
   if(auto* spell=weilong::form<RE::SpellItem>(0x1241))growth45::castTiming.transform=spell->GetFormID();
   if(growth45::castTiming.spell||growth45::castTiming.transform)
    events->AddEventSink<RE::TESSpellCastEvent>(&growth45::castTiming);
   events->AddEventSink<RE::TESEquipEvent>(&primaryEvents);
   events->AddEventSink<RE::TESSwitchRaceCompleteEvent>(&externalFormCompat::raceEvents);
   psqTdf66::Listen(events);
   sinkRegistered=true;
   storage21::Register();
  }
 }
 if(message->type==SKSE::MessagingInterface::kPreLoadGame || message->type==SKSE::MessagingInterface::kNewGame || message->type==SKSE::MessagingInterface::kPostLoadGame){
  if(message->type==SKSE::MessagingInterface::kNewGame || (message->type==SKSE::MessagingInterface::kPostLoadGame && message->data))weilong::restore();
  static std::atomic_uint64_t loadCycle{};
  const auto expected=++loadCycle;
  if(message->type==SKSE::MessagingInterface::kPostLoadGame && message->data && ready)
   SKSE::GetTaskInterface()->AddTask([expected]{if(ready && expected==loadCycle.load())utilityPowers::RemoveRetiredPowers();});
#if !defined(PSQ_TARGET_OSTIM)
  ++sceneRoles42::loadGeneration;
#endif // PSQ_TARGET_OSTIM
  sceneRoles42::claimed=0;sceneRoles42::gear=0;
#if !defined(PSQ_TARGET_OSTIM)
  if(message->type==SKSE::MessagingInterface::kPostLoadGame && ready && message->data)SKSE::GetTaskInterface()->AddTask([generation=sceneRoles42::loadGeneration.load()]{if(generation==sceneRoles42::loadGeneration.load())sceneRoles42::Send(nullptr,4);});
#endif // PSQ_TARGET_OSTIM
  inkPulse::reset();
  appearance22::inkCycle.reset();
  appearance22::resetInkMemory();
  thrall50::Reset();
  if(message->type!=SKSE::MessagingInterface::kPostLoadGame)
   settlement50::Reset(message->type==SKSE::MessagingInterface::kPreLoadGame);
  else if(ready) {
   if(message->data)thrall50::QueueRehydrate();
   SKSE::GetTaskInterface()->AddTask(settlement50::MakeRecoveryTask());
  }
  gameplay54::Reset();morph54::reset();
  coronation::reset();
  timeline49::Reset();
  vis50::Stop();flow50::Reset();refresh50::Reset();appearance22::ClearUnlock501();
  primaryEvents.Clear();
  exit41::Reset();
  exit41::nodeTiming.reset();
  headRender::Reset();
  outfitPerks38::ResetSatietyRequests();
  satiety40::Reset();
  finishTiming::Reset();
  exitTiming29::Reset();
  appearance22::InvalidatePlan31(nullptr);
  execution21::Reset();
  appearance22::Reset();
  appearance22::ResetBodyTimer();
  bonus23::Reset();
  storage21::Detach();
  {
   std::scoped_lock guard(entryMutex);
   entryFlow.Reset();
   exitFlow.Reset();
  }
  std::scoped_lock guard(lock);++generation;RestoreOwned();
 }
 if(message->type==SKSE::MessagingInterface::kPostLoadGame && message->data){
  if(ready)vis50::BeginLoad();
  appearance22::ReconcileTransformTattoo(true);
  if(ready && externalFormCompat::CosaveValue()==2)
   externalFormCompat::RequestFastUpdate(weilong::form<RE::TESQuest>(0xD62));
 }
}
}
#include "ExternalExport33.inc"
SKSEPluginLoad(const SKSE::LoadInterface* skse) {
 if(!skse)return false;
 SKSE::Init(skse);
 const auto version=skse->RuntimeVersion().string();
 ready=psq::address::ready();
 // Do not register game-facing natives and listeners on an unsupported runtime.
 if(!ready){SKSE::log::error("PSQ v0.52 needs the SE/AE Address Library for {}",version);return false;}
 auto* papyrus=SKSE::GetPapyrusInterface();auto* messages=SKSE::GetMessagingInterface();
 auto* serialization=SKSE::GetSerializationInterface();
 if(!papyrus || !messages || !SKSE::GetTaskInterface() || !serialization ||
    !papyrus->Register(Register) || !messages->RegisterListener(OnMessage)){
  ready=false;return false;
 }
 serialization->SetUniqueID(potion42::scope);
 serialization->SetSaveCallback(potion42::Save);
 serialization->SetLoadCallback(potion42::Load);
 serialization->SetRevertCallback(potion42::Revert);
 SKSE::log::info("PSQ v0.52 API {} loaded", kAppearanceAPI);
 return true;
}


// Explicit fourth component distinguishes this helper from the API 1 build.
SKSEPluginInfo(
 .Version = kSKSEVersion,
 .Name = "PSQ Appearance",
 .Author = "PSQ Reburn contributors",
 .SupportEmail = "",
 .StructCompatibility = SKSE::StructCompatibility::Independent,
 .RuntimeCompatibility = SKSE::VersionIndependence::AddressLibrary
)
