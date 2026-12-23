// All inventory list pointers below belong to the current synchronous engine call.
std::string ReceiptKey(const RE::ExtraUniqueID& id) {
    auto* owner = RE::TESForm::LookupByID(id.baseID);
    if (!owner) return {};
    if (owner->IsPlayerRef()) return "player/" + std::to_string(id.uniqueID);
    auto* file = owner->GetFile(0);
    if (!file && !owner->IsDynamicForm()) return {};
    return (file ? std::string(file->GetFilename()) + "/" + std::to_string(owner->GetLocalFormID())
                 : std::string("dynamic/") + std::to_string(id.baseID)) + "/" + std::to_string(id.uniqueID);
}

std::vector<RE::BSFixedString> CaptureOriginalCopies(RE::StaticFunctionTag* tag, RE::Actor* player,
    RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch, bool busy, std::vector<RE::TESForm*> originals) {
    if (!player || player != RE::PlayerCharacter::GetSingleton() || !IsReady(tag) ||
        GuardTransformWrite(player, quest, race, owner, epoch, busy) != 1) return {};
    std::vector<RE::BSFixedString> keys(originals.size());
    auto* changes = player->GetInventoryChanges(true);
    if (!changes || !changes->entryList) return {};
    auto wanted = Convert(originals);
    auto inventory = player->GetInventory([&](RE::TESBoundObject& obj){return wanted.contains(obj.GetFormID());}, true);
    for (auto* entry : *changes->entryList) {
        if (!entry || !entry->object || !entry->extraLists) continue;
        auto found = inventory.find(entry->object);
        if (found == inventory.end() || found->second.first <= 1) continue;
        for (auto* list : *entry->extraLists) {
            if (!list || !list->HasType<RE::ExtraWorn>()) continue;
            auto* id = list->GetByType<RE::ExtraUniqueID>();
            if (!id) {
                id = new RE::ExtraUniqueID(player->GetFormID(), changes->GetNextUniqueID());
                list->Add(id);
                changes->changed = true;
            }
            auto index = std::find(originals.begin(), originals.end(), entry->object) - originals.begin();
            keys[index] = ReceiptKey(*id);
            break;
        }
    }
    return keys;
}

// 2 = resolved (worn or gone), 1 = submitted, -1 = keep pending.
int OriginalCopyAction(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESObjectARMO* item,
    RE::BSFixedString key, RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch, bool busy,
    bool submit, bool protectSlots) {
    if (!player || player != RE::PlayerCharacter::GetSingleton() || !item || key.empty() || !IsReady(tag) ||
        GuardTransformWrite(player, quest, race, owner, epoch, busy) != 1) return -1;
    auto* changes = player->GetInventoryChanges(true);
    if (!changes || !changes->entryList) return -1;
    RE::ExtraDataList* match = nullptr;
    bool blocked = false;
    int identified = 0;
    for (auto* entry : *changes->entryList) {
        if (!entry || !entry->object || !entry->extraLists) continue;
        if (entry->object != item) {
            if (!submit || !protectSlots) continue;
            auto* armor = entry->object->As<RE::TESObjectARMO>();
            if (protectSlots && armor && entry->IsWorn() && (armor->GetSlotMask().underlying() & item->GetSlotMask().underlying())) blocked = true;
            continue;
        }
        for (auto* list : *entry->extraLists) {
            if (!list) continue;
            auto* id = list->GetByType<RE::ExtraUniqueID>();
            if (!id) continue;
            ++identified;
            if (ReceiptKey(*id) != key.c_str()) continue;
            if (match) return -1;
            match = list;
        }
    }
    if (!match) {
        // A missing receipt is final only when every remaining copy has a distinct instance record.
        auto state = ReadExitArmorState(tag, player, item, race, false);
        return state.size() == 2 && state[0] >= 0 && state[0] == identified ? 2 : -1;
    }
    if (match->HasType<RE::ExtraWorn>() || match->HasType<RE::ExtraWornLeft>()) return 2;
    auto* manager = RE::ActorEquipManager::GetSingleton();
    if (!submit || blocked || !manager) return -1;
    manager->EquipObject(player, item, match, 1, nullptr, true, false, false);
    return 1;
}

float DigestRemoved(RE::StaticFunctionTag*, int pool, float request, float vaginal, float anal,
    float after, float combinedAfter, float combinedLimit) {
    if (!std::isfinite(request) || !std::isfinite(vaginal) || !std::isfinite(anal) ||
        !std::isfinite(after) || !std::isfinite(combinedAfter) || !std::isfinite(combinedLimit)) return 0;
    auto before = pool == 4 ? request : pool == 2 ? anal : vaginal;
    auto limit = request;
    if (pool != 4 && vaginal + anal - request <= 1.f) {
        before = vaginal + anal;
        after = combinedAfter;
        limit = combinedLimit;
    }
    return std::clamp(before - after, 0.f, (std::max)(0.f, limit));
}

std::vector<float> DrainSettlement(RE::StaticFunctionTag*, float requested, float available, float rank, float experience) {
    const auto settled = psq::drain::settle(
        requested, available, rank, experience,
        psq::drain::cachedMultiplier.load(std::memory_order_relaxed));
    return {settled.amount, settled.reward};
}

RE::Actor* ThrallAt(RE::TESQuest* holder, int slot) {
    if (!holder || slot < 0 || slot >= 4) return nullptr;
    auto ref = holder->GetAliasedRef(slot).get();
    return ref ? ref->As<RE::Actor>() : nullptr;
}
int InspectThralls(RE::StaticFunctionTag*, RE::TESQuest* holder, RE::Actor* target, int mode) {
    int count = 0, vacancy = 4, member = -1;
    for (int i = 0; i < 4; ++i) {
        if (auto* actor = ThrallAt(holder,i)) {
            ++count;
            if (actor == target) member = i;
        } else if (vacancy == 4) vacancy = i;
    }
    return mode == 0 ? count : mode == 1 ? vacancy : member;
}

int StopOwnedShader(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESEffectShader* shader,
    RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch) {
    auto* effects = RE::ProcessLists::GetSingleton();
    if (!effects || !IsReady(tag) || !player || player != RE::PlayerCharacter::GetSingleton() || !shader) return 0;
    int guard = GuardTransformWrite(player, quest, race, owner, epoch, true);
    if (guard != 1) return guard;
    auto handle = player->GetHandle();
    effects->ForEachShaderEffect([&](RE::ShaderReferenceEffect* fx) {
        if (fx && fx->effectData == shader && fx->target == handle) fx->finished = true;
        return RE::BSContainer::ForEachResult::kContinue;
    });
    return 1;
}

