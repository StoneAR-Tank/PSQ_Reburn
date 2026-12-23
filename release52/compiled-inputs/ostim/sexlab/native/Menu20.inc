// Access the race and load from the saved quest before modifying any selection.
int MenuAppearanceGuard(RE::TESQuest* quest, int owner, int epoch, bool busy, ScriptObject& script) {
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player || !IsReady(nullptr)) return 0;
    int result = GuardTransformWrite(player, quest, nullptr, owner, epoch, busy, &script);
    if (result != 1) return result;
    auto* variable = script->GetVariable("PlayerAppearanceRace");
    if (!variable) return 0;
    auto* race = variable->IsObject() ? variable->Unpack<RE::TESRace*>() : nullptr;
    return !race || race == player->GetRace() ? 1 : -1;
}

int MenuChoiceCommit(RE::StaticFunctionTag*, RE::TESQuest* quest, int owner, int epoch, bool busy, int kind,
                     int choice, int limit, RE::TESForm* resource, bool eyeApplied) {
    ScriptObject script;
    int guard = MenuAppearanceGuard(quest, owner, epoch, busy, script);
    if (guard != 1) return guard;
    if (choice < 0) return -1;
    switch (kind) {
    case 0: { // Eye material
        if (choice > limit) return -1;
        if (choice && (!resource || !resource->As<RE::BGSTextureSet>())) return -2;
        auto* enabled = AutoField(script, "HenshinEyes");
        auto* selected = AutoField(script, "SuccubusEyeMaterialSelection");
        auto* original = AutoField(script, "OrgEyes");
        if (!enabled || !enabled->IsBool() || !selected || !selected->IsInt() || !original) return 0;
        if (!choice && !enabled->GetBool() && (!original->IsObject() || !original->GetObject())) return 1;
        if (choice && choice == selected->GetSInt() && eyeApplied) return 1;
        if (choice) selected->SetSInt(choice);
        enabled->SetBool(choice != 0);
        return 2;
    }
    case 1: { // Hair
        auto* changing = AutoField(script, "IsHenshinchu");
        auto* selected = AutoField(script, "SuccubusHairSelection");
        if (!changing || !changing->IsBool() || !selected || !selected->IsInt()) return 0;
        if (changing->GetBool() || choice > 4) return -1;
        if (choice && (!resource || !resource->As<RE::BGSHeadPart>())) return -2;
        selected->SetSInt(choice);
        return 2;
    }
    case 2: {
        auto* selected = AutoField(script, "SuccubusTattooSelection");
        if (!selected || !selected->IsInt()) return 0;
        if (!psq::scarlet::validMark(choice)) return -1;
        selected->SetSInt(choice);
        return 2;
    }
    case 3:
    case 4: {
        auto* part = AutoField(script, kind == 3 ? "PlayerHumanSchlong" : "PlayerSuccubusSchlong");
        if (!part) return 0;
        auto* armor = resource ? resource->As<RE::TESObjectARMO>() : nullptr;
        if (choice > 2 || !armor) return -2;
        part->Pack(armor);
        return 2;
    }
    default: return -1;
    }
}

// Preparation snapshots only cross the native boundary as forms. The caller
// executes the requested equipment/third-party operations through their owner-aware entry points.
int MenuWingCommit(RE::StaticFunctionTag*, RE::TESQuest* quest, int owner, int epoch, bool busy, int choice,
                   RE::TESObjectARMO* next, RE::SpellItem* awu, RE::TESObjectARMO* previous, RE::TESObjectARMO* original) {
    ScriptObject script;
    int guard = MenuAppearanceGuard(quest, owner, epoch, busy, script);
    if (guard != 1) return guard;
    auto* changing = AutoField(script,"IsHenshinchu");
    auto* active = AutoField(script,"IsHenshined");
    auto* enabled = AutoField(script,"HenshinWings");
    auto* selected = AutoField(script,"PSQSuccubusWings");
    auto* backup = AutoField(script,"OrgWings");
    auto* awuID = AutoField(script,"AWUWingID");
    if (!changing || !changing->IsBool() || !active || !active->IsBool() || !enabled || !enabled->IsBool() ||
        !selected || !backup || !awuID || !awuID->IsInt()) return 0;
    if (choice == INT_MIN || choice > 19 || changing->GetBool()) return -1;
    if ((choice < 0 && !awu) || (choice > 0 && !next)) return -2;
    auto getArmor = [](RE::BSScript::Variable* v){ return v->IsObject() ? v->Unpack<RE::TESObjectARMO*>() : nullptr; };
    if (getArmor(selected) != previous || getArmor(backup) != original) return -1;
    const bool worn = active->GetBool(), wasEnabled = enabled->GetBool();
    int actions = 1;
    if (choice < 0) {
        if (worn && wasEnabled && previous) actions |= 2;
        selected->Pack(static_cast<RE::TESObjectARMO*>(nullptr));
        enabled->SetBool(true);
        awuID->SetSInt(-choice);
        return actions | 4;
    }
    if (awuID->GetSInt() > 0) { awuID->SetSInt(0); actions |= 4; }
    if (wasEnabled == (choice != 0) && (!choice || previous == next)) return actions;
    if (worn && wasEnabled && previous) actions |= 2;
    if (choice) {
        if (worn && !wasEnabled) {
            auto* player = RE::PlayerCharacter::GetSingleton();
            backup->Pack(player->GetWornArmor(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(32768u)));
        }
        selected->Pack(next);
        if (worn) actions |= 8;
    } else if (worn && wasEnabled) {
        if (original) actions |= 16;
        backup->Pack(static_cast<RE::TESObjectARMO*>(nullptr));
    }
    enabled->SetBool(choice != 0);
    return actions;
}

