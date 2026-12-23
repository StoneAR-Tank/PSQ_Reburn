bool SkinReady(Job& j,RE::Actor* target,bool futa) {
    if(!futa&&skinCue52::allow(j.quest,target))return true;
    return target && target->Is3DLoaded() && !j.flag("AppearanceEditBusy") && !j.flag("IsHenshinchu")
        && !j.flag("BodySelectionRefreshBusy") && (!futa || !j.flag("AppearanceRecoveryPending"));
}
// A default TRX skin uses provider mode 3. An explicitly selected skin uses mode 2.
bool SkinMatches(Tag*,bool futa,String current,int mode,String applied) {
    return current==applied && mode==(futa && applied.empty()?3:2);
}
bool SkinRestore(Job& j,String wanted,int raceMode) {
    return !j.flag("IsHenshined") || wanted.empty() || raceMode==1
        || j.flag("UninstallPrepared") || j.flag("UninstallCleanupBusy");
}
bool FHUTaskCurrent(Job& j,int request,int owner) {
    return owner==j.integer("ActiveDigestionGeneration") && request==j.integer("FHUTransferSerial")
        && j.flag("FHUActiveDigestionFinished") && !j.flag("UninstallPrepared") && !j.flag("UninstallCleanupBusy");
}
bool XPEnabled(Job& j) {
    return j.prop<RE::Actor>("PlayerRef") && Succubus(j) && SatietyMode(j)
        && !j.flag("UninstallPrepared") && !j.flag("UninstallCleanupBusy");
}
// -1 means use the cached tier. A nonnegative tier must also refresh the timestamp and skill perks.
int RefreshXPTier(Job& j,int previous,float now,float last) {
    if (previous>=0 && previous<=2 && now>=last && now-last<10.f) return -1;
    return SatiationTier(nullptr,previous,EnergyRatio(j));
}
float XPMultiplier(Tag*,int tier) {
    return tier==0 ? 1.25f : tier==2 ? 0.75f : 1.f;
}
