// Equipment is re-read at every phase boundary. No engine pointer survives a wait.
int RestoreOutfitPhase(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest, RE::TESRace* race,
    int owner, int epoch, bool busy, std::vector<RE::TESForm*> plan, int begin, int end,
    std::vector<RE::TESForm*> protectedForms, std::vector<RE::TESForm*> saved, std::vector<RE::BSFixedString> keys) {
    if (!IsReady(tag) || !player || player!=RE::PlayerCharacter::GetSingleton() || begin<0 || end<begin ||
        size_t(end)>plan.size() || saved.size()!=keys.size()) return 0;
    if (GuardTransformWrite(player,quest,race,owner,epoch,busy)!=1) return -1;
    auto* inventory=player->GetInventoryChanges(true);
    if (!inventory || !inventory->entryList) return 0;
    auto excluded=Convert(protectedForms);
    struct Original { RE::TESObjectARMO* armor; RE::BSFixedString key; };
    std::vector<Original> pieces;
    for (int i=begin;i<end;++i) {
        auto* item=plan[i] ? plan[i]->As<RE::TESObjectARMO>() : nullptr;
        if (!item || excluded.contains(item->GetFormID())) continue;
        auto at=std::find(saved.begin(),saved.end(),item);
        auto key=at==saved.end()?RE::BSFixedString{}:keys[at-saved.begin()];
        auto state=ReadExitArmorState(tag,player,item,race,true);
        if(state.size()!=2 || state[0]<0) return 0;
        if(key.empty() && state[0]>1 && state[1]==0) return 0;
        if(key.empty() && state[0]==1 && state[1]==0) {
            for(auto* entry:*inventory->entryList) {
                if(!entry || entry->object!=item || !entry->extraLists) continue;
                int lists=0;
                for(auto* list:*entry->extraLists) if(!list || ++lists>1) return 0;
                if(!lists) return 0;
            }
        }
        pieces.push_back({item,key});
    }
    for(auto& [item,key]:pieces) {
        if(GuardTransformWrite(player,quest,race,owner,epoch,busy)!=1) return -1;
        if(key.empty()) SubmitOriginalArmor(tag,player,item,quest,race,owner,epoch,busy);
        else OriginalCopyAction(tag,player,item,key,quest,race,owner,epoch,busy,true,true);
    }
    for(auto& [item,key]:pieces) {
        if(!key.empty()) {
            if(OriginalCopyAction(tag,player,item,key,quest,race,owner,epoch,busy,false,true)!=2) return 1;
        } else {
            auto result=ReadExitArmorState(tag,player,item,race,false);
            if(result.size()!=2 || (result[0]!=0 && result[1]!=1)) return 1;
        }
    }
    return GuardTransformWrite(player,quest,race,owner,epoch,busy)==1 ? 2 : -1;
}

bool RaceHasTrait(RE::StaticFunctionTag*,RE::TESRace* race,RE::SpellItem* spell) {
    return race && spell && race->actorEffects && race->actorEffects->GetIndex(spell).has_value();
}

// [player sentinel, source trait, actual grant, newly granted secondary]. A single sentinel means no award.
std::vector<RE::TESForm*> AcquireRacialTrait(RE::StaticFunctionTag*,RE::Actor* player,RE::Actor* target,
    std::vector<RE::BSFixedString> names,std::vector<int> primary,std::vector<int> secondary,std::vector<int> grant,
    std::vector<RE::TESForm*> acquired,int seed) {
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!data || !player || player!=RE::PlayerCharacter::GetSingleton() || primary.size()!=names.size() ||
       secondary.size()>names.size() || grant.size()>names.size()) return {};
    if(!target || player==target || player->IsDead() || target->IsDead() || target->IsChild() ||
       !target->HasKeywordString("ActorTypeNPC")) return {player};
    struct Trait {RE::SpellItem* source; RE::SpellItem* reward; RE::SpellItem* extra; int index;};
    auto known=Convert(acquired);
    std::vector<Trait> options;
    for(size_t i=0;i<names.size();++i) {
        auto name=names[i].c_str();
        if(!primary[i] || !name || !*name) continue;
        auto* source=data->LookupForm<RE::SpellItem>(primary[i],name);
        if(!RaceHasTrait(nullptr,target->GetRace(),source) || known.contains(source->GetFormID()) ||
            player->HasSpell(source) || RaceHasTrait(nullptr,player->GetRace(),source)) continue;
        int extraID=i<secondary.size()?secondary[i]:0, grantID=i<grant.size()?grant[i]:0;
        auto* extra=extraID?data->LookupForm<RE::SpellItem>(extraID,name):nullptr;
        auto* reward=grantID?data->LookupForm<RE::SpellItem>(grantID,"PSQ PlayerSuccubusQuest.esm"):source;
        if((extraID&&!extra)||!reward||player->HasSpell(reward)) continue;
        options.push_back({source,reward,grantID?nullptr:extra,int(i)});
    }
    if(options.empty()) return {player};
    std::mt19937 rng(static_cast<unsigned>(seed));
    auto picked=options[std::uniform_int_distribution<size_t>(0,options.size()-1)(rng)];
    auto* extra=picked.extra;
    if(extra && (player->HasSpell(extra)||RaceHasTrait(nullptr,player->GetRace(),extra))) extra=nullptr;
    if(extra && !player->AddSpell(extra)) return {player};
    if(!player->AddSpell(picked.reward)) {
        if(extra) player->RemoveSpell(extra);
        return {player};
    }
    return {player,picked.source,picked.reward,extra};
}

