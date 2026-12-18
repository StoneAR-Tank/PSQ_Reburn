namespace externalFormCompat {

std::mutex stateMutex;
psq::externalForm::StateMachine machine;

void Reset() {
    std::scoped_lock lock(stateMutex);
    machine.reset();
}

std::uint8_t CosaveValue() {
    std::scoped_lock lock(stateMutex);
    return machine.cosaveValue();
}

void RestoreCosave(std::uint8_t value) {
    std::scoped_lock lock(stateMutex);
    machine.restoreFromCosave(value);
}

bool RaceInList(RE::BGSListForm* list, RE::TESRace* race) {
    return list && race && list->HasForm(race);
}

psq::externalForm::RaceSignals ClassifyRaceSignals(RE::TESRace* race) {
    psq::externalForm::RaceSignals s{};
    if (!race) return s;
    auto* data = RE::TESDataHandler::GetSingleton();
    if (data) {
        s.isVanillaBeast =
            race == data->LookupForm<RE::TESRace>(843140, "Skyrim.esm") ||
            race == data->LookupForm<RE::TESRace>(10298, "Dawnguard.esm");
        if (auto* normalList = data->LookupForm<RE::BGSListForm>(3426, "RaceCompatibility.esm");
            RaceInList(normalList, race)) {
            s.isRaceCompatPaired = true;
        }
        if (!s.isRaceCompatPaired) {
            if (auto* vampireList = data->LookupForm<RE::BGSListForm>(3427, "RaceCompatibility.esm");
                RaceInList(vampireList, race)) {
                s.isRaceCompatPaired = true;
            }
        }
    }
    if (const char* edid = race->GetFormEditorID(); edid && edid[0] != '\0') {
        s.isKnownExternalEditorId = psq::externalForm::isKnownExternalEditorId(edid);
        s.hasHumanoidVampireEditorId = psq::externalForm::isHumanoidVampireEditorId(edid);
    }
    s.isVanillaHumanoid = outfitPolicy29::VanillaRace(race->GetFormID());
    s.isPlayable = race->data.flags.any(RE::RACE_DATA::Flag::kPlayable);
    s.hasActorTypeNPC = race->HasKeywordID(0x013794) || race->HasKeywordString("ActorTypeNPC");
    s.hasVampireKeyword = race->HasKeywordID(0x0A82BB) || race->HasKeywordString("Vampire");
    return s;
}

bool IsExternalTransformRace(RE::TESRace* race) {
    return race && psq::externalForm::isExternalTransformRace(ClassifyRaceSignals(race));
}

bool QuestEligible(appearance22::Job& j, RE::PlayerCharacter* player) {
    if (!player || player->IsDead() || !j.q) return false;
    return runtime34::Succubus(j) && !j.flag("UninstallPrepared") && !j.flag("UninstallCleanupBusy");
}

// This spell is private to PSQ. Only its effect calls the parent entry point with a request.
constexpr auto resumePlugin = "PSQ PlayerSuccubusQuest.esm";
constexpr RE::FormID resumeSpell = 0xF041;

bool SceneBlocked(RE::PlayerCharacter* player) {
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!data || !player) return true;
    auto blocks = [&](const char* file, RE::FormID id) {
        if (!data->LookupLoadedModByName(file) && !data->LookupLoadedLightModByName(file)) return false;
        auto* faction = data->LookupForm<RE::TESFaction>(id, file);
        // Unknown framework layout: skip the optional automatic entry.
        return !faction || player->IsInFaction(faction);
    };
    return blocks("SexLab.esm", 0xE50F) || blocks("OStim.esp", 0xD93) || player->HasKeywordString("SexLabActive");
}

void RequestFastUpdate(RE::TESQuest* quest) {
    if(dsr52::pending)dsr52::pump();
    unsigned world;
    { std::scoped_lock lock(stateMutex); if (!machine.needsPump()) return; world = machine.generation(); }
    auto* tasks=SKSE::GetTaskInterface();
    if(!tasks)return;
    tasks->AddTask([world, id = quest ? quest->GetFormID() : 0u] {
        { std::scoped_lock lock(stateMutex); if (world != machine.generation()) return; }
        TryPumpResume(id ? RE::TESForm::LookupByID<RE::TESQuest>(id) : nullptr);
    });
}

