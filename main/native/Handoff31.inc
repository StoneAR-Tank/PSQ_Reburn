namespace appearance22 {
// Exact inverse of the first-grant fast path. Never touch another mod's wing.
static bool releaseOwnedWing050(Job& j){
    if(!j.current() || j.flag("IsHenshined") || j.actor!=RE::PlayerCharacter::GetSingleton() ||
       j.prop<RE::Actor>("PlayerRef")!=j.actor)return false;
    auto* receipt=j.q->GetVariable("AWUOwnedWing");
    auto* gen=j.q->GetVariable("AWUControlGeneration");
    auto* checks=j.q->GetVariable("AWUControlChecks");
    auto* data=RE::TESDataHandler::GetSingleton();
    auto id=j.integer("AWUWingID");
    if(!receipt || !receipt->IsObject() || !gen || !gen->IsInt() || !checks || !checks->IsInt() || !data || id<=0)return false;
    auto* spell=receipt->Unpack<RE::SpellItem*>();
    if(!spell || spell!=data->LookupForm<RE::SpellItem>(id,"Animated Wings Ultimate.esp"))return false;
    gen->SetSInt(static_cast<int>(static_cast<unsigned>(gen->GetSInt())+1u));
    checks->SetSInt(0);
    if(j.actor->HasSpell(spell) && !j.actor->RemoveSpell(spell) && j.actor->HasSpell(spell))return false;
    if(j.current() && receipt->IsObject() && receipt->Unpack<RE::SpellItem*>()==spell)
        receipt->Pack(static_cast<RE::SpellItem*>(nullptr));
    return true;
}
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
    int roseMode{-1},roseRevision{-1};
    StripInputs52 inputs;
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
// Only independent reads share this barrier. Prefer PO3's enumeration order
// where available, but never let a missing optional provider suppress the
// native inventory fallback. StorageUtil's three inputs have typed defaults.
Task ReadSnapshotInputs50(Job& j,SnapshotInputs50& out) {
    if(!j.current())co_return -1;
    auto* current52=j.actor->GetWornArmor(RE::BIPED_MODEL::BipedObjectSlot::kModPelvisSecondary);
    const auto menu=storage21::menuRevision.load();
    const auto worn52=current52?current52->GetFormID():0u;
    TideBatch read;
    read.add(j.global("StorageUtil","GetIntValue",j.form(),String("PSQ_RaceAppearanceMode"),0));
    read.add(j.global("StorageUtil","GetIntValue",static_cast<RE::TESForm*>(j.quest),String("PSQ_HideOriginalAccessories"),1));
    out.save52=j.flag("HenshinPenis");
    read.add(j.global("StorageUtil","GetIntValue",j.form(),String("PSQ_HasPenis"),0));
    read.add(j.global("StorageUtil","GetFormValue",j.form(),String("PSQ_TRXFutaItem"),static_cast<RE::TESForm*>(nullptr)));
    const bool po3=external33::PluginVersion(nullptr,"powerofthree's Papyrus Extender")>=0 ||
        external33::PluginVersion(nullptr,"po3_PapyrusExtender")>=0;
    const unsigned wornIndex=po3?read.add(j.global("po3_sksefunctions","AddAllEquippedItemsToArray",j.actor)):0;
    auto requests=read.issue(j);
    requests.provider=String("snapshot.inputs");
    co_await requests;
    if(!j.current() || !read[0].IsInt() || !read[1].IsInt() || (!out.save52 && !read[2].IsInt()))co_return -1;
    out.mode=read[0].GetSInt();
    out.hide=read[1].GetSInt()==1;
    // Remember this transaction's exact StorageUtil answer, even when
    // HasPenis was false. managed52 is a different ownership decision.
    if(menu&&read.ok()&&read[2].IsInt()&&(read[3].IsNoneObject()||read[3].IsObject())){
        auto* stored=read[3].IsObject()&&read[3].GetObject()?read[3].Unpack<RE::TESForm*>():nullptr;
        if(stored||read[3].IsNoneObject()||!read[3].GetObject())
            out.strip={menu,stored?stored->GetFormID():0u,worn52,out.save52};
    }
    if(!out.save52)out.save52=read[2].GetSInt()==1;
    if(read[2].IsInt()&&read[2].GetSInt()==1&&read[3].IsObject()&&read[3].GetObject())
        out.managed52=read[3].Unpack<RE::TESObjectARMO*>();
    if(po3 && read[wornIndex].IsArray() && read[wornIndex].GetArray() && read[wornIndex].GetArray()->type_info().IsObject())
        out.worn=read[wornIndex].Unpack<Forms>();
    co_return 1;
}
// Resolve only ambiguous slots. When both native enumeration and PO3 were
// unavailable, obtain the full 32-bit mask in two batches, with bit 31 intact.
Task ReadExactSlots50(Job& j,Forms& slots,Forms& worn,bool full) {
    constexpr std::array<unsigned,7> primary{7,2,3,14,15,10,22};
    if(slots.size()<primary.size() || !j.current())co_return -1;
    if(full)worn.assign(32,nullptr);
    const unsigned count=full?32u:static_cast<unsigned>(primary.size());
    for(unsigned start=0;start<count;start+=TideBatch::capacity){
        TideBatch read;
        std::array<unsigned,TideBatch::capacity> targets{};
        for(unsigned i=start;i<count && i<start+TideBatch::capacity;++i){
            if(!full && slots[i]!=j.actor)continue;
            const auto mask=static_cast<int>(1u<<(full?i:primary[i]));
            targets[read.add(j.engine(j.actor,"Actor","GetWornForm",mask))]=i;
        }
        if(read.empty())continue;
        const auto total=read.calls.size();
        auto request=read.issue(j);
        request.provider=String("snapshot.exactSlots");
        co_await request;
        if(!read.ok() || !j.current())co_return -1;
        for(unsigned n=0;n<total;++n){
            const auto& val=read[n];
            if(!val.IsObject() && !val.IsNoneObject())co_return -1;
            (full?worn:slots)[targets[n]]=val.IsObject()?val.Unpack<RE::TESForm*>():nullptr;
        }
    }
    if(full)for(unsigned i=0;i<primary.size();++i)slots[i]=worn[primary[i]];
    co_return 1;
}
Task PublishSnapshot31(Job& j,StripInputs52 inputs) {
    const auto started=Clock31::now();
    const auto split=std::find(j.packet.begin(),j.packet.end(),nullptr);
    if (split==j.packet.end() || split-j.packet.begin()>(dsr52::active(j.actor)?8:7) ||
        std::find(split+1,j.packet.end(),nullptr)!=j.packet.end() || !PlanCurrent31(j)) co_return -1;
    Published31 next{j.quest,j.race,j.owner,j.epoch,j.family,j.option,
        Forms(j.packet.begin(),split),Forms(split+1,j.packet.end())};
    // Apply the same reservation before publishing either ledger. Keep the
    // fixed-size SMP/UBE protection cache and the UI selection untouched.
    if(coronation::installed)reserved52::filter(j.actor,next.parts,next.strip);
    auto* holder=static_cast<RE::TESForm*>(j.quest);
    next.roseMode=j.roseMode;next.roseRevision=j.roseRevision;
    next.inputs=inputs;
    const auto revision=ClearPlan31();
    auto current=[&]{
        std::scoped_lock lock(planLock31);
        return revision31==revision;
    };
    // Three ordered barriers: invalidate the old owner, write independent
    // fields together, and publish the owner only after every receipt. The
    // Papyrus read order and the persisted keys are unchanged.
    const auto reset=co_await j.global("StorageUtil","UnsetIntValue",holder,String("PSQ_EquipPlanOwner"));
    if (!reset.IsBool() || !current() || !PlanCurrent31(j))co_return -1;
    TideBatch writes;
    for (bool strip : {false,true}) {
        const auto& forms=strip ? next.strip : next.parts;
        String key(strip ? "PSQ_EquipPlanStrip" : "PSQ_EquipPlanParts");
        if (forms.empty())writes.add(j.global("StorageUtil","FormListClear",holder,key));
        else writes.add(j.global("StorageUtil","FormListCopy",holder,key,forms));
    }
    writes.add(j.global("StorageUtil","SetIntValue",holder,String("PSQ_EquipPlanHide"),int(next.hide)));
    writes.add(j.global("StorageUtil","SetIntValue",holder,String("PSQ_EquipPlanLoad"),j.epoch));
    writes.add(j.global("StorageUtil","SetFormValue",holder,String("PSQ_EquipPlanRace"),static_cast<RE::TESForm*>(j.race)));
    writes.add(j.global("StorageUtil","SetIntValue",holder,String("PSQ_EquipPlanUBE"),j.family));
    auto publishing=writes.issue(j);
    publishing.provider=String("snapshot.publish");
    co_await publishing;
    auto received=[&](unsigned i,int expected){return writes[i].IsInt() && writes[i].GetSInt()==expected;};
    if (!current() || !PlanCurrent31(j) || !writes.ok() ||
        (next.parts.empty() ? !writes[0].IsInt() : (!writes[0].IsBool() || !writes[0].GetBool())) ||
        (next.strip.empty() ? !writes[1].IsInt() : (!writes[1].IsBool() || !writes[1].GetBool())) ||
        !received(2,int(next.hide)) || !received(3,j.epoch) || !received(5,j.family) ||
        !writes[4].IsObject() || writes[4].Unpack<RE::TESForm*>()!=j.race)co_return -1;
    auto published=co_await j.global("StorageUtil","SetIntValue",holder,String("PSQ_EquipPlanOwner"),j.owner);
    if (!current() || !PlanCurrent31(j) || !published.IsInt() || published.GetSInt()!=j.owner)co_return -1;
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
Task Publish31(Job& j){return PublishSnapshot31(j,{});}
Task BuildSnapshotPlan31(Job& j,const Forms& originals,const Forms& protect,const SnapshotInputs50& inputs) {
    const int mode=inputs.mode;
    if(coronation::installed){
        j.roseMode=psq::coronation::storageMode(mode);j.roseRevision=j.integer("AppearanceCacheRevision");
    }
    auto policy=outfitPolicy29::ReadOutfitPolicy29(nullptr,j.actor,j.quest,j.prop<RE::TESRace>("PlayerAppearanceRace"),
        j.race,j.owner,j.epoch,j.busy,mode);
    if (policy.size()==3) {
        j.family=policy[0];
        j.option=inputs.hide;
        j.packet=outfitPlanner28::PrepareOutfitPlan28(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,j.busy,
            originals,protect,policy[1]!=0,!j.flag("HenshinHair") || policy[2]!=0,j.option,j.family);
        if (!j.packet.empty()) co_return co_await PublishSnapshot31(j,inputs.strip);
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
static int ShedRose52(int job,int owner,int epoch,unsigned form){
    auto j=Find(job);
    if(!form||!j||j->id!=job||j->status!=2||!j->busy||j->owner!=owner||j->epoch!=epoch||
       !j->current()||j->action!=stages31||!j->option||!j->rosePlayed||
       !coronation::matches(coronation::id(*j))||!coronation::manual(*j)||!coronation::worthPreparing(*j)||
       !j->flag("TransformInventoryLedgerReady")||j->flag("AppearanceRecoveryPending")||
       j->flag("AppearanceRecoveryRequested")||j->flag("AppearanceRecoveryInProgress"))return -1;
    const auto plan=CurrentPlan31(j->actor,j->quest,owner,epoch,true);
    if(!plan||plan->parts!=j->roseSelected||plan->race!=j->race||
       plan->roseRevision!=j->integer("AppearanceCacheRevision"))return 0;
    auto protect=ReadProtectedArmor42(nullptr,j->actor);
    if(protect.size()!=13)return 0;
    // Never bypass conflicts, protection, or the old ledger. The unchanged
    // terminal batch re-reads what is actually worn, even on a refused call.
    return execution21::EquipChecked52(nullptr,j->actor,j->quest,j->race,owner,epoch,true,true,
        false,0.f,plan->parts,std::move(protect),plan->race,plan->family,form);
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
// Per-operation continuation only, never stored on the quest or shared between loads.
#include "CoronationLanes.inc"
struct EntryPrelude31 {
    std::vector<int> cursor;
    RE::FormID hair{};
    bool compatibility{};
};
Task Pump31(Job& j,int group,int start,float stageClock=0,EntryPrelude31* prelude=nullptr) {
    std::vector<int> cursor;
    execution21::ExitLookTiming36 timing;
    RE::FormID earlyApplied=0;
    bool compatibility=false;
    const bool opening=prelude && prelude->cursor.empty();
    if (prelude && !opening) {
        cursor=std::move(prelude->cursor);
        earlyApplied=prelude->hair;
        compatibility=prelude->compatibility;
    }
    int lastStep=-1,lastPart=-1,lastTicket=0,attempts=0;
    double waited=0;
    auto* trace=j.fx ? j.fx->GetVariable("TraceStageTimings") : nullptr;
    const bool measure=!group && (start==40 || start==60) &&
        (j.diagnostics || (trace && trace->IsBool() && trace->GetBool()));
    for (;;) {
        const auto begin=Clock31::now();
        cursor=execution21::ExecuteHeld31(j.fx,nullptr,nullptr,j.actor,j.quest,j.owner,j.epoch,group,start,stageClock,std::move(cursor),measure ? &timing : nullptr,&earlyApplied,compatibility,&j,opening);
        const auto submitted=Clock31::now();
        if(!group&&start==40&&j.roseReturn&&j.rosePlayed&&!j.roseMet&&!compatibility&&
           cursor.size()==7&&cursor[0]==int(LookAction::release52)&&!cursor[1]&&!cursor[4]){
            j.roseMet=true;
            if(j.roseWingLater){
                j.roseWingLater=false;
                // Retain an owned spell through the rising shoulder pass.
                if((co_await coronation::gate(j,coronation::wingReleaseTime(j)))!=1)co_return -1;
                if(!j.current())co_return -1;
                const auto wingStart=std::chrono::steady_clock::now();
                const bool fastWing=releaseOwnedWing050(j);
                if(!fastWing && j.current())co_await j.method(j.q,"SyncAWUWing");
                SKSE::log::info("[PSQ-PERF] exit.wing050 owner={} native={} ms={:.3f}",j.owner,fastWing,
                    std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-wingStart).count());
                if(!j.current())co_return -1;
            }
            if(coronation::matches(coronation::id(j))&&coronation::worthPreparing(j)&&coronation::independentReturn(j)){
                if((co_await coronation::gate(j,coronation::handbackTime(j)))!=1)co_return -1;
                if(coronation::matches(coronation::id(j))&&coronation::worthPreparing(j)&&coronation::independentReturn(j)){
                    coronation::beforeRestore(j);
                    const auto ticket=StartJob(nullptr,j.actor,j.quest,nullptr,j.owner,j.epoch,true,exitRestore,false,0.f,{},false,0,j.fx,{},0,true);
                    if(ticket>=2)j.roseGearJob=ticket;
                }
            }
            SKSE::log::info("{} returnLanes owner={} epoch={} restoreJob={} localMs={:.1f}",
                coronation::trace,j.owner,j.epoch,j.roseGearJob,coronation::actorMs(j));
            continue;
        }
        if (opening && cursor.size()==7 && cursor[0]==int(LookAction::stripAccessories) && !cursor[1] && !cursor[4]) {
            prelude->cursor=std::move(cursor);
            prelude->hair=earlyApplied;
            prelude->compatibility=compatibility;
            co_return 1;
        }
        if (cursor.size()==1) {
            if (opening) co_return -1;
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
            else co_await j.nextUpdate();
            if(group==5 && j.diagnostics)
                SKSE::log::info("[PSQ-PERF] enter.gearWait owner={} epoch={} step={} elapsedMs={:.3f}",
                    j.owner,j.epoch,cursor[0],Ms31(submitted,Clock31::now()));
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
                if(auto* ui=RE::UI::GetSingleton();!ui || !ui->GameIsPaused()) {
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
static Task DaedraStage52(Job& j,bool target,bool settled){
    if(!j.current())co_return -1;
    if(!dsr52::active(j.actor))co_return 1;
    auto ds=dsr52::controller();
    if(!dsr52::has(ds,"PSQApply052"))co_return 1;
    if(settled&&!dsr52::get().grants&&dsr52::choice(dsr52::sd::claws)!=dsr52::sd::race&&dsr52::choice(dsr52::sd::wings)!=dsr52::sd::race)co_return 1;
    auto start=Clock31::now();
    auto receipt=co_await j.method(ds,"PSQApply052",target,j.owner,j.epoch,settled);
    int status=receipt.IsInt()?receipt.GetSInt():-1;
    SKSE::log::info("[PSQ-DSR] owner={} epoch={} entering={} settled={} result={} ms={:.2f}",j.owner,j.epoch,target,settled,status,Ms31(start,Clock31::now()));
    if(!j.current())co_return -1;
    // A missing face is a cosmetic failure, never a second transaction.
    co_return 1;
}
Task Stages31(Job& j) {
    if(!j.fx || !j.q || !j.current())co_return -1;
    std::vector<int> cursor;
    int result=0;
    const bool entering=j.option;
    EntryPrelude31 prelude;
    for (;;) {
        cursor=TransformStageInternal(nullptr,j.actor,j.quest,j.owner,j.epoch,entering,std::move(cursor),result,entering&&j.roseArmed);
        if (cursor.size()!=4) co_return -1;
        const int phase=cursor[1];
        if (phase==flow20::reject) co_return -2;
        if (phase<0) co_return -1;
        if (phase==0 || phase==flow20::refused) {
            if(phase==0){
                if(!entering)exit41::Exit();
                coronation::finishFace53(j);
            }
            co_return 1;
        }
        if (entering) {
            switch(phase) {
            case 1:
                if(!j.race)co_return -1;
                exit41::nodeTiming.reset();
                exit41::Enter(j.quest->GetFormID(),j.race->GetFormID(),j.epoch,j.owner);
                coronation::startFace53(j);
                coronation::acknowledge(j);
                result=co_await Pump31(j,1,0);
                if(result==1&&!j.flag("TransformInventoryLedgerReady"))coronation::decline53(j,"ledger-unavailable");
                if(result==1 && coronation::ready && j.current() && j.flag("TransformInventoryLedgerReady") && coronation::worthPreparing(j)){
                    if(auto plan=CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,true)){
                        j.roseHide=plan->hide;j.roseSelected=plan->parts;j.roseStrip=plan->strip;j.roseArmed=true;
                        j.roseMode=plan->roseMode;j.roseRevision=plan->roseRevision;
                        coronation::planModels(j,plan->family);
                    }
                }
                break;
            case 2:
                j.roseDeferred=j.roseArmed;
                result=co_await Finish31(j,0); break;
            case 3: {
                // Re-evaluate once after the inventory commit, before any clothing changes.
                if(!j.roseArmed&&!galleryCompat::installed&&coronation::ready&&j.current()&&j.flag("TransformInventoryLedgerReady")&&coronation::worthPreparing(j)){
                    if(auto plan=CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,true)){
                        j.roseHide=plan->hide;j.roseSelected=plan->parts;j.roseStrip=plan->strip;
                        j.roseMode=plan->roseMode;j.roseRevision=plan->roseRevision;
                        coronation::planModels(j,plan->family);
                        j.roseArmed=true;
                    }else coronation::decline53(j,"no-inventory-plan");
                }
                if(j.roseArmed && (!coronation::ready || !coronation::worthPreparing(j) ||
                   !CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,true))){
                    // The player may have lost the model or changed camera
                    // while the ledger was committed. Keep ordinary gear flow.
                    coronation::cancel(j.owner,j.epoch,"entry setup changed");
                    // beforeStrip still owes Gallery its deferred handoff.
                    j.roseArmed=false;
                }
                // Let the ritual start while still dressed. A legacy/recovery plan
                // retains its old order. Never advance phase 3 without an undress receipt.
                if (j.flag("TransformInventoryLedgerReady") && !j.flag("AppearanceRecoveryPending") &&
                    !j.flag("AppearanceRecoveryRequested") && !j.flag("AppearanceRecoveryInProgress") &&
                    CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,true)) {
                    result=co_await Pump31(j,0,0,0.f,&prelude);
                    if (result!=1 || !j.current()) { result=-1; break; }
                }
                if(!j.rosePlayed)SKSE::log::info("[PSQ-ROSE] short owner={} armed={} ledger={} gallery={}",j.owner,j.roseArmed,j.flag("TransformInventoryLedgerReady"),bool(galleryCompat::installed));
                if(j.rosePlayed&&coronation::matches(coronation::id(j)))
                    coronation::live->shedding.job=j.id;
                if(j.rosePlayed && (co_await coronation::gate(j,psq::ritual::sheet::strip.end))!=1)co_return -1;
                coronation::beforeStrip(j);
                auto* clock=j.fx->GetVariable("TransformStageClock");
                result=co_await Pump31(j,3,0,clock && clock->IsFloat()?clock->GetFloat():0.f);
                if(result==1&&j.rosePlayed)coronation::requestSkin52(j,true);
                if(result==1&&dsr52::active(j.actor)){
                    if(j.rosePlayed&&PlanRose31(j,false,0,0,true)<0)co_return -1;
                    if((co_await DaedraStage52(j,true,false))<0)co_return -1;
                }
                if(result==1&&j.rosePlayed&&PrimeRose31(j,true)<0)co_return -1;
                break;
            }
            case 4: result=co_await Pump31(j,0,0,0.f,prelude.cursor.empty()?nullptr:&prelude); break;
            case 5: {
                // Only a validated continuous preview can dress against a
                // moving body. All other paths keep the original receipt gate.
                const int id=j.integer("BCNGBodyRequest");
                if(!j.morphTicket50 && id>0 && j.integer("BCNGBodyRequestOwner")==j.owner && j.integer("BCNGBodyRequestLoad")==j.epoch) {
                    const int joined=co_await JoinExternal33(j,id);
                    if(joined!=1) SKSE::log::warn("[PSQ] entry.bodyBeforeOutfit request={} owner={} epoch={} result={} dressing without body confirmation",id,j.owner,j.epoch,joined);
                }
                if(j.rosePlayed){
                    if(PrimeRose31(j,false)<0)co_return -1;
                    if((co_await coronation::prepare52(j))<0)co_return -1;
                    if((co_await coronation::joinDressing(j))<0)co_return -1;
                }
                result=co_await Pump31(j,5,0);
                if(result==1&&dsr52::active(j.actor)){
                    if((co_await DaedraStage52(j,true,true))<0)co_return -1;
                    if(j.rosePlayed)coronation::noteWing(j);
                }
                if(result==1&&j.rosePlayed)coronation::observeGear(j);
                break;
            }
            case 6: result=co_await Finish31(j,20,cursor[2]!=0); break;
            default: co_return -1;
            }
        } else {
            switch(phase) {
            case 1: {
                auto* energy=j.prop<RE::TESGlobal>("SuccubusEnergy");
                j.roseReturn=coronation::returnReady&&j.fx&&j.race&&j.current()&&energy&&energy->value>0.f&&
                    j.flag("IsHenshined")&&j.flag("TransformInventoryLedgerReady")&&
                    j.integer("AppearanceTransformDirection")==2&&j.flag("AppearanceSnapshotReady");
                // Play against the outgoing ownership before exitEffects clears
                // IsHenshined and releases the AWU spell. No gate on quick exits.
                coronation::startFace53(j);
                if(j.roseReturn)coronation::openReturn(j,execution21::property<RE::TESIdleForm>(j.fx,"IdleDisHenshin"));
                result=(co_await Pump31(j,0,30))>=0; break;
            }
            case 2: {
                // Pump 40 starts with human scale/body/skin before release52.
                // Wait here, not after it, or the player changes while fully dressed.
                if(j.roseReturn&&j.rosePlayed&&coronation::matches(coronation::id(j))){
                    if((co_await coronation::gate(j,psq::ritual::sheet::revert.start))!=1)co_return -1;
                    coronation::requestSkin52(j,false);
                }
                result=co_await Pump31(j,0,40); break;
            }
            case 3:
                if(j.roseReturn&&j.rosePlayed){
                    if((co_await coronation::gate(j,coronation::handbackTime(j)))!=1)co_return -1;
                    coronation::beforeRestore(j);
                }
                if(dsr52::active(j.actor)&&(co_await DaedraStage52(j,false,false))<0)co_return -1;
                result=co_await Finish31(j,50); break;
            case 4: result=co_await Finish31(j,60,cursor[2]!=0,cursor[3]!=0); break;
            case 5: result=(co_await Pump31(j,0,60))>=0; break;
            case 6:
                if(dsr52::active(j.actor)&&(co_await DaedraStage52(j,false,true))<0)co_return -1;
                result=co_await Finish31(j,70); break;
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