int MenuColorCommit(RE::StaticFunctionTag*, RE::TESQuest* quest, int kind, int value, int owner, int epoch, bool busy) {
    auto script = GameplayQuest(quest);
    if (!script) return 0;
    if (owner >= 0) {
        int guard = MenuAppearanceGuard(quest,owner,epoch,busy,script);
        if (guard != 1) return guard;
    }
    auto* skin = AutoField(script,"PSQSkinColor");
    auto* alpha = AutoField(script,"PSQSkinColorAlpha");
    auto* hair = AutoField(script,"PSQSuccubusHairColorInt");
    auto* enabledSkin = AutoField(script,"HenshinSkin");
    auto* enabledHair = AutoField(script,"HenshinHairColor");
    auto* active = AutoField(script,"IsHenshined");
    if (!skin || !skin->IsInt() || !alpha || !alpha->IsInt() || !hair || !hair->IsInt() ||
        !enabledSkin || !enabledSkin->IsBool() || !enabledHair || !enabledHair->IsBool() || !active || !active->IsBool()) return 0;
    if (kind == 3 || kind == 4) {
        (kind == 3 ? enabledSkin : enabledHair)->SetBool(value != 0);
        return 1;
    }
    if (kind == 5) { // Copy the active tint mask, including its existing alpha.
        skin->SetSInt(value);
        alpha->SetUInt(uint32_t(value) >> 24);
        return 1;
    }
    if (kind == 0 || kind == 2) {
        if (kind == 2) alpha->SetSInt(std::clamp(value,0,255));
        uint32_t rgb = kind == 0 ? uint32_t(value) : skin->GetUInt();
        skin->SetUInt((rgb & 0xffffffu) | (uint32_t(std::clamp(alpha->GetSInt(),0,255)) << 24));
    } else if (kind == 1) hair->SetSInt(value);
    else return -1;
    if (!active->GetBool()) return 2;
    if (kind != 1 && !enabledSkin->GetBool()) return 3;
    if (kind == 1 && !enabledHair->GetBool()) return 4;
    return 1;
}

int MenuGlowCommit(RE::StaticFunctionTag*, RE::TESQuest* quest, int mode, int color, bool setColor) {
    auto s = GameplayQuest(quest);
    if (!s) return 0;
    if (mode < 0 || mode > 2) return -1;
    auto* m = AutoField(s,"TattooGlowMode"); auto* c = AutoField(s,"CustomTattooGlowColor");
    auto* enabled = AutoField(s,"EnableCustomTattooGlow"); auto* preserve = AutoField(s,"PreserveTattooGlowColor");
    if (!m || !m->IsInt() || !c || !c->IsInt() || !enabled || !enabled->IsBool() || !preserve || !preserve->IsBool()) return 0;
    if (setColor) c->SetSInt(color);
    m->SetSInt(mode);
    enabled->SetBool(mode != 0);
    preserve->SetBool(mode == 1);
    return 1;
}

