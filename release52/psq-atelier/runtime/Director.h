#pragma once
#include "Appearance.h"
#include "WardrobePlan.h"
#include "core/Sample.h"
#include "core/EvolutionInk.h"
namespace psq::ritual::run {
struct Ticket {
    std::uint64_t world{},actor{},owner{},serial{};
    constexpr bool operator==(const Ticket&) const =default;
    bool valid()const{return world && actor && owner && serial;}
};
struct Request {
    Ticket id;
    Plan plan;
    Backend backend;
    Mask appearance;
    Direction direction;
};
enum class End { Running, Completed, Interrupted, Stale, Invalid, TimedOut, Declined };
struct Tick {
    Ticket id;
    std::uint64_t graph;
    float dt;
    bool paused{},cancel{},graphReady=true;
    ink::Equipped equipped{};
};
// A returned batch is valid only for its ticket. Re-check it after every host
// callback, including callbacks that might replace the player skeleton.
struct Batch {
    Ticket id;
    std::uint64_t graph{};
    Frame visual{};
    ink::Accent temporaryInk{};
    End status{End::Running};
    Mask launch{},contact{},breakShell{};
    Items shed{},equip{};
    Changes appearance{};
    bool hold{},rebind{},retire{};
};
struct Receipt {
    Ticket id;
    Items shed{},equip{};
    Mask changed{};
    bool refused{};
};

class Director {
    Request job;
    Mask mask,launched{},hit{},broken{},sentFields{},doneFields{};
    Items sentRemove{},sentInstall{},removed{},installed{};
    std::uint64_t graph{};
    float cursor{},waiting{},lost{};
    End state{End::Running};
    bool retiring{};
    Batch value(ink::Equipped current={})const{
        Batch b{};
        b.id=job.id;b.graph=graph;b.status=state;
        b.visual=sample(job.direction,cursor,mask);
        if(graph&&state==End::Running)b.temporaryInk=ink::accent(b.visual,current);
        return b;
    }
    Batch finish(End reason){
        state=reason;
        auto b=value();
        b.retire=!retiring;retiring=true;
        return b;
    }
public:
    explicit Director(const Request& req):job(req),mask(0){
        if(!req.id.valid() || (job.appearance&~channels) || req.plan.size>capacity ||
           (req.direction!=Direction::Enter&&req.direction!=Direction::Restore) ||
           (req.backend!=Backend::OBodyAndOSkin&&req.backend!=Backend::BodyChange) ||
           (req.plan.install&req.plan.remove)) {state=End::Invalid;return;}
        Plan clean;
        if(!plan(std::span(req.plan.entries.data(),req.plan.size),req.plan.visuals,clean)
            || clean.install!=req.plan.install || clean.remove!=req.plan.remove || clean.size!=req.plan.size) {
            state=End::Invalid;return;
        }
        mask=effectMask(req.plan,req.direction);
    }
    [[nodiscard]] End status()const{return state;}
    [[nodiscard]] float time()const{return cursor;}
    [[nodiscard]] bool accept(Receipt x){
        if(state!=End::Running || x.id!=job.id || (x.shed&~sentRemove) ||
           (x.equip&~sentInstall) || (x.changed&~sentFields))return false;
        if(x.refused){state=End::Declined;return true;}
        removed|=x.shed;installed|=x.equip;doneFields|=x.changed;
        return true;
    }
    Batch advance(Tick in){
        using namespace sheet;
        if(state!=End::Running)return finish(state);
        if(in.id!=job.id)return finish(End::Stale);
        if(in.cancel)return finish(End::Interrupted);
        if(!std::isfinite(in.dt)||in.dt<0)return finish(End::Invalid);
        if(in.paused){
            auto b=value(in.graphReady&&graph==in.graph?in.equipped:ink::Equipped{});
            b.hold=true;
            return b;
        }
        if(!in.graphReady||!in.graph){
            lost+=in.dt;
            if(lost>1.35f)return finish(End::TimedOut);
            graph=0;
            auto b=value();b.hold=true;return b;
        }
        lost=0;
        const bool rebind=graph!=in.graph;
        graph=in.graph;
        const bool entering=job.direction==Direction::Enter;
        const float end=sheet::length(job.direction);
        const Span window=change(job.direction);
        const float bare=entering?strip.end:returnStrip.end;
        // The visual clock can be held. The inventory belongs to the host.
        // Bound the advance to preserve a visible flight even after a hitch.
        float next=(std::min)(end,cursor+(std::min)(in.dt,.050f));
        float fence=end;
        if(removed!=job.plan.remove)fence=bare;
        else if(doneFields!=job.appearance)fence=window.end;
        else if(installed!=job.plan.install)fence=entering?seal.end:cooldown.start;
        const bool blocked=next>=fence&&fence<end;
        const float previous=cursor;
        cursor=(std::min)(next,fence);
        if(blocked&&cursor==previous)waiting+=in.dt;
        else waiting=0;
        if(waiting>1.5f)return finish(End::TimedOut);
        Batch b=value(in.equipped);b.hold=blocked;b.rebind=rebind;
        if(cursor>=bare){
            b.shed=job.plan.remove&~sentRemove;
            sentRemove|=b.shed;
        }
        if(cursor>=window.start&&removed==job.plan.remove){
            b.appearance=route(job.backend,job.appearance&~sentFields);
            sentFields|=job.appearance;
        }
        if(entering){
            for(size_t i=0;i<count;i++){
                Mask k=Mask(1u<<i);
                if(!(mask&k))continue;
                if(cursor>=beats[i].strike-flight && !(launched&k))b.launch|=k;
                if(cursor>=beats[i].strike && !(hit&k))b.contact|=k;
                if(cursor>=beats[i].shatter && !(broken&k))b.breakShell|=k;
            }
            launched|=b.launch;hit|=b.contact;broken|=b.breakShell;
            b.equip=job.plan.arrived(hit)&~sentInstall;
        }else if(cursor>=redress.start){
            b.equip=job.plan.install&~sentInstall;
        }
        sentInstall|=b.equip;
        if(cursor>=end)return finish(End::Completed);
        return b;
    }
};
}