int FHURecoveryStep(RE::StaticFunctionTag*,RE::TESQuest* quest,bool loaded,bool available,int jobs,float now) {
    auto obj=GameplayQuest(quest);
    if(!obj || !std::isfinite(now)) return -1;
    auto field=[&](const char* key){return obj->GetVariable(key);};
    auto waiting=field("FHUActiveDigestionWaiting"),busy=field("FHUTransferReceiptBusy"),serial=field("FHUTransferSerial"),
        settled=field("FHUTransferSettlementSerial"),epoch=field("FHUTransferReceiptEpoch"),manual=field("ManualDigestionBusy"),
        deadline=field("FHUTransferDeadline"),uncertain=field("FHUTransferUncertain"),event=field("FHUTransferEvent");
    auto prepared=AutoField(obj,"UninstallPrepared"),cleanup=AutoField(obj,"UninstallCleanupBusy");
    if(!waiting||!waiting->IsBool()||!busy||!busy->IsBool()||!serial||!serial->IsInt()||!settled||!settled->IsInt()||
       !epoch||!epoch->IsInt()||!manual||!manual->IsBool()||!deadline||!deadline->IsFloat()||!uncertain||!uncertain->IsBool()||
       !event||!event->IsString()||!prepared||!prepared->IsBool()||!cleanup||!cleanup->IsBool()) return -1;
    if(!waiting->GetBool()||prepared->GetBool()||cleanup->GetBool()) return 0;
    bool registerEvent=false;
    if(loaded) {
        epoch->SetUInt(epoch->GetUInt()+1u);
        busy->SetBool(false);
        if(serial->GetSInt()==settled->GetSInt()) return 2;
        manual->SetBool(false);
        deadline->SetFloat(now+30.f);
        registerEvent=available&&!event->GetString().empty();
    }
    if(busy->GetBool()) return 0;
    if(jobs>1) uncertain->SetBool(true);
    if(!available||event->GetString().empty()||now>=deadline->GetFloat()) return 3;
    return registerEvent?1:0;
}

RE::Actor* GetRosterActor(RE::StaticFunctionTag*,RE::TESQuest* holder,int slot) {
    return ThrallAt(holder,slot);
}
int BeginThrallRelease(RE::StaticFunctionTag*,RE::TESQuest* quest,RE::TESQuest* holder,int slot,RE::Actor* expected) {
    auto script=GameplayQuest(quest);
    if(!script) return 0;
    auto* busy=script->GetVariable("ThrallConversionBusy");
    if(!busy || !busy->IsBool()) return 0;
    if(!expected || expected!=ThrallAt(holder,slot) || busy->GetBool()) return -1;
    busy->SetBool(true);
    return 1;
}
int RecallRosterActor(RE::StaticFunctionTag*,RE::TESQuest* quest,RE::TESQuest* holder,RE::Actor* target,int slot) {
    auto obj=GameplayQuest(quest);
    auto* player=RE::PlayerCharacter::GetSingleton();
    if(!obj || !player) return 0;
    auto prepared=AutoField(obj,"UninstallPrepared"),cleanup=AutoField(obj,"UninstallCleanupBusy");
    if(!prepared || !prepared->IsBool() || !cleanup || !cleanup->IsBool()) return 0;
    if(prepared->GetBool() || cleanup->GetBool() || !target || ThrallAt(holder,slot)!=target || target->IsDead() ||
       target->IsDisabled() || player->IsInCombat() || target->IsInCombat() || !player->GetParentCell()) return -1;
    target->MoveTo(player);
    auto pos=player->GetPosition();
    pos.x+=100.f;
    target->TESObjectREFR::SetPosition(pos);
    target->EvaluatePackage();
    return 1;
}