int SettingIndex(RE::StaticFunctionTag*, RE::BSFixedString option, bool continuous) {
    if (continuous) {
        if (_stricmp(option.c_str(), "FortifyMagickaSpell") == 0) return 0;
        if (_stricmp(option.c_str(), "FortifyStaminaSpell") == 0) return 1;
        if (_stricmp(option.c_str(), "FortifyHealthSpell") == 0) return 2;
        if (_stricmp(option.c_str(), "FortifyCarrySpell") == 0) return 3;
        if (_stricmp(option.c_str(), "FortifyUnarmedSpell") == 0) return 4;
        if (_stricmp(option.c_str(), "SuccubusStorageSpell") == 0) return 5;
        if (_stricmp(option.c_str(), "FortifySneakSpell") == 0) return 6;
        if (_stricmp(option.c_str(), "EnableFortifyDestruction") == 0) return 7;
        if (_stricmp(option.c_str(), "EnableFortifyIllusion") == 0) return 8;
        if (_stricmp(option.c_str(), "EnableMagicResistance") == 0) return 9;
        if (_stricmp(option.c_str(), "EnableSuccubusSpellBooster") == 0) return 10;
        if (_stricmp(option.c_str(), "EnableFortifyBartar") == 0) return 11;
        if (_stricmp(option.c_str(), "EnableSpellCastingNotification") == 0) return 13;
    }
    if (!continuous) {
        if (_stricmp(option.c_str(), "EnableSuccubusDrainHealthSpell") == 0) return 0;
        if (_stricmp(option.c_str(), "EnableSuccubusDrainStaminaSpell") == 0) return 1;
        if (_stricmp(option.c_str(), "EnableSuccubusDrainFF") == 0) return 2;
        if (_stricmp(option.c_str(), "CreatePenisSpellSelf") == 0) return 3;
        if (_stricmp(option.c_str(), "CreatePenisSpellOther") == 0) return 4;
        if (_stricmp(option.c_str(), "SuccubusCurseSpell") == 0) return 5;
        if (_stricmp(option.c_str(), "StarkRealitySpell") == 0) return 6;
        if (_stricmp(option.c_str(), "SuccuKanashibari") == 0) return 7;
        if (_stricmp(option.c_str(), "SuccubusRaiseArousalSpell") == 0) return 8;
        if (_stricmp(option.c_str(), "SuccubusArousalCloakSpell") == 0) return 9;
        if (_stricmp(option.c_str(), "FortifyMSGBoxSpell") == 0) return 10;
        if (_stricmp(option.c_str(), "SuccubusSpellLearningMSGBoxSpell") == 0) return 11;
        if (_stricmp(option.c_str(), "SuccubusSummonMerchantSpell") == 0) return 12;
        if (_stricmp(option.c_str(), "RestoreMagickaSpell") == 0) return 13;
        if (_stricmp(option.c_str(), "MasturbationSpell") == 0) return 14;
    }
    return -1;
}

using ScriptObject = RE::BSTSmartPointer<RE::BSScript::Object>;
ScriptObject GameplayQuest(RE::TESQuest* quest) {
    ScriptObject obj;
    auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
    auto* handles = vm ? vm->GetObjectHandlePolicy() : nullptr;
    if (handles && quest)
        vm->FindBoundObject(handles->GetHandleForObject(quest->GetFormType(),quest), "playersuccubusquestscript", obj);
    return obj;
}
RE::BSScript::Variable* AutoField(const ScriptObject& script, std::string_view name) {
    return script->GetVariable("::" + std::string(name) + "_var");
}

// Resolve every required field before touching saved state.
int ChangeGameplayMode(RE::StaticFunctionTag*, RE::TESQuest* quest, int group, int mode) {
    constexpr std::array fields{"SatiationEffectMode","AbilityManagementMode","ContinuousAbilityMode"};
    if (group < 0 || group >= int(fields.size()) || mode < 0 || mode > 2) return -1;
    auto script = GameplayQuest(quest);
    if (!script) return -1;
    auto* setting = AutoField(script,fields[group]);
    if (!setting || !setting->IsInt()) return -1;
    if (group == 0) {
        auto* enabled = AutoField(script,"EnableSatiationEffect");
        if (!enabled || !enabled->IsBool()) return -1;
        mode = 1;
        enabled->SetBool(mode != 0);
    }
    if (group == 1 || group == 2) mode = 1; // Managed spells always follow rank.
    setting->SetSInt(mode);
    return mode;
}

constexpr std::array abilityFamilies34{"SuccubusDrainHealthSpell","SuccubusDrainStaminaSpell","SuccubusDrainFF"};
constexpr std::array abilitySwitches34{"EnableSuccubusDrainHealthSpell","EnableSuccubusDrainStaminaSpell","EnableSuccubusDrainFF"};
constexpr std::array otherAbilities34{"CreatePenisSpellSelf","CreatePenisSpellOther","SuccubusCurseSpell","StarkRealitySpell",
        "SuccuKanashibari","SuccubusRaiseArousalSpell","SuccubusArousalCloakSpell","FortifyMSGBoxSpell",
        "SuccubusSpellLearningMSGBoxSpell","SuccubusSummonMerchantSpell","RestoreMagickaSpell","MasturbationSpell"};

