// The reverse wave detaches only *currently worn* ledger forms. This is
// deliberately not ReleaseLedgerPart: the latter owns copy accounting,
// deferred claims, original enchantments and the final restore transaction.
namespace coronation {
static bool normalReturn(const Job& j){
    return j.rosePlayed&&j.roseReturn&&!j.option&&j.action==appearance22::stages31&&j.busy&&
        j.actor==Player::GetSingleton()&&j.actor==j.prop<RE::Actor>("PlayerRef")&&
        j.current()&&j.integer("AppearanceTransformDirection")==2&&
        j.flag("TransformInventoryLedgerReady")&&j.flag("AppearanceSnapshotReady")&&
        !j.flag("AppearanceRecoveryRequested")&&!j.flag("AppearanceRecoveryPending")&&
        !j.flag("AppearanceRecoveryInProgress")&&!j.flag("UninstallCleanupBusy")&&!j.flag("UninstallPrepared");
}
static bool primaryOriginal(const Job& j,RE::TESObjectARMO* item){
    for(auto key:{"OrgArmor","OrgBoots","OrgGloves","OrgHorns","OrgTail","OrgWings","OrgSlot52"})
        if(item==j.prop<RE::TESObjectARMO>(key))return true;
    return false;
}
static void prepareReturn(Job& j,Wardrobe& suit,rc::Unweave& out){
    using Armor=RE::TESObjectARMO;
    auto ledger=j.field("TransformInventoryItems").Unpack<appearance22::Forms>();
    suit.configureReturn(j,ledger);
    if(!suit.safe)return;
    out.job=j.id;
    unsigned wornMask=0;
    for(auto* f:ledger){
        auto* a=f?f->As<Armor>():nullptr;
        if(!a||!suit.outgoingIDs.contains(a->GetFormID())||primaryOriginal(j,a)||j.actor->GetSkin()==a)continue;
        const auto slots=static_cast<unsigned>(a->GetSlotMask().underlying());
        if(!slots||(slots&rc::nth(22)))continue;
        const auto k=suit.classify(a->GetFormID(),std::countr_zero(slots));
        if(k>=rc::none||j.actor->GetWornArmor(a->GetFormID())!=a)continue;
        wornMask|=rc::nth(k);
        out.add(a->GetFormID(),slots,k);
    }
    // A legacy selection can have missing claim rows. Its existing light is
    // still allowed, but physical teardown stays with the original finalizer.
    if(wornMask)suit.mask=wornMask|(suit.mask&rc::nth(rc::wing));
    suit.director.wave.mask=suit.mask;
}
static bool unwear(int job,rc::Key key,rc::Unweave::Item request){
    using Armor=RE::TESObjectARMO;
    auto j=appearance22::Find(job);
    if(!j||j->status!=2||j->id!=job||j->owner!=key.owner||j->epoch!=key.epoch||!normalReturn(*j))return false;
    auto* a=RE::TESForm::LookupByID<Armor>(request.form);
    if(!a||!request.slots||(request.slots&rc::nth(22))||a==j->actor->GetSkin()||
        static_cast<unsigned>(a->GetSlotMask().underlying())!=request.slots||primaryOriginal(*j,a))return false;
    auto* list=j->prop<RE::BGSListForm>("OrgArmorList");
    if(!list||list->HasForm(a)||j->actor->GetWornArmor(request.form)!=a)return false;
    const auto protect=appearance22::ReadProtectedArmor42(nullptr,j->actor);
    if(protect.size()!=13||std::find(protect.begin(),protect.end(),a)!=protect.end())return false;
    const auto items=j->field("TransformInventoryItems").Unpack<appearance22::Forms>();
    const auto baseline=j->field("TransformInventoryBaseline").Unpack<std::vector<int>>();
    const auto added=j->field("TransformInventoryAdded").Unpack<std::vector<int>>();
    if(!request.tracked(items,baseline,added,a))return false;
    auto* manager=RE::ActorEquipManager::GetSingleton();
    if(!manager||!j->current())return false;
    manager->UnequipObject(j->actor,a,nullptr,1,nullptr,false,false,false,true);
    // The engine's worn receipt, not the request, is the truth. A rejected
    // early removal remains in the untouched canonical return ledger.
    return j->current()&&j->actor->GetWornArmor(request.form)!=a;
}
// Parallelize only physically disjoint sets. A body armor that also owns
// 52, a non-standard original 52 or legacy items keep the canonical order.
static bool independentReturn(Job& j){
    using Armor=RE::TESObjectARMO;
    if(!normalReturn(j)||j.flag("IsHenshined")||j.prop<RE::TESRace>("PlayerAppearanceRace")!=j.race||
       !appearance22::NormalSlotExit43(j)||appearance22::InspectLegacy43(j).state!=appearance22::LegacySlot43::empty)return false;
    auto* list=j.prop<RE::BGSListForm>("OrgArmorList");
    if(!list)return false;
    auto bits=[](Armor* a){return a?static_cast<unsigned>(a->GetSlotMask().underlying()):0u;};
    unsigned shared=rc::nth(22);
    shared|=bits(j.actor->GetWornArmor(RE::BIPED_MODEL::BipedObjectSlot::kModPelvisSecondary));
    for(auto key:{"OrgSlot52","PlayerHumanSchlong","PlayerSuccubusSchlong","FemaleSchlongA","FemaleSchlongB","FemaleSchlongC","FemaleSchlongD","FemaleSchlongE"})
        shared|=bits(j.prop<Armor>(key));
    auto safe=[&](auto forms){
        for(auto* f:forms)if(f&&(bits(f->template As<Armor>())&shared))return false;
        return true;
    };
    for(auto key:{"OrgArmor","OrgBoots","OrgGloves","OrgHorns","OrgTail","OrgWings"})
        if(bits(j.prop<Armor>(key))&shared)return false;
    return safe(appearance22::ListContents(list))&&
        safe(j.field("TransformInventoryItems").Unpack<appearance22::Forms>())&&
        safe(j.field("TransformEquipmentRecoveryItems").Unpack<appearance22::Forms>());
}
}
