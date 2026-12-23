#include "ExternalBody33.inc"
// Included inside appearance22. Provider callbacks resume on the game thread,
// where Drive rechecks the actor, owner and load epoch before any next write.
Task EquipPhase32(Job& j) {
    const auto start = Clock31::now();
    int result = 0;
    if (j.flag("TransformInventoryLedgerReady") && CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,true)) {
        Forms protect;
        co_await Protection30(j,protect);
        float elapsed = 0.f;
        if (j.diagnostics && !j.option) {
            std::scoped_lock lock(timeline49::mutex);
            if(timeline49::run.matches(j.owner,j.epoch))
                elapsed=static_cast<float>(timeline49::run.elapsed()/1000.);
        }
        // Reacquire the plan after provider calls; the family can change without a race change.
        result = EquipPublished31(nullptr,j.actor,j.quest,j.owner,j.epoch,true,j.option,j.diagnostics,elapsed,std::move(protect));
    }
    const bool legacy = result == 0;
    if (legacy) {
        // Old plans and missing ledgers use the same idempotent per-item recovery as API 31.
        co_await j.method(j.q,"EquipTransformPartsPhase",j.owner,true,j.option,j.ratio);
        result = j.current() ? 1 : -1;
    }
    if(result==1 && j.current())coronation::observeBatch(j);
    if (j.diagnostics) {
        SKSE::log::info("[PSQ-PERF] enter.equipment32 owner={} epoch={} main={} legacy={} result={} elapsedMs={:.3f}",
            j.owner,j.epoch,j.option,legacy,result,Ms31(start,Clock31::now()));
        if (!legacy && !j.option && result==1) {
            auto events = TakePrimaryEquipTimes(nullptr,j.owner,j.epoch);
            if (events.size()==2) transformCaller::Report(std::format("[PSQ-PERF] enter.equip_events; owner={}; cuirassSinceEntry={}; bootsSinceEntry={}",j.owner,events[0],events[1]),0);
        }
    }
    co_return result;
}

Task Child32(Job& j, Operation action, bool option, float ratio,int request) {
    const int ticket=StartJob(nullptr,j.actor,j.quest,nullptr,j.owner,j.epoch,true,action,option,ratio,{},false,request,j.fx,{},0,true);
    if(ticket>=2) {
        if(PendingForPump(ticket,j.owner,j.epoch))co_await Await31(j,-ticket);
        co_return Poll(nullptr,ticket,j.quest,j.owner,j.epoch);
    }
    if(ticket==-2 && action==paint){
        QueueSatietyPaint(nullptr,j.quest); // The running paint wakes its single successor on completion.
        co_return 1;
    }
    if(ticket==-2 && action==lookRecovery40 && request==4)co_return 0;
    if(ticket!=-2 && action==transformSatiety && j.current()){
        co_await j.method(j.q,"Satiety",0.f);
        co_return j.current()?1:-1;
    }
    co_return -1;
}

const char* FinishLabel32(FinishAction action) {
    using enum FinishAction;
    switch (action) {
    case chargeReady: return "enter.energy_charge";
    case buffReady: return "enter.attribute_bonus";
    case protectionReady: return "enter.attribute_prime";
    case preModelReady: return "enter.pre_model_refresh";
    case modelReady: return "enter.model_refresh";
    case finalReady: return "enter.final_effects";
    case visualComplete: return "enter.visual_complete";
    case refillReady: return "enter.attribute_refill";
    case gearReady: return "exit.equipment_restore";
    case exitReady: return "exit.final_effects";
    default: return nullptr;
    }
}