namespace utilityPowers {
constexpr std::array<unsigned,2> ids{0xCBF0,0xCBF1};
RE::SpellItem* Resolve(unsigned id) {
    auto* data = RE::TESDataHandler::GetSingleton();
    return data ? data->LookupForm<RE::SpellItem>(id,"PSQ PlayerSuccubusQuest.esm") : nullptr;
}
// Retain the old records for save compatibility. Remove just the player's PSQ passives.
void RemoveRetiredPowers() {
    auto* d=RE::TESDataHandler::GetSingleton();
    if(auto* quest=d?d->LookupForm<RE::TESQuest>(0xD62,"PSQ PlayerSuccubusQuest.esm"):nullptr){
        if(auto script=GameplayQuest(quest)){
            if(auto* v=AutoField(script,"EnableFutanariPower"); v && v->IsBool())v->SetBool(false);
            if(auto* v=AutoField(script,"SkillDrainMode"); v && v->IsInt())v->SetSInt(2);
            if(auto* v=AutoField(script,"AttributeDrainMode"); v && v->IsInt())v->SetSInt(1);
        }
    }
    auto* player=RE::PlayerCharacter::GetSingleton();
    if(!player)return;
    for(unsigned id : {0x1D34u,0xCBF2u,0xEB3u,0xE7Fu}){
        auto* spell=Resolve(id);
        if(spell && player->HasSpell(spell))player->RemoveSpell(spell);
    }
}
int Identify(RE::TESForm* form) {
    if (!form) return 0;
    for (unsigned i=0;i<ids.size();++i)
        if (form->GetLocalFormID()==ids[i] && form==Resolve(ids[i])) return i+1;
    return 0;
}
void Set(RE::Actor* actor,bool enabled) {
    if (!actor) return;
    for (auto id:ids) {
        auto* spell=Resolve(id);
        if (!spell || actor->HasSpell(spell)==enabled) continue;
        if (enabled) actor->AddSpell(spell); else actor->RemoveSpell(spell);
    }
}
}
bool SyncAbilityBook(RE::StaticFunctionTag*, RE::TESQuest* quest, RE::Actor* player, int rank, int mode, std::vector<bool> manual) {
    if (!player || player != RE::PlayerCharacter::GetSingleton() || mode < 0 || mode > 2 || (mode == 2 && manual.size()!=15)) return false;
    auto script = GameplayQuest(quest);
    if (!script) return false;
    std::vector<std::pair<RE::SpellItem*,bool>> actions;
    std::array<RE::BSScript::Variable*,3> flags{};
    std::array<bool,3> values{};
    auto append = [&](const std::string& name, bool enabled) {
        auto* field = AutoField(script,name);
        if (!field || !field->IsObject()) return false;
        actions.emplace_back(field->Unpack<RE::SpellItem*>(),enabled);
        return true;
    };
    for (int index=0; index<15; ++index) {
        bool enabled = mode == 1 ? rank >= psq::rules::UnlockRank(index) : mode == 2 && manual[index];
        if (index == 10 || index == 11 || index == 13 || (index == 5 && rank < 7)) enabled = false;
        if (index < 3) {
            flags[index]=AutoField(script,abilitySwitches34[index]);
            if (!flags[index] || !flags[index]->IsBool()) return false;
            values[index]=enabled;
            for(int tier=1;tier<=8;++tier)
                if(!append(std::string(abilityFamilies34[index])+"0"+std::to_string(tier),enabled && tier==std::clamp(rank,1,8))) return false;
        } else if(!append(otherAbilities34[index-3],enabled)) return false;
    }
    for (auto [spell,enabled] : actions) {
        if (!spell || player->HasSpell(spell)==enabled) continue;
        if (enabled) player->AddSpell(spell); else player->RemoveSpell(spell);
    }
    for (int i=0;i<3;++i) flags[i]->SetBool(values[i]);
    return true;
}

int FHUReceipt(RE::StaticFunctionTag*, RE::TESQuest* quest, int serial, int epoch, int action) {
    auto script = GameplayQuest(quest);
    if (!script) return 0;
    auto* busy=script->GetVariable("FHUTransferReceiptBusy");
    auto* waiting=script->GetVariable("FHUActiveDigestionWaiting");
    auto* request=script->GetVariable("FHUTransferSerial");
    auto* generation=script->GetVariable("FHUTransferReceiptEpoch");
    auto* settled=script->GetVariable("FHUTransferSettlementSerial");
    auto* event=script->GetVariable("FHUTransferEvent");
    auto* prepared=AutoField(script,"UninstallPrepared");
    auto* cleanup=AutoField(script,"UninstallCleanupBusy");
    if(!busy || !busy->IsBool() || !waiting || !waiting->IsBool() || !request || !request->IsInt()
       || !generation || !generation->IsInt() || !settled || !settled->IsInt() || !event || !event->IsString()
       || !prepared || !prepared->IsBool() || !cleanup || !cleanup->IsBool()) return 0;
    if(request->GetSInt()!=serial || generation->GetSInt()!=epoch || !waiting->GetBool()
       || prepared->GetBool() || cleanup->GetBool()) return -1;
    if(action==0) {
        if(busy->GetBool() || settled->GetSInt()==serial || event->GetString().empty()) return -1;
        busy->SetBool(true);
    } else {
        if(!busy->GetBool()) return -1;
        if(action==2) {
            if(settled->GetSInt()==serial) return -1;
            settled->SetSInt(serial);
        }
    }
    return 1;
}

int WriteOutfitChoice(const ScriptObject& script, int part, int choice, RE::TESObjectARMO* next) {
    if (part < 0 || part > 4 || choice < 0 || (choice && !next)) return -1;
    constexpr std::array armor{"PSQSuccubusCuirass","PSQSuccubusBoots","PSQSuccubusGauntlets","PSQSuccubusHorns","PSQSuccubusTail"};
    constexpr std::array flags{"HenshinCuirass","HenshinBoots","HenshinGloves","HenshinHorn","HenshinTail"};
    auto* item=AutoField(script,armor[part]);
    auto* flag=AutoField(script,flags[part]);
    auto* sources=AutoField(script,"TransformPartSources");
    if(!item || (!item->IsObject() && !item->IsNoneObject()) || !flag || !flag->IsBool() || !sources || !sources->IsArray()) return 0;
    auto array=sources->GetArray();
    if(!array || array->size()<=unsigned(part) || !(*array)[part].IsInt()) return 0;
    if(part==3) {
        auto* selection=script->GetVariable("OptionalHornSelectedKey");
        if(!selection || !selection->IsString()) return 0;
        std::string name;
        if(choice>8 && choice!=100) {
            auto* keys=script->GetVariable("OptionalHornKeys");
            if(!keys || !keys->IsArray()) return 0;
            auto names=keys->GetArray();
            if(!names || unsigned(choice-9)>=names->size()) return -1;
            name=(*names)[choice-9].GetString();
        }
        selection->SetString(name);
    }
    if(choice && (choice<=8 || choice==100)) (*array)[part].SetSInt(choice);
    if(next) item->Pack(next);
    else if(item->IsObject()) *item=RE::BSScript::Variable(item->GetType());
    flag->SetBool(choice>0);
    return 1;
}

int CommitOutfitChoice(RE::StaticFunctionTag*, RE::Actor* player, RE::TESQuest* quest, RE::TESRace* race,
    int owner, int epoch, int part, int choice, RE::TESObjectARMO* next) {
    if (!player || player != RE::PlayerCharacter::GetSingleton()) return -1;
    ScriptObject script;
    auto guard = GuardTransformWrite(player,quest,race,owner,epoch,true,&script);
    return guard == 1 ? WriteOutfitChoice(script,part,choice,next) : guard;
}

int ChooseThrall(RE::StaticFunctionTag*, RE::TESQuest* holder, RE::Actor* target, int capacity) {
    if (!holder || !target || target==RE::PlayerCharacter::GetSingleton() || target->IsDead() || target->IsChild()) return -1;
    if (InspectThralls(nullptr,holder,target,2)>=0 || InspectThralls(nullptr,holder,nullptr,0)>=capacity) return -1;
    int slot=InspectThralls(nullptr,holder,nullptr,1);
    if(slot<0 || slot>=4) return -1;
    for(auto* alias:holder->aliases) {
        if(!alias || alias->aliasID!=unsigned(slot)) continue;
        auto* seat=skyrim_cast<RE::BGSRefAlias*>(alias);
        if(!seat || seat->GetActorReference()) return -1;
        seat->ForceRefTo(target);
        return seat->GetActorReference()==target ? slot : -1;
    }
    return -1;
}