void ObserveCurrentState(RE::TESQuest* quest) {
    if (!ready) return;
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player) return;
    auto* q = quest ? quest : weilong::form<RE::TESQuest>(0xD62);
    if (!q) return;
    appearance22::Job j;
    j.quest = q;
    j.q = GameplayQuest(q);
    if (!j.q) return;
    try {
        const bool eligible = QuestEligible(j, player);
        auto* race = player->GetRace();
        const bool external = IsExternalTransformRace(race);
        if (!eligible) {
            std::scoped_lock lock(stateMutex);
            machine.reset();
            return;
        }
        if (external) {
            const bool inSuccubusOrEntering =
                j.flag("IsHenshined") ||
                (j.flag("IsHenshinchu") && j.integer("AppearanceTransformDirection") == 1);
            bool suspended = false;
            {
                std::scoped_lock lock(stateMutex);
                suspended = machine.suspend(inSuccubusOrEntering);
            }
            if (suspended) {
                const char* edid = race && race->GetFormEditorID() ? race->GetFormEditorID() : "";
                SKSE::log::info("[PSQ-ExternalForm] Suspended Succubus form for external race {:08X} ({})",
                                race ? race->GetFormID() : 0u, edid);
            }
        }
    } catch (const std::exception& err) {
        SKSE::log::warn("[PSQ-ExternalForm] ObserveCurrentState: {}", err.what());
    }
}

void OnClaimRecovery(RE::Actor* actor, RE::TESQuest* quest, int result) {
    if (!ready || !quest || !actor || actor != RE::PlayerCharacter::GetSingleton() ||
        IsExternalTransformRace(actor->GetRace())) return;
    bool schedule;
    { std::scoped_lock lock(stateMutex); schedule = machine.claimRecovery(result); }
    if (schedule) RequestFastUpdate(quest);
}

int ReadTicket(RE::StaticFunctionTag*, RE::ActiveEffect* effect) {
    if (!ready || !effect || !effect->spell) return 0;
    auto* data = RE::TESDataHandler::GetSingleton();
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!data || !player || effect->GetTargetActor() != player ||
        effect->spell != data->LookupForm<RE::SpellItem>(resumeSpell, resumePlugin)) return 0;
    const float magnitude = effect->GetMagnitude();
    if (!(magnitude >= 1.f && magnitude <= 16777215.f)) return 0;
    const int ticket = static_cast<int>(magnitude);
    if (static_cast<float>(ticket) != magnitude) return 0;
    std::scoped_lock lock(stateMutex);
    return machine.issued(ticket) ? ticket : 0;
}

void CloseTicket(RE::StaticFunctionTag*, int ticket) {
    std::scoped_lock lock(stateMutex);
    machine.close(ticket);
}

int CallerRequest() {
    // CallParent preserves the child's Papyrus frame and its local ticket even
    // when the engine ActiveEffect has expired during equipment acquisition.
    for (auto* f = transformCaller::activeFrame; f; f = f->previousFrame) {
        auto obj = f->self.IsObject() ? f->self.GetObject() : nullptr;
        const bool receiverFrame = f->owningObjectType && _stricmp(f->owningObjectType->GetName(), "PSQResumeEffect046") == 0;
        const bool receiverSelf = obj && obj->GetTypeInfo() && _stricmp(obj->GetTypeInfo()->GetName(), "PSQResumeEffect046") == 0;
        if (!receiverFrame && !receiverSelf) continue;
        if (!obj) return -1;
        auto* ticket = obj->GetVariable("PSQResumeTicket");
        return ticket && ticket->IsInt() && ticket->GetSInt() > 0 ? ticket->GetSInt() : -1;
    }
    return 0; // A regular cast.
}

bool OnTransformDirectionOpened(int direction, int owner, int epoch, const ScriptObject& script) {
    const int request = CallerRequest();
    auto* player = RE::PlayerCharacter::GetSingleton();
    auto* recovering = AutoField(script, "AppearanceRecoveryInProgress");
    if (request && (!player || player->IsDead() || !player->GetRace() ||
                    SceneBlocked(player) || IsExternalTransformRace(player->GetRace()))) {
        std::scoped_lock lock(stateMutex);
        machine.skip(request);
        return false;
    }
    const bool airborne = request > 0 && external33::Airborne(nullptr,nullptr) != 0;
    std::scoped_lock lock(stateMutex);
    if (request > 0 && airborne) {
        machine.deferUntilLanding(request);
        return false;
    }
    return machine.open(direction, owner, epoch, recovering && recovering->IsBool() && recovering->GetBool(), request);
}

bool ConsumeFreeCharge(int owner, int epoch) {
    std::scoped_lock lock(stateMutex);
    const bool free = machine.isFree(owner, epoch);
    if (free) SKSE::log::info("[PSQ-ExternalForm] Auto entry waived 20 energy owner={} epoch={}",owner,epoch);
    return free;
}

