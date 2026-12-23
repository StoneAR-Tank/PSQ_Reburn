namespace coronation {
// A magic-effect wing is not an armor form. Use the spell that PSQ actually
// owns as a receipt. Never traverse, cull or repaint AWU's own render tree.
static Form actualWing(Job& j){
    auto* p=Player::GetSingleton();
    if(!p||p!=j.actor||!j.current())return 0;
    if(dsr52::active(p)&&dsr52::grant(nullptr,0,-1)){
        auto* spell=dsr52::ds<RE::SpellItem>(0xa77);
        if(spell&&p->HasSpell(spell))return spell->GetFormID();
    }
    if(!field(j.q,"HenshinWings"))return 0;
    auto* saved=j.q->GetVariable("AWUOwnedWing");
    auto* owned=saved&&saved->IsObject()?saved->Unpack<RE::SpellItem*>():nullptr;
    auto* value=AutoField(j.q,"AWUWingID");
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!owned||!value||!value->IsInt()||value->GetSInt()<=0||!data||
       data->LookupForm<RE::SpellItem>(value->GetSInt(),"Animated Wings Ultimate.esp")!=owned||
       !p->HasSpell(owned))return 0;
    return owned->GetFormID();
}
static void noteWing(Job& j){
    if(!matches(id(j))||live->reversing||live->anticipating||live->suit.wingSpell||
       live->suit.ids[rc::wing]||!(live->suit.mask&rc::nth(rc::wing)))return;
    if(auto acquired=actualWing(j)){
        live->suit.wingSpell=acquired;
        SKSE::log::info("{} wingGrant owner={} epoch={} spell={:08X} localMs={:.1f} mode=trackedArt",trace,
            j.owner,j.epoch,acquired,1000*live->timing.local);
    }
}
}