int RitualMotion(RE::StaticFunctionTag* tag, RE::Actor* player, RE::BGSReferenceEffect* effect, float duration,
    RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch) {
    if(!IsReady(tag) || !player || player!=RE::PlayerCharacter::GetSingleton() || !effect) return 0;
    int guard=GuardTransformWrite(player,quest,race,owner,epoch,true);
    if(guard!=1) return guard;
    const auto& data=effect->data;
    if(duration>=0 && data.artObject && !data.effectShader && player->Is3DLoaded() && !player->IsDead() && player->GetParentCell()){
        const char* model=data.artObject->GetModel();
        if(model && _stricmp(model,"PSQ\\FX\\Prototype\\psqfx_sustainenter.nif")==0){
            const RE::NiPoint3 rotation{0.f,0.f,player->GetAngleZ()};
            auto* circle=RE::BSTempEffectParticle::Spawn(player->GetParentCell(),1.15f,model,rotation,player->GetPosition(),1.f,0,nullptr);
            SKSE::log::info("[PSQ-VISUAL] entry ground draw owner={} epoch={} spawned={}",owner,epoch,circle!=nullptr);
            if(circle)return 1;
        }
    }
    // Records with inherited rotation use the engine VisualEffect entry point.
    using Flag=RE::BGSReferenceEffect::Flag;
    if(data.flags.any(Flag::kInheritRotation)) return 0;
    if(duration>=0) {
        if(!player->Is3DLoaded() || player->IsDead()) return -1;
        bool face=data.flags.any(Flag::kFaceTarget), camera=data.flags.any(Flag::kAttachToCamera);
        if(data.artObject) player->ApplyArtObject(data.artObject,duration,nullptr,face,camera);
        if(data.effectShader) player->ApplyEffectShader(data.effectShader,duration,nullptr,face,camera);
    } else {
        auto* active=RE::ProcessLists::GetSingleton();
        if(!active) return 0;
        auto handle=player->GetHandle();
        if(data.artObject) active->ForEachModelEffect([&](RE::ModelReferenceEffect* fx) {
            if(fx && fx->target==handle && fx->artObject==data.artObject) fx->finished=true;
            return RE::BSContainer::ForEachResult::kContinue;
        });
        if(data.effectShader) StopOwnedShader(tag,player,data.effectShader,quest,race,owner,epoch);
    }
    return 1;
}

bool ProtectedDrainTarget(RE::StaticFunctionTag*, RE::Actor* target, RE::TESQuest* holder, RE::TESFaction* followers) {
    return !target || target==RE::PlayerCharacter::GetSingleton() || target->IsPlayerTeammate() ||
        (followers && target->IsInFaction(followers)) || InspectThralls(nullptr,holder,target,2)>=0;
}

float TransferAttribute(RE::StaticFunctionTag* tag, RE::Actor* target, RE::Actor* player, RE::TESQuest* holder,
    RE::TESFaction* followers, RE::BSFixedString name, float requested) {
    if(!player || player!=RE::PlayerCharacter::GetSingleton() || ProtectedDrainTarget(tag,target,holder,followers)
        || target->IsDead() || player->IsDead() || !std::isfinite(requested)) return 0;
    auto av=RE::ActorValueList::LookupActorValueByName(name.c_str());
    if(av!=RE::ActorValue::kHealth && av!=RE::ActorValue::kMagicka && av!=RE::ActorValue::kStamina) return 0;
    auto* from=target->AsActorValueOwner();
    auto* to=player->AsActorValueOwner();
    float floor=av==RE::ActorValue::kHealth ? 1.f : 0.f;
    float base=from->GetBaseActorValue(av), playerBase=to->GetBaseActorValue(av);
    float maximum=target->GetActorValueMax(av);
    float amount=(std::min)({requested,base-floor,maximum-floor});
    float original=from->GetActorValue(av), originalPlayer=to->GetActorValue(av);
    if(!(amount>0) || !std::isfinite(base+playerBase+original+originalPlayer+maximum)) return 0;
    if(floor>0) from->RestoreActorValue(av,maximum);
    from->SetActorValue(av,base-amount);
    float debited=std::clamp(base-from->GetBaseActorValue(av),0.f,amount);
    float received=0;
    if(debited>0) {
        to->SetActorValue(av,playerBase+debited);
        float actual=to->GetBaseActorValue(av)-playerBase;
        received=std::clamp(actual,0.f,debited);
        if(actual>debited) to->SetActorValue(av,playerBase+debited);
        if(received<debited) from->SetActorValue(av,base-received);
    }
    auto restore=[&](RE::Actor* actor,float saved){
        auto* values=actor->AsActorValueOwner();
        float goal=(std::max)(floor,(std::min)(saved,actor->GetActorValueMax(av)));
        float delta=goal-values->GetActorValue(av);
        if(delta>0) values->RestoreActorValue(av,delta);
        else if(delta<0) values->DamageActorValue(av,-delta);
    };
    restore(target,original);
    restore(player,originalPlayer);
    return received;
}

float DigestStep(RE::StaticFunctionTag*, float rate, float reserve, float room, bool manual) {
    if(!std::isfinite(rate) || !std::isfinite(reserve) || !std::isfinite(room)) return 0;
    return manual ? (std::max)(0.f,(std::min)({rate,reserve,room})) : (std::min)(rate,reserve);
}

bool ContinuousEntry(RE::StaticFunctionTag*, RE::TESQuest* quest, RE::Actor* player, RE::TESForm* ability, bool enabled,
    int epoch, int owner) {
    if(!player || player!=RE::PlayerCharacter::GetSingleton() || !ability) return true;
    if(epoch>=0) {
        auto script=GameplayQuest(quest);
        if(!script) return false;
        auto* busy=script->GetVariable("StatPoolEditBusy");
        auto* current=script->GetVariable("StatPoolEditEpoch");
        auto* operation=AutoField(script,"AppearanceOperationId");
        if(!busy || !current || !operation || !busy->IsBool() || !current->IsInt() || !operation->IsInt()) return false;
        if(!busy->GetBool() || current->GetSInt()!=epoch || (owner>=0 && operation->GetSInt()!=owner)) return true;
    }
    if(auto* spell=ability->As<RE::SpellItem>(); spell && player->HasSpell(spell)!=enabled) {
        if(enabled) player->AddSpell(spell); else player->RemoveSpell(spell);
    } else if(auto* perk=ability->As<RE::BGSPerk>(); perk && player->HasPerk(perk)!=enabled) {
        if(enabled) player->AddPerk(perk); else player->RemovePerk(perk);
    }
    return true;
}

