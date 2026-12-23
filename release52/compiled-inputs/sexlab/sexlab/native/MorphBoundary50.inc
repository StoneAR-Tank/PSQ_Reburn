// The transform queue already owns the request and observes its final result.
// Park only its provider write until the draw reaches the requested body.
// Gear, magic-circle contacts, other appearance jobs and undo remain runnable.
static void scaleEdge50(const Job& j,bool done){
    if(j.observedRequest==1 && matches(id(j)) && !live->anticipating &&
       live->reversing!=j.option) live->morph.scaleEdge(done);
}
static bool parkable50(const Job& j,bool apply,const Name& preset){
    if(!j.rosePlayed||!j.current()||j.action!=appearance22::stages31||
        !matches(id(j))||live->anticipating||j.morphTicket50)return false;
    auto& m=live->morph;
    if(!m.admit.matches(apply,m.preset,apply&&preset.c_str()?preset.c_str():""))return false;
    m.admit.offered=true;
    return m.admit.hold(live->timing.local);
}
static Task bodyWindow50(Job& j){
    const auto key=id(j);
    if(!matches(key)||live->anticipating)co_return 1;
    auto& m=live->morph;
    if(!m.admit.offered || !m.admit.matches(j.option,m.preset,j.option&&j.preset.c_str()?j.preset.c_str():""))co_return 1;
    if(m.admit.hold(live->timing.local)){
        auto parked=Job::Request{j,[key](Callback& reply){
            if(matches(key)&&live->morph.admit.hold(live->timing.local)&&!live->morph.boundary){
                live->morph.boundary=reply;
                ++live->morph.deferrals;
            }else (*reply)(Value{});
            return true;
        }};
        co_await parked;
    }
    // A cancelled visual resumes the ordinary request, but an obsolete
    // owner, world, actor, generation or preset may not submit a stale one.
    if(!j.current()||!j.q||!j.actor||j.actor!=Player::GetSingleton()||j.actor->GetRace()!=j.race||
       j.flag("UninstallPrepared")||j.flag("UninstallCleanupBusy"))co_return -1;
    if(j.option){
        auto* current=j.q->GetVariable("BCNGSelectedPresetId");
        if(!j.flag("HenshinBody")||!j.flag("IsHenshined")||!current||
            !current->IsString()||current->GetString()!=j.preset)co_return -1;
    }
    if(matches(key)){
        live->morph.admit.dispatch();
        SKSE::log::info("[PSQ-MORPH] handoff owner={} epoch={} apply={} localMs={:.2f}",
            j.owner,j.epoch,j.option,live->timing.local*1000.f);
    }
    co_return 1;
}
static void dispatchResult50(Job& j,bool ok){
    if(!matches(id(j))||!live->morph.admit.offered||live->reversing==j.option)return;
    if(!ok)live->morph.admit.reject();
}
