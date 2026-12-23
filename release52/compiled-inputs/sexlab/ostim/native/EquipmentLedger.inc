namespace transformCaller {void Report(std::string);}
using QuestObject = RE::BSTSmartPointer<RE::BSScript::Object>;
using ScriptArray = RE::BSTSmartPointer<RE::BSScript::Array>;

ScriptArray LedgerArray(const QuestObject& script, const char* name) {
    auto* field = script->GetVariable(name);
    return field && field->IsArray() ? field->GetArray() : nullptr;
}

#include "TransformClaims25.inc"

// Reads and writes the same three quest arrays that older saves already own.
// 0 delegates before mutation, negative rejects, positive consumes the request.
int EquipLedgerObserved56(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESObjectARMO* item,
                    RE::TESRace* race, RE::TESQuest* quest, int owner, int load, bool busy, ArmorConfirmation55* view, bool* changed) {
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton() || !item) return 0;
    QuestObject script;
    int valid = GuardTransformWrite(actor, quest, race, owner, load, busy, &script);
    if (valid != 1) return valid;
    auto items = LedgerArray(script, "TransformInventoryItems");
    auto baseline = LedgerArray(script, "TransformInventoryBaseline");
    auto added = LedgerArray(script, "TransformInventoryAdded");
    auto* readyFlag = script->GetVariable("TransformInventoryLedgerReady");
    if (!readyFlag || !readyFlag->IsBool() || !readyFlag->GetBool() || !items || !baseline || !added ||
        items->size() != baseline->size() || items->size() != added->size()) return 0;
    auto state = view ? view->read(item) : ReadArmorState(tag, actor, item);
    if (state.size()==2 && state[0]<0) return -1;
    auto* manager = RE::ActorEquipManager::GetSingleton();
    if (state.size() != 2 || !manager) return 0;
    auto slot = items->size();
    bool known = false;
    for (unsigned i = 0; i < items->size(); ++i) {
        auto& entry = (*items)[i];
        if (entry.IsNoneObject() || (entry.IsObject() && !entry.GetObject())) {
            if (slot == items->size()) slot = i;
        } else if (entry.IsObject() && entry.Unpack<RE::TESForm*>() == item) {
            slot = i;
            known = true;
            break;
        }
    }
    if (slot == items->size()) return 0;
    auto& original = (*baseline)[slot];
    auto& claim = (*added)[slot];
    if (!original.IsInt() || !claim.IsInt() || original.GetSInt() < 0 || claim.GetSInt() < 0) return -1;
    if (!known) {
        if (claim.GetSInt() != 0) return -1;
        (*items)[slot].Pack(static_cast<RE::TESForm*>(item));
        if ((*items)[slot].Unpack<RE::TESForm*>() != item) return -1;
        original.SetSInt(state[0]);
    }
    if (state[1]) return 1;
    if(view) view->invalidate();
    if(changed) *changed=true;
    if (state[0] == 0) {
        if (claim.GetSInt() == INT32_MAX) return -1;
        actor->AddObjectToContainer(item,nullptr,1,nullptr);
        auto after = ReadArmorState(tag, actor, item);
        if (after.size() != 2 || after[0] < 1) return -1;
        // No copy existed before this addition. Any prior claim is obsolete.
        claim.SetSInt(1);
    }
    manager->EquipObject(actor, item, nullptr, 1, nullptr, true, true, false);
    if(state[0]==0 && original.GetSInt()==0 && claim.GetSInt()==1){
        // Equipping creates the worn instance list. Identify it only while this
        // transaction still owns the sole copy. Never relabel an existing ID.
        SKSE::GetTaskInterface()->AddTask([actor,quest,race,item,owner,load,busy,slot]{
            QuestObject current;
            if(GuardTransformWrite(actor,quest,race,owner,load,busy,&current)!=1)return;
            auto tracked=LedgerArray(current,"TransformInventoryItems");
            auto claims=LedgerArray(current,"TransformInventoryAdded");
            if(!tracked || !claims || slot>=tracked->size() || slot>=claims->size() ||
               (*tracked)[slot].Unpack<RE::TESForm*>()!=item || (*claims)[slot].GetSInt()!=1)return;
            auto live=ReadArmorState(nullptr,actor,item);
            if(live.size()!=2 || live[0]!=1 || !live[1])return;
            auto* changes=actor->GetInventoryChanges(true);
            if(!changes || !changes->entryList)return;
            for(auto* e:*changes->entryList){
                if(!e || e->object!=item || !e->extraLists)continue;
                for(auto* list:*e->extraLists){
                    if(!list || !list->HasType<RE::ExtraWorn>() || list->GetCount()!=1 ||
                       list->GetByType<RE::ExtraUniqueID>())continue;
                    list->Add(new RE::ExtraUniqueID(quest->GetFormID(),changes->GetNextUniqueID()));
                    changes->changed=true;
                    return;
                }
            }
        });
    }
    return 1;
}

int EquipLedgerPart(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESObjectARMO* item,
                    RE::TESRace* race, RE::TESQuest* quest, int owner, int load, bool busy) {
    return EquipLedgerObserved56(tag,actor,item,race,quest,owner,load,busy,nullptr,nullptr);
}