void OnTransformFinished(int direction, int owner, int epoch, bool success) {
    unsigned world;
    {
        std::scoped_lock lock(stateMutex);
        if (!machine.ownsFinish(direction, owner, epoch)) return;
        world = machine.generation();
    }
    auto* tasks=SKSE::GetTaskInterface();
    if(!tasks){
        std::scoped_lock lock(stateMutex);
        machine.finish(world,direction,owner,epoch,false);
        return;
    }
    tasks->AddTask([=] {
        bool schedule;
        { std::scoped_lock lock(stateMutex); schedule = machine.finish(world,direction,owner,epoch,success); }
        if (schedule) TryPumpResume();
    });
}

// OStim answers on a VM thread. Keep only scalars across that boundary and
// re-read the live quest immediately before casting, including manual edits
// that started and finished while the scene provider was busy.
struct ResumeContext50 {
    RE::FormID quest{},race{};
    int owner{},epoch{};
};
static bool AllowedEnergy50(appearance22::Job& j) {
    if(!j.flag("AllowHenshinConsumeEnergy") || j.flag("StopEnergyConsuming"))return true;
    const auto& cost=j.field("HenshinConsumeEnergy");
    if(!cost.IsFloat() || !std::isfinite(cost.GetFloat()))return false;
    return cost.GetFloat()<=0.f || runtime34::Global(j,"SuccubusEnergy")>0.f;
}
static bool CurrentResume50(const ResumeContext50& context, RE::PlayerCharacter* player) {
    if(!ready || !player || !player->GetRace() || player->GetRace()->GetFormID()!=context.race)return false;
    appearance22::Job j;
    j.quest=RE::TESForm::LookupByID<RE::TESQuest>(context.quest);
    if(!j.quest)return false;
    j.q=GameplayQuest(j.quest);
    if(!QuestEligible(j,player) || j.integer("AppearanceOperationId")!=context.owner ||
       j.integer("PSQLoadEpoch")!=context.epoch)return false;
    for(auto name:{"AppearanceRecoveryPending","AppearanceRecoveryInProgress","AppearanceRecoveryRequested",
                   "TransformLoadInitializing","PSQReloadBusy","IsHenshined","AppearanceEditBusy",
                   "IsHenshinchu","BodySelectionRefreshBusy","StatPoolEditBusy"})
        if(j.flag(name))return false;
    auto* expected=j.prop<RE::TESRace>("PlayerAppearanceRace");
    return (!expected || player->GetRace()==expected) && AllowedEnergy50(j);
}
void ApplyOnce(int ticket,ResumeContext50 context={}) try {
    { std::scoped_lock lock(stateMutex); if (!machine.issued(ticket)) return; }
    auto* player = RE::PlayerCharacter::GetSingleton();
    auto* data = RE::TESDataHandler::GetSingleton();
    auto* spell = data ? data->LookupForm<RE::SpellItem>(resumeSpell,resumePlugin) : nullptr;
    auto* ui = RE::UI::GetSingleton();
    if (!player || !player->GetRace() || !spell || spell->effects.empty() || !spell->effects[0] ||
        !spell->effects[0]->baseEffect || !ui || ui->GameIsPaused() || player->IsDead() ||
        IsExternalTransformRace(player->GetRace()) || SceneBlocked(player) ||
        (context.quest && !CurrentResume50(context,player))) {
        CloseTicket(nullptr,ticket);
        SKSE::log::warn("[PSQ-ExternalForm] Auto entry skipped: scene, form or player unavailable");
        return;
    }
    if (external33::Airborne(nullptr,nullptr) != 0) {
        std::scoped_lock lock(stateMutex);
        machine.deferUntilLanding(ticket);
        return;
    }
    RE::MagicTarget::AddTargetData cast{};
    cast.caster = player;
    cast.magicItem = spell;
    cast.effect = spell->effects[0];
    cast.castingSource = RE::MagicSystem::CastingSource::kInstant;
    cast.power = 1.f;
    cast.magnitude = static_cast<float>(ticket);
    if (!player->AddTarget(cast)) {
        CloseTicket(nullptr,ticket);
        SKSE::log::warn("[PSQ-ExternalForm] Auto entry skipped: effect rejected request={}",ticket);
    } else {
        SKSE::log::info("[PSQ-ExternalForm] Auto entry requested once request={}",ticket);
    }
} catch(const std::exception& e) {
    CloseTicket(nullptr,ticket);
    SKSE::log::warn("[PSQ-ExternalForm] Auto entry skipped: {}",e.what());
}