Task Progress32(Job& j,const char* stage) {
    // Sample the VM clock once per operation; stage markers use the same time origin.
    struct Anchor {int owner{},epoch{};RE::FormID quest{};Clock31::time_point at{};float seconds{};};
    static std::mutex anchorLock;
    static Anchor shared;
    Anchor clock;
    {std::scoped_lock lock(anchorLock);clock=shared;}
    Clock31::time_point loadStart;
    {std::scoped_lock lock(timeline49::mutex);loadStart=timeline49::lastReset;}
    if(clock.at<loadStart || clock.quest!=j.quest->GetFormID() || clock.owner!=j.owner || clock.epoch!=j.epoch ||
       clock.at==Clock31::time_point{}){
        auto sample=co_await j.global("Utility","GetCurrentRealTime");
        if(!sample.IsFloat())co_return -1;
        clock={j.owner,j.epoch,j.quest->GetFormID(),Clock31::now(),sample.GetFloat()};
        std::scoped_lock lock(anchorLock);shared=clock;
    }
    const float now=clock.seconds+std::chrono::duration<float>(Clock31::now()-clock.at).count();
    j.field("AppearanceOperationStage").SetString(stage);
    j.field("AppearanceLastProgress").SetFloat(now);
    auto* trace = j.fx->GetVariable("TraceStageTimings");
    if (trace && trace->IsBool() && trace->GetBool()) {
        auto* previous = j.fx->GetVariable("TransformStageClock");
        if (!previous || !previous->IsFloat()) co_return -1;
        transformCaller::Report(std::format("[PSQ-PERF] {}; seconds={}",stage,now-previous->GetFloat()),0);
        previous->SetFloat(now);
    }
    co_return 1;
}

float ElapsedEnergy32(float realSeconds,float gameDays,float previousScale,float scale,bool active) {
    if (!active || previousScale<=0.f || scale!=previousScale || realSeconds<=0.f) return 0.f;
    const float elapsed=gameDays*86400.f/scale;
    return elapsed>0.f && elapsed<=realSeconds*1.5f+1.f ? elapsed : 0.f;
}

Task ResetClock32(Job& j,float* consumed=nullptr) {
    const float atSubmission=j.field("TransformClockReal").GetFloat();
    auto now = co_await j.global("Utility","GetCurrentRealTime");
    if (!now.IsFloat()) co_return -1;
    // A maintenance update may have sampled the same clock during the VM call.
    // Compute and claim only the remaining interval on this uninterrupted game-thread pass.
    const float lastReal=j.field("TransformClockReal").GetFloat();
    if (lastReal!=atSubmission && now.GetFloat()<lastReal) co_return 1;
    auto* scale = j.prop<RE::TESGlobal>("TransformClockTimeScale");
    if (!scale) {
        auto* data = RE::TESDataHandler::GetSingleton();
        scale = data ? data->LookupForm<RE::TESGlobal>(58,"Skyrim.esm") : nullptr;
        if (scale) j.field("TransformClockTimeScale").Pack(scale);
    }
    auto* days = j.prop<RE::TESGlobal>("GameDaysPassed");
    auto* succubus = j.prop<RE::TESGlobal>("PlayerIsSuccubus");
    const bool active = j.flag("IsHenshined") && j.flag("AllowHenshinConsumeEnergy") && !j.flag("StopEnergyConsuming")
        && succubus && succubus->value==1.f && !j.flag("UninstallPrepared") && !j.flag("UninstallCleanupBusy");
    if (consumed) {
        *consumed=ElapsedEnergy32(now.GetFloat()-lastReal,(days?days->value:0.f)-j.field("TransformClockDays").GetFloat(),
            j.field("TransformClockScale").GetFloat(),scale?scale->value:0.f,
            active && j.flag("TransformClockReady") && j.flag("TransformClockActive"));
    }
    j.field("TransformClockReal").SetFloat(now.GetFloat());
    j.field("TransformClockDays").SetFloat(days ? days->value : 0.f);
    j.field("TransformClockScale").SetFloat(scale ? scale->value : 0.f);
    j.field("TransformClockActive").SetBool(active);
    j.field("TransformClockReady").SetBool(true);
    co_return 1;
}