bool IsLovedOrThrall(RE::Actor* target,bool* known=nullptr) {
    if(known)*known=false;
    if (!target) return false;
    auto* data = RE::TESDataHandler::GetSingleton();
    auto* holder=data?data->LookupForm<RE::TESQuest>(41485, "PSQ PlayerSuccubusQuest.esm"):nullptr;
    if (holder && InspectThralls(nullptr, holder, target, 2) >= 0) {
        return true;
    }
    auto* married=data?data->LookupForm<RE::TESFaction>(0x0C6472, "Skyrim.esm"):nullptr;
    if (married && target->IsInFaction(married)) {
        return true;
    }
    auto* player = RE::PlayerCharacter::GetSingleton();
    auto* playerBase = player ? player->GetActorBase() : nullptr;
    if (!playerBase) return false;
    const auto isLover = [playerBase](RE::TESNPC* npc) {
        if (!npc) return false;
        const auto* rel = RE::BGSRelationship::GetRelationship(npc, playerBase);
        return rel && rel->level.get() == RE::BGSRelationship::RELATIONSHIP_LEVEL::kLover;
    };
    auto* current = target->GetActorBase();
    if(known)*known=holder && married && current;
    if (isLover(current)) return true;
    const auto* leveled = target->extraList.GetByType<RE::ExtraLeveledCreature>();
    if (!leveled) return false;
    for (auto* base : {leveled->originalBase, leveled->templateBase}) {
        if (base && base != current && isLover(base->As<RE::TESNPC>())) return true;
    }
    return false;
}

// Missing relationship providers leave the target protected. Engine
// protection remains mandatory even when the player disables loved protection.
static bool CanDrainKill50(RE::Actor* target,bool requested) {
    if(!requested || !target || target->IsEssential() || target->IsProtected() || target->IsChild())return false;
    if(!psq::drain::protectLoved.load(std::memory_order_relaxed))return true;
    bool known=false;
    const bool loved=IsLovedOrThrall(target,&known);
    return known && !loved;
}

bool FlushDrainDamage(RE::StaticFunctionTag*, RE::Actor* target, float health, float stamina, bool lethal) {
    if(!target || target->IsDeleted() || target->IsDisabled() || target->IsDead() ||
       !std::isfinite(health) || !std::isfinite(stamina)) return false;
    auto* values=target->AsActorValueOwner();
    if(!values)return false;
    // Non-lethal receipts never require a relationship lookup.
    if(health>0){
        lethal=CanDrainKill50(target,lethal);
        const float hp=values->GetActorValue(RE::ActorValue::kHealth);
        if(!std::isfinite(hp))return false;
        if(!lethal)health=(std::min)(health,(std::max)(0.f,hp-1.f));
    }
    if(health>0) values->DamageActorValue(RE::ActorValue::kHealth,health);
    if(stamina>0) values->DamageActorValue(RE::ActorValue::kStamina,stamina);
    return true;
}

std::vector<float> ThrallSkillTick(RE::StaticFunctionTag*, RE::TESQuest* quest, RE::TESQuest* holder, RE::Actor* target,
    int generation,std::vector<float> baseline) {
    if(!target || target->IsDead() || !target->Is3DLoaded() || baseline.size()!=18 ||
        InspectThralls(nullptr,holder,target,2)<0) return {};
    auto script=GameplayQuest(quest);
    if(!script) return {};
    auto* ticket=script->GetVariable("ThrallSkillGrowthGeneration");
    auto* busy=script->GetVariable("ThrallSkillGrowthBusy");
    auto* uninstalled=AutoField(script,"UninstallPrepared");
    auto* cleanup=AutoField(script,"UninstallCleanupBusy");
    if(!ticket || !ticket->IsInt() || ticket->GetSInt()!=generation || !busy || !busy->IsBool() || !busy->GetBool() ||
        !uninstalled || !uninstalled->IsBool() || uninstalled->GetBool() || !cleanup || !cleanup->IsBool() || cleanup->GetBool()) return {};
    auto* values=target->AsActorValueOwner();
    for(int i=0;i<18;++i) {
        auto skill=RE::ActorValue(int(RE::ActorValue::kOneHanded)+i);
        float current=values->GetBaseActorValue(skill);
        float bonus=ThrallSkillBonus(nullptr,current,baseline[i]);
        if(bonus>0) values->ModActorValue(RE::ACTOR_VALUE_MODIFIER::kPermanent,skill,bonus);
        baseline[i]=values->GetBaseActorValue(skill);
    }
    return baseline;
}

