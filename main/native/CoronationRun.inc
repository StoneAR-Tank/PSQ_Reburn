namespace galleryCompat { extern std::atomic_bool active; }
namespace appearance22 { static int IssueRose31(int,int,int,unsigned,unsigned,bool); }
namespace appearance22 { static int ShedRose52(int,int,int,unsigned); }
namespace coronation {
using Callback=appearance22::Callback;
using Value=appearance22::Value;
using Key=rc::Key;
#include "PrayerB04.h"
#include "MorphPerformance50.inc"
#include "PrayerB04.inc"
static void tick(uint64_t);
static Key id(const Job& j){return {j.owner,j.epoch};}
static std::uint64_t serial=0;
// At most one outstanding task. The worker has no game/VM/renderer pointers, never touches
// a form and sleeps without a timer when the sequence ends. Avoid same-frame recursive AddTask.
class Pulse {
    std::mutex mutex;
    std::condition_variable_any changed;
    std::uint64_t pending{};
    int delay=4;
    std::jthread thread{[this](std::stop_token stop){
        std::unique_lock l(mutex);
        while(!stop.stop_requested()){
            changed.wait(l,stop,[&]{return pending!=0;});
            if(stop.stop_requested())break;
            const auto n=pending;
            changed.wait_for(l,stop,std::chrono::milliseconds(delay),[&]{return pending!=n;});
            if(stop.stop_requested())break;
            if(pending!=n)continue;
            pending=0;
            l.unlock();
            if(auto* queue=SKSE::GetTaskInterface())queue->AddTask([n]{tick(n);});
            l.lock();
        }
    }};
public:
    void schedule(uint64_t n,bool paused){later(n,paused?28:1);}
    void later(uint64_t n,int ms){
        {std::scoped_lock g(mutex);pending=n;delay=ms;}
        changed.notify_one();
    }
};
static Pulse& pulse(){static Pulse queue;return queue;}
#include "atelier/FaceBoundary.inc"
#include "atelier/InkSurface.inc"
#include "atelier/FaceLayers.inc"
struct Live {
    FaceBoundary52 face;
    bool skinPending{};
    void finishSkin(bool cancelled){
        if(!skinPending)return;
        skinPending=false;
        auto k=session.key;
        auto receipt=skinCue52::finish(k.owner,k.epoch);
        SKSE::log::info("[PSQ-ATELIER] skinCue owner={} epoch={} direction={} ticket={} stages={:02X} time={:.3f} cancelled={}",
            k.owner,k.epoch,receipt.key.direction,receipt.ticket,receipt.stages,timing.local,cancelled);
        if(!cancelled&&receipt.ticket>0&&(receipt.stages&0x2Eu)){
            auto* p=Player::GetSingleton();
            face.inspect(p,k,"skin",false,true);
            FaceLayers52::checkpoint(p,k,face);
        }
    }
    rc::Session session;
    rc::Alignment alignment;
    rc::CueTrack authored;
    rc::PoseSync pose;
    rc::adapter::Clock timing;
    MorphPerformance50 morph;
    PrayerB04 prayer;
    unsigned joining{};
    bool reversing{};
    float endTime()const{return reversing?rc::returnEnd:rc::finish;}
    Audio sound;
    Rosette rose;
    Wardrobe suit;
    Live(){suit.canvas=&rose.canvas;}
    rc::ShedWindow shedding;
    rc::Unweave reverseGear;
    unsigned flightSeen{},missed{};
    Clock::time_point last{},begin{};
    Form questID{},raceID{},cellID{};
    std::uint64_t number{};
    unsigned rank=1,frames=0,missingRoots=0,lit=0;
    bool preparing=true,anticipating=false;
    float anticipation{};
    double maxMs{},cpuMs{};
    // Count real, unpaused SKSE task intervals independently of animation
    // time dilation. These are not GPU present intervals or a framerate.
    struct Work04 {
        struct Step {
            double sum{},peak{};unsigned calls{};
            void add(double dt){sum+=dt;++calls;if(dt>peak)peak=dt;}
        };
        Step morph,arms,cloth,rose,post;
        double maxGap{};
        unsigned gap33{},gap50{},gap100{};
        void interval(double ms){
            if(!(ms>0.))return;
            if(ms>maxGap)maxGap=ms;
            gap33+=ms>1000./30.;gap50+=ms>50.;gap100+=ms>100.;
        }
    } work;
    static void measure04(Work04::Step& segment,auto&& action){
        const auto a=Clock::now();
        action();
        segment.add(std::chrono::duration<double,std::milli>(Clock::now()-a).count());
    }
    float resumeAt{};
    Callback completion{};
    // Preflight runs on the main thread. A published session is retired by
    // close() only. Static destruction must not call the game singletons.
    ~Live(){if(preparing){markerSink.disarm(number);suit.release();rose.detach();}}
    void notify(){
        joining=0;
        auto cb=std::move(completion);
        if(cb)(*cb)(Value{});
    }
    void cleanup(bool interrupted){
        finishSkin(true);
        if(!interrupted&&!anticipating)suit.report(session.key,suit.director.lag);
        reportBook(suit.recipe,session.key);rose.aura.stop(interrupted);
        markerSink.disarm(number);suit.release();rose.detach();
        if(anticipating){
            SKSE::log::info("{} leadEnded owner={} epoch={} durationMs={:.1f}",trace,session.key.owner,session.key.epoch,ms(begin));
            return;
        }
        SKSE::log::info("{} sync owner={} track={} graph={:03X} projected={:03X} pose={:02X}",
            trace,session.key.owner,reversing?"reverse-no-annotations":"entry",authored.graph,authored.projected,pose.seen);
        unsigned audible=0;
        for(unsigned i=0;i<sound.started.size();++i)if(sound.started[i])audible|=rc::nth(i);
        SKSE::log::info("{} receipt owner={} epoch={} markers={:03X} dropped={:03X} maxOffsetMs={:.2f} scale={:.3f} floor={:.1f} equipped={} seen={:02X} late={:02X} rootsMissing={} audioPlayed={:05X} aimed={:02X} reflow={} expired={:02X} poseCues={:02X} poseOutliers={} poseOffsetMs={:.1f}",
            trace,session.key.owner,session.key.epoch,alignment.accepted,alignment.rejected,alignment.maxDiff*1000.f,rose.fit,rose.floor,suit.equipped,suit.seen,suit.late,missingRoots,audible,rose.contacts.seen,suit.director.reflow,suit.director.expired,pose.seen,pose.ignored,pose.peak*1000.f);
        SKSE::log::info("{} costs04 owner={} epoch={} reverse={} gapMaxMs={:.3f} gaps33={} gaps50={} gaps100={} morphSumMs={:.3f} armsSumMs={:.3f} clothSumMs={:.3f} roseSumMs={:.3f} postSumMs={:.3f} postCalls={} morphMaxMs={:.3f} armsMaxMs={:.3f} clothMaxMs={:.3f} roseMaxMs={:.3f} postMaxMs={:.3f}",
            trace,session.key.owner,session.key.epoch,reversing,work.maxGap,work.gap33,work.gap50,work.gap100,
            work.morph.sum,work.arms.sum,work.cloth.sum,work.rose.sum,work.post.sum,work.post.calls,
            work.morph.peak,work.arms.peak,work.cloth.peak,work.rose.peak,work.post.peak);
        SKSE::log::info("{} score owner={} epoch={} return={} requested={:05X} played={:05X} count={} catchUp={:05X} expired={:05X} mountOnly={:05X}",
            trace,session.key.owner,session.key.epoch,reversing,session.delivered,audible,std::popcount(audible),
            session.caughtUp,session.expiredSound,session.mountSound);
        if(interrupted)sound.detach();
        const auto& key=session.key;
        SKSE::log::info("{} end owner={} epoch={} canceled={} wallMs={:.2f} localMs={:.1f} seen={:02X} parts={:02X} meshBinds={} skipLeaves={} rebuilds={} delivered={:05X} dropped={:05X} frames={} avgCpuMs={:.3f} peakCpuMs={:.3f}",
           trace,key.owner,key.epoch,interrupted,ms(begin),timing.local*1000,suit.seen,session.mask,suit.bound,suit.skips,suit.rebuilds,session.delivered,session.muted,frames,cpuMs/(std::max)(1u,frames),maxMs);
    }
    void dress(Player* p,bool postGallery=false){
        const auto key=session.key;
        suit.deferPlans=!reversing&&!postGallery&&suit.stripIssued&&galleryCompat::active;
        suit.refresh(p,timing.local,key,timing.local);
        session.mask|=suit.mask;
        // One receipt per group even after an SMP/3D rebuild. It only proves
        // an applied shader on an unculled leaf, never a pixel on screen.
        const unsigned added=suit.visible&session.mask&~lit;
        if(!added)return;
        lit|=added;
        for(unsigned k=0;k<6;++k){
            if(!(added&rc::nth(k)))continue;
            SKSE::log::info("{} owner={} epoch={} highlight group={} localMs={:.1f} wallMs={:.1f} offsetMs={:.1f}",
                trace,key.owner,key.epoch,k,timing.local*1000,ms(begin),(timing.local-rc::strike[k])*1000);
        }
    }
    void emit(Player* p){
        const auto key=session.key;
        float step=(std::max)(0.f,timing.local-session.t);
        if(reversing){
            session.withdraw(key,timing.local,suit.director,
                [&](unsigned i,const rc::Cue& cue){sound.play(p,i,cue,session.mask);});
            return;
        }
        session.advance(key,step,false,
          [&](unsigned i,const rc::Cue& cue){sound.play(p,i,cue,session.mask);},
          [&](unsigned group,bool burst){SKSE::log::info("{} owner={} epoch={} {} group={} localMs={:.1f} hasMesh={} lit={} spell={}",
              trace,key.owner,key.epoch,burst?"restoreColor":"bind",group,timing.local*1000,
              bool(suit.director.present&rc::nth(group)),bool(suit.director.lit&rc::nth(group)),bool(suit.director.spell&rc::nth(group)));},&suit.director);
    }
    bool frame(Player* p,Node* host,float dt,Clock::time_point started=Clock::now()){
        if(!host||!rose.mount(host))return false;
        timing.advance(dt,reversing);
        authored.cross(timing.local,alignment.accepted,reversing);
        measure04(work.morph,[&]{morph.frame(p,host,timing.local);});
        if(host!=p->Get3D(false)){
            morph.topology.invalidate();suit.release();rose.detach();emit(p);return true;
        }
        measure04(work.arms,[&]{prayer.frame(p,host,timing.local,reversing,morph);});
        measure04(work.cloth,[&]{dress(p);});
        emit(p);
        measure04(work.rose,[&]{rose.draw(p,host,session.t,session.mask,rank,suit.visible,suit);});
        // Inspect what the renderer actually submitted, not the due time.
        for(unsigned k=0;k<rc::none;++k){
            const auto bit=rc::nth(k);
            if(!(session.mask&bit)||((flightSeen|missed)&bit))continue;
            const auto& wave=suit.director.wave;
            const float start=reversing?wave.reverseLaunch(k):wave.begin(k);
            if(session.t<=start)continue;
            const bool submitted=rose.drawn&bit;
            if(submitted)flightSeen|=bit;
            else if(session.t>start+rc::Wave::flight+.12f)missed|=bit;
            else continue;
            SKSE::log::info("{} {} owner={} epoch={} reverse={} group={} ringZ={:.1f} targetZ={:.1f} localMs={:.1f} contactZ={:.1f} dueMs={:.1f}",
                trace,submitted?"ray":"droppedRay",session.key.owner,session.key.epoch,reversing,k,rose.drawZ,rose.aimZ[k],session.t*1000.f,
                wave.layers[k],(reversing?wave.reverseAt(k):wave.cross[k])*1000.f);
        }
        const double v=ms(started);maxMs=(std::max)(maxMs,v);cpuMs+=v;frames++;
        return true;
    }
};
static std::unique_ptr<Live> live;
static bool matches(Key key){return live&&live->session.owns(key);}
static FaceBoundary52 fallbackFace53;
static Key fallbackKey53{};
static void hairEdge52(Player* p,int owner,int epoch,bool after){
    const Key k{owner,epoch};
    if(owner<0||epoch<0||p!=Player::GetSingleton())return;
    if(!matches(k)){
        if(live||fallbackKey53!=k)return;
        try{
            if(!after){
                fallbackFace53={};
                fallbackFace53.take(p);
            }else if(fallbackKey53.owner==owner&&fallbackKey53.epoch==epoch){
                if(fallbackFace53.armed)fallbackFace53.inspect(p,k,"short-hair",true,false);
                fallbackFace53.discard();
                if(!live)lateFace52.begin(k,++serial);
            }
        }catch(...){fallbackFace53.discard();}
        return;
    }
    try{
        auto& face=live->face;
        if(!after){
            // A restore operation may have done its skin pass first.
            face={};
            if(!face.take(p))SKSE::log::info("[PSQ-ATELIER] faceCheck owner={} epoch={} step=hair unavailable",owner,epoch);
        }else if(face.armed){
            face.inspect(p,k,"hair",true,false);
            if(matches(k))FaceLayers52::checkpoint(p,k,live->face);
            if(matches(k)&&live->face.armed)live->face.settleAt=live->timing.local+.09f;
        }
    }catch(const std::exception&){
        if(matches(k))live->face.armed=false;
    }
}
static void requestSkin52(Job& j,bool entering){
    const auto k=id(j);
    if(!j.rosePlayed||!matches(k)||live->reversing==entering||live->anticipating||
       !j.current()||j.flag("IsHenshined")!=entering||!j.q||!j.quest||live->skinPending)return;
    auto span=entering?rc::score52::transition:rc::score52::revert;
    if(live->timing.local<span.start-.006f||live->timing.local>=span.end)return;
    auto* p=Player::GetSingleton();
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    auto key=skinCue52::identity(j.quest,p,j.owner,j.epoch,entering?1:2);
    if(!vm||p!=j.actor||!key.valid()||!FaceBoundary52::allowed(p))return;
    live->face.take(p);
    skinCue52::arm(key);
    live->skinPending=true;
    Callback none;
    if(!vm->DispatchMethodCall(j.q,"QueueBCNGTransformSkin",RE::MakeFunctionArguments(),none)){
        if(matches(k))live->finishSkin(true);
        return;
    }
    if(matches(k))SKSE::log::info("[PSQ-ATELIER] skinQueue owner={} epoch={} direction={} time={:.3f}",
        k.owner,k.epoch,key.direction,live->timing.local);
}
static float actorMs(const Job& j){return matches(id(j))?live->timing.local*1000.f:-1.f;}
#include "MorphBoundary50.inc"
static bool stagePart(Job& j,unsigned form,unsigned slots,bool headOnly){
    if(!slots||!matches(id(j))||live->reversing||live->anticipating||!live->suit.stripIssued)return false;
    const auto k=live->suit.classify(form,std::countr_zero(slots));
    return live->suit.dressing.add(j.id,form,slots,k,headOnly);
}
static void armParts(Job& j){
    if(!matches(id(j))||live->suit.dressing.job!=j.id)return;
    live->suit.dressing.arm(live->suit.director,live->timing.local);
}
static void close(Key key,bool cancel,const char* reason,bool wake=true){
    if(!matches(key))return;
    auto owner=std::move(live);
    ++serial;
    owner->session.stop(key);
    SKSE::log::info("{} close owner={} epoch={} reason={}",trace,key.owner,key.epoch,reason);
    owner->prayer.release(wake);
    if(!owner->anticipating)owner->morph.end(key,cancel,wake,owner->timing.local);
    owner->cleanup(cancel);
    if(!cancel&&wake&&!live&&!owner->anticipating)lateFace52.begin(key,serial);
    if(wake)owner->notify();
}
static void cancel(int owner,int epoch,const char* reason){
    close({owner,epoch},true,reason);
    reconcile50({owner,epoch});
}
static void reset(){
    if(live)close(live->session.key,true,"world",false);
    lateFace52.window={};fallbackFace53.discard();fallbackKey53={};++serial;
    lateBody50.reset();
    forgetModels();
}
static void startFace53(Job& j){
    fallbackKey53=id(j);
    fallbackFace53.discard();
    lateFace52.window={};
    if(!live)++serial;
}
static void finishFace53(Job& j){
    if(fallbackKey53!=id(j))return;
    fallbackKey53={};fallbackFace53.discard();
    if(!live&&!j.rosePlayed&&j.current()&&j.owner>=0&&j.epoch>=0&&j.actor==Player::GetSingleton())
        lateFace52.begin(id(j),++serial);
}
static bool cameraOK(){
    auto* camera=RE::PlayerCamera::GetSingleton();
    return camera&&camera->IsInThirdPerson()&&!camera->IsInFirstPerson()&&!camera->IsInFreeCameraMode();
}
static bool restricted(Player* actor){
    return !actor||actor->IsDead()||actor->IsOnMount()||actor->IsInKillMove()||actor->IsInCombat()||
        !actor->GetParentCell()||externalFormCompat::IsExternalTransformRace(actor->GetRace());
}
static bool manual(const Job& j){
    if((!j.option&&!j.roseReturn)||field(j.q,"AppearanceRecoveryInProgress")||field(j.q,"AppearanceRecoveryPending")||
       field(j.q,"AppearanceRecoveryRequested")||field(j.q,"UninstallPrepared")||field(j.q,"UninstallCleanupBusy"))return false;
    std::scoped_lock guard(externalFormCompat::stateMutex);
    return !externalFormCompat::machine.isFree(j.owner,j.epoch);
}
#include "atelier/RitualGate.inc"
// During the real ledger/cost work keep the original clothes and graph intact.
// This is a passive visual. It never suspends the job or marks any gear ready.
static void acknowledge(Job& j) try {
    if(!ready)warm();
    if(!j.current()||!worthPreparing(j))return;
    const auto key=id(j);
    if(matches(key))return;
    if(live)close(live->session.key,true,"next request");
    auto* p=Player::GetSingleton();
    if(!p||p!=j.actor||!j.current())return;
    auto* av=p->Get3D(false);
    auto* host=av?av->AsNode():nullptr;
    if(!host||!j.race||!p->GetParentCell())return;
    auto next=std::make_unique<Live>();
    auto& run=*next;
    run.begin=Clock::now();
    run.questID=j.quest->GetFormID();run.raceID=j.race->GetFormID();run.cellID=p->GetParentCell()->GetFormID();
    if(!run.rose.prepare()||!run.rose.mount(host)){decline53(j,"prepare-graph");return;}
    run.session.restart(key,0);run.anticipating=true;
    run.anticipation=.045f;
    run.rose.draw(p,host,-.555f,0u,1u,0u,run.suit);
    run.last=Clock::now();
    run.number=++serial;live=std::move(next);run.preparing=false;
    double requestMs=-1,acquireMs=-1;
    {
        std::scoped_lock g(timeline49::mutex);
        if(timeline49::run.matches(j.owner,j.epoch)){
            acquireMs=timeline49::run.acquireMs;
            if(acquireMs>=0)requestMs=timeline49::run.elapsed();
        }
    }
    SKSE::log::info("{} acknowledged owner={} epoch={} sinceJobMs={:.2f} sinceRequestMs={:.2f} acquireMs={:.2f} prepareMs={:.2f}",
        trace,j.owner,j.epoch,ms(j.created),requestMs,acquireMs,ms(run.begin));
    pulse().schedule(run.number,false);
}catch(const std::exception& e){
    close(id(j),true,"no acknowledgement");
    SKSE::log::warn("{} skipping wrist seals: {}",trace,e.what());
}
static void tick(uint64_t n){
    if(n!=serial)return;
    if(!live){lateFace52.follow(n);return;}
    if(n!=live->number)return;
    auto& run=*live;auto key=run.session.key;
    try{
        auto now=Clock::now();
        float dt=std::chrono::duration<float>(now-run.last).count();run.last=now;
        auto* ui=RE::UI::GetSingleton();
        if(!ui){close(key,true,"no UI");return;}
        if((appearance22::inkCycle.epoch.load()&1)||ui->IsMenuOpen(RE::RaceSexMenu::MENU_NAME)){
            run.rose.aura.release();
            if(run.face.armed)run.face.discard();
            run.finishSkin(true);
        }
        if(ui->GameIsPaused()){
            if(!run.session.paused){run.sound.pause(true);run.rose.aura.pause(true);}
            run.session.paused=true;pulse().schedule(n,true);return;
        }
        if(run.session.paused){run.sound.pause(false);run.rose.aura.pause(false);run.session.paused=false;dt=0.f;}
        auto* p=Player::GetSingleton();
        auto* q=RE::TESForm::LookupByID<RE::TESQuest>(run.questID);
        auto* race=p?p->GetRace():nullptr;
        ScriptObject object;
        if(!p||!q||!race||race->GetFormID()!=run.raceID||!p->GetParentCell()||p->GetParentCell()->GetFormID()!=run.cellID||
            !cameraOK()||p->IsDead()||p->IsInKillMove()||p->IsOnMount()||p->IsInCombat()||
            GuardTransformWrite(p,q,race,key.owner,key.epoch,true,&object)!=1||field(object,"UninstallPrepared")||
            field(object,"UninstallCleanupBusy")||field(object,"AppearanceRecoveryInProgress")){
            close(key,true,"interruption");return;
        }
        run.rose.aura.validateInk(object);
        if(run.skinPending&&run.timing.local>=(run.reversing?rc::score52::revert.end:rc::score52::transition.end)){
            run.finishSkin(false);
            if(!live||n!=serial||n!=live->number)return;
        }
        if(!run.anticipating&&run.face.settleAt>=0.f&&run.timing.local>=run.face.settleAt){
            run.face.settleAt=-1.f;
            run.face.inspect(p,key,"hair-settle",true,true);
            if(matches(key))FaceLayers52::checkpoint(p,key,live->face);
            if(!live||n!=serial||n!=live->number)return;
        }
        const auto blockedNow=[&](){return restricted(p)||sceneBusy53(p)||offGround53(p);};
        if(!run.anticipating&&run.frames>0){
            run.work.interval(double(dt)*1000.);
            if(dt>.1f&&run.work.gap100<=5)SKSE::log::info("[PSQ-B06] gap owner={} frame={} local={:.3f} dtMs={:.2f} morphPeak={:.2f} postPeak={:.2f}",key.owner,run.frames,run.timing.local,dt*1000.,run.work.morph.peak,run.work.post.peak);
        }
        if(run.frames%6==0&&blockedNow()){
            close(key,true,"scene/flight");return;
        }
        if(auto* clock=RE::BSTimer::GetSingleton();clock&&clock->realTimeDelta>.00001f&&clock->delta>0.f)
            dt*=(std::clamp)(clock->delta/clock->realTimeDelta,.10f,3.f);
        if(!std::isfinite(dt)||dt<0.f){close(key,true,"invalid delta");return;}
        if(run.anticipating){
            // Follow the hands without advancing the performance or spending
            // the audio cues. Give up the visual alone if the graph disappears.
            auto* av=p->Get3D(false);auto* host=av?av->AsNode():nullptr;
            if(!host||!run.rose.mount(host)){close(key,true,"lead lost 3D");return;}
            warmModel(key);
            run.anticipation+=dt;++run.frames;
            const float u=run.anticipation;
            const float t=u<=.36f?u-.60f:-.24f+.15f*std::sin((u-.36f)*2.13f);
            run.rose.draw(p,host,t,0u,1u,0u,run.suit);
            pulse().schedule(n,false);
            return;
        }
        unsigned bits=run.reversing?0u:markerSink.read(n);
        if(bits)SKSE::log::info("{} owner={} epoch={} hkxMarks={:03X} localMs={:.2f}",trace,key.owner,key.epoch,bits,1000*run.timing.local);
        // The measurement belongs to the frame just drawn, not the next one.
        dt=run.alignment.correct(run.timing.local,dt,bits);
        dt=run.pose.adjust(run.timing.local,dt,run.reversing,run.rose.wristSpan,
            run.rose.wristHeight,bits!=0||std::abs(run.alignment.residual)>.0001f);
        if(run.reversing&&!run.suit.stripIssued&&!run.rose.canvas.armed){
            auto next=run.timing;next.advance(dt,true);
            const auto item=run.reverseGear.take(run.suit.director.wave,next.local);
            if(item.form){
                if(run.frames%6&&blockedNow()){close(key,true,"unweave interrupted");return;}
                const bool sent=unwear(run.reverseGear.job,key,item);
                if(!live||n!=serial||n!=live->number)return;
                SKSE::log::info("{} unweave owner={} epoch={} form={:08X} group={} localMs={:.1f} issued={}",
                    trace,key.owner,key.epoch,item.form,item.k,next.local*1000.f,sent);
            }
        }
        if(!run.rose.canvas.armed&&!run.reversing&&!run.suit.stripIssued&&run.shedding.open(run.timing.local)&&
           run.timing.local+dt<rc::score52::strip.end){
            if(auto form=run.suit.readyToShed(run.shedding)){
                if(run.frames%6&&blockedNow()){close(key,true,"undress interrupted");return;}
                run.shedding.mark(form,run.timing.local);
                const int result=appearance22::ShedRose52(run.shedding.job,key.owner,key.epoch,form);
                if(!live||n!=serial||n!=live->number)return;
                SKSE::log::info("{} shed owner={} epoch={} form={:08X} result={} localMs={:.1f}",
                    trace,key.owner,key.epoch,form,result,run.timing.local*1000);
            }
        }
        unsigned submittedThisTick=0;
        auto& dressing=run.suit.dressing;
        if(dressing.pending()&&!run.reversing){
            auto next=run.timing;next.advance(dt,false);
            const auto request=dressing.take(run.suit.director,next.local);
            if(request.form){
                if(run.frames%6&&blockedNow()){close(key,true,"weave interrupted");return;}
                // Guard the actor/ledger again at the actual point of use.
                // An equip callback may replace the entire graph or owner.
                const int result=appearance22::IssueRose31(dressing.job,key.owner,key.epoch,
                    request.form,request.slots,request.headOnly);
                if(!live||n!=serial||n!=live->number)return;
                SKSE::log::info("{} weave owner={} epoch={} form={:08X} group={} dueMs={:.1f} issueMs={:.1f} result={} remaining={}",
                    trace,key.owner,key.epoch,request.form,request.group,request.due*1000.f,next.local*1000.f,result,
                    dressing.count-dressing.cursor);
                if(result<0){close(key,true,"lost dressing owner");return;}
                if(!result)dressing.declined(run.suit.director);
                else submittedThisTick=request.slots;
            }
        }
        auto* host=p->Get3D(false);
        if(!host||!host->AsNode()){
            // A model rebuild may have no visible root for a frame. Never hold the ledger for it.
            run.morph.topology.invalidate();
            if(run.morph.boundary&&!run.morph.admit.hold(run.timing.local))run.morph.wake();
            run.suit.release();run.rose.detach();++run.missingRoots;
            run.suit.director.present=run.suit.director.spell=0;
            run.timing.advance(dt,run.reversing);run.emit(p);
        }else if(!run.frame(p,host->AsNode(),dt,now)){
            close(key,true,"detached");return;
        }
        if(run.completion && (run.joining?dressing.readyToConfirm(run.joining,submittedThisTick):run.timing.local>=run.resumeAt)){
            run.notify();
            if(!live||n!=serial||n!=live->number)return;
        }
        if(run.timing.local>=run.endTime()){close(key,false,"complete");return;}
        pulse().schedule(n,false);
    }catch(const std::exception& e){SKSE::log::warn("{} optional visual ended {}",trace,e.what());close(key,true,"visual exception");}
}
static Task gate(Job& j,float target){
    const auto key=id(j);
    if(!matches(key)||live->timing.local>=target)co_return 1;
    auto hold=Job::Request{j,[key,target](Callback& reply){
        if(matches(key)&&live->timing.local<target&&!live->completion){
            live->resumeAt=target;live->completion=reply;
        }else (*reply)(Value{});
        return true;
    }};
    co_await hold;
    co_return j.current()?1:-1;
}
// Only the existing final inventory pass joins the last issued part. Slot
// 52, visuals and independent parts make progress in parallel. close() wakes
// the same continuation on an interruption; reset() discards the old world.
static Task joinDressing(Job& j,unsigned slots=~0u){
    const auto key=id(j);
    if(!matches(key)||!live->suit.dressing.pending(slots))co_return j.current()?1:-1;
    if(live->suit.dressing.job!=j.id||live->completion)co_return -1;
    auto hold=Job::Request{j,[key,job=j.id,slots](Callback& reply){
        if(matches(key)&&live->suit.dressing.job==job&&live->suit.dressing.pending(slots)&&!live->completion){
            live->joining=slots;live->completion=reply;
        }else (*reply)(Value{});
        return true;
    }};
    co_await hold;
    co_return j.current()?1:-1;
}
static bool open(Job& j,RE::TESIdleForm* idle,const std::vector<RE::TESForm*>& selected,const std::vector<RE::TESForm*>& strip){
    if(!j.roseArmed||j.rosePlayed)return false;
    if(!idle)return decline53(j,"entry-idle-missing");
    if(!worthPreparing(j))return false;
    const auto key=id(j);
    if(matches(key)&&!live->anticipating)return true;
    if(live&&!matches(key))close(live->session.key,true,"superseded");
    auto start=Clock::now();
    auto* p=Player::GetSingleton();
    if(!p||p!=j.actor||!j.current()||!p->GetParentCell())return false;
    auto* process=p->GetActorRuntimeData().currentProcess;
    auto* av=p->Get3D(false);auto* root=av?av->AsNode():nullptr;
    auto* rank=j.prop<RE::TESGlobal>("SuccubusRank");
    rc::Admission permission{installed,manual(j),cameraOK(),j.current(),bool(idle&&process),bool(root&&ready&&white&&rank)};
    if(!permission.canStart())return decline53(j,"process-rank-root");
    try{
        const bool prepared=matches(key)&&live->anticipating;
        auto next=prepared?std::move(live):std::make_unique<Live>();
        auto& run=*next;
        run.preparing=true;run.anticipating=false;run.frames=0;
        run.rank=std::isfinite(rank->value)?unsigned((std::clamp)(rank->value,1.f,10.f)):1u;
        run.questID=j.quest->GetFormID();run.raceID=j.race->GetFormID();run.cellID=p->GetParentCell()->GetFormID();
        run.suit.recipe=identifyModels(j,selected);
        run.suit.configure(j,selected,strip);
        run.rose.aura.configure(j,run.rank,false);
        if(!run.suit.safe||(!prepared&&!run.rose.prepare())||!run.rose.mount(root)){run.rose.detach();return decline53(j,run.suit.safe?"entry-graph":"wardrobe");}
        run.session.restart(key,run.suit.mask);
        // Probe leaves while the player is fully dressed, then play exactly once.
        run.suit.refresh(p,0,key);
        run.number=++serial;
        const bool listening=markerSink.arm(p,run.number);
        if(!j.current()||!process->PlayIdle(p,idle,nullptr)){
            run.suit.release();run.rose.detach();return decline53(j,"entry-idle");
        }
        j.rosePlayed=true;
        run.last=run.begin=Clock::now();
        SKSE::log::info("{} motion listener={} owner={}",trace,listening,j.owner);
        live=std::move(next);
        run.preparing=false;
        double sinceRequest=-1.;
        {
            std::scoped_lock g(timeline49::mutex);
            if(timeline49::run.matches(j.owner,j.epoch)&&timeline49::run.acquireMs>=0)
                sinceRequest=timeline49::run.elapsed();
        }
        SKSE::log::info("{} start owner={} epoch={} rank={} mask={:02X} preflightMs={:.2f} sinceStageMs={:.3f} sinceRequestMs={:.2f} idle=accepted",trace,j.owner,j.epoch,run.rank,run.session.mask,ms(start),ms(j.created),sinceRequest);
        run.morph.begin(j,p,p->Get3D(false),false);
        run.morph.fitWindow((run.suit.policy.replacing & (1u<<2))!=0);
        // The idle call may have invalidated the original scene graph.
        if(auto* now=p->Get3D(false);!now||!run.frame(p,now->AsNode(),0.f)){close(key,true,"no mount");return true;}
        pulse().schedule(run.number,false);
        return true;
    }catch(const std::exception& e){
        SKSE::log::warn("{} presentation declined {}",trace,e.what());
        close(key,true,"preflight exception");return j.rosePlayed;
    }
}
static bool openReturn(Job& j,RE::TESIdleForm* idle){
    if(!j.roseReturn||j.option||!idle||!j.current()||!ready||!worthPreparing(j))return false;
    auto key=id(j);
    if(matches(key)&&live->reversing)return true;
    if(j.rosePlayed)return false; // an interrupted return must not replay PlayIdle on a late callback
    if(live)close(live->session.key,true,"return request");
    try{
        auto* p=Player::GetSingleton();
        if(!p||p!=j.actor||!j.current())return false;
        auto* root=p->Get3D(false)?p->Get3D(false)->AsNode():nullptr;
        auto* process=p->GetActorRuntimeData().currentProcess;
        if(!root||!process||!j.race||!p->GetParentCell())return false;
        auto next=std::make_unique<Live>();auto& run=*next;
        run.reversing=true;
        if(auto* rank=j.prop<RE::TESGlobal>("SuccubusRank");rank&&std::isfinite(rank->value))
            run.rank=unsigned((std::clamp)(rank->value,1.f,10.f));
        run.questID=j.quest->GetFormID();run.raceID=j.race->GetFormID();run.cellID=p->GetParentCell()->GetFormID();
        prepareReturn(j,run.suit,run.reverseGear);
        run.suit.wingSpell=actualWing(j);run.rose.aura.configure(j,run.rank,true);
        if(!run.suit.safe||!run.rose.prepare()||!run.rose.mount(root)){run.rose.detach();return decline53(j,run.suit.safe?"return-graph":"return-wardrobe");}
        run.session.restart(key,run.suit.mask);
        run.number=++serial;
        if(!j.current()||!process->PlayIdle(p,idle,nullptr)){run.rose.detach();return decline53(j,"return-idle");}
        j.rosePlayed=true;run.last=run.begin=Clock::now();
        live=std::move(next);run.preparing=false;
        SKSE::log::info("{} return owner={} epoch={} mask={:02X} idle=accepted",trace,key.owner,key.epoch,run.suit.mask);
        run.morph.begin(j,p,p->Get3D(false),true);
        run.morph.fitWindow((run.suit.policy.replacing & (1u<<2))!=0);
        auto* fresh=p->Get3D(false);
        if(!fresh||!run.frame(p,fresh->AsNode(),0.f)){close(key,true,"return root");return true;}
        pulse().schedule(run.number,false);return true;
    }catch(const std::exception& e){
        close(key,true,"return exception");
        SKSE::log::warn("{} return presentation declined {}",trace,e.what());return j.rosePlayed;
    }
}
// Shoulder-height departure only, still guarded by the original wing claim.
[[maybe_unused]] static float wingReleaseTime(const Job& j){
    if(!matches(id(j))||!live->reversing)return 0.f;
    const auto& wave=live->suit.director.wave;
    return (wave.mask&rc::nth(rc::wing))?
        (std::clamp)(wave.reverseLaunch(rc::wing),.95f,1.155f):1.155f;
}
// The original chest must not race the last horn at an unusually tall
// crown. A completed or interrupted visual never holds the restoration.
static float handbackTime(const Job& j){
    if(!matches(id(j))||!live->reversing)return 0.f;
    const auto& wave=live->suit.director.wave;
    return (wave.mask&rc::nth(rc::crown))?(std::max)(rc::score52::revert.start,wave.reverseAt(rc::crown)+.012f):rc::score52::revert.start;
}
static void beforeRestore(Job& j){
    if(matches(id(j))&&live->reversing)live->suit.stripIssued=true;
}
static void beforeStrip(Job& j){
    if(matches(id(j))&&live->anticipating)close(id(j),true,"short route");
    if(matches(id(j))){
        auto& run=*live;run.suit.stripIssued=true;
        SKSE::log::info("{} strip owner={} epoch={} localMs={:.2f}",trace,j.owner,j.epoch,run.session.t*1000);
    }
    if(j.roseDeferred&&galleryCompat::installed)galleryCompat::select(true);
    j.roseDeferred=false;
}
// Visibility50 can take ownership of a disappearing single-geometry
// root. Drop only our own temporary cull or light before its Reconcile().
static void handover(AV* node){
    if(live&&node)live->suit.handover(node);
}
static void observeBatch(Job& j){
    if(!matches(id(j))||live->anticipating||!live->suit.stripIssued)return;
    try {live->dress(Player::GetSingleton());}
    catch(const std::exception&){close(id(j),true,"batch model lost");}
}
static bool protectedByRose(AV* node){
    if(!live||!node)return false;
    for(auto& part:live->suit.leases)
        if(part.hidden&&!part.retired&&part.geom.get()==node)return true;
    return false;
}
// Gallery maintains its full look in the same SKSE queue. During a manual
// switch, only the transaction's incoming forms may supplement its primed list.
// Never lift ownership or reveal original accessories or unrelated children.
static bool requestedByRose(Form item){
    return live&&!live->reversing&&!live->anticipating&&live->session.active&&live->suit.stripIssued&&
           live->suit.chosen.contains(item)&&!live->suit.protectedIds.contains(item);
}
static void afterGallery(){
    if(!live||live->anticipating||!live->session.active||(!live->reversing&&!live->suit.stripIssued)||
       live->session.paused||live->number!=serial)return;
    auto* p=Player::GetSingleton();
    if(!p||!p->Is3DLoaded()||!p->Get3D(false)||!p->GetParentCell()||
       p->GetParentCell()->GetFormID()!=live->cellID||!p->GetRace()||
       p->GetRace()->GetFormID()!=live->raceID)return;
    // Never advance sound, an equipment receipt, or the actor clock here.
    // The second observation after Gallery sees roots that were still culled
    // inside ProcessTasks. There is no new hook or queued retry.
    const auto key=live->session.key;
    try{
        auto* q=RE::TESForm::LookupByID<RE::TESQuest>(live->questID);
        ScriptObject object;
        auto* ui=RE::UI::GetSingleton();
        if(!q||!ui||ui->GameIsPaused()||!cameraOK()||restricted(p)||
           GuardTransformWrite(p,q,p->GetRace(),key.owner,key.epoch,true,&object)!=1||
           field(object,"UninstallPrepared")||field(object,"UninstallCleanupBusy")||
           field(object,"AppearanceRecoveryInProgress"))return;
        const auto n=live->number;
        const auto postStart=Clock::now();
        live->morph.rebind(p,p->Get3D(false),live->timing.local);
        if(!live||live->number!=n||!matches(key))return;
        auto* host=p->Get3D(false);
        if(!host||!host->AsNode())return;
        live->prayer.frame(p,host->AsNode(),live->timing.local,live->reversing,live->morph);
        live->dress(p,true);
        if(live&&live->number==n&&matches(key))live->work.post.add(ms(postStart));
    }catch(const std::exception&){close(key,true,"post-gallery lost model");}
}
static void observeGear(Job& j){
    if(matches(id(j))){
        auto& run=*live;run.suit.equipped=true;
        // The same visible armor may return on the same root and old skin
        // before its final receipt. Re-evaluate that root once at the receipt.
        run.morph.topology.invalidate();
        run.suit.handover(nullptr); // full receipt check, preserve valid lighting leases
        run.dress(Player::GetSingleton());
        SKSE::log::info("{} applied owner={} epoch={} localMs={:.2f} attached={:02X}",trace,j.owner,j.epoch,run.timing.local*1000,run.suit.seen);
    }
}
}
