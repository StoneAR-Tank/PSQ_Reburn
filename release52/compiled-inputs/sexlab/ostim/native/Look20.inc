enum class LookAction : int {
    entry = 0, magicCost, entryVisual, visualReady, stripAccessories, stripReady, scaleSuccubus, waterWalk,
    eyes, enterBody, bodyReady, enterSkin, tattoo, hair, enterHairColor, hairReady, entryEnd,
    exitVisual = 30, settleEnergy, exitEffects, exitIdle, exitVisualReady, exitVisualEnd,
    exitLook = 40, removeBuff, removeSpells, scaleHuman, restoreEyes, restoreBody, restoreSkin,
    restoreHairColor, release52, exitLookReady, exitLookEnd,
    exitHair = 60, restoreHair, exitHairReady, exitHairEnd
};

// Each return either requests one engine/third-party call, or completes the phase.
// Re-read the live quest after every VM yield; nothing here survives a load.
int AdvanceAppearanceLook(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest, int owner, int epoch,
                          int last, bool previousResult, bool refresh) {
    if (!IsReady(tag) || !player || player != RE::PlayerCharacter::GetSingleton()) return -1;
    QuestObject script;
    if (GuardTransformWrite(player, quest, nullptr, owner, epoch, true, &script) != 1) return -1;
    auto* raceField = script->GetVariable("PlayerAppearanceRace");
    if (!raceField) return -1;
    if (raceField->IsObject() && raceField->GetObject() && raceField->Unpack<RE::TESRace*>() != player->GetRace()) return -1;
    auto flag = [&](const char* name) {
        auto* v = AutoField(script, name);
        return v && v->IsBool() && v->GetBool();
    };
    auto* originalColor = AutoField(script, "OrgHairColor");
    if (!originalColor) return -1;
    bool hasColor = originalColor->IsObject() && originalColor->GetObject();
    using enum LookAction;
    if ((last == int(enterSkin) && !flag("HenshinHairColor")) ||
        (last == int(enterHairColor) && hasColor) || (last == int(restoreSkin) && previousResult && !hasColor) ||
        (last == int(restoreHairColor) && previousResult)) refresh = true;
    auto spell = [&](const char* name) -> RE::SpellItem* {
        auto* f = AutoField(script, name);
        return f && f->IsObject() ? f->Unpack<RE::SpellItem*>() : nullptr;
    };
    if (last == int(exitVisual)) {
        auto* changing = AutoField(script, "IsHenshinchu");
        if (!changing || !changing->IsBool()) return -1;
        changing->SetBool(true);
    }
    for (int next = last + 1; next <= int(exitHairEnd); ++next) {
        switch (static_cast<LookAction>(next)) {
        case entryEnd: case exitVisualEnd: case exitLookEnd: case exitHairEnd:
            return refresh ? 101 : 100;
        case scaleSuccubus:
            // Restore a typed None so an older saved color property remains writable.
            if (hasColor) *originalColor = RE::BSScript::Variable(originalColor->GetType());
            break;
        case waterWalk:
            if (flag("CanWalkOnTheWater")) if (auto* water = spell("SuccubusWaterWalking")) player->AddSpell(water);
            continue;
        case eyes: if (!flag("HenshinEyes")) continue; break;
        case enterBody: case restoreBody: if (!flag("HenshinBody")) continue; break;
        case enterSkin: if (!flag("HenshinSkin")) continue; break;
        case tattoo: if (!psq::tattoo::needsEntryPaint(flag("HenshinTattoo"),flag("EnableDragonbornSuccubusTattoo"))) continue; break;
        case enterHairColor: if (!flag("HenshinHairColor")) continue; break;
        case settleEnergy: case exitIdle: if (flag("AppearanceRecoveryInProgress")) continue; break;
        case exitEffects: {
            auto* transformed = AutoField(script, "IsHenshined");
            if (!transformed || !transformed->IsBool()) return -1;
            transformed->SetBool(false);
            break;
        }
        case removeSpells:
            if (auto* water = spell("SuccubusWaterWalking")) player->RemoveSpell(water);
            if (auto* armor = spell("SuccubusArmorSpell")) player->RemoveSpell(armor);
            continue;
        default: break;
        }
        return next + (refresh ? 256 : 0);
    }
    return -1;
}
bool OutfitSelectionAllowed(RE::StaticFunctionTag*, int part, int choice, int hornCount, bool available) {
    if (part < 0 || part > 4 || choice < 0) return false;
    if (choice == 0) return true;
    return available && (choice <= 8 || choice == 100 || (part == 3 && choice - 8 <= hornCount));
}

// Result bits: 1 commit acknowledged, 2 refresh equipped models, 4 remove old, 8 equip new.
int SetOutfitSelection(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest, RE::TESRace* race,
                       int owner, int epoch, int part, int choice, RE::TESObjectARMO* previous, RE::TESObjectARMO* next,
                       bool wasEnabled, int source, bool softBody) {
    if (!IsReady(tag) || !player || player != RE::PlayerCharacter::GetSingleton()) return -1;
    QuestObject script;
    if (GuardTransformWrite(player, quest, race, owner, epoch, true, &script) != 1) return -1;
    auto* changing = AutoField(script, "IsHenshinchu");
    auto* transformed = AutoField(script, "IsHenshined");
    if (!changing || !changing->IsBool() || changing->GetBool() || !transformed || !transformed->IsBool() ||
        (transformed->GetBool() && softBody) || part < 0 || part > 4 || choice < 0 || (choice && !next)) return -1;
    if (wasEnabled == (choice > 0) && previous == next && (!choice || choice == source)) return 1;
    int result = CommitOutfitChoice(tag, player, quest, race, owner, epoch, part, choice, next);
    if (result != 1) return -1;
    if (!transformed->GetBool()) return 1;
    return 3 | ((wasEnabled && previous && (choice == 0 || previous != next)) ? 4 : 0) | (choice ? 8 : 0);
}