bool WriteMenuSetting(RE::StaticFunctionTag*, RE::TESQuest* quest, int index, int iv, float fv, bool bv, bool toggle) {
    constexpr std::array names{
        "EnableDrain",
        "AllowDrainFromFemale",
        "AllowDrainFromBeast",
        "AllowDrainFromUndead",
        "ExtractSemenPotion",
        "AutoExtractSemenPotion",
        "FastMode",
        "AdjustMinEnergyOfHuman",
        "EnableSoulTrap",
        "AllowKill",
        "EnableCaptive",
        "UseArousalAtDrain",
        "EnableSatiationEffect",
        "EnableSatiationNotification",
        "EnableStarvation",
        "AutoGenderSwitch",
        "EnableFutanariPower",
        "EnableAutoAddFlying",
        "ChargeFull",
        "EnablePSQRape",
        "EnableCumInflation",
        "CumInflationAnal",
        "CumInflationOral",
        "FluidNeedArousal",
        "AllowHybrid",
        "EnableDragonbornSuccubusTattoo",
        "HenshinTattoo",
        "EnableBodyPaintTintChangeSatiation",
        "EnableBodyPaintAlphaChangeSatiation",
        "EnableBodyPaintGlowTintChangeSatiation",
        "EnableBodyPaintGlowAlphaChangeSatiation",
        "EnableCursePaintGradient",
        "EnableCursePaintTint",
        "EnableCursePaintAlpha",
        "EnableCursePaintGlowTint",
        "EnableCursePaintGlowAlpha",
        "HenshinSkin",
        "HenshinWings",
        "HenshinHorn",
        "HenshinTail",
        "HenshinCuirass",
        "HenshinBoots",
        "HenshinGloves",
        "HenshinPenis",
        "EnableSuccubusSpellBooster",
        "CanWalkOnTheWater",
        "HenshinIsCrime",
        "HenshinFear",
        "ArousedForceTransform",
        "ArousedForceDeTransform",
        "AllowHenshinAddExposure",
        "AllowHenshinConsumeEnergy",
        "EnableHeightChangeSuccubus",
        "EnableButtChangeSuccubus",
        "EnableGenitalsChangeSuccubus",
        "EnableScrotumChangeSuccubus",
        "EnableSuccubusDrainHealthSpell",
        "EnableSuccubusDrainStaminaSpell",
        "EnableSuccubusDrainFF",
        "PhysicalWeakness",
        "EnableEnergyConsumingBySuccubusSpell",
        "EnableSpellCastingNotification",
        "StopEnergyConsuming",
        "ConsumeTimer",
        "LastConsumeTime",
        "EnableFortifyDestruction",
        "EnableFortifyIllusion",
        "EnableMagicResistance",
        "EnableFortifyBartar",
        "RapeArousalThreshold",
        "RapeHealthThreshold",
        "RapeChance",
        "RestoreMagickaMAX",
        "WingMaxJumpHeight",
        "DefaultJumpHeight",
        "CanFlyingLevel",
        "EnergyConsumptionPerMax",
        "EnergyConsumption",
        "HenshinBuffRateHealth",
        "HenshinBuffRateMagicka",
        "HenshinBuffRateStamina",
        "HenshinBuffRateCarry",
        "SuccubusArmorMagnitude",
        "TransformThreshold",
        "DeTransformThreshold",
        "HenshinConsumeEnergy",
        "ChargeValueAuto",
        "CumInflationIncrement",
        "RequiredToFluid",
        "SuccubusNightEyeStrength",
        "SuccubusHeight",
        "SuccubusButt",
        "SuccubusGenitals",
        "SuccubusScrotum",
        "PSQSkinColorAlpha",
        "PSQSkinColor",
        "HealthBuffInc",
        "HealthBuffDec",
        "MagickaBuffInc",
        "MagickaBuffDec",
        "StaminaBuffInc",
        "StaminaBuffDec",
        "CarryBuffInc",
        "CarryBuffDec",
        "HealthRateBuffInc",
        "HealthRateBuffDec",
        "MagickaRateBuffInc",
        "MagickaRateBuffDec",
        "StaminaRateBuffInc",
        "StaminaRateBuffDec",
        "SpeedBuffInc",
        "SpeedBuffDec",
        "FortifyDestructionMult",
        "FortifyIllusionMult",
        "MagicResistanceMult",
        "PSQSuccubusHairColorInt",
        "HotkeyEnableDrain",
        "HotkeyAllowKill",
        "HotkeyHenshin",
        "HotkeySuccubusStats",
        "HotkeySuccubusCharmSpell",
        "HotkeyMasturbation",
        "HotkeyRestoreMagicka",
        "HotkeyExtractSemenPotion",
        "HotkeyEnableSoulTrap",
        "HotkeyCreatePenisSelf",
        "HotkeyEnergyBar",
        "HotkeyNightEye",
        "", // retired setting; keep subsequent numeric indices stable
        "HotkeyIncreaseNode",
        "HotkeyDecreaseNode",
        "HotkeyHeight",
        "HotkeyButtNode",
        "HotkeyGenitalsNode",
        "HotkeyScrotumNode",
        "HotkeyDigestion",
        "DigestionMode",
        "AWUWingID",
        "HenshinEyes",
        "SuccubusEyeMaterialSelection",
        "SuccubusHairSelection",
        "SuccubusTattooSelection",
        "EnableAproposRepairSpell",
        "AttributeDrainMode",
        "AutoExtractSemenPotionThreshold",
        "CalcMaxEnergyHealth",
        "ConditionToKill",
        "ConditionToSoulTrap",
        "CustomTattooGlowColor",
        "PreserveTattooGlowColor",
        "TattooGlowMode",
        "EnableCustomTattooGlow",
        "DrainValueMultipliers",
        "EXPGainedMultipliers",
        "EnableEnergySenseSpell",
        "EnableEquipmentDiagnostics",
        "FastModeTime",
        "LoversRestoreMult",
        "MinEnergyOfHuman",
        "RacialTraitDrainMode",
        "EnableRankMagicCostReduction",
        "EnableRankShoutCooldownBonus",
        "EnableRankSpeedBonus",
        "SkillDrainMode",
        "LoversDrainMult"
    };
    if(index<0 || index>=int(names.size()) || !*names[index]) return false;
    auto script=GameplayQuest(quest);
    if(!script) return false;
    auto* field=AutoField(script,names[index]);
    if(!field) return false;
    const std::string_view name{names[index]};
    if((name=="EnableDrain" || name=="EnableSoulTrap" || name=="ExtractSemenPotion" || name=="EnableSatiationEffect" || name=="EnableSatiationNotification" || name=="AllowHybrid") && field->IsBool()) field->SetBool(true);
    else if(name=="EnergyConsumptionPerMax" && field->IsFloat()) field->SetFloat(14.f);
    else if(field->IsBool()) field->SetBool(toggle ? !field->GetBool() : bv);
    else if(field->IsInt()) field->SetSInt(iv);
    else if(field->IsFloat() && std::isfinite(fv)) field->SetFloat(fv);
    else return false;
    return true;
}