Task Charge32(Job& j,float amount) {
    if (j.field("MaxEnergy").GetFloat()<=0.f) co_await j.method(j.q,"RefreshEnergyCapacity");
    auto* playerFlag = j.prop<RE::TESGlobal>("PlayerIsSuccubus");
    if (!playerFlag || playerFlag->value!=1.f) co_return 1;
    auto* energy = j.prop<RE::TESGlobal>("SuccubusEnergy");
    const float max = j.field("MaxEnergy").GetFloat();
    if (!energy || !std::isfinite(max) || max<=0.f || !std::isfinite(energy->value)) {
        // No debit has occurred. Preserve the legacy repair path for incomplete saves.
        co_await j.method(j.q,"ChangeSatiationEnergy",-amount,false);
        co_return 1;
    }
    const float next = std::clamp(energy->value-amount,0.f,max);
    const auto debitBegan=Clock31::now();
    // Keep Skyrim's SetValue change tracking. Never debit a second time.
    if(!j.current())co_return -1;
    co_await j.engine(energy,"GlobalVariable","SetValue",next);
    const auto debitDone=Clock31::now();
    auto* starvation = j.prop<RE::SpellItem>("SuccubusStarvation");
    if (starvation) {
        const bool desired = energy->value<=0.f && j.flag("EnableStarvation");
        if (desired && !j.actor->HasSpell(starvation)) co_await j.engine(j.actor,"Actor","AddSpell",starvation,false);
        else if (!desired && j.actor->HasSpell(starvation)) co_await j.engine(j.actor,"Actor","RemoveSpell",starvation);
    }
    const auto starvationDone=Clock31::now();
    if(!j.current())co_return -1;
    bool direct=false;
    if(j.roseArmed && j.action==stages31 && j.option){
        // Mirrors UpdatePSQWingJumpHeight(false) -> UpdateJump34 on this build.
        direct=runtime34::UpdateJump(j);
    }
    if(!direct)co_await j.method(j.q,"UpdatePSQWingJumpHeight",false);
    if(j.roseArmed)SKSE::log::info("{} energy owner={} epoch={} debitMs={:.2f} starvationMs={:.2f} jumpMs={:.2f} direct={}",
        coronation::trace,j.owner,j.epoch,Ms31(debitBegan,debitDone),Ms31(debitDone,starvationDone),
        Ms31(starvationDone,Clock31::now()),direct);
    co_return 1;
}

Task EnergyClock32(Job& j) {
    if (!j.option) co_return co_await ResetClock32(j);
    float seconds=0.f;
    if ((co_await ResetClock32(j,&seconds))!=1) co_return -1;
    const float rate=j.field("HenshinConsumeEnergy").GetFloat();
    if (seconds>0.f && rate>0.f) co_return co_await Charge32(j,seconds*rate);
    co_return 1;
}