int ContinuousLoadout(RE::StaticFunctionTag*,RE::TESQuest* quest,RE::Actor* player,int epoch,int owner,int mode,
    bool storage,std::vector<bool> choices) {
    if(!player || player!=RE::PlayerCharacter::GetSingleton() || choices.size()!=14 || mode<0 || mode>2) return 0;
    auto script=GameplayQuest(quest);
    if(!script) return 0;
    auto busy=script->GetVariable("StatPoolEditBusy"),token=script->GetVariable("StatPoolEditEpoch"),
        operation=AutoField(script,"AppearanceOperationId");
    if(!busy||!busy->IsBool()||!token||!token->IsInt()||!operation||!operation->IsInt()) return 0;
    if(!busy->GetBool()||epoch!=token->GetSInt()||(owner>=0&&operation->GetSInt()!=owner)) return -1;
    constexpr std::array toggles{"EnableFortifyDestruction","EnableFortifyIllusion","EnableMagicResistance","EnableSuccubusSpellBooster","EnableFortifyBartar","EnableSpellCastingNotification"};
    std::array<RE::BSScript::Variable*,6> flags{};
    for(size_t i=0;i<flags.size();++i) {
        flags[i]=AutoField(script,toggles[i]); if(!flags[i]||!flags[i]->IsBool()) return 0;
    }
    constexpr std::array names{"FortifyMagickaSpell","FortifyStaminaSpell","FortifyHealthSpell","FortifyCarrySpell","FortifyUnarmedSpell","SuccubusStorageSpell","FortifySneakSpell",
        "FortifyDestructionSpell","FortifyIllusionSpell","MagicResistanceSpell","FortifyBartarSpell1","FortifyBartarSpell2","FortifyBartarSpell3","FortifyBartarSpell4","FortifyBartarSpell5","FortifyBartarSpell6","FortifyBartarSpell7","FortifyBartarSpell8"};
    std::vector<std::pair<RE::SpellItem*,bool>> spells;
    for(size_t i=0;i<names.size();++i) {
        if(i>=7 && mode==2) break;
        auto v=AutoField(script,names[i]); if(!v||!v->IsObject()) return 0;
        spells.emplace_back(v->Unpack<RE::SpellItem*>(),i==5?storage:i<7&&mode==2&&choices[i]);
    }
    constexpr std::array perkNames{"FortifyIllusionPerk","FortifySneakPerk","FortifyBartarPerk","SuccubusSpellBoostPerk"};
    constexpr std::array indices{8,6,11,10};
    std::array<RE::BGSPerk*,4> perks;
    for(size_t i=0;i<perks.size();++i) {
        auto v=AutoField(script,perkNames[i]); if(!v||!v->IsObject()) return 0;
        perks[i]=v->Unpack<RE::BGSPerk*>();
    }
    for(size_t i=0;i<5;++i) flags[i]->SetBool(mode==2&&choices[i+7]);
    flags[5]->SetBool(mode!=0&&choices[13]);
    for(auto [spell,enable]:spells) {
        if(!spell || player->HasSpell(spell)==enable) continue;
        if(enable) player->AddSpell(spell); else player->RemoveSpell(spell);
    }
    for(size_t i=0;i<perks.size();++i) {
        bool enable=mode==2&&choices[indices[i]];
        if(!perks[i] || player->HasPerk(perks[i])==enable) continue;
        if(enable) player->AddPerk(perks[i]); else player->RemovePerk(perks[i]);
    }
    return 1;
}
std::vector<float> SelectDrainSkill(RE::StaticFunctionTag*,RE::Actor* target,RE::Actor* player,int mode,int rank,int seed) {
    if(!target || !player || player!=RE::PlayerCharacter::GetSingleton() || target==player || target->IsDead()) return {};
    float highest=2.f;
    std::vector<int> best;
    for(int i=0;i<18;++i) {
        auto av=RE::ActorValue(int(RE::ActorValue::kOneHanded)+i);
        float level=target->AsActorValueOwner()->GetBaseActorValue(av);
        if(level>highest) {highest=level;best.clear();}
        if(level==highest) best.push_back(i);
    }
    if(best.empty()) return {-1,0,0,0};
    std::mt19937 rng(static_cast<unsigned>(seed));
    int i=best[std::uniform_int_distribution<size_t>(0,best.size()-1)(rng)];
    float before=player->AsActorValueOwner()->GetBaseActorValue(RE::ActorValue(int(RE::ActorValue::kOneHanded)+i));
    return {float(i),highest,before,float(SkillDrainAmount(nullptr,mode,rank,highest,before))};
}

std::vector<int> SkinTintRequest(RE::StaticFunctionTag*,RE::Actor* player,RE::TESQuest* quest,RE::TESRace* race,
    int owner,int epoch,bool busy,bool restoring,bool capture,int current) {
    if(!player || player!=RE::PlayerCharacter::GetSingleton()) return {};
    ScriptObject script;
    int status=GuardTransformWrite(player,quest,race,owner,epoch,busy,&script);
    if(status!=1) return {status,0};
    auto saved=AutoField(script,"TransformSkinOriginalSaved"),original=AutoField(script,"OrgSkinColor"),
        color=AutoField(script,"PSQSkinColor"),alpha=AutoField(script,"PSQSkinColorAlpha");
    if(!saved||!saved->IsBool()||!original||!original->IsInt()||!color||!color->IsInt()||!alpha||!alpha->IsInt()) return {};
    if(restoring) return {saved->GetBool() || original->GetUInt()!=0 ? 1 : -1,original->GetSInt()};
    if(!saved->GetBool()) {
        if(!original->GetUInt()&&!capture) return {-1,0};
        if(!original->GetUInt()) original->SetSInt(current);
        saved->SetBool(true);
    }
    uint32_t argb=(color->GetUInt()&0xffffffu)|(uint32_t(std::clamp(alpha->GetSInt(),0,255))<<24);
    color->SetUInt(argb);
    return {1,color->GetSInt()};
}
bool FinishSkinRestore(RE::StaticFunctionTag*,RE::Actor* player,RE::TESQuest* quest,RE::TESRace* race,
    int owner,int epoch,bool busy,int requested,int actual) {
    if(!player||player!=RE::PlayerCharacter::GetSingleton()||requested!=actual) return false;
    ScriptObject script;
    if(GuardTransformWrite(player,quest,race,owner,epoch,busy,&script)!=1) return false;
    auto saved=AutoField(script,"TransformSkinOriginalSaved"),original=AutoField(script,"OrgSkinColor");
    if(!saved||!saved->IsBool()||!original||!original->IsInt()||original->GetSInt()!=requested) return false;
    saved->SetBool(false);
    original->SetSInt(0);
    return true;
}

// Return (catalog index, status) pairs. -1 header distinguishes an empty result from an unavailable lookup.
std::vector<int> RacialCollectionRows(RE::StaticFunctionTag*,RE::Actor* player,RE::TESRace* race,
    std::vector<RE::BSFixedString> names,std::vector<int> primary,std::vector<int> grants,std::vector<RE::TESForm*> acquired,
    std::vector<RE::SpellItem*> existing,bool acquiredOnly,int capacity) {
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!data || !player || player!=RE::PlayerCharacter::GetSingleton() || names.size()!=primary.size() || capacity<0) return {};
    auto known=Convert(acquired);
    std::unordered_set<RE::SpellItem*> seen(existing.begin(),existing.end());
    std::vector<int> result{-1};
    for(size_t i=0;i<names.size() && capacity>0;++i) {
        if(names[i].empty() || primary[i]==0) continue;
        auto* source=data->LookupForm<RE::SpellItem>(primary[i],names[i].c_str());
        if(!source || seen.contains(source)) continue;
        int status=known.contains(source->GetFormID())?1:0;
        if(acquiredOnly && status!=1) continue;
        if(!status) {
            auto* grant=i<grants.size() && grants[i]?data->LookupForm<RE::SpellItem>(grants[i],"PSQ PlayerSuccubusQuest.esm"):nullptr;
            if(player->HasSpell(source)||RaceHasTrait(nullptr,race,source)||(grant&&player->HasSpell(grant))) status=2;
        }
        seen.insert(source);
        result.push_back(int(i));
        result.push_back(status);
        --capacity;
    }
    return result;
}