int MenuBodyStep(RE::StaticFunctionTag*, RE::TESQuest* quest, int owner, int epoch, bool busy,
                 int choice, RE::BSFixedString id, RE::BSFixedString label, bool accepted, bool finish) {
    ScriptObject s;
    int guard = MenuAppearanceGuard(quest,owner,epoch,busy,s);
    if (guard != 1) return guard;
    auto* lock = s->GetVariable("BodySelectionRefreshBusy");
    auto* changing = AutoField(s,"IsHenshinchu"); auto* active = AutoField(s,"IsHenshined");
    auto* req = s->GetVariable("BCNGBodyRequest"); auto* owned = s->GetVariable("BCNGBodyOwned");
    auto* select = AutoField(s,"SuccubusBodySelection"); auto* preset = s->GetVariable("BCNGSelectedPresetId");
    auto* name = s->GetVariable("TransformPresetName"); auto* use = AutoField(s,"HenshinBody");
    auto* clear = s->GetVariable("BCNGBodyClearOnly"); auto* version = s->GetVariable("TransformPresetCatalogVersion");
    auto* sync = s->GetVariable("BCNGBodyNeedsSync"); auto* applied = s->GetVariable("BCNGBodyAppliedPreset");
    auto* load = s->GetVariable("BCNGBodyAppliedLoad");
    if (!lock || !lock->IsBool() || !changing || !changing->IsBool() || !active || !active->IsBool() || !req || !req->IsInt() ||
        !owned || !owned->IsBool() || !select || !select->IsInt() || !preset || !preset->IsString() || !name || !name->IsString() ||
        !use || !use->IsBool() || !clear || !clear->IsBool() || !version || !version->IsInt() || !sync || !sync->IsBool() ||
        !applied || !applied->IsString() || !load || !load->IsInt()) return 0;
    if (!finish) {
        if (lock->GetBool() || changing->GetBool() || choice < 0 || (choice && (id.empty() || label.empty()))) return -1;
        if (choice > 0) {
            auto* catalog = s->GetVariable("BCNGBodyPresetIds");
            if (!catalog || !catalog->IsArray()) return 0;
            auto ids = catalog->GetArray();
            if (!ids || static_cast<unsigned>(choice) > ids->size()) return -1;
            auto& entry = (*ids)[choice - 1];
            if (!entry.IsString() || entry.GetString() != id.c_str()) return -1;
        }
        lock->SetBool(true);
        if (active->GetBool() && choice) return 3;
        return active->GetBool() || owned->GetBool() || req->GetSInt() > 0 ? 2 : 1;
    }
    if (!lock->GetBool()) return -1;
    lock->SetBool(false);
    if (!accepted) return -1;
    select->SetSInt(choice); preset->SetString(id.c_str()); name->SetString(label.c_str()); use->SetBool(choice > 0);
    clear->SetBool(choice == 0); version->SetSInt(2);
    if (!active->GetBool()) return 1;
    sync->SetBool(req->GetSInt() != 0 || load->GetSInt() != epoch || applied->GetString() != id.c_str());
    return 2;
}

float MenuFutaSize(RE::StaticFunctionTag*, RE::TESQuest* quest, int kind, bool scrotum, float input) {
    if (!std::isfinite(input)) return -1.f;
    float value = std::clamp(input,0.25f,3.f);
    if (kind != 1) return value;
    auto s = GameplayQuest(quest);
    if (!s) return 0;
    auto* size = AutoField(s,scrotum ? "SuccubusScrotum" : "SuccubusGenitals");
    auto* flag = AutoField(s,scrotum ? "EnableScrotumChangeSuccubus" : "EnableGenitalsChangeSuccubus");
    if (!size || !size->IsFloat() || !flag || !flag->IsBool()) return 0;
    size->SetFloat(value); flag->SetBool(true);
    return value;
}

bool MenuAppearanceLock(RE::StaticFunctionTag*, RE::BSFixedString option) {
    constexpr std::array keys{"HenshinTattoo","HenshinSkin","HenshinWings","HenshinHorn","HenshinTail","HenshinCuirass",
        "HenshinBoots","HenshinGloves","HenshinPenis","HenshinHairColor","PSQSkinColor","PSQSuccubusHairColorInt",
        "HenshinSkinColorfulness","SuccubusHeight","SuccubusButt","SuccubusGenitals","SuccubusScrotum","EnableHeightChangeSuccubus",
        "EnableButtChangeSuccubus","EnableGenitalsChangeSuccubus","EnableScrotumChangeSuccubus","PlayerHumanSchlong"};
    return std::any_of(keys.begin(),keys.end(),[&](auto key){return _stricmp(key,option.c_str()) == 0;});
}