Task Finish31(Job& j,int step,bool refreshNodes=false,bool refreshBody=false) {
    using enum FinishAction;
    auto* trace=j.fx ? j.fx->GetVariable("TraceStageTimings") : nullptr;
    const bool detailed=j.diagnostics || (trace && trace->IsBool() && trace->GetBool());
    double satietyMs=0.,eyesMs=0.;
    bool eyesApplied=false;
    const bool exitBodyPhase=step==int(exitBody);
    double clearMs=0.,queueMs=0.;
    bool cleared=false,queued=false;
    for (;;) {
        step = AdvanceTransformFinish(nullptr,j.actor,j.quest,j.owner,j.epoch,step,refreshNodes,refreshBody||j.morphTicket50>=2);
        if (step<=0) {
            if(exitBodyPhase && detailed) transformCaller::Report(std::format(
                "[PSQ-PERF] exit.cleanup41 owner={} epoch={} complete={} cleared={} gearClearMs={:.3f} queued={} modelRequestMs={:.3f}",
                j.owner,j.epoch,step==0,cleared,clearMs,queued,queueMs),0);
            co_return step==0 ? 1 : -1;
        }
        const auto action = static_cast<FinishAction>(step);
        if (auto label=FinishLabel32(action)) {
            if (action==finalReady && detailed)
                transformCaller::Report(std::format("[PSQ-PERF] enter.final36 owner={} epoch={} satietyMs={:.1f} eyesMs={:.1f} eyesApplied={}",j.owner,j.epoch,satietyMs,eyesMs,eyesApplied),0);
            if ((co_await Progress32(j,label))!=1) co_return -1;
            continue;
        }
        const auto begin = Clock31::now();
        const auto serial = j.serial;
        const char* split = nullptr;
        switch (action) {
        case resetClock: if ((co_await ResetClock32(j))!=1) co_return -1; break;
        case chargeEnergy: if ((co_await Charge32(j,20.f))!=1) co_return -1; break;
        case updateBuff: case refill: case protectHealth: {
            const bool final = action==refill;
            int result = entry23::Now(nullptr,j.actor,j.quest,j.owner,j.epoch,final);
            if (result==2) result=co_await Child32(j,entryStats,final);
            if (result!=1) co_return -1;
            if (action==updateBuff) step=int(protectHealth); // Early health floor already applied.
            break;
        }
        case fear:
            if (auto* spell=j.prop<RE::SpellItem>("SuccubusFormFearSpell"))
                co_await j.engine(spell,"Spell","Cast",j.ref(),static_cast<RE::TESObjectREFR*>(nullptr));
            break;
        case crime: case leaveFaction: {
            const bool add=action==crime;
            auto* faction=j.prop<RE::TESFaction>("SuccubusFoeFaction");
            const bool updateFoe=NeedsFoe59(j.actor,faction,add);
            if(updateFoe)co_await j.engine(j.actor,"Actor",add?"AddToFaction":"RemoveFromFaction",faction);
            if(!j.current())co_return -1;
            const bool updateSight=NeedsSight59(j.actor,add);
            if(updateSight)co_await j.global("PSQSettings59","SetSight",j.actor,add);
            if(detailed)SKSE::log::info("[PSQ-PERF] crime59 owner={} epoch={} add={} factionWrite={} sightRequest={}",
                j.owner,j.epoch,add,updateFoe,updateSight);
            break;
        }
        case setBooster: {
            auto* xp=j.prop<RE::TESGlobal>("SuccubusEXP");
            auto* perk=j.prop<RE::BGSPerk>("SuccubusSpellBoostPerk");
            if (!perk) break;
            const float rate=TransformationBoosterRate(nullptr,xp?xp->value:0.f);
            int applied=ApplyTransformBooster(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,perk,rate);
            if (applied<0) co_return -1;
            if (!applied) for (int i=0;i<7;++i) co_await j.engine(perk,"Perk","SetNthEntryValue",i,1,rate);
            break;
        }
        case enableBooster: case disableBooster:
            if (auto* global=j.prop<RE::TESGlobal>("TransformBooster")) {
                const float desired=action==enableBooster?1.f:0.f;
                if(global->value!=desired) co_await j.engine(global,"GlobalVariable","SetValue",desired);
            }
            break;
        case bodySettle: case bodySettleExit: {
            split = action==bodySettle ? "entry.bodySettle" : "exit.bodySettle";
            if(j.morphTicket50>=2){
                const auto ticket=std::exchange(j.morphTicket50,0);
                if(PendingForPump(ticket,j.owner,j.epoch))co_await Await31(j,-ticket);
                if(!j.current())co_return -1;
                const int status=Poll(nullptr,ticket,j.quest,j.owner,j.epoch);
                if(status!=1)SKSE::log::warn("[PSQ-MORPH] {} dispatch owner={} epoch={} status={}",split,j.owner,j.epoch,status);
            }
            int id=j.integer("BCNGBodyRequest");
            if (id>0 && j.integer("BCNGBodyRequestOwner")==j.owner && j.integer("BCNGBodyRequestLoad")==j.epoch)
            {
                const int result=co_await JoinExternal33(j,id);
                if(result!=1) SKSE::log::warn("[PSQ] {} request={} owner={} epoch={} result={} continuing without body confirmation",split,id,j.owner,j.epoch,result);
            }
            break;
        }
        case nodesExit: case FinishAction::nodes:
            if(action==nodesExit && detailed)exit41::nodeTiming.arm(j.owner,j.epoch);
            co_await j.engine(j.actor,"Actor","QueueNiNodeUpdate");
            if(action==nodesExit){queued=true;queueMs=Ms31(begin,Clock31::now());}
            break;
        case finalSatiety: case exitSatiety:
            if ((co_await Child32(j,transformSatiety,false))!=1) co_return -1;
            if (detailed && action==finalSatiety) satietyMs=Ms31(begin,Clock31::now());
            break;
        case finalEyes: {
            split="entry.finalEyes";
            bool migrated=j.integer("HeartEyeCatalogVersion")>=1 && j.prop<RE::TESRace>("PlayerAppearanceRace")==j.race;
            if (migrated && j.integer("SuccubusEyeMaterialSelection")==0) j.field("HenshinEyes").SetBool(false);
            eyesApplied=!migrated || (j.flag("IsHenshined") && j.flag("HenshinEyes"));
            if (eyesApplied) {
                if(j.prop<RE::TESRace>("PlayerAppearanceRace")!=j.race)
                    co_await j.method(j.q,"ApplySelectedSuccubusEyes",j.owner,true);
                else co_await Child32(j,lookRecovery40,false,0.f,4);
            }
            if (detailed) eyesMs=Ms31(begin,Clock31::now());
            break;
        }
        case completeVisual:
            if(j.rosePlayed){
                if((co_await coronation::gate(j,psq::coronation::finish))!=1)co_return -1;
                break;
            }
            [[fallthrough]];
        case exitVisual:
            if(j.roseReturn&&j.rosePlayed){
                if((co_await coronation::gate(j,psq::coronation::returnEnd))!=1)co_return -1;
            }else co_await Child32(j,finishVisual,action==completeVisual);
            break;
        case restoreGear: {
            if (j.prop<RE::TESRace>("PlayerAppearanceRace")!=j.race) co_await j.method(j.q,"SyncPlayerAppearanceRace");
            int restored=-1;
            if(j.roseGearJob>=2){
                const int ticket=std::exchange(j.roseGearJob,0);
                if(PendingForPump(ticket,j.owner,j.epoch))co_await Await31(j,-ticket);
                restored=Poll(nullptr,ticket,j.quest,j.owner,j.epoch);
            }else restored=co_await Child32(j,exitRestore,false);
            if (j.diagnostics) transformCaller::Report(std::format("[PSQ-PERF] exit.return_total owner={}; outcome={}; seconds={:.4f}",
                j.owner,restored,Ms31(begin,Clock31::now())/1000.),0);
            if (restored!=1 && restored!=3) co_return -1;
            break;
        }
        case clearGear:
            cleared=ClearReturnedFields(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,true);
            clearMs=Ms31(begin,Clock31::now());
            if (!cleared) {
                if(detailed) transformCaller::Report(std::format("[PSQ-PERF] exit.cleanup41 owner={} epoch={} complete=false cleared=false gearClearMs={:.3f} queued=false modelRequestMs=0",j.owner,j.epoch,clearMs),0);
                co_return -1;
            }
            break;
        default: co_return -1;
        }
        if (split && j.diagnostics) {
            const auto end=Clock31::now();
            bool waited=j.serial!=serial;
            SKSE::log::info("[PSQ-PERF] appearance.split32 owner={} epoch={} stage={} dispatched={} receiptMs={:.3f} resumeMs={:.3f} elapsedMs={:.3f}",
                j.owner,j.epoch,split,waited,waited?Ms31(begin,j.arrival31):0.,waited?Ms31(j.arrival31,end):0.,Ms31(begin,end));
        }
    }
}