int BeginDigestPool(RE::StaticFunctionTag*,RE::TESQuest* quest,int owner,int pool,RE::BSFixedString key,float amount,float vaginal,float anal,float now) {
    auto s=GameplayQuest(quest);
    if(!s) return 0;
    auto f=[&](const char* n){return s->GetVariable(n);};
    auto gen=f("ActiveDigestionGeneration"),serial=f("FHUTransferSerial"),event=f("FHUTransferEvent"),
        kind=f("FHUTransferPool"),poolKey=f("FHUTransferPoolKey"),qty=f("FHUTransferAmount"),
        v=f("FHUTransferBeforeVaginal"),a=f("FHUTransferBeforeAnal"),deadline=f("FHUTransferDeadline"),
        unsure=f("FHUTransferUncertain"),finished=f("FHUActiveDigestionFinished"),waiting=f("FHUActiveDigestionWaiting");
    auto prepared=AutoField(s,"UninstallPrepared"),cleanup=AutoField(s,"UninstallCleanupBusy");
    if(!gen||!gen->IsInt()||!serial||!serial->IsInt()||!event||!event->IsString()||!kind||!kind->IsInt()||
       !poolKey||!poolKey->IsString()||!qty||!qty->IsFloat()||!v||!v->IsFloat()||!a||!a->IsFloat()||
       !deadline||!deadline->IsFloat()||!unsure||!unsure->IsBool()||!finished||!finished->IsBool()||!waiting||!waiting->IsBool()||
       !prepared||!prepared->IsBool()||!cleanup||!cleanup->IsBool()) return 0;
    if(gen->GetSInt()!=owner||waiting->GetBool()||prepared->GetBool()||cleanup->GetBool()||
       !std::isfinite(amount)||amount<=0||!std::isfinite(vaginal)||!std::isfinite(anal)||!std::isfinite(now)) return -1;
    int next=serial->GetSInt();
    if(next<0 || next==INT_MAX) return -1;
    ++next;
    serial->SetSInt(next);event->SetString("PSQ_FHUTransfer_"+std::to_string(next));
    kind->SetSInt(pool);poolKey->SetString(key.c_str());qty->SetFloat(amount);
    v->SetFloat(vaginal);a->SetFloat(anal);deadline->SetFloat(now+30.f);
    unsure->SetBool(false);finished->SetBool(false);waiting->SetBool(true);
    return next;
}
int EndDigestPool(RE::StaticFunctionTag* tag,RE::TESQuest* quest,int serial,int epoch,RE::BSFixedString expected,bool completed,bool receipt) {
    auto s=GameplayQuest(quest);
    if(!s) return 0;
    auto event=s->GetVariable("FHUTransferEvent"),busy=s->GetVariable("FHUTransferReceiptBusy"),
        waiting=s->GetVariable("FHUActiveDigestionWaiting"),finished=s->GetVariable("FHUActiveDigestionFinished"),
        deadline=s->GetVariable("FHUTransferDeadline"),current=s->GetVariable("FHUTransferSerial"),generation=s->GetVariable("FHUTransferReceiptEpoch");
    if(!event||!event->IsString()||!busy||!busy->IsBool()||!waiting||!waiting->IsBool()||!finished||!finished->IsBool()||
       !deadline||!deadline->IsFloat()||!current||!current->IsInt()||!generation||!generation->IsInt()) return 0;
    if(current->GetSInt()!=serial || generation->GetSInt()!=epoch || event->GetString()!=expected.c_str()) return -1;
    if(receipt && FHUReceipt(tag,quest,serial,epoch,1)!=1) return -1;
    event->SetString("");busy->SetBool(false);waiting->SetBool(false);finished->SetBool(completed);deadline->SetFloat(0);
    return 1;
}

