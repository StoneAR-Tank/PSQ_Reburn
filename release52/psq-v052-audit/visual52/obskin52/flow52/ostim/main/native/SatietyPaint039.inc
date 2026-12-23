namespace appearance22 {
void PumpSatietyPaint(std::uint64_t generation);

bool PaintRunningLocked() {
    return std::any_of(jobs.begin(),jobs.end(),[](const auto& entry){
        const auto& job=*entry.second;
        return job.action==paint && job.status==2;
    });
}

void KickSatietyPaint() {
    std::uint64_t generation;
    {
        std::scoped_lock lock(jobsLock);
        if(!tattooRequests.pending || satietyPumpQueued || PaintRunningLocked())return;
        satietyPumpQueued=true;
        generation=satietyPaintGeneration;
    }
    SKSE::GetTaskInterface()->AddTask([generation]{PumpSatietyPaint(generation);});
}

void ResumeMount(RE::FormID id,unsigned long long token){
    {std::scoped_lock guard(jobsLock);
     if(!mountRetry.fire(token))return;
     auto* actor=RE::PlayerCharacter::GetSingleton();
     if(!actor || !actor->Is3DLoaded()){mountRetry.cancel();return;}
     if(tattooRequests.waiting!=id)return;
     tattooRequests.wake();}
    KickSatietyPaint();
}

void QueueSatietyPaint(RE::StaticFunctionTag* tag, RE::TESQuest* quest) {
    if(!quest || !IsReady(tag))return;
    {
        std::scoped_lock lock(jobsLock);
        mountRetry.cancel();
        tattooRequests.request(quest->GetFormID());
    }
    KickSatietyPaint();
}

void TattooGearChanged(){
    {
        std::scoped_lock lock(jobsLock);
        if(!tattooRequests.equipmentChanged())return;
    }
    KickSatietyPaint();
}

void WakeDeferredTattoo(){
    {
        std::scoped_lock lock(jobsLock);
        tattooRequests.wake();
    }
    KickSatietyPaint();
}

void ReconcileTransformTattoo(bool afterLoad=false){
    {
        std::scoped_lock lock(jobsLock);
        ++tattooRequests.modelEvent;
    }
    if(afterLoad || tattooVisibility42::transformOnly || inkV5Armed.load())
        QueueSatietyPaint(nullptr,weilong::form<RE::TESQuest>(0xD62));
    else WakeDeferredTattoo();
}

struct InkEditor final : RE::BSTEventSink<RE::MenuOpenCloseEvent>{
    RE::BSEventNotifyControl ProcessEvent(const RE::MenuOpenCloseEvent* e,RE::BSTEventSource<RE::MenuOpenCloseEvent>*) override{
        if(e && e->menuName==RE::RaceSexMenu::MENU_NAME)dsr52::menu(e->opening);
        if(e && e->menuName==RE::RaceSexMenu::MENU_NAME && inkCycle.menu(e->opening)){
            inkPulse::reset();
            resetPlayerReceipt();
            if(e->opening)inkNative::suspend();
            else ReconcileTransformTattoo(true);
            SKSE::log::info("[PSQ-TATTOO] RaceMenu {}",e->opening?"release owned layers":"reconcile current selection");
        }
        return RE::BSEventNotifyControl::kContinue;
    }
};
InkEditor inkEditor;

struct TattooEquipmentSettled : RE::BSTEventSink<SKSE::ModCallbackEvent> {
    RE::BSEventNotifyControl ProcessEvent(const SKSE::ModCallbackEvent* event, RE::BSTEventSource<SKSE::ModCallbackEvent>*) override {
        if(event && event->eventName=="PSQ_EquipmentSwapComplete" && event->sender &&
           event->sender==weilong::form<RE::TESQuest>(0xD62))
            ReconcileTransformTattoo();
        return RE::BSEventNotifyControl::kContinue;
    }
};
TattooEquipmentSettled tattooEquipmentSettled;

void PumpSatietyPaint(std::uint64_t generation) {
    RE::FormID questID;
    {
        std::scoped_lock lock(jobsLock);
        if(generation!=satietyPaintGeneration)return;
        satietyPumpQueued=false;
        if(inkCycle.epoch.load()&1)return;
        if(!tattooRequests.pending || PaintRunningLocked())return;
        questID=tattooRequests.take();
    }
    auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(questID);
    auto* player=RE::PlayerCharacter::GetSingleton();
    if(!quest || !external33::HasNiOverride(nullptr))return;
    if(!player || !player->Is3DLoaded()){DeferTattooPaint(questID);return;}
    Job state;
    state.actor=player;
    state.quest=quest;
    state.q=GameplayQuest(quest);
    if(!state.q){DeferTattooPaint(questID);return;}
    try{
        if(state.flag("UninstallPrepared") || state.flag("UninstallCleanupBusy"))return;
        if(entry23::playerFirst(state.q)){
            SKSE::log::info("[PSQ-CAST] phase=yield writer={}","satiety-ink");
            DeferTattooPaint(questID);return;
        }
        for(const auto* key:{"AppearanceEditBusy","IsHenshinchu","AppearanceRecoveryPending","AppearanceRecoveryInProgress"}){
            if(state.flag(key)){DeferTattooPaint(questID);return;}
        }
        const auto ratio=runtime34::EnergyRatio(state);
        if(!std::isfinite(ratio))return;
        // No VM caller waits for this receipt. All provider callbacks still
        // resume the normal paint job and share its ownership checks.
        const int ticket=StartJob(nullptr,player,quest,nullptr,state.integer("AppearanceOperationId"),state.integer("PSQLoadEpoch"),
                 false,paint,false,ratio,{},false,0,{},{},0,true,-1,0,true);
        if(ticket<0)DeferTattooPaint(questID);
    }catch(const std::exception& e){
        SKSE::log::warn("[PSQ-PERF] background tattoo skipped: {}",e.what());
    }
}
}
