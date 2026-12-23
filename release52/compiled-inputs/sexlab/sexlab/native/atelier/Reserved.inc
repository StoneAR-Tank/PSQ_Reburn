namespace reserved52 {
using Armor=RE::TESObjectARMO;
inline bool device(const Armor* a){
    if(!a)return false;
    for(auto* k:a->GetKeywords())if(k){
        auto* name=k->GetFormEditorID();
        if(name&&psq::atelier::deviceKeyword(name))return true;
    }
    return false;
}
inline psq::atelier::Reserve current(RE::Actor* actor){
    psq::atelier::Reserve state;
    if(!actor||actor!=RE::PlayerCharacter::GetSingleton())return state;
    const auto* skin=actor->GetSkin();
    auto note=[&](Armor* a){
        if(!a||a==skin)return;
        auto id=a->GetFormID();
        state.note(id,unsigned(a->GetSlotMask().underlying()),device(a));
    };
    if(auto* c=actor->GetInventoryChanges(true);c&&c->entryList)for(auto* e:*c->entryList){
        if(e&&e->object&&e->IsWorn())note(e->object->As<Armor>());
    }
    if(auto b=actor->GetBiped(false))for(unsigned i=0;i<32;++i)
        if(auto* item=b->objects[i].item)note(item->As<Armor>());
    state.propagate();return state;
}
template<class Forms>
void filter(RE::Actor* actor,Forms& parts,Forms& strip){
    auto locks=current(actor);
    for(auto* f:parts)if(auto* a=f?f->template As<Armor>():nullptr)
        locks.note(a->GetFormID(),unsigned(a->GetSlotMask().underlying()),device(a));
    // A proposed composite can join otherwise separate slots. Close the set
    // before filtering either vector so enumeration order cannot evict gear.
    locks.propagate();
    auto keep=[&](auto* form){
        auto* a=form?form->template As<Armor>():nullptr;
        return a&&(device(a)||
            locks.protects(a->GetFormID(),unsigned(a->GetSlotMask().underlying())));
    };
    std::erase_if(parts,keep);std::erase_if(strip,keep);
}
}