bool CarryRepairRequired(RE::StaticFunctionTag*,RE::Actor* player,RE::SpellItem* ability,int index,float expected) {
    if(!player||!ability||index<0||size_t(index)>=ability->effects.size()||!(expected>0)||!player->HasSpell(ability)) return false;
    auto* effect=ability->effects[index];
    if(!effect||!effect->baseEffect) return false;
    auto* target=player->AsMagicTarget();
    if(!target) return false;
    if(!target->HasMagicEffect(effect->baseEffect)) return true;
    auto* list=target->GetActiveEffectList();
    if(!list) return false;
    bool known=false;
    for(auto* active:*list) {
        if(!active||active->GetBaseObject()!=effect->baseEffect||!active->spell) continue;
        known=true;
        if(active->spell!=ability) continue;
        float record=effect->effectItem.magnitude;
        bool outdated=std::abs(record-expected)>.01f&&std::abs(active->magnitude-record)<=.01f;
        if(active->magnitude>0 && !outdated) return false;
    }
    return known;
}
int UpdateCarrySpells(RE::StaticFunctionTag* tag,RE::Actor* player,RE::TESQuest* quest,int load,int revision,int old,int wanted,bool review) {
    if(!IsReady(tag)||!player||player!=RE::PlayerCharacter::GetSingleton()||wanted<0) return 0;
    auto s=GameplayQuest(quest);auto* data=RE::TESDataHandler::GetSingleton();
    if(!s||!data) return 0;
    auto epoch=s->GetVariable("PSQLoadEpoch"),version=s->GetVariable("StrongCarryRevision"),busy=s->GetVariable("StrongCarryBusy");
    auto uninstalled=AutoField(s,"UninstallPrepared"),cleanup=AutoField(s,"UninstallCleanupBusy");
    if(!epoch||!epoch->IsInt()||!version||!version->IsInt()||!busy||!busy->IsBool()||!uninstalled||!uninstalled->IsBool()||!cleanup||!cleanup->IsBool()) return 0;
    if(load!=epoch->GetSInt()||revision!=version->GetSInt()||!busy->GetBool()||uninstalled->GetBool()||cleanup->GetBool()) return -1;
    std::array<RE::SpellItem*,31> spells{};
    for(int bit=0;bit<31;++bit) {
        if(old>=0&& !((uint32_t(old)|uint32_t(wanted))&(1u<<bit))) continue;
        spells[bit]=data->LookupForm<RE::SpellItem>(0xb911+bit,"PSQ PlayerSuccubusQuest.esm");
        if(!spells[bit]) return -1;
    }
    for(int pass=0;pass<2;++pass) for(int bit=0;bit<31;++bit) {
        auto* spell=spells[bit];
        bool need=(uint32_t(wanted)&(1u<<bit))!=0;
        if(!spell || need!=(pass==0)) continue;
        if(need && review && !spell->effects.empty() && spell->effects[0] &&
           CarryRepairRequired(tag,player,spell,0,spell->effects[0]->effectItem.magnitude)) {
            player->RemoveSpell(spell);
            if(player->HasSpell(spell)) return -1;
        }
        if(player->HasSpell(spell)==need) continue;
        if(need) player->AddSpell(spell); else player->RemoveSpell(spell);
        if(player->HasSpell(spell)!=need) return -1;
    }
    return 1;
}

std::vector<float> DrainRewardRoute(RE::StaticFunctionTag*, float amount, bool, bool canExtract, bool oral) {
    if (!std::isfinite(amount) || amount < 0.f) return {};
    const float energy = potion42::Route(amount, canExtract);
    return {0.f, energy, oral ? energy / 10.f : 0.f, oral ? energy / 15.f : 0.f};
}

bool DrainRoleAllowed(RE::StaticFunctionTag*, bool enabled, int mode, bool victim, bool aggressor) {
    return enabled && (mode == 0 || (mode == 1 && aggressor) || (mode == 2 && victim) || (mode == 3 && (victim || aggressor)));
}

float AdjustArousalDrain(RE::StaticFunctionTag*, float amount, float arousal) {
    float rank = 1.f;
    if (auto* data = RE::TESDataHandler::GetSingleton()) {
        if (auto* quest = data->LookupForm<RE::TESQuest>(0xD62, "PSQ PlayerSuccubusQuest.esm")) {
            if (auto script = GameplayQuest(quest)) {
                if (auto* field = AutoField(script, "SuccubusRank"); field && field->IsObject() && field->GetObject()) {
                    if (auto* g = field->Unpack<RE::TESGlobal*>()) rank = g->value;
                }
            }
        }
    }
    return psq::drain::adjustArousal(amount, arousal, rank);
}

// Reserve conversion before any Papyrus calls that can suspend the stack.
int BeginThrallConversion(RE::StaticFunctionTag*, RE::TESQuest* quest, RE::TESQuest* holder, RE::Actor* caster,
                          RE::Actor* target, RE::SpellItem* curse, int capacity) {
    auto script = GameplayQuest(quest);
    if (!script) return 0;
    auto* busy = script->GetVariable("ThrallConversionBusy");
    auto* prepared = AutoField(script, "UninstallPrepared");
    auto* cleanup = AutoField(script, "UninstallCleanupBusy");
    if (!busy || !busy->IsBool() || !prepared || !prepared->IsBool() || !cleanup || !cleanup->IsBool()) return 0;
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player || caster != player || !target || busy->GetBool() || prepared->GetBool() || cleanup->GetBool()) return -1;
    if (capacity <= 0 || !curse || !player->HasSpell(curse)) return -2;
    if (target == player || target->IsDead() || target->IsChild() || !target->HasKeywordString("ActorTypeNPC")) return -3;
    if (InspectThralls(nullptr, holder, target, 2) >= 0) return -4;
    if (InspectThralls(nullptr, holder, nullptr, 0) >= capacity) return -5;
    busy->SetBool(true);
    return 1;
}

std::vector<float> ThrallInitialSkills(RE::StaticFunctionTag*, RE::Actor* target) {
    if (!target || !target->AsActorValueOwner()) return {};
    std::vector<float> baseline;
    baseline.reserve(18);
    for (int i = 0; i < 18; ++i) {
        auto skill = RE::ActorValue(int(RE::ActorValue::kOneHanded) + i);
        baseline.push_back(target->AsActorValueOwner()->GetBaseActorValue(skill));
    }
    return baseline;
}