int MenuNPCWing(RE::StaticFunctionTag*, RE::Actor* target, RE::TESObjectARMO* previous, RE::TESObjectARMO* next) {
    if (!target || !next || target == RE::PlayerCharacter::GetSingleton()) return -1;
    auto* manager = RE::ActorEquipManager::GetSingleton();
    if (!IsReady(nullptr) || !manager) return 0;
    if (previous == next || !previous) return 1;
    auto inventory = target->GetInventoryCounts([&](auto& item){return &item == previous;});
    auto it = inventory.find(previous);
    if (it != inventory.end() && it->second > 0) {
        target->RemoveItem(previous,it->second,RE::ITEM_REMOVE_REASON::kRemove,nullptr,nullptr);
        target->AddObjectToContainer(next,nullptr,1,nullptr);
        manager->EquipObject(target,next,nullptr,1,nullptr,true,false,false);
    }
    return 1;
}
// Each toggle has one storage field and one post-commit adapter action.
std::vector<int> MenuToggleAppearance(RE::StaticFunctionTag*, RE::TESQuest* quest, RE::BSFixedString option,
                                      int owner,int epoch,bool busy) {
    enum { updateLabel, paintRatio, paintClear, satiety, skin, wings, hair, retireCurse };
    struct Setting { const char* option; int update; };
    constexpr Setting settings[] = {
        {"DragonbornSuccubusTattoo",paintRatio},{"HenshinTattoo",satiety},
        {"EnableBodyPaintTintChangeSatiation",updateLabel},{"EnableBodyPaintAlphaChangeSatiation",updateLabel},
        {"EnableBodyPaintGlowTintChangeSatiation",paintRatio},{"EnableBodyPaintGlowAlphaChangeSatiation",paintRatio},
        {"EnableCursePaintGradient",retireCurse},{"EnableCursePaintTint",updateLabel},{"EnableCursePaintAlpha",updateLabel},
        {"EnableCursePaintGlowTint",updateLabel},{"EnableCursePaintGlowAlpha",updateLabel},{"HenshinSkin",skin},
        {"HenshinWings",wings},{"HenshinHorn",updateLabel},{"HenshinTail",updateLabel},{"HenshinCuirass",updateLabel},
        {"HenshinBoots",updateLabel},{"HenshinGloves",updateLabel},{"HenshinPenis",updateLabel},{"HenshinHairColor",hair},
        {"EnableHeightChangeSuccubus",updateLabel},{"EnableButtChangeSuccubus",updateLabel},
        {"EnableGenitalsChangeSuccubus",updateLabel},{"EnableScrotumChangeSuccubus",updateLabel}};
    auto item = std::find_if(std::begin(settings),std::end(settings),
        [&](const auto& x){return _stricmp(x.option,option.c_str()) == 0;});
    if (item == std::end(settings)) return {};
    ScriptObject script;
    int guard = MenuAppearanceGuard(quest,owner,epoch,busy,script);
    if (guard == -1) return {-1,0};
    if (!guard) return {};
    const bool baseTattoo = item == std::begin(settings);
    auto* field = AutoField(script, baseTattoo ? "EnableDragonbornSuccubusTattoo" : item->option);
    if (!field || !field->IsBool()) return {};
    int update = item->update;
    if (baseTattoo || update == satiety) {
        auto* state = AutoField(script,"PlayerIsSuccubus");
        auto* global = state && state->IsObject() ? state->Unpack<RE::TESGlobal*>() : nullptr;
        if (!global) return {};
        if (int(global->value) != 1) update = paintClear;
    }
    const bool enabled = update != retireCurse && !field->GetBool();
    field->SetBool(enabled);
    return {update,enabled ? 1 : 0};
}

int MenuShapeSlider(RE::StaticFunctionTag* tag,RE::TESQuest* quest,RE::BSFixedString option,float value,
                    int owner,int epoch,bool busy) {
    constexpr std::array shapes{"SuccubusHeight","SuccubusButt","SuccubusGenitals","SuccubusScrotum"};
    if (_stricmp(option.c_str(),"HenshinSkinColorfulness")==0) {
        if (!std::isfinite(value)) return -1;
        auto status = MenuColorCommit(tag,quest,2,int(std::clamp(value,0.f,255.f)),owner,epoch,busy);
        return status > 0 ? 3 : status;
    }
    auto match = std::find_if(shapes.begin(), shapes.end(), [&](auto key){return _stricmp(option.c_str(),key)==0;});
    if (match == shapes.end()) return 0;
    if (!std::isfinite(value)) return -1;
    ScriptObject script;
    int guard = MenuAppearanceGuard(quest,owner,epoch,busy,script);
    if (guard != 1) return guard;
    auto* field = AutoField(script,*match); auto* active = AutoField(script,"IsHenshined");
    if (!field || !field->IsFloat() || !active || !active->IsBool()) return 0;
    const auto index=std::distance(shapes.begin(),match);
    if(index<2){
        auto* toggle=AutoField(script,index==0?"EnableHeightChangeSuccubus":"EnableButtChangeSuccubus");
        if(!toggle || !toggle->IsBool())return 0;
        // A neutral value still needs a native scale pass to replace an older PSQ node transform.
        toggle->SetBool(true);
    }
    field->SetFloat(value);
    return active->GetBool() ? 2 : 1;
}

