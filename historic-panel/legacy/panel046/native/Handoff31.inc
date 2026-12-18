namespace appearance22 {
using Clock31 = std::chrono::steady_clock;
double Ms31(Clock31::time_point a, Clock31::time_point b) {
    return std::chrono::duration<double,std::milli>(b-a).count();
}

// Main-thread only. Legacy plans are read from StorageUtil when this cache is absent.
struct Published31 {
    RE::TESQuest* quest{};
    RE::TESRace* race{};
    int owner{}, epoch{}, family{};
    bool hide{};
    Forms parts, strip;
};
std::mutex planLock31;
std::shared_ptr<const Published31> plan31;
std::uint64_t revision31{};
std::uint64_t ClearPlan31() {
    std::scoped_lock lock(planLock31);
    plan31.reset();
    return ++revision31;
}
void InvalidatePlan31(RE::StaticFunctionTag*) { ClearPlan31(); }
bool PlanCurrent31(Job& j) {
    return outfitPolicy29::IsOutfitPlanCurrent29(nullptr,j.actor,j.quest,
        j.prop<RE::TESRace>("PlayerAppearanceRace"),j.race,j.owner,j.epoch,j.busy,j.family);
}
std::shared_ptr<const Published31> CurrentPlan31(RE::Actor* actor,RE::TESQuest* quest,int owner,int epoch,bool busy) {
    std::shared_ptr<const Published31> snapshot;
    {
        std::scoped_lock lock(planLock31);
        snapshot=plan31;
    }
    if (!snapshot || snapshot->quest!=quest || snapshot->owner!=owner || snapshot->epoch!=epoch) return {};
    auto q=GameplayQuest(quest);
    auto* expected=q?q->GetVariable("PlayerAppearanceRace"):nullptr;
    if (!expected || !outfitPolicy29::IsOutfitPlanCurrent29(nullptr,actor,quest,expected->Unpack<RE::TESRace*>(),
        snapshot->race,owner,epoch,busy,snapshot->family)) return {};
    return snapshot;
}
int ReadPlanState31(RE::StaticFunctionTag*,RE::Actor* actor,RE::TESQuest* quest,int owner,int epoch,bool busy) {
    auto snapshot=CurrentPlan31(actor,quest,owner,epoch,busy);
    return snapshot ? int(snapshot->hide) : -1;
}
Forms ReadPlan31(RE::StaticFunctionTag*, RE::Actor* actor,RE::TESQuest* quest,int owner,int epoch,bool busy,bool strip) {
    auto snapshot=CurrentPlan31(actor,quest,owner,epoch,busy);
    return snapshot ? (strip ? snapshot->strip : snapshot->parts) : Forms{};
}
Task Publish31(Job& j) {
    const auto started=Clock31::now();
    const auto split=std::find(j.packet.begin(),j.packet.end(),nullptr);
    if (split==j.packet.end() || split-j.packet.begin()>7 ||
        std::find(split+1,j.packet.end(),nullptr)!=j.packet.end() || !PlanCurrent31(j)) co_return -1;
    Published31 next{j.quest,j.race,j.owner,j.epoch,j.family,j.option,
        Forms(j.packet.begin(),split),Forms(split+1,j.packet.end())};
    auto* holder=static_cast<RE::TESForm*>(j.quest);
    const auto revision=ClearPlan31();
    auto current=[&]{
        std::scoped_lock lock(planLock31);
        return revision31==revision;
    };
    co_await j.global("StorageUtil","UnsetIntValue",holder,String("PSQ_EquipPlanOwner"));
    for (bool strip : {false,true}) {
        if (!current()) co_return -1;
        const auto& forms=strip ? next.strip : next.parts;
        String key(strip ? "PSQ_EquipPlanStrip" : "PSQ_EquipPlanParts");
        if (forms.empty()) co_await j.global("StorageUtil","FormListClear",holder,key);
        else if (!(co_await j.global("StorageUtil","FormListCopy",holder,key,forms)).GetBool()) co_return -1;
    }
    if (!current()) co_return -1;
    co_await j.global("StorageUtil","SetIntValue",holder,String("PSQ_EquipPlanHide"),int(next.hide));
    if (!current()) co_return -1;
    co_await j.global("StorageUtil","SetIntValue",holder,String("PSQ_EquipPlanLoad"),j.epoch);
    if (!current()) co_return -1;
    co_await j.global("StorageUtil","SetFormValue",holder,String("PSQ_EquipPlanRace"),static_cast<RE::TESForm*>(j.race));
    if (!current()) co_return -1;
    co_await j.global("StorageUtil","SetIntValue",holder,String("PSQ_EquipPlanUBE"),j.family);
    if (!current() || !PlanCurrent31(j)) co_return -1;
    co_await j.global("StorageUtil","SetIntValue",holder,String("PSQ_EquipPlanOwner"),j.owner);
    if (!current() || !PlanCurrent31(j)) co_return -1;
    // Keep the on-disk ABI in its original order. Native consumers get chest before boots.
    const auto* chest=j.prop<RE::TESObjectARMO>("PSQSuccubusCuirass");
    const auto* boots=j.prop<RE::TESObjectARMO>("PSQSuccubusBoots");
    if (next.parts.size()>=2 && next.parts[0]==boots && next.parts[1]==chest) std::swap(next.parts[0],next.parts[1]);

    if (j.diagnostics) SKSE::log::info("[PSQ-PERF] outfit.publish31 owner={} epoch={} family={} parts={} strip={} elapsedMs={:.3f}",
        j.owner,j.epoch,j.family,next.parts.size(),next.strip.size(),Ms31(started,Clock31::now()));
    {
        std::scoped_lock lock(planLock31);
        if (revision!=revision31) co_return -1;
        plan31=std::make_shared<Published31>(std::move(next));
    }
    co_return 1;
}
Task BuildSnapshotPlan31(Job& j,const Forms& originals,const Forms& protect) {
    const int mode=(co_await j.global("StorageUtil","GetIntValue",j.form(),String("PSQ_RaceAppearanceMode"),0)).GetSInt();
    auto policy=outfitPolicy29::ReadOutfitPolicy29(nullptr,j.actor,j.quest,j.prop<RE::TESRace>("PlayerAppearanceRace"),
        j.race,j.owner,j.epoch,j.busy,mode);
    if (policy.size()==3) {
        j.family=policy[0];
        j.option=(co_await j.global("StorageUtil","GetIntValue",static_cast<RE::TESForm*>(j.quest),String("PSQ_HideOriginalAccessories"),1)).GetSInt()==1;
        j.packet=outfitPlanner28::PrepareOutfitPlan28(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,j.busy,
            originals,protect,policy[1]!=0,!j.flag("HenshinHair") || policy[2]!=0,j.option,j.family);
        if (!j.packet.empty()) co_return co_await Publish31(j);
    }
    if (!j.current()) co_return -1;
    auto legacy=co_await j.method(j.q,"BuildEquipmentSwapPlan28",originals,protect,j.owner,j.busy);
    co_return legacy.IsBool() && legacy.GetBool() ? 1 : -1;
}
int EquipPublished31(RE::StaticFunctionTag* tag,RE::Actor* actor,RE::TESQuest* quest,int owner,int epoch,bool busy,
        bool main,bool diagnostics,float elapsed,Forms protect) {
    auto snapshot=CurrentPlan31(actor,quest,owner,epoch,busy);
    if (!snapshot) return 0;
    return execution21::EquipBatch(tag,actor,quest,snapshot->race,owner,epoch,busy,main,diagnostics,elapsed,
        snapshot->parts,std::move(protect),snapshot->race,snapshot->family);
}
int PublishPlan31(RE::StaticFunctionTag* tag,RE::Actor* a,RE::TESQuest* q,RE::TESRace* race,int owner,int epoch,bool busy,int family,bool hide,Forms packet) {
    if (!a || a->GetRace()!=race) return -1;
    return StartJob(tag,a,q,nullptr,owner,epoch,busy,publish31,hide,0,{},false,0,{},std::move(packet),family);
}

// Subscribe after issuing: an already-complete receipt schedules exactly one continuation.
Job::Request Await31(Job& j,int ticket) {
    return {j,[ticket,owner=j.owner,epoch=j.epoch](Callback& cb){
        if (ticket>0) {
            std::scoped_lock lock(execution21::receiptMutex);
            auto it=execution21::receipts.find(ticket);
            if (it==execution21::receipts.end() || it->second.owner!=owner || it->second.epoch!=epoch) return false;
            if (!it->second.done) {
                if (it->second.observer) return false;
                it->second.observer=cb;
                return true;
            }
        } else {
            auto child=Find(-ticket);
            if (!child || child->owner!=owner || child->epoch!=epoch) return false;
            if (child->status==2) { child->observers.push_back(cb); return true; }
        }
        (*cb)(Value{});
        return true;
    }};
}
const char* LookName31(int step) {
    if(step==execution21::earlyHair58)return "entry.earlyHair58";
    switch(static_cast<LookAction>(step)){
    case LookAction::eyes: return "entry.eyes";
    case LookAction::enterBody: return "entry.body";
    case LookAction::enterSkin: return "entry.skin";
    case LookAction::tattoo: return "entry.tattoo";
    case LookAction::hair: return "entry.hair";
    case LookAction::enterHairColor: return "entry.hairColor";
    case LookAction::restoreEyes: return "exit.eyes";
    case LookAction::restoreBody: return "exit.body";
    case LookAction::restoreSkin: return "exit.skin";
    case LookAction::restoreHairColor: return "exit.hairColor";
    case LookAction::magicCost: return "entry.spellCost";
    case LookAction::entryVisual: return "entry.animationAndEffects";
    case LookAction::visualReady: return "entry.visualReady";
    case LookAction::stripAccessories: return "entry.removeAccessories";
    case LookAction::stripReady: return "entry.accessoriesReady";
    case LookAction::scaleSuccubus: return "entry.bodyScale";
    case LookAction::bodyReady: return "entry.bodyReady";
    case LookAction::hairReady: return "entry.appearanceReady";
    case LookAction::settleEnergy: return "exit.energy";
    case LookAction::exitEffects: return "exit.effects";
    case LookAction::exitIdle: return "exit.animation";
    case LookAction::exitVisualReady: return "exit.visualReady";
    case LookAction::removeBuff: return "exit.attributes";
    case LookAction::scaleHuman: return "exit.bodyScale";
    case LookAction::release52: return "exit.restoreAccessory";
    case LookAction::exitLookReady: return "exit.appearanceReady";
    case LookAction::exitHairReady: return "exit.hairReady";
    case LookAction::restoreHair: return "exit.hair";
    default: return nullptr;
    }
}
Task Pump31(Job& j,int group,int start,float stageClock=0) {
    std::vector<int> cursor;
    execution21::ExitLookTiming36 timing;
    RE::FormID earlyApplied=0;
    bool compatibility=false;
    int lastStep=-1,lastPart=-1,lastTicket=0,attempts=0;
    double waited=0;
    auto* trace=j.fx ? j.fx->GetVariable("TraceStageTimings") : nullptr;
    const bool measure=!group && (start==40 || start==60) &&
        (j.diagnostics || (trace && trace->IsBool() && trace->GetBool()));
    for (;;) {
        const auto begin=Clock31::now();
        cursor=execution21::ExecuteHeld31(j.fx,nullptr,nullptr,j.actor,j.quest,j.owner,j.epoch,group,start,stageClock,std::move(cursor),measure ? &timing : nullptr,&earlyApplied,compatibility);
        const auto submitted=Clock31::now();
        if (cursor.size()==1) {
            if(compatibility) SKSE::log::info("[PSQ-RECOVERY] outfit appearance recovery finished owner={} epoch={} result={}",j.owner,j.epoch,cursor.front());
            if (measure) {
                timing.next(-1);
                timing.part(-1,-1);
                const auto& r=timing.recoveryMs;
                transformCaller::Report(std::format("[PSQ-PERF] exit.recovery40 owner={} epoch={} group={} legacyBodyMs={:.1f} outfitSourcesMs={:.1f} bodyRequestMs={:.1f} hairLookupMs={:.1f} hairSwapMs={:.1f} hairReceiptMs={:.1f} eyesMs={:.1f}",j.owner,j.epoch,start,r[0],r[1],r[2],r[3],r[4],r[5],r[6]),0);
                if(timing.visited & 128)
                    transformCaller::Report(std::format("[PSQ-PERF] exit.slot52Detail42 owner={} route={} decisionAndSyncMs={:.1f} cleanupMs={:.1f} originalMs={:.1f}",j.owner,timing.slotRoute,r[7],r[8],r[9]),0);
                const auto& ms=timing.elapsed;
                if (start==40)
                    transformCaller::Report(std::format("[PSQ-PERF] exit.look36 owner={} epoch={} result={} visited={} buffMs={:.1f} scaleMs={:.1f} eyesMs={:.1f} bodyPresetMs={:.1f} skinMs={:.1f} hairColorMs={:.1f} slot52Ms={:.1f}",j.owner,j.epoch,cursor.front(),timing.visited,ms[0],ms[2],ms[3],ms[4],ms[5],ms[6],ms[7]),0);
                else
                    transformCaller::Report(std::format("[PSQ-PERF] exit.hair36 owner={} epoch={} result={} ran={} hairStyleMs={:.1f}",j.owner,j.epoch,cursor.front(),(timing.visited & 256)!=0,ms[8]),0);
            }
            co_return cursor.front();
        }
        if (cursor.size()!=7 || cursor[4]==-1 || cursor[4]==INT_MIN) co_return -1;
        if(group) {
            if(cursor[4]) co_await Await31(j,cursor[4]);
            else co_await j.global("Utility","WaitMenuMode",0.03f);
        } else {
            const int step=cursor[0],part=cursor[1],ticket=cursor[4];
            if(step!=lastStep || part!=lastPart || ticket!=lastTicket) {
                waited=0;attempts=0;lastStep=step;lastPart=part;lastTicket=ticket;
            }
            if(!ticket)++attempts;
            auto previous=Clock31::now();
            double slice=0;
            // Use game-thread ticks: a lost VM reply must not stop the watchdog itself.
            for(;;) {
                if(ticket && !execution21::TransformPumpWait26(nullptr,ticket,0,j.owner,j.epoch))break;
                if(!ticket && slice>=30)break;
                if(waited>=15000 || attempts>=90)break;
                co_await j.nextUpdate();
                const auto now=Clock31::now();
                if(auto* ui=RE::UI::GetSingleton();ui && !ui->GameIsPaused()) {
                    const auto elapsed=Ms31(previous,now);waited+=elapsed;slice+=elapsed;
                }
                previous=now;
            }
            if((waited>=15000 || attempts>=90) &&
               (!ticket || execution21::TransformPumpWait26(nullptr,ticket,0,j.owner,j.epoch))) {
                if(!j.current())co_return -1;
                auto label=LookName31(step);
                SKSE::log::warn("[PSQ-RECOVERY] outfit appearance owner={} epoch={} step={}({}) part={} reason={} retries={} elapsedMs={:.0f} ticket={} route={}",
                    j.owner,j.epoch,step,label?label:"appearance",ticket?part-1:part,ticket?"missing response":"busy",attempts,waited,ticket,compatibility?"interrupted recovery":"standard");
                bool repeatRead=false;
                if(ticket>0) {
                    std::scoped_lock lock(execution21::receiptMutex);
                    auto it=execution21::receipts.find(ticket);
                    if(it!=execution21::receipts.end() && it->second.owner==j.owner && it->second.epoch==j.epoch){
                        if(it->second.done)continue;
                        repeatRead=it->second.readOnly;
                        execution21::receipts.erase(it);
                    }
                } else if(ticket<0) {
                    auto child=Find(-ticket);
                    if(child && child->quest==j.quest && child->owner==j.owner && child->epoch==j.epoch){
                        if(child->status!=2)continue;
                        child->status=-1;child->wakeObserver();Poll(nullptr,-ticket,j.quest,j.owner,j.epoch);
                    }
                }
                if(compatibility)co_return -1;
                compatibility=true;
                // Busy means nothing was submitted: retry precisely this substep.
                // For an issued call never replay an idle, sound, energy settlement or
                // unknown write. Reconcile appearance through the matching old method.
                if(ticket>0){
                    cursor[4]=0;
                    if(repeatRead && cursor[1]>0)--cursor[1];
                    else cursor[2]=0; // No confirmation of a write. Never send it twice.
                }else if(ticket<0){
                    cursor[4]=0;
                    const char* fn=nullptr;
                    switch(step){
                    case 6:fn="SetScaleSuccubus";break;
                    case 8:fn="ApplySelectedSuccubusEyes";break;
                    case 13:case execution21::earlyHair58:fn="ApplySelectedTransformHair";break;
                    case 43:fn="SetScaleHuman";break;
                    case 44:fn="RestoreOriginalPlayerEyes";break;
                    case 46:fn="RestoreTransformSkinColor";break;
                    case 47:fn="RestoreOriginalPlayerHairColor";break;
                    case 61:fn="RestoreTransformHair";break;
                    }
                    execution21::Calls old{VM::GetSingleton(),j.owner,j.epoch};
                    if((step==6 || step==43) && external33::HasNiOverride(nullptr))
                        co_await TransformBreastScale(j,step==6);
                    if(fn)cursor[4]=old.method(j.q,fn,j.owner,true);
                    else if(step==11 || step==14)cursor[4]=old.method(j.q,step==11?"ApplyTransformSkinColor":"ApplyTransformHairColor",part<=3,j.owner,true);
                    else if(step==4)cursor[4]=old.method(j.q,"StripTransformAccessories",j.owner,true);
                    else if(step==12){
                        auto* energy=j.prop<RE::TESGlobal>("SuccubusEnergy");auto& cap=j.field("MaxEnergy");
                        const float ratio=energy && cap.IsFloat() && cap.GetFloat()>0 ? std::clamp(energy->value/cap.GetFloat(),0.f,1.f) : 0.f;
                        cursor[4]=old.method(j.q,"ChangeBodyPaint",ratio,true);
                    }
                    else if(step==48)cursor[4]=old.method(j.q,"ReleaseTransformSlot52",true,j.owner,true);
                    else if((step==9 || step==45) && part<7)cursor[4]=old.method(j.q,step==9?"ApplyTransformBodyMorphs":"RestoreTransformBodyMorphs",false,j.owner,true);
                    if(cursor[4]<0)co_return -1;
                    if(cursor[4] || step==9 || step==45)cursor[1]=-1;
                }
                waited=0;attempts=0;
            }
        }
        if (!group && j.diagnostics) {
            if (auto* name=LookName31(cursor[0]))
                SKSE::log::info("[PSQ-PERF] appearance.split31 owner={} epoch={} stage={} part={} submitMs={:.3f} receiptMs={:.3f} resumeMs={:.3f}",
                    j.owner,j.epoch,name,cursor[1]-1,Ms31(begin,submitted),Ms31(submitted,j.arrival31),Ms31(j.arrival31,Clock31::now()));
        }
    }
}
#include "Finish32.inc"
#include "Strip32.inc"
#include "Entry32.inc"
Task Stages31(Job& j) {
    std::vector<int> cursor;
    int result=0;
    const bool entering=j.option;
    for (;;) {
        cursor=TransformStage(nullptr,j.actor,j.quest,j.owner,j.epoch,entering,std::move(cursor),result);
        if (cursor.size()!=4) co_return -1;
        const int phase=cursor[1];
        if (phase==flow20::reject) co_return -2;
        if (phase<0) co_return -1;
        if (phase==0 || phase==flow20::refused) {
            if(!entering && phase==0)exit41::Exit();
            co_return 1;
        }
        if (entering) {
            switch(phase) {
            case 1:
                if(!j.race)co_return -1;
                exit41::nodeTiming.reset();
                exit41::Enter(j.quest->GetFormID(),j.race->GetFormID(),j.epoch,j.owner);
                result=co_await Pump31(j,1,0); break;
            case 2: result=co_await Finish31(j,0); break;
            case 3: {
                auto* clock=j.fx->GetVariable("TransformStageClock");
                result=co_await Pump31(j,3,0,clock && clock->IsFloat()?clock->GetFloat():0.f);
                break;
            }
            case 4: result=co_await Pump31(j,0,0); break;
            case 5: result=co_await Pump31(j,5,0); break;
            case 6: result=co_await Finish31(j,20,cursor[2]!=0); break;
            default: co_return -1;
            }
        } else {
            switch(phase) {
            case 1: result=(co_await Pump31(j,0,30))>=0; break;
            case 2: result=co_await Pump31(j,0,40); break;
            case 3: result=co_await Finish31(j,50); break;
            case 4: result=co_await Finish31(j,60,cursor[2]!=0,cursor[3]!=0); break;
            case 5: result=(co_await Pump31(j,0,60))>=0; break;
            case 6: result=co_await Finish31(j,70); break;
            default: co_return -1;
            }
        }
        if (j.diagnostics) SKSE::log::info("[PSQ-PERF] transform.stage31 owner={} epoch={} entering={} phase={} result={}",j.owner,j.epoch,entering,phase,result);
    }
}
int StartStages31(RE::StaticFunctionTag* tag,RE::Actor* a,RE::TESQuest* q,RE::ActiveEffect* fx,int owner,int epoch,bool entering) {
    return StartJob(tag,a,q,fx,owner,epoch,true,stages31,entering,0);
}

Task CommitRetry31(Job& j,const Forms& originals,const Forms& protect,const Forms& saved,const std::vector<String>& keys) {
    int result=CommitOriginalLedger(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,true,originals,int(originals.size()),protect,saved,keys);
    if (result!=0) co_return result;
    auto fallback=co_await j.method(j.q,"CommitPendingOriginalEquipment",originals,int(originals.size()),protect,j.owner,true);
    co_return fallback.IsBool() && fallback.GetBool() ? 1 : -1;
}
Task Retry31(Job& j) {
    auto* list=j.prop<RE::BGSListForm>("OrgArmorList");
    Forms protect;
    co_await Protection30(j,protect);
    auto saved=j.field("OriginalCopyForms").Unpack<Forms>();
    auto keys=j.field("OriginalCopyKeys").Unpack<std::vector<String>>();
    auto originals=list ? ListContents(list) : Forms{};
    if ((co_await CommitRetry31(j,originals,protect,saved,keys))<1) co_return -1;
    if (list && !originals.empty()) co_await j.engine(list,"FormList","Revert");
    auto plan=j.field("TransformEquipmentRecoveryItems").Unpack<Forms>();
    std::vector<int> cursor;
    for (;;) {
        cursor=execution21::ExecuteRestore(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,true,plan,0,int(plan.size()),protect,saved,keys,std::move(cursor),true);
        if (cursor.size()==1) break;
        if (cursor.size()!=5 || cursor.back()<=0) co_return -1;
        co_await Await31(j,cursor.back());
    }
    if (cursor.front()<0) co_return -1;
    if (cursor.front()!=0) co_await j.global("Utility","WaitMenuMode",0.1f);
    if ((co_await j.global("Utility","IsInMenuMode")).GetBool()) co_return 4;
    if ((co_await CommitRetry31(j,Forms{},protect,saved,keys))<1) co_return -1;
    const bool pending=!j.field("TransformEquipmentRecoveryItems").Unpack<Forms>().empty() || (list && !ListContents(list).empty());
    if (j.diagnostics) SKSE::log::info("[PSQ-PERF] exit.retry31 owner={} epoch={} pending={} elapsedMs={:.2f}",j.owner,j.epoch,pending,Ms31(j.created,Clock31::now()));
    co_return pending ? 3 : 1;
}
Task MenuRetry31(Job& j) {
    const int request=j.observedRequest;
    for (;;) {
        bool menu=(co_await j.global("Utility","IsInMenuMode")).GetBool();
        int result=GearRetryRequest(nullptr,j.quest,j.actor,1,request,j.owner,j.epoch,menu,float(Ms31(j.created,Clock31::now())/1000.0),30.f);
        if (result!=2) co_return result==1 ? 1 : -1;
        co_await j.global("Utility","WaitMenuMode",0.25f);
    }
}
int StartMenuRetry31(RE::StaticFunctionTag* tag,RE::Actor* a,RE::TESQuest* q,int owner,int epoch,int request) {
    return StartJob(tag,a,q,nullptr,owner,epoch,false,menuRetry31,false,0,{},false,request);
}
}