int TransformShaderPhase(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESEffectShader* purple,
                         RE::TESEffectShader* pink, RE::TESQuest* quest, int owner, int epoch,
                         bool entering, bool start, int rank) {
    if (!player || !purple || !pink || !IsReady(tag)) return 0;
    auto* race = player->GetRace();
    int result = StopOwnedShader(tag, player, purple, quest, race, owner, epoch);
    if (result != 1) return result;
    result = StopOwnedShader(tag, player, pink, quest, race, owner, epoch);
    if (result != 1 || !start) return result;
    if (!entering) {
        float duration = 0.65f + (std::clamp(rank, 1, 10) - 1) * 0.035f;
        result = PlayOwnedShader(tag, player, pink, duration, quest, race, owner, epoch);
        if (result != 1) return result;
    }
    return PlayOwnedShader(tag, player, purple, 120.f, quest, race, owner, epoch);
}

int SpendDragonSoul(RE::StaticFunctionTag* tag, RE::Actor* actor, int mode, RE::TESGlobal* succubus,
                    RE::TESGlobal* energy, RE::TESGlobal* experience, float capacity) {
    if (!IsReady(tag)) return 0;
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player || actor != player || (mode != 1 && mode != 2) || !succubus || !energy ||
        !std::isfinite(capacity) || capacity <= 0 || static_cast<int>(succubus->value) != 1 || (mode == 2 && !experience)) return -1;
    auto* values = player->AsActorValueOwner();
    auto souls = values->GetActorValue(RE::ActorValue::kDragonSouls);
    if (!std::isfinite(souls) || souls < 1.f) return -2;
    auto& points = player->GetGameStatsData().perkCount;
    if (mode == 2 && points == 255) return -3;
    values->ModActorValue(RE::ACTOR_VALUE_MODIFIER::kPermanent, RE::ActorValue::kDragonSouls, -1.f);
    if (mode == 2) ++points;
    return mode;
}

std::vector<float> DrainAttributesBatch(RE::StaticFunctionTag* tag, RE::Actor* target, RE::Actor* player,
                                        RE::TESQuest* holder, RE::TESFaction* followers, int rank, int seed) {
    std::vector<float> received(3, 0.f);
    if (!target || !player || player != RE::PlayerCharacter::GetSingleton() || target == player ||
        target->IsDead() || player->IsDead() || !target->HasKeywordString("ActorTypeNPC") ||
        ProtectedDrainTarget(tag, target, holder, followers)) return received;
    auto amount = psq::rules::DrainAmount(rank);
    if (amount <= 0) return received;
    constexpr std::array names{"Health", "Magicka", "Stamina"};
    std::array<int, 3> candidates{};
    int count = 0;
    float highest = -1.f;
    if (rank < 8) {
        for (int i = 0; i < 3; ++i) {
            auto av = RE::ActorValueList::LookupActorValueByName(names[i]);
            float value = target->AsActorValueOwner()->GetBaseActorValue(av);
            if (value > highest) { highest = value; count = 0; }
            if (value == highest) candidates[count++] = i;
        }
        if (count == 0) return received;
        std::mt19937 rng(static_cast<unsigned>(seed));
        int selected = candidates[std::uniform_int_distribution<int>(0, count - 1)(rng)];
        received[selected] = TransferAttribute(tag, target, player, holder, followers, names[selected], float(amount));
    } else {
        for (int i = 0; i < 3; ++i)
            received[i] = TransferAttribute(tag, target, player, holder, followers, names[i], float(amount));
    }
    return received;
}

// B06: never discard genuine slot 52 originals or named copies.
static bool RecognizedTRX06(RE::TESObjectARMO* a) {
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!a || !data || a->GetSlotMask().underlying()!=4194304u)return false;
    constexpr auto plugin="SOS - TRX - Futanari Addon.esp";
    if(!data->LookupModByName(plugin))return false;
    for(unsigned id:{224269u,224267u,224265u,2114u,2112u,2110u})
        if(data->LookupForm<RE::TESObjectARMO>(id,plugin)==a)return true;
    return false;
}
static bool OrphanTRX06(const ScriptObject& script,RE::TESObjectARMO* armor) {
    if(!RecognizedTRX06(armor))return false;
    auto* original=AutoField(script,"OrgSlot52");
    if(!original || (!original->IsNoneObject() && (!original->IsObject()||original->GetObject())))return false;
    for(auto key:{"PlayerHumanSchlong","PlayerSuccubusSchlong"}){
        auto* v=AutoField(script,key);
        if(!v||!v->IsObject()||v->Unpack<RE::TESObjectARMO*>()!=armor)return false;
    }
    return true;
}
int CommitOriginalLedger(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest, RE::TESRace* race,
                         int owner, int epoch, bool busy, std::vector<RE::TESForm*> originals, int used,
                         std::vector<RE::TESForm*> protectedForms, std::vector<RE::TESForm*> saved,
                         std::vector<RE::BSFixedString> keys) {
    if (!IsReady(tag) || !player || player != RE::PlayerCharacter::GetSingleton() || used < 0 ||
        size_t(used) > originals.size() || saved.size() != keys.size()) return 0;
    if (GuardTransformWrite(player, quest, race, owner, epoch, busy) != 1) return -1;
    auto script = GameplayQuest(quest);
    auto* ledger = script ? script->GetVariable("TransformEquipmentRecoveryItems") : nullptr;
    if (!ledger || (!ledger->IsObjectArray() && !ledger->IsNoneArray() && ledger->GetType().GetRawType() != RE::BSScript::TypeInfo::RawType::kNone)) return 0;
    std::vector<RE::TESForm*> plan;
    if (ledger->IsArray() && ledger->GetArray()) plan = ledger->Unpack<std::vector<RE::TESForm*>>();
    plan.insert(plan.end(), originals.begin(), originals.begin() + used);
    auto seen = Convert(protectedForms);
    std::vector<RE::TESForm*> pending;
    ArmorConfirmation55 confirmation(player,race,plan);
    for (auto* form : plan) {
        if (!form || !seen.insert(form->GetFormID()).second) continue;
        auto* armor = form->As<RE::TESObjectARMO>();
        if (!armor) continue;
        auto pos = std::find(saved.begin(), saved.end(), form);
        auto key = pos == saved.end() ? RE::BSFixedString{} : keys[pos - saved.begin()];
        if (!key.empty()) {
            if (OriginalCopyAction(tag, player, armor, key, quest, race, owner, epoch, busy, false, true) != 2)
                pending.push_back(form);
        } else {
            auto state = confirmation.read(armor);
            if (state.size() != 2 || state[0] < 0) return 0;
            if (state[0] > 0 && state[1] != 1) {
                if(pos==saved.end() && !saved.empty() &&
                   std::find(originals.begin(),originals.begin()+used,form)==originals.begin()+used &&
                   OrphanTRX06(script,armor)){
                    SKSE::log::info("[PSQ-B06] stale TRX receipt only owner={} id={:08X}",owner,armor->GetFormID());
                    continue;
                }
                pending.push_back(form);
            }
        }
    }
    // Build and validate the replacement before touching the authoritative old-save field.
    RE::BSScript::Variable next;
    next.Pack(pending);
    if (!next.IsArray() || !next.GetArray() || next.Unpack<std::vector<RE::TESForm*>>() != pending) return 0;
    if (GuardTransformWrite(player, quest, race, owner, epoch, busy) != 1) return -1;
    *ledger = std::move(next);
    return 1 + static_cast<int>(pending.size());
}