int MenuListChoice(RE::StaticFunctionTag*, RE::Actor* player, RE::TESRace* cachedRace,int cachedUBE,int ube,
                   int cachedEpoch,int epoch,int index,int count) {
    if (!player || player!=RE::PlayerCharacter::GetSingleton() || index<0 || index>=count) return -1;
    if (cachedEpoch != epoch || cachedUBE != ube || (cachedRace && player->GetRace()!=cachedRace)) return -1;
    return index;
}
std::vector<RE::BSFixedString> MenuBodyPageIDs(RE::StaticFunctionTag*, RE::TESQuest* quest,int offset,int count) {
    auto script = GameplayQuest(quest);
    if (!script || offset < 0 || count < 1 || count > 120) return {};
    auto* field = script->GetVariable("BCNGBodyPresetIds");
    auto entries = field && field->IsArray() ? field->GetArray() : nullptr;
    if (!entries || unsigned(offset)>entries->size() || unsigned(count)>entries->size()-unsigned(offset)) return {};
    std::vector<RE::BSFixedString> ids;
    ids.reserve(count);
    for(int i=0;i<count;++i) {
        auto& v=(*entries)[offset+i];
        if (!v.IsString()) return {};
        ids.emplace_back(v.GetString());
    }
    return ids;
}

RE::BSFixedString MenuNPCKey(RE::StaticFunctionTag*,RE::BSFixedString option) {
    struct Entry {const char* option; const char* key;};
    constexpr Entry settings[]={{"NPCBecomeSuccubus","PSQ_NPCTransformRegistered"},{"NPCHenshinBody","PSQ_NPCTransformBody"},
        {"NPCHenshinSkin","PSQ_NPCTransformSkin"},{"NPCHenshinEyes","PSQ_NPCTransformEye"},{"NPCHenshinWings","PSQ_NPCTransformWings"},
        {"NPCHenshinHorn","PSQ_NPCTransformHorns"},{"NPCHenshinTail","PSQ_NPCTransformTail"},{"NPCHenshinCuirass","PSQ_NPCTransformCuirass"},
        {"NPCHenshinBoots","PSQ_NPCTransformBoots"},{"NPCHenshinGloves","PSQ_NPCTransformGauntlets"},{"NPCHenshinPenis","PSQ_NPCTransformPenis"},
        {"NPCHenshinScale","PSQ_NPCTransformScale"}};
    for(const auto& entry:settings) if(_stricmp(option.c_str(),entry.option)==0) return RE::BSFixedString(entry.key);
    return {};
}

// Returns bits for the StorageUtil and NiOverride adapters, which retain their public keys.
int MenuNPCAction(RE::StaticFunctionTag*, RE::TESQuest* quest,RE::Actor* target,RE::BSFixedString key,int prior,bool hasWing,
                  bool visualRuntime,int owner,int epoch,bool busy) {
    if (!target || target==RE::PlayerCharacter::GetSingleton()) return -1;
    ScriptObject s;
    int guard=MenuAppearanceGuard(quest,owner,epoch,busy,s);
    if (guard!=1) return guard;
    bool enabled=prior==0;
    int action=1 | (enabled ? 2 : 0);
    if (key=="PSQ_NPCTransformRegistered") {
        auto* field=AutoField(s,"SuccubusNPCFaction");
        auto* faction=field && field->IsObject() ? field->Unpack<RE::TESFaction*>() : nullptr;
        if (!faction) return 0;
        if (enabled) target->AddToFaction(faction,0); else target->RemoveFromFaction(faction);
        if (enabled && visualRuntime) action |= 4;
    } else if (key=="PSQ_NPCTransformWings" && enabled && !hasWing) action |= 8;
    return action;
}
