namespace bonus23 {
using Variable = RE::BSScript::Variable;
// Access only from the game thread. A spell can be in the actor's spell list
// for a frame before its active effects are visible. Never remove it to poll.
struct Attachment {
    RE::FormID quest{}, spell{};
    int owner{}, load{};
    bool matches(RE::TESQuest* q, RE::SpellItem* s, int o, int e) const {
        return quest==q->GetFormID() && spell==s->GetFormID() && owner==o && load==e;
    }
};
Attachment attached;
void Reset() { attached={}; }

int Mode(const ScriptObject& q) {
    auto* setting=AutoField(q,"HenshinBuffMode");
    auto* legacy=AutoField(q,"HenshinBuff");
    auto* armor=AutoField(q,"HenshinArmorRate");
    if (!setting || !setting->IsInt() || !legacy || !legacy->IsBool() || !armor || !armor->IsBool()) return -1;
    int mode=setting->GetSInt();
    if (mode<0 || mode>2) {
        mode=legacy->GetBool()?2:0;
        setting->SetSInt(mode);
    }
    legacy->SetBool(mode!=0);
    armor->SetBool(mode!=0);
    return mode;
}
template<class T> T* Property(const ScriptObject& q, const char* name) {
    auto* field=AutoField(q,name);
    return field && field->IsObject()?field->Unpack<T*>():nullptr;
}
bool ValidEffects(RE::SpellItem* spell, unsigned count) {
    if (!spell || spell->effects.size()<count) return false;
    for (unsigned i=0;i<count;++i) {
        auto* effect=spell->effects[i];
        if (!effect || !effect->baseEffect || !std::isfinite(effect->effectItem.magnitude)) return false;
    }
    return true;
}
bool Ready(RE::Actor* actor, RE::SpellItem* spell, const std::vector<float>& expected) {
    if (!actor || !ValidEffects(spell,3) || !actor->HasSpell(spell)) return false;
    auto* target=actor->AsMagicTarget();
    auto* list=target?target->GetActiveEffectList():nullptr;
    for (unsigned i=0;i<3;++i) {
        auto* effect=spell->effects[i];
        const float amount=expected.size()>=3?expected[i]:effect->effectItem.magnitude;
        if (!std::isfinite(amount)) return false;
        if (amount==0) continue;
        if (!list) return false;
        const bool found=std::any_of(list->begin(),list->end(),[&](const auto* active){
            // The base effect can be shared by another spell. Engine perks
            // can scale the effective amount, so test presence and sign.
            return active && active->spell==spell && active->effect==effect &&
                active->GetBaseObject()==effect->baseEffect &&
                !active->flags.any(RE::ActiveEffect::Flag::kInactive,RE::ActiveEffect::Flag::kDispelled) &&
                !(active->flags.any(RE::ActiveEffect::Flag::kHasConditions) &&
                  active->conditionStatus.get()==RE::ActiveEffect::ConditionStatus::kFalse) &&
                std::isfinite(active->magnitude) && (amount>0?active->magnitude>0:active->magnitude<0);
        });
        if (!found) return false;
    }
    return true;
}
bool Armor(RE::Actor* actor, RE::SpellItem* spell, float target) {
    if (!spell) return true; // The armor spell property is optional.
    if (!ValidEffects(spell,1) || !std::isfinite(target)) return false;
    bool present=actor->HasSpell(spell);
    auto& magnitude=spell->effects[0]->effectItem.magnitude;
    if (target<=0) return !present || actor->RemoveSpell(spell);
    if (present && magnitude==target) return true;
    if (present && !actor->RemoveSpell(spell)) return false;
    float old=magnitude;
    magnitude=target;
    if (actor->AddSpell(spell)) return true;
    magnitude=old;
    if (present) actor->AddSpell(spell);
    return false;
}

// Exit and MCM changes preserve the previous current values under the new
// caps. On entry the caller fills all pools immediately instead.
bool Preserve(RE::Actor* actor, const std::array<float,6>& before) {
    std::array<float,6> after;
    if (!pools23::Sample(actor,after)) return false;
    auto* av=actor->AsActorValueOwner();
    for (unsigned i=0;i<3;++i) {
        if (i==0 && (actor->IsDead() || after[0]<=0 || after[3]<1)) return false;
        const float target=std::clamp(before[i],i==0?1.f:0.f,after[i+3]);
        const float delta=target-after[i];
        if (delta>0) av->RestoreActorValue(transformPools[i],delta);
        else if (delta<0) av->DamageActorValue(transformPools[i],-delta);
    }
    return true;
}

// Caller owns the existing stat transaction. 1 = synchronized, 2 = retry
// once the actor can be safely edited, -1 = invalid binding or record.
int Sync(RE::Actor* actor, RE::TESQuest* quest, const ScriptObject& q, int owner, int load,
         int poolEpoch, bool during, bool force, bool removing=false) {
    if (!q || CheckPoolWriter(nullptr,actor,quest,owner,load,poolEpoch,false)!=1) return -1;
    auto* going=AutoField(q,"IsHenshinchu");
    auto* transformed=AutoField(q,"IsHenshined");
    auto* cache=q->GetVariable("StableTransformMagnitudes");
    auto* recordPending=q->GetVariable("TransformRecordSyncPending");
    auto* review=q->GetVariable("ReviewTransformCarry");
    if (!going || !going->IsBool() || !transformed || !transformed->IsBool() || !cache ||
        !recordPending || !recordPending->IsBool() || !review || !review->IsBool()) return -1;
    if (!during && going->GetBool() && !removing) return 2;
    auto* ability=Property<RE::SpellItem>(q,"SuccubusHenshinBonusSpell");
    if (!ValidEffects(ability,4)) return -1;
    const bool owned=actor->HasSpell(ability);
    auto saved=cache->Unpack<std::vector<float>>();
    std::vector<float> records(4);
    for (unsigned i=0;i<4;++i) records[i]=ability->effects[i]->effectItem.magnitude;
    const auto write=[&](const auto& values){
        for (unsigned i=0;i<4;++i) ability->effects[i]->effectItem.magnitude=values[i];
    };
    if (saved.size()!=4 || !std::all_of(saved.begin(),saved.end(),[](float x){return std::isfinite(x) && x>=0;})) saved.clear();
    int mode=Mode(q);
    if (mode<0) return -1;
    std::vector<float> amounts;
    if (!removing) {
        auto* rank=Property<RE::TESGlobal>(q,"SuccubusRank");
        auto* armorRate=AutoField(q,"SuccubusArmorMagnitude");
        if (!rank || !std::isfinite(rank->value) || !armorRate || !armorRate->IsFloat()) return -1;
        int level=static_cast<int>(std::clamp(rank->value,0.f,10.f));
        bool apply=transformed->GetBool() && mode!=0;
        if (apply) {
            std::array<float,4> rates{};
            constexpr const char* names[]={"HenshinBuffRateHealth","HenshinBuffRateMagicka","HenshinBuffRateStamina","HenshinBuffRateCarry"};
            for (unsigned i=0;i<4;++i) {
                auto* v=AutoField(q,names[i]);
                if (!v || !v->IsFloat()) return -1;
                rates[i]=v->GetFloat();
            }
            amounts=TransformBonuses(nullptr,actor,mode,(std::max)(1,level),rates[0],rates[1],rates[2],rates[3]);
            if (amounts.size()!=4) return -1;
        }
        auto* uninstall=AutoField(q,"UninstallPrepared");
        auto* cleaning=AutoField(q,"UninstallCleanupBusy");
        if (!uninstall || !cleaning) return -1;
        const float armor=apply && !uninstall->GetBool() && !cleaning->GetBool()
            ?level*(mode==1?50.f:armorRate->GetFloat()):0.f;
        if (!Armor(actor,Property<RE::SpellItem>(q,"SuccubusArmorSpell"),armor)) return -1;
        removing=!apply;
    }
    const bool repair=review->GetBool() && !removing && actor->Is3DLoaded() && !actor->IsDead() &&
        RE::UI::GetSingleton() && !RE::UI::GetSingleton()->GameIsPaused();
    const bool submitted=attached.matches(quest,ability,owner,load);
    const bool awaitingEffects=submitted && !removing && !Ready(actor,ability,amounts);
    if (repair) force |= !awaitingEffects && CarryRepairRequired(nullptr,actor,ability,3,amounts[3]);
    const bool same=owned && !removing && (saved.empty()?records==amounts:saved==amounts);
    if (same && (awaitingEffects || (!force && Ready(actor,ability,amounts)))) {
        if (recordPending->GetBool() || records!=amounts) write(amounts);
        if (saved.empty()) cache->Pack(amounts);
        recordPending->SetBool(false);
        if (repair && !awaitingEffects) review->SetBool(false);
        return 1;
    }
    if (removing && !owned) {
        cache->Pack(std::vector<float>{});
        recordPending->SetBool(false);
        Reset();
        return 1;
    }
    std::array<float,6> before;
    if (actor->IsDead() || !pools23::Sample(actor,before) || before[0]<=0) return 2;
    if (owned) {
        // The cached receipt belongs to this save; the shared spell record may
        // still contain values from the previously loaded character.
        float previousHealth=saved.empty()?records[0]:saved[0];
        auto* effects=actor->AsMagicTarget()->GetActiveEffectList();
        float activeHealth=0.f;
        if (effects) for (auto* e:*effects) {
            if (e && e->spell==ability && e->effect==ability->effects[0] &&
                !e->flags.any(RE::ActiveEffect::Flag::kInactive,RE::ActiveEffect::Flag::kDispelled))
                activeHealth+=(std::max)(0.f,e->magnitude);
        }
        if (activeHealth>0) previousHealth=activeHealth;
        if (previousHealth>0 && before[3]-previousHealth<1) return 2;
        if (!pools23::ProtectHealth(actor)) return 2;
        if (recordPending->GetBool() && !saved.empty()) write(saved);
        if (!actor->RemoveSpell(ability)) {
            Preserve(actor,before);
            return -1;
        }
    }
    if (!removing) {
        write(amounts);
        if (!actor->AddSpell(ability)) {
            write(saved.empty()?records:saved);
            if (owned) actor->AddSpell(ability);
            Preserve(actor,before);
            return -1;
        }
        attached={quest->GetFormID(),ability->GetFormID(),owner,load};
    } else Reset();
    cache->Pack(amounts);
    recordPending->SetBool(false);
    if (repair) review->SetBool(false);
    if ((removing || !during) && !Preserve(actor,before)) return 2;
    return 1;
}
}