std::string InkFileV5(const char* part,int rank){
    return std::format(R"(PSQ\Overlays\InkV5\{}{:02}.dds)",part,std::clamp(rank,1,10));
}
std::string InkRegionV5(int area,int rank){
    int n=psq::scarlet::inkPartV5(area,rank);
    return n?InkFileV5(area==1?"Hand":"Face",n):std::string{};
}
std::string TattooCatalogPath(int choice, int rank, bool ube) {
    if(!psq::scarlet::validMark(choice))return {};
    if(choice==psq::scarlet::inkV5)return ube?std::string{}:InkFileV5("Rank",rank);
    bool mark = choice >= 1 && choice <= 8;
    int number = mark ? choice : choice >= 9 && choice <= 18 ? choice - 8 : std::clamp(rank, 1, 10);
    std::string path = ube ? "PSQ\\Overlays\\UBE\\" : "PSQ\\Overlays\\";
    path += mark ? "LewdMarks\\3BA_LM_" : "RankTattoos\\Rank";
    if (number < 10) path += '0';
    return path + std::to_string(number) + ".dds";
}

RE::BSFixedString TattooTexture(RE::StaticFunctionTag*, int choice, int rank) {
    return RE::BSFixedString(TattooCatalogPath(choice, rank, false).c_str());
}

bool SameTattooPath46(RE::StaticFunctionTag*,RE::BSFixedString a,RE::BSFixedString b) {
    return psq::tattoo::sameTexture(a,b);
}
bool OwnsTattooTexture(RE::StaticFunctionTag*, RE::BSFixedString texture) {
    if (texture.empty()) return false;
    // Read-only migration for old ownership receipts. Never offered or drawn again.
    if(psq::tattoo::sameTexture(texture,R"(PSQ\Overlays\DragonbornSuccubus_Pink.dds)"))return true;
    for(int i=1;i<=10;++i)if(psq::tattoo::sameTexture(texture,InkFileV5("Rank",i)))return true;
    for (bool ube : {false, true}) for (int i = 1; i <= psq::scarlet::lastMark; ++i) {
        if (psq::tattoo::sameTexture(texture,TattooCatalogPath(i,1,ube))) return true;
    }
    return false;
}

int PromotionRank(RE::StaticFunctionTag*, int rank, float experience, bool advanced) {
    if (!std::isfinite(experience)) return rank;
    if (advanced) {
        if (rank >= 8 && rank < 10 && experience >= 8000.f) return 10;
        if (rank == 8 && experience >= 4000.f) return 9;
        return rank;
    }
    constexpr std::array thresholds{10.f, 50.f, 100.f, 250.f, 500.f, 1000.f, 2000.f};
    return rank >= 1 && rank <= 7 && experience >= thresholds[rank - 1] ? rank + 1 : rank;
}

int ApplyPromotionAbilities(RE::StaticFunctionTag* tag, RE::TESQuest* quest, RE::Actor* player,
                           RE::TESGlobal* rank, RE::TESGlobal* experience) {
    if (!IsReady(tag) || !player || player != RE::PlayerCharacter::GetSingleton() || !rank || !experience) return 0;
    if (!std::isfinite(rank->value) || rank->value < 1.f || rank->value > 7.f || std::trunc(rank->value) != rank->value) return -1;
    int old = int(rank->value);
    int next = PromotionRank(tag, old, experience->value, false);
    if (next == old) return -1;
    auto script = GameplayQuest(quest);
    if (!script) return 0;
    constexpr std::array flags{"EnableSuccubusDrainFF", "EnableSuccubusDrainHealthSpell", "EnableSuccubusDrainStaminaSpell", "EnableFortifyBartar"};
    constexpr std::array prefix{"SuccubusDrainFF0", "SuccubusDrainHealthSpell0", "SuccubusDrainStaminaSpell0", "FortifyBartarSpell"};
    std::array<RE::SpellItem*, 4> remove{}, give{};
    auto getSpell = [&](const std::string& name) -> RE::SpellItem* {
        auto* field = AutoField(script, name);
        return field && field->IsObject() ? field->Unpack<RE::SpellItem*>() : nullptr;
    };
    for (size_t i=0; i<flags.size(); ++i) {
        auto* enabled = AutoField(script, flags[i]);
        if (!enabled || !enabled->IsBool()) return 0;
        remove[i] = getSpell(prefix[i] + std::to_string(old));
        if (!remove[i]) return 0;
        if (enabled->GetBool()) {
            give[i] = getSpell(prefix[i] + std::to_string(next));
            if (!give[i]) return 0;
        }
    }
    auto* special = next == 2 ? getSpell("SuccuKanashibari") : nullptr;
    if (next == 2 && !special) return 0;
    for (auto* spell : give) if (spell && !player->HasSpell(spell)) player->AddSpell(spell);
    if (special && !player->HasSpell(special)) player->AddSpell(special);
    for (auto* spell : remove) if (player->HasSpell(spell)) player->RemoveSpell(spell);
    return next;
}