int ReleaseLedgerPart(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESObjectARMO* item,
                      RE::TESRace* race, RE::TESQuest* quest, int owner, int load, bool busy, int index) {
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton() || !item) return 0;
    QuestObject script;
    int valid = GuardTransformWrite(actor, quest, race, owner, load, busy, &script);
    if (valid != 1) return valid;
    auto items = LedgerArray(script, "TransformInventoryItems");
    auto baseline = LedgerArray(script, "TransformInventoryBaseline");
    auto added = LedgerArray(script, "TransformInventoryAdded");
    if (!items || !baseline || !added || index < 0 || static_cast<unsigned>(index) >= items->size() ||
        items->size() != baseline->size() || items->size() != added->size()) return 0;
    auto& entry = (*items)[index];
    auto& original = (*baseline)[index];
    auto& claim = (*added)[index];
    if (!entry.IsObject() || entry.Unpack<RE::TESForm*>() != item ||
        !original.IsInt() || !claim.IsInt() || original.GetSInt() < 0 || claim.GetSInt() < 0) return -1;
    auto* deferred=script->GetVariable("DeferredTransformClaims25");
    if(!deferred)return -1;
    auto state=ReadArmorState(tag,actor,item);
    if(state.size()!=2)return -1;
    if(!claim.GetSInt()){
        if(state[1]){
            auto* manager=RE::ActorEquipManager::GetSingleton();
            if(!manager)return -1;
            manager->UnequipObject(actor,item,nullptr,1,nullptr,false,false,false,true);
        }
        return 2;
    }
    auto* instance=MarkedTransformCopy(actor,item,quest);
    auto prior=deferred->Unpack<ClaimForms>();
    const bool previouslyDeferred=std::find(prior.begin(),prior.end(),item)!=prior.end();
    const bool legacySingle=!previouslyDeferred && !original.GetSInt() && claim.GetSInt()==1 && state[0]==1;
    if(state[0]>0){
        // Persist the ambiguous/attempted claim before the mutation. Later
        // retries may remove only a positively identified PSQ instance.
        if(!SaveDeferredClaim(*deferred,item,true))return -1;
        if(instance || legacySingle){
            actor->RemoveItem(item,1,RE::ITEM_REMOVE_REASON::kRemove,instance,nullptr);
            auto after=ReadArmorState(tag,actor,item);
            if(instance && !MarkedTransformCopy(actor,item,quest))state={0,0};
            else if(after.size()==2 && after[0]==0)state=after;
        }
    }
    if(state[0]>0){
        transformCaller::Report(std::format("[PSQ-RECOVERY] exit.unconfirmed_removal form={:08X} count={} marked={}",item->GetFormID(),state[0],instance!=nullptr));
        if(state[1] && !instance){
            auto* manager=RE::ActorEquipManager::GetSingleton();
            if(manager)manager->UnequipObject(actor,item,nullptr,1,nullptr,false,false,false,true);
        }
        claim.SetSInt(0); // unresolved ownership is now in the saved deferred list
        return 3;
    }
    if(!SaveDeferredClaim(*deferred,item,false))return -1;
    claim.SetSInt(0);
    return 1;
}

int CheckRecoveryRequest(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
                         int request, int owner, int load) {
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton()) return 0;
    QuestObject script;
    int valid = GuardTransformWrite(actor, quest, nullptr, owner, load, false, &script);
    if (valid != 1) return valid;
    for (auto [name, expected] : {std::pair{"EquipmentRecoveryRequest", request},
             {"EquipmentRecoveryRequestOwner", owner}, {"EquipmentRecoveryRequestLoad", load}}) {
        auto* value = script->GetVariable(name);
        if (!value || !value->IsInt()) return 0;
        if (value->GetSInt() != expected) return -1;
    }
    for (auto [name, expected] : {std::pair{"EquipmentRecoveryRequestQueued", true},
             {"::IsHenshined_var", false}, {"::IsHenshinchu_var", false}, {"::AppearanceEditBusy_var", false},
             {"::AppearanceRecoveryPending_var", false}, {"::UninstallPrepared_var", false},
             {"::UninstallCleanupBusy_var", false}}) {
        auto* value = script->GetVariable(name);
        if (!value || !value->IsBool()) return 0;
        if (value->GetBool() != expected) return -1;
    }
    return actor->IsDead() ? -1 : 1;
}

// Once external scene checks have passed, claim the recovery in the saved quest
// before returning to Papyrus. -1 waits, 1 clears an empty recovery, 2 casts.
int ClaimAppearanceRecovery(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
                            int owner, int load, int originalCount) {
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton()) return 0;
    QuestObject script;
    int valid = GuardTransformWrite(actor, quest, nullptr, owner, load, false, &script);
    if (valid != 1) return valid;
    constexpr std::array names{"::AppearanceRecoveryPending_var", "AppearanceRecoveryRequested",
        "::AppearanceRecoveryInProgress_var", "::IsHenshined_var", "::AppearanceSnapshotReady_var",
        "TransformInventoryLedgerReady", "::AppearanceEditBusy_var", "StatPoolEditBusy",
        "::UninstallPrepared_var", "::UninstallCleanupBusy_var"};
    std::array<RE::BSScript::Variable*, names.size()> flags{};
    for (size_t i = 0; i < names.size(); ++i) {
        flags[i] = script->GetVariable(names[i]);
        if (!flags[i] || !flags[i]->IsBool()) return 0;
    }
    if (!flags[0]->GetBool() || flags[1]->GetBool() || flags[2]->GetBool() ||
        flags[6]->GetBool() || flags[7]->GetBool() || flags[8]->GetBool() || flags[9]->GetBool()) return -1;
    if (originalCount == 0 && !flags[3]->GetBool() && !flags[4]->GetBool() && !flags[5]->GetBool()) {
        flags[0]->SetBool(false);
        externalFormCompat::OnClaimRecovery(actor, quest, 1);
        return 1;
    }
    flags[1]->SetBool(true);
    flags[2]->SetBool(true);
    flags[3]->SetBool(true);
    externalFormCompat::OnClaimRecovery(actor, quest, 2);
    return 2;
}