class OStimSceneResult final : public RE::BSScript::IStackCallbackFunctor {
    int request;
    ResumeContext50 context;
    std::atomic_flag consumed=ATOMIC_FLAG_INIT;
public:
    OStimSceneResult(int ticket,ResumeContext50 saved) : request(ticket),context(saved) {}
    void SetObject(const ScriptObject&) override {}
    void operator()(RE::BSScript::Variable result) override {
        if(consumed.test_and_set(std::memory_order_relaxed))return;
        if (!result.IsBool() || result.GetBool()) {
            CloseTicket(nullptr,request);
            SKSE::log::info("[PSQ-ExternalForm] Auto entry skipped: OStim scene or unknown scene state");
            return;
        }
        auto* tasks=SKSE::GetTaskInterface();
        if(!tasks){CloseTicket(nullptr,request);return;}
        tasks->AddTask([ticket=request,saved=context] { ApplyOnce(ticket,saved); });
    }
};

void TryPumpResume(RE::TESQuest* quest) {
    if (!ready) return;
    unsigned world;
    {
        std::scoped_lock lock(stateMutex);
        if (!machine.needsPump()) return;
        world = machine.generation();
    }
    auto clear = [world] {
        std::scoped_lock lock(stateMutex);
        if (world == machine.generation() && machine.needsPump()) machine.reset();
    };
    auto* player = RE::PlayerCharacter::GetSingleton();
    auto* q = quest ? quest : weilong::form<RE::TESQuest>(0xD62);
    appearance22::Job j;
    j.quest = q;
    if (q) j.q = GameplayQuest(q);
    if (!player || !j.q) { clear(); return; }
    int ticket=0;
    try {
        if (!QuestEligible(j, player)) { clear(); return; }
        auto* race = player->GetRace();
        if (!race || IsExternalTransformRace(race)) return;
        if (external33::Airborne(nullptr,q) != 0) return; // The existing quest OnUpdate pumps again after landing.
        if (j.flag("AppearanceRecoveryPending") || j.flag("AppearanceRecoveryInProgress") ||
            j.flag("AppearanceRecoveryRequested") || j.flag("TransformLoadInitializing") || j.flag("PSQReloadBusy")) return;
        if (j.flag("IsHenshined") || j.flag("AppearanceEditBusy") || j.flag("IsHenshinchu") ||
            j.flag("BodySelectionRefreshBusy") || j.flag("StatPoolEditBusy")) { clear(); return; }
        auto* ui = RE::UI::GetSingleton();
        auto* expected = j.prop<RE::TESRace>("PlayerAppearanceRace");
        if (!ui || ui->GameIsPaused() || (expected && race != expected) || SceneBlocked(player)) {
            SKSE::log::info("[PSQ-ExternalForm] Auto entry skipped: scene, menu or player unavailable");
            clear(); return;
        }
        if (!AllowedEnergy50(j)) { clear(); return; }
        auto* data = RE::TESDataHandler::GetSingleton();
        {
            std::scoped_lock lock(stateMutex);
            if (world != machine.generation()) return;
            // A float carries all 24 bits exactly through the scripted magic effect.
            static unsigned serial = static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count());
            serial = serial % 0xFFFFFFu + 1;
            ticket = machine.issue(static_cast<int>(serial));
        }
        if (!ticket) return;
        if (data && (data->LookupLoadedModByName("OStim.esp") || data->LookupLoadedLightModByName("OStim.esp"))) {
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            const ResumeContext50 context{q->GetFormID(),race->GetFormID(),j.integer("AppearanceOperationId"),j.integer("PSQLoadEpoch")};
            RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> callback{new OStimSceneResult(ticket,context)};
            if (!vm || !vm->DispatchStaticCall("OActor", "IsInOStim",
                    RE::MakeFunctionArguments(static_cast<RE::Actor*>(player)),callback)) {
                CloseTicket(nullptr,ticket);
                SKSE::log::warn("[PSQ-ExternalForm] Auto entry skipped: OStim scene query unavailable");
            }
        } else {
            ApplyOnce(ticket);
        }
    } catch (const std::exception& e) {
        if(ticket)CloseTicket(nullptr,ticket);
        else clear();
        SKSE::log::warn("[PSQ-ExternalForm] Auto entry skipped: {}",e.what());
    }
}

class RaceSwitchEvents final : public RE::BSTEventSink<RE::TESSwitchRaceCompleteEvent> {
public:
    RE::BSEventNotifyControl ProcessEvent(
        const RE::TESSwitchRaceCompleteEvent* event,
        RE::BSTEventSource<RE::TESSwitchRaceCompleteEvent>*) override {
        if (!ready || !event || !event->subject) return RE::BSEventNotifyControl::kContinue;
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player || event->subject.get() != player) return RE::BSEventNotifyControl::kContinue;
        ObserveCurrentState();
        return RE::BSEventNotifyControl::kContinue;
    }
};

RaceSwitchEvents raceEvents;

}  // namespace externalFormCompat