struct BodyChangeRequest {
    RE::BSScript::Variable *id, *owner, *load, *active, *preset, *started, *owned, *appliedLoad, *appliedPreset, *status, *needsSync;
    explicit BodyChangeRequest(const QuestObject& s) :
        id(s->GetVariable("BCNGBodyRequest")), owner(s->GetVariable("BCNGBodyRequestOwner")),
        load(s->GetVariable("BCNGBodyRequestLoad")), active(s->GetVariable("BCNGBodyRequestActive")),
        preset(s->GetVariable("BCNGBodyRequestPreset")), started(s->GetVariable("BCNGBodyRequestStarted")),
        owned(s->GetVariable("BCNGBodyOwned")), appliedLoad(s->GetVariable("BCNGBodyAppliedLoad")),
        appliedPreset(s->GetVariable("BCNGBodyAppliedPreset")), status(s->GetVariable("BCNGBodyStatus")),
        needsSync(s->GetVariable("BCNGBodyNeedsSync")) {}
    bool valid() const {
        return id && id->IsInt() && owner && owner->IsInt() && load && load->IsInt() &&
               active && active->IsBool() && preset && preset->IsString() && started && started->IsFloat() &&
               owned && owned->IsBool() && appliedLoad && appliedLoad->IsInt() &&
               appliedPreset && appliedPreset->IsString() && status && status->IsInt() && needsSync && needsSync->IsBool();
    }
};

int RecordBodyChange(RE::StaticFunctionTag* tag, RE::TESQuest* quest, int owner, int epoch, bool busy,
                     int request, bool apply, RE::BSFixedString preset, float now) {
    if (!IsReady(tag) || !std::isfinite(now)) return 0;
    QuestObject script;
    auto guard = GuardTransformWrite(nullptr, quest, nullptr, owner, epoch, busy, &script);
    if (guard != 1) return guard;
    BodyChangeRequest fields(script);
    if (!fields.valid()) return 0;
    fields.needsSync->SetBool(true);
    if (request <= 0) {
        fields.status->SetSInt(request < 0 ? request : -4);
        return -1;
    }
    fields.id->SetSInt(request);
    fields.owner->SetSInt(owner);
    fields.load->SetSInt(epoch);
    fields.active->SetBool(apply);
    fields.preset->SetString(preset.c_str());
    fields.started->SetFloat(now);
    fields.status->SetSInt(0);
    if (apply) fields.owned->SetBool(true);
    return 1;
}

int SettleBodyChange(RE::StaticFunctionTag* tag, RE::TESQuest* quest, int owner, int epoch, bool busy,
                     int request, int status) {
    if (!IsReady(tag)) return 0;
    QuestObject script;
    int guard = GuardTransformWrite(nullptr, quest, nullptr, owner, epoch, busy, &script);
    if (guard != 1) return guard;
    BodyChangeRequest fields(script);
    if (!fields.valid()) return 0;
    if (request <= 0 || fields.id->GetSInt() != request || fields.load->GetSInt() != epoch ||
        fields.owner->GetSInt() != owner || status == 0) return -1;
    const bool applied = fields.active->GetBool();
    const bool success = status == (applied ? 1 : 2);
    if (success) {
        fields.owned->SetBool(applied);
        fields.appliedPreset->SetString(fields.preset->GetString());
        fields.appliedLoad->SetSInt(epoch);
    }
    fields.id->SetSInt(0);
    fields.status->SetSInt(success ? 1 : status < 0 ? status : -4);
    fields.needsSync->SetBool(!success);
    return success ? 1 : -1;
}

int CountInflaterJobs(RE::StaticFunctionTag*, RE::Actor* player, RE::TESQuest* inflater) {
    if (!player || player != RE::PlayerCharacter::GetSingleton() || !inflater) return -1;
    auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
    auto* policy = vm ? vm->GetObjectHandlePolicy() : nullptr;
    QuestObject script;
    if (!policy || !vm->FindBoundObject(policy->GetHandleForObject(inflater->GetFormType(), inflater),
        "sr_inflateQuest", script) || !script) return -1;
    auto* threads = AutoField(script, "threads");
    if (!threads || !threads->IsObjectArray()) return -1;
    auto slots = threads->GetArray();
    int count = 0;
    if (slots) for (auto& slot : *slots) {
        if (!slot.IsObject() || !slot.GetObject()) continue;
        auto* alias = slot.Unpack<RE::BGSRefAlias*>();
        if (!alias) return -1;
        if (alias->GetActorReference() == player) ++count;
    }
    return count;
}