// Body Change and StorageUtil remain independently installed providers.
int BodySkinSelection(RE::StaticFunctionTag*, bool futa, bool transformed, bool activeForm, bool playerPresent,
                      RE::BSFixedString id, bool available, bool named) {
    bool follow = id.empty() || (futa && _stricmp(id.c_str(), "@follow") == 0);
    if (!follow && !available) return -1;
    if (!follow && !(futa && _stricmp(id.c_str(), "@default") == 0) && !named) return -2;
    // 1=body skin, 2=human, 3=transformed; bit 4 applies to current form; bit 8 stores follow.
    int selection = !futa ? 1 : transformed ? 3 : 2;
    return selection | ((!futa || (playerPresent && transformed == activeForm)) ? 4 : 0) | (follow ? 8 : 0);
}
enum class FinishAction : int {
    entryCost=0, resetClock, chargeEnergy, chargeReady, updateBuff, buffReady, protectHealth, protectionReady, costDone,
    entryFinish=20, fear, crime, setBooster, enableBooster, preModelReady, bodySettle, nodes, modelReady,
    finalSatiety, finalEyes, finalReady, completeVisual, visualComplete, refill, refillReady, finishDone,
    exitEquipment=50, restoreGear, disableBooster, leaveFaction, gearReady, gearDone,
    exitBody=60, clearGear, bodySettleExit, nodesExit, bodyDone,
    exitFinish=70, exitSatiety, exitReady, exitVisual, exitDone
};

namespace finishTiming {
using Clock = std::chrono::steady_clock;
struct Sample { int owner, epoch, action; Clock::time_point started; };
std::mutex sampleLock;
std::optional<Sample> current;

const char* Name(int action) {
    using enum FinishAction;
    switch (static_cast<FinishAction>(action)) {
    case chargeEnergy: return "entry.energy";
    case finalSatiety: return "entry.satiety";
    case finalEyes: return "entry.eyes";
    case exitSatiety: return "exit.satiety";
    default: return nullptr;
    }
}
void Reset() {
    std::scoped_lock guard(sampleLock);
    current.reset();
}
void Advance(int owner,int epoch,int last,int next,bool enabled) {
    const char* finished=Name(last);
    if(!finished && !Name(next))return;
    auto now=Clock::now();
    std::optional<Sample> completed;
    {
        std::scoped_lock guard(sampleLock);
        if(current && current->owner==owner && current->epoch==epoch && current->action==last){
            completed=current;
            current.reset();
        }
        if(enabled && Name(next))current=Sample{owner,epoch,next,now};
    }
    if(enabled && completed){
        double elapsed=std::chrono::duration<double,std::milli>(now-completed->started).count();
        SKSE::log::info("[PSQ-PERF] finish.action26 owner={} epoch={} stage={} elapsedMs={:.1f}",owner,epoch,finished,elapsed);
    }
}
}

int AdvanceTransformFinish(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest, int owner, int epoch,
                           int last, bool refreshNodes, bool refreshBody) {
    if (!IsReady(tag) || !player || player != RE::PlayerCharacter::GetSingleton()) return -1;
    QuestObject s;
    if (GuardTransformWrite(player,quest,nullptr,owner,epoch,true,&s)!=1) return -1;
    auto* race = s->GetVariable("PlayerAppearanceRace");
    if (!race || (race->IsObject() && race->GetObject() && race->Unpack<RE::TESRace*>() != player->GetRace())) return -1;
    auto flag=[&](const char* key){auto* f=AutoField(s,key);return f && f->IsBool() && f->GetBool();};
    using enum FinishAction;
    auto* changing = AutoField(s,"IsHenshinchu");
    auto* transformed = AutoField(s,"IsHenshined");
    if (!changing || !changing->IsBool() || !transformed || !transformed->IsBool()) return -1;
    if (last==int(entryCost)) { changing->SetBool(true); transformed->SetBool(true); }
    for (int i=last+1; i<=int(exitDone); ++i) {
        switch (static_cast<FinishAction>(i)) {
        case costDone: case finishDone: case gearDone: case bodyDone: case exitDone: return 0;
        case chargeEnergy: if (externalFormCompat::ConsumeFreeCharge(owner, epoch)) continue; break;
        case fear: if (!flag("HenshinFear")) continue; break;
        case crime: if (!flag("HenshinIsCrime")) continue; break;
        case enableBooster: if (!flag("EnableSuccubusSpellBooster")) continue; break;
        case bodySettle: if (!flag("HenshinBody")) continue; break;
        case bodySettleExit: if (!refreshBody) continue; break;
        case nodes: case nodesExit: if (!refreshNodes) continue; break;
        case finalSatiety: case exitSatiety: changing->SetBool(false); break;
        default: break;
        }
        if (finishTiming::Name(last) || finishTiming::Name(i))
            finishTiming::Advance(owner,epoch,last,i,flag("EnableEquipmentDiagnostics"));
        return i;
    }
    return -1;
}

float TransformationBoosterRate(RE::StaticFunctionTag*, float experience) {
    return std::isfinite(experience) && experience > 16.f ? std::sqrt(std::sqrt(experience)) * 0.5f : 1.f;
}
