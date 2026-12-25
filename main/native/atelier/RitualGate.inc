// These predicates only decide whether the local cinematic may run.
// Other gameplay, real flight, and autonomous entry retain their own guards.
static bool sceneBusy53(Player* player){
#if defined(PSQ_TARGET_OSTIM)
    auto* map=OStim::getInferfaceMap();
    auto* threads=map?static_cast<OStim::ThreadInterface*>(map->queryInterface(OStim::ThreadInterface::NAME)):nullptr;
    if(threads&&threads->getVersion()>=3)return threads->getActor(player)!=nullptr;
#endif // PSQ_TARGET_OSTIM
    return externalFormCompat::SceneBlocked(player);
}
static bool offGround53(Player* p){
    if(!p||!p->GetCharController()||p->IsInMidair())return true;
    auto* state=p->AsActorState();
    if(!state||state->IsFlying()||state->IsSwimming())return true;
    if(dsr52::playerRace(p)&&dsr52::flying())return true;
    // UsePose alone is only an animation selection. A grounded character may keep it enabled.
    return psq::flight::flag(p,"Wingflight_IsFlying")||psq::flight::flag(p,"PSQ_WingflightAirborne")||
        psq::flight::flag(p,"Wingflight_LocalTakeoff")||psq::flight::flag(p,"Wingflight_GroundHover");
}
static bool decline53(const Job& j,const char* why){
    SKSE::log::info("{} gate owner={} epoch={} reason={}",trace,j.owner,j.epoch,why);
    return false;
}
static bool worthPreparing(Job& j){
    if(!installed||!ready)return decline53(j,"resources");
    if(!j.quest||!j.race||!manual(j))return decline53(j,"automatic-or-recovery");
    if(!cameraOK())return decline53(j,"camera");
    auto* p=Player::GetSingleton();auto* ui=RE::UI::GetSingleton();
    if(!p||p!=j.actor||!p->GetParentCell()||!p->Is3DLoaded()||!p->Get3D(false))return decline53(j,"player-3D");
    if(!ui||ui->GameIsPaused()||ui->IsMenuOpen(RE::RaceSexMenu::MENU_NAME))return decline53(j,"menu");
    if(restricted(p))return decline53(j,p->IsInCombat()?"combat":"mount-death-or-race");
    if(sceneBusy53(p))return decline53(j,"active-scene");
    if(offGround53(p))return decline53(j,"air-water");
    return true;
}