namespace headRender {
using Completion = std::function<void(int)>;
constexpr unsigned tintSlot = static_cast<unsigned>(RE::BGSHeadPart::HeadPartType::kTotal);
struct Request {
    std::uint64_t ticket{};
    RE::FormID base{}, race{}, quest{}, from{}, to{};
    int owner{}, epoch{};
    unsigned slot{};
    bool busy{}, meshOnly{}, verifyVisible{};
};
std::mutex pendingLock;
std::array<Request,tintSlot+1> pending{};
std::uint64_t sequence{};

RE::BGSHeadPart* Current(RE::TESNPC* base, unsigned slot) {
    if(slot==2u || slot==3u)return ReadTransformHead(nullptr,base,slot==3u);
    return base->GetCurrentHeadPartByType(static_cast<RE::BGSHeadPart::HeadPartType>(slot));
}
void Reset() {
    std::scoped_lock guard(pendingLock);
    pending.fill({});
}
void Trace(const Request& request, const char* phase, int result) {
    spdlog::info("[PSQ-HEAD] {} ticket={} owner={} epoch={} slot={} old={:08X} new={:08X} meshOnly={} result={}",
        phase,request.ticket,request.owner,request.epoch,request.slot,request.from,request.to,request.meshOnly,result);
    spdlog::default_logger()->flush();
}
// SKSE's Actor.ChangeHeadPart updates the NPC record synchronously and queues
// the loaded-mesh change. A second edit before that task runs still needs to
// remove the ORIGINAL visible mesh, even though the NPC record has advanced.
void Submit(Request request, Completion done) {
    {
        std::unique_lock guard(pendingLock);
        auto& previous=pending[request.slot];
        if(request.verifyVisible && previous.ticket){
            // A read/repair pass never supersedes an actual head edit.
            guard.unlock();
            if(done)done(0);
            return;
        }
        if(previous.ticket && previous.base==request.base && previous.race==request.race &&
            request.slot!=tintSlot && previous.to==request.from)
            request.from=previous.from;
        request.ticket=++sequence;
        previous=request;
    }
    Trace(request,"queued",1);
    SKSE::GetTaskInterface()->AddTask([request,done=std::move(done)] {
        bool active;
        {
            std::scoped_lock guard(pendingLock);
            auto& slot=pending[request.slot];
            active=slot.ticket==request.ticket;
            if(active)slot={};
        }
        auto execute=[&]() -> int {
            if(!active)return -1;
            auto* actor=RE::PlayerCharacter::GetSingleton();
            auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(request.quest);
            auto* base=actor?actor->GetActorBase():nullptr;
            auto* race=actor?actor->GetRace():nullptr;
            if(!base || base->GetFormID()!=request.base || !race || race->GetFormID()!=request.race ||
                GuardTransformWrite(actor,quest,race,request.owner,request.epoch,request.busy)!=1)return -1;
            if(request.slot==tintSlot) {
                auto* color=base->headRelatedData?base->headRelatedData->hairColor:nullptr;
                if(!color || color->GetFormID()!=request.to)return -1;
                if(actor->Is3DLoaded() && actor->GetFaceNode()) {
                    Trace(request,"tint.begin",1);
                    actor->UpdateHairColor();
                }
                return 1;
            }
            auto* from=RE::TESForm::LookupByID<RE::BGSHeadPart>(request.from);
            auto* to=RE::TESForm::LookupByID<RE::BGSHeadPart>(request.to);
            if(!from || !to || from->type!=to->type || from->type.underlying()!=request.slot)return -1;
            if(Current(base,request.slot)!=to)return -1;
            if(from==to)return 1;
            if(!actor->Is3DLoaded() || !actor->GetFaceNode())return request.meshOnly ? -1 : 1;
            if(request.verifyVisible){
                auto* face=actor->GetFaceNode();
                if(!face || from->formEditorID.empty() || to->formEditorID.empty() ||
                    face->GetObjectByName(to->formEditorID) || !face->GetObjectByName(from->formEditorID))return 1;
                Trace(request,"hair.repair58",1);
            }
            Trace(request,"mesh.begin",1);
            const bool hair52=request.slot==3u;
            if(hair52)coronation::hairEdge52(actor,request.owner,request.epoch,false);
            actor->ChangeHeadPart(from,to);
            if(hair52)coronation::hairEdge52(actor,request.owner,request.epoch,true);
            return 1;
        };
        const int result=execute();
        Trace(request,"complete",result);
        if(done)done(result);
    });
}
}

int ScheduleHairTint(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESNPC* base, RE::BGSColorForm* color,
    RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch, bool busy, headRender::Completion done) {
    if(!IsReady(tag) || !player || player!=RE::PlayerCharacter::GetSingleton() || !base ||
        base!=player->GetActorBase() || !color || !quest || !player->GetRace())return 0;
    const int guard=GuardTransformWrite(player,quest,race,owner,epoch,busy);
    if(guard!=1)return guard;
    base->SetHairColor(color);
    // A color form can be edited in place, so pointer equality alone cannot
    // skip the visible tint update.
    const bool guardBusy=busy && bool(done);
    headRender::Submit({0,base->GetFormID(),player->GetRace()->GetFormID(),quest->GetFormID(),0,
        color->GetFormID(),owner,epoch,headRender::tintSlot,guardBusy,false},std::move(done));
    return 1;
}
int ApplyHairTint(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESNPC* base, RE::BGSColorForm* color,
    RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch, bool busy) {
    return ScheduleHairTint(tag,player,base,color,quest,race,owner,epoch,busy,{});
}

int DrainPotionCount(RE::StaticFunctionTag*,float amount) {
    if(!std::isfinite(amount) || amount<50.f) return 0;
    return int((std::min)(double(amount)/50.0,double(INT_MAX)));
}

int RetryOriginalBatch(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest, RE::TESRace* race,
    int owner, int epoch, bool busy, std::vector<RE::TESForm*> retry, int count, std::vector<RE::TESForm*> protect,
    std::vector<RE::TESForm*> originals, std::vector<RE::BSFixedString> keys) {
    if (!IsReady(tag) || !player || player!=RE::PlayerCharacter::GetSingleton() || count<0 ||
        unsigned(count)>retry.size() || originals.size()!=keys.size()) return 0;
    if(GuardTransformWrite(player,quest,race,owner,epoch,busy)!=1) return -1;
    const auto excluded=Convert(protect);
    // Preflight every legacy form before the first actor mutation.
    for(int i=0;i<count;++i) {
        auto* item=retry[i] ? retry[i]->As<RE::TESObjectARMO>() : nullptr;
        if(!item || excluded.contains(item->GetFormID())) continue;
        auto it=std::find(originals.begin(),originals.end(),item);
        if(it!=originals.end() && !keys[it-originals.begin()].empty()) continue;
        auto live=ReadExitArmorState(tag,player,item,race,true);
        if(live.size()!=2 || (live[0]>1 && live[1]==0)) return 0;
        if(live[0]==1 && live[1]==0) {
            auto* changes=player->GetInventoryChanges(true);
            if(!changes || !changes->entryList) return 0;
            for(auto* entry:*changes->entryList) {
                if(!entry || entry->object!=item || !entry->extraLists) continue;
                unsigned lists=0;
                for(auto* list:*entry->extraLists) { if(!list || ++lists>1) return 0; }
                if(lists==0) return 0;
            }
        }
    }
    bool pending=false;
    for(int i=0;i<count;++i) {
        auto* item=retry[i] ? retry[i]->As<RE::TESObjectARMO>() : nullptr;
        if(!item || excluded.contains(item->GetFormID())) continue;
        auto it=std::find(originals.begin(),originals.end(),item);
        auto key=it==originals.end() ? RE::BSFixedString{} : keys[it-originals.begin()];
        if(!key.empty()) {
            auto result=OriginalCopyAction(tag,player,item,key,quest,race,owner,epoch,busy,true,true);
            if(result==1) result=OriginalCopyAction(tag,player,item,key,quest,race,owner,epoch,busy,false,true);
            pending |= result!=2;
        } else {
            auto result=SubmitOriginalArmor(tag,player,item,quest,race,owner,epoch,busy);
            if(result==0) { pending=true; continue; }
            if(result==1) {
                auto live=ReadExitArmorState(tag,player,item,race,false);
                result=live.size()==2 && (live[0]==0 || live[1]==1) ? 2 : -1;
            }
            pending |= result!=2;
        }
    }
    return pending ? 1 : 2;
}

