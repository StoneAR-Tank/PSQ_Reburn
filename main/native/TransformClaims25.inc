using ClaimForms = std::vector<RE::TESForm*>;

// Only PSQ-created instances get the quest's marker. Old saves may have a
// count claim but no marker, so an ambiguous stack must survive cleanup.
RE::ExtraDataList* MarkedTransformCopy(RE::Actor* actor,RE::TESObjectARMO* item,RE::TESQuest* quest){
    auto* changes=actor->GetInventoryChanges(true);
    RE::ExtraDataList* matched=nullptr;
    if(!changes || !changes->entryList)return nullptr;
    for(auto* entry:*changes->entryList){
        if(!entry || entry->object!=item || !entry->extraLists)continue;
        for(auto* instance:*entry->extraLists){
            if(!instance)continue;
            auto* key=instance->GetByType<RE::ExtraUniqueID>();
            if(!key || key->baseID!=quest->GetFormID())continue;
            if(matched || instance->GetCount()!=1)return nullptr;
            matched=instance;
        }
    }
    return matched;
}
bool SaveDeferredClaim(RE::BSScript::Variable& field,RE::TESForm* item,bool pending){
    auto forms=field.Unpack<ClaimForms>();
    auto it=std::find(forms.begin(),forms.end(),item);
    if((it!=forms.end())==pending)return true;
    if(pending)forms.push_back(item);
    else forms.erase(it);
    RE::BSScript::Variable updated;
    updated.Pack(forms);
    if(!updated.IsArray() || !updated.GetArray() || updated.Unpack<ClaimForms>()!=forms)return false;
    field=std::move(updated);
    return true;
}
void RetryDeferredClaims(RE::Actor* actor,RE::TESQuest* quest,const QuestObject& script,const ClaimForms& protect,const ClaimForms& originals){
    auto* field=script->GetVariable("DeferredTransformClaims25");
    if(!field)return;
    for(auto* form:field->Unpack<ClaimForms>()){
        auto* item=form?form->As<RE::TESObjectARMO>():nullptr;
        if(!item || std::find(protect.begin(),protect.end(),form)!=protect.end() ||
           std::find(originals.begin(),originals.end(),form)!=originals.end())continue;
        auto state=ReadArmorState(nullptr,actor,item);
        if(state.size()!=2)continue;
        if(state[0]==0){SaveDeferredClaim(*field,item,false);continue;}
        auto* instance=MarkedTransformCopy(actor,item,quest);
        if(!instance)continue;
        actor->RemoveItem(item,1,RE::ITEM_REMOVE_REASON::kRemove,instance,nullptr);
        if(!MarkedTransformCopy(actor,item,quest))SaveDeferredClaim(*field,item,false);
    }
}
