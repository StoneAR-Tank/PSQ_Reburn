// Positive proof of unchanged state only. All negative and unknown results
// return to the original quest checks and their localized notifications.
// ClaimEditTicket still owns serialization, the load epoch and the busy gate.
namespace flow50 {
bool ClearPath(RE::StaticFunctionTag*,RE::TESQuest* q,RE::Actor* a,int epoch){
    if(!q||!a||a!=RE::PlayerCharacter::GetSingleton()||!a->Is3DLoaded()||!a->GetRace()||epoch<0)return false;
    try{
        auto obj=GameplayQuest(q);
        if(!obj)return false;
        appearance22::Job j;
        j.q=obj;j.actor=a;j.quest=q;j.epoch=epoch;
        if(j.integer("PSQLoadEpoch")!=epoch||j.prop<RE::Actor>("PlayerRef")!=a||
           j.prop<RE::TESRace>("PlayerAppearanceRace")!=a->GetRace()||
           j.flag("UninstallPrepared")||j.flag("UninstallCleanupBusy")||
           j.flag("AppearanceRecoveryInProgress")||j.flag("AppearanceRecoveryPending"))return false;
        // A potentially running alternate-start quest must check its stages.
        if(j.flag("AppearanceEditBusy"))return false;
        if(!j.flag("AlternateStartReleased")){
            if(!j.flag("AlternateStartChecked"))return false;
            const auto& alternate=j.field("AlternateStartChargen");
            if(!alternate.IsNoneObject()&&(!alternate.IsObject()||alternate.GetObject()))return false;
        }
        return external33::Airborne(nullptr,q)==0&&!external33::Beast(a->GetRace());
    }catch(const std::exception&){return false;}
}
}