RE::BGSHeadPart* ResolveHairChoice(RE::StaticFunctionTag*, int choice) {
    constexpr std::array ids{27426u,48663u,31678u,40047u};
    auto* catalog=RE::TESDataHandler::GetSingleton();
    if(choice<1 || choice>4 || !catalog) return nullptr;
    auto* part=catalog->LookupForm<RE::BGSHeadPart>(ids[choice-1],"[Dint999] BDOr_Hairstyles.esp");
    return part && part->type.underlying()==3 ? part : nullptr;
}

int ScheduleHeadSwap(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESNPC* base, RE::BGSHeadPart* oldPart,
    RE::BGSHeadPart* newPart, RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch, bool busy,
    bool meshOnly, headRender::Completion done,bool verifyVisible=false) {
    if(!IsReady(tag) || !player || player!=RE::PlayerCharacter::GetSingleton() || !base ||
        base!=player->GetActorBase() || !newPart || !oldPart || !quest || !player->GetRace() ||
        oldPart->type!=newPart->type || !newPart->type.underlying() || newPart->type.underlying()>=headRender::tintSlot)
        return 0;
    const int guard=GuardTransformWrite(player,quest,race,owner,epoch,busy);
    if(guard!=1)return guard;
    auto* current=headRender::Current(base,newPart->type.underlying());
    if(!meshOnly && current!=oldPart && current!=newPart)return -1;
    if(meshOnly && current!=newPart)return -1;
    if(!meshOnly && current!=newPart)base->ChangeHeadPart(newPart);
    // A duplicate request whose predecessor is still pending will inherit that
    // predecessor's original visible mesh in Submit. Otherwise it is a no-op.
    if(!meshOnly && current==newPart)oldPart=newPart;
    const bool guardBusy=busy && bool(done);
    headRender::Submit({0,base->GetFormID(),player->GetRace()->GetFormID(),quest->GetFormID(),oldPart->GetFormID(),
        newPart->GetFormID(),owner,epoch,newPart->type.underlying(),guardBusy,meshOnly,verifyVisible},std::move(done));
    return 1;
}
int SwitchHead(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESNPC* base, RE::BGSHeadPart* oldPart,
    RE::BGSHeadPart* newPart, RE::TESQuest* quest, RE::TESRace* race, int owner, int epoch, bool busy, bool meshOnly) {
    return ScheduleHeadSwap(tag,player,base,oldPart,newPart,quest,race,owner,epoch,busy,meshOnly,{});
}

bool TattooGradient(RE::StaticFunctionTag*, RE::TESQuest* quest, float ratio) {
    auto script=GameplayQuest(quest);
    if(!script || !std::isfinite(ratio)) return false;
    constexpr std::array options{"EnableCustomTattooGlow","PreserveTattooGlowColor","EnableBodyPaintTintChangeSatiation",
        "EnableBodyPaintGlowTintChangeSatiation","EnableBodyPaintGlowAlphaChangeSatiation"};
    std::array<bool,5> on{};
    for(size_t i=0;i<on.size();++i) {
        auto* v=AutoField(script,options[i]);
        if(!v || !v->IsBool()) return false;
        on[i]=v->GetBool();
    }
    auto* start=AutoField(script,"CustomTattooGlowColor");
    auto* end=AutoField(script,"BPGTintColorEnd");
    auto* opacity=script->GetVariable("BPGCurrentAlpha");
    auto* glow=script->GetVariable("BPGTintCurrentColor");
    auto* opacityStart=AutoField(script,"BPGAlphaStart");
    auto* delta=script->GetVariable("BPGAlphaDef");
    if(!start || !start->IsInt() || !end || !end->IsInt() || !opacity || !opacity->IsFloat() || !glow || !glow->IsInt()
        || !opacityStart || !opacityStart->IsFloat() || !delta || !delta->IsFloat()) return false;
    float distance=std::abs(1.f-ratio);
    struct Channel {RE::BSScript::Variable* output;float value;};
    struct Color { RE::BSScript::Variable* packed; std::array<Channel,3> channels; };
    std::vector<Color> gradients;
    for(auto prefix:{"BP","BPG"}) {
        if(prefix==std::string_view("BP") ? !on[2] : (!on[3] || on[0])) continue;
        std::string key=prefix;
        Color color{script->GetVariable(key+"TintCurrentColor"),{}};
        if(!color.packed || !color.packed->IsInt()) return false;
        int i=0;
        for(auto suffix:{"Red","Green","Blue"}) {
            auto* upper=script->GetVariable(key+"TintColorMax"+suffix);
            auto* def=script->GetVariable(key+"TintDef"+suffix);
            auto* out=script->GetVariable(key+"TintColorTemp"+suffix);
            if(!upper || !upper->IsFloat() || !def || !def->IsFloat() || !out || !out->IsFloat()) return false;
            float v=upper->GetFloat()-def->GetFloat()*distance;
            // Preserve ColorComponent's signed-to-unsigned channel shifts for legacy settings.
            if(!std::isfinite(v) || double(v)<INT_MIN || double(v)>INT_MAX) return false;
            color.channels[i++]={out,v};
        }
        gradients.push_back(color);
    }
    if(on[0]) {
        uint32_t rgb=start->GetUInt();
        if(on[1]) rgb=0xffffff;
        else if(on[3]) {
            auto fraction=std::clamp(ratio,0.f,1.f);
            for(auto shift:{16,8,0}) {
                int first=(end->GetUInt()>>shift)&255, last=(rgb>>shift)&255;
                auto component=uint32_t(first+(last-first)*fraction);
                rgb=(rgb & ~(255u<<shift)) | (component<<shift);
            }
        }
        glow->SetUInt(rgb);
        opacity->SetFloat(2.f);
    }
    for(auto& gradient:gradients) {
        uint32_t rgb=gradient.packed->GetUInt()&0xff000000u;
        int shift=16;
        for(auto& ch:gradient.channels) {
            ch.output->SetFloat(ch.value);
            rgb=(rgb & ~(255u<<shift)) | (static_cast<uint32_t>(static_cast<int>(ch.value))<<shift);
            shift-=8;
        }
        gradient.packed->SetUInt(rgb);
    }
    if(on[4]) opacity->SetFloat(opacityStart->GetFloat()-delta->GetFloat()*distance);
    return true;
}

