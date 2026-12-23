#pragma once
#include <algorithm>
#include <cmath>
#include <chrono>
#include <deque>
#include <vector>
#include <cstdint>
#include <limits>
#include <list>
#include <set>
#include <tuple>
#include <mutex>
#include <unordered_map>

// Only numeric receipts live here. Actor resolution and all game operations stay with the caller.
namespace psq {
struct Scene { int tid, epoch, generation; bool operator==(const Scene&) const = default; };
struct ReceiptTiming {
    int ticket,actor,count;
    double queuedMs,processingMs,totalMs;
};
struct Receipt {
    int ticket{}, actor{}, count{}, flags{};
    float time{};
    bool ready{};
    std::uint64_t rosterVersion{};
    std::chrono::steady_clock::time_point arrived{};
    std::uint64_t order{};
};
class SceneQueue {
    std::mutex mutex;
    Scene scene{-1,0,0};
    std::list<Receipt> events;
    using Iterator = std::list<Receipt>::iterator;
    std::unordered_map<int,Iterator> tickets;
    using Published = std::tuple<std::uint64_t,int,int,std::uint64_t,int>;
    std::set<Published> published;
    std::uint64_t collapsed{};
    std::uint64_t sequence{};
    static Published identity(const Receipt& r){return {r.rosterVersion,r.actor,r.count,r.order,r.ticket};}
    std::uint64_t queuedRoster{}, appliedRoster{}, fastReceipts{}, normalReceipts{};
    double queueMs{}, longestQueueMs{};
    int serial, handle{}, worker{};
    Receipt active{};
    using Clock = std::chrono::steady_clock;
    Clock::time_point dispatched{};
    std::uint64_t delivered{}, peak{};
    double elapsedMs{}, longestMs{};
    std::deque<ReceiptTiming> timings;
    double totalReceiptMs{},worstReceiptMs{};
    std::uint64_t completed{};
    std::uint64_t externalCasts{};
    double castMs{}, longestCastMs{};
    bool stopping{}, processingRoster{}, auditedStop{}, auditedEnd{};
    int next() { return serial = serial == (std::numeric_limits<int>::max)() ? 1 : serial+1; }
    Iterator find(int ticket) {
        if(tickets.empty()){
            return std::find_if(events.begin(),events.end(),[ticket](const auto& item){return item.ticket==ticket;});
        }
        auto it=tickets.find(ticket);
        return it==tickets.end()?events.end():it->second;
    }
    int append(int actor,bool ready=false) {
        auto it=events.insert(events.end(),{next(),actor,0,0,0.f,ready,queuedRoster,Clock::now(),++sequence});
        if(!tickets.empty())tickets.emplace(it->ticket,it);
        else if(events.size()==9){
            for(auto current=events.begin();current!=events.end();++current){
                tickets.emplace(current->ticket,current);
                if(current->ready&&current->count>0)published.insert(identity(*current));
            }
        }
        peak=(std::max)(peak,static_cast<std::uint64_t>(events.size()));
        return it->ticket;
    }
    void discard() {timings.clear();completed=0;totalReceiptMs=worstReceiptMs=0;published.clear();tickets.clear();events.clear();sequence=0;active={};worker=handle=0;processingRoster=false;}
    bool observeAt(Iterator pos,int count) {
        if(pos==events.end()||pos->ready||count<=0)return false;
        if(!tickets.empty()){
            auto found=published.lower_bound({pos->rosterVersion,pos->actor,count,0,0});
            if(found!=published.end()&&*found<Published{pos->rosterVersion,pos->actor,count,pos->order,0})return false;
        }else for(auto it=pos;it!=events.begin();){
            --it;if(!it->actor)break;
            if(it->ready&&it->actor==pos->actor&&it->count==count)return false;
        }
        pos->count=count;return true;
    }
    // Offer and Publish are independent VM calls. Two tasklets can observe the
    // same count before either publishes. Elect the earliest *valid* ticket,
    // even when the later tasklet returns first. Never merge across a roster
    // boundary, the active transfer, an audit or a previously completed call.
    bool elect(Iterator pos) {
        if(!pos->actor || pos->count<=0)return true;
        if(!tickets.empty()){
            auto key=identity(*pos);
            auto it=published.lower_bound({pos->rosterVersion,pos->actor,pos->count,0,0});
            if(it!=published.end() && std::get<0>(*it)==pos->rosterVersion &&
               std::get<1>(*it)==pos->actor && std::get<2>(*it)==pos->count){
                if(*it<key){++collapsed;return false;}
                // Replace the later publication in O(log n). Its ticket is
                // deliberately retired so a late Publish cannot revive it.
                auto later=tickets.find(std::get<4>(*it));
                if(later!=tickets.end()){
                    events.erase(later->second);tickets.erase(later);published.erase(it);++collapsed;
                }
            }
            return true;
        }
        for(auto it=events.begin();it!=events.end();++it){
            if(it==pos||!it->ready||it->rosterVersion!=pos->rosterVersion||it->actor!=pos->actor||it->count!=pos->count)continue;
            ++collapsed;
            if(it->order<pos->order)return false;
            events.erase(it);break;
        }
        return true;
    }
    // The energy HUD and gameplay effects remain immediate. Only background
    // paint requests are folded together, until the last receipt releases ownership.
    unsigned heldPaint{};
    Clock::time_point ending{};
    double arithmetic{};
    bool heldCatalog{};
    int pausedLoad{-1},pausedSync{-1};
    bool heldStats{};
    std::set<int> preparing;
public:
    struct Background { bool stats{},catalog{};unsigned paint{};
        explicit operator bool() const {return stats||catalog||paint;}
    };
    // Snapshot and consume all work under one mutex. The actual VM calls
    // remain on the game thread. A scene that reopens reclaims the dirty bits.
    Background takeBackground(){
        std::lock_guard lock(mutex);
        if(handle)return {};
        Background work{heldStats,heldCatalog&&preparing.empty()&&pausedLoad==-1,heldPaint};
        heldStats=false;if(work.catalog)heldCatalog=false;heldPaint=0;
        return work;
    }
    std::uint64_t duplicates(){std::lock_guard lock(mutex);return collapsed;}
    void recordArithmetic(double ms){std::lock_guard lock(mutex);if(handle)arithmetic+=ms;}
    double arithmeticMs(Scene s){std::lock_guard lock(mutex);return s==scene?arithmetic:0.;}
    void markEnd(Scene s){
        std::lock_guard lock(mutex);
        if(handle&&scene==s&&ending==Clock::time_point{})ending=Clock::now();
    }
    double endMs(Scene s){
        std::lock_guard lock(mutex);
        if(scene!=s||ending==Clock::time_point{})return -1;
        return std::chrono::duration<double,std::milli>(Clock::now()-ending).count();
    }
    int beginPreparation(){std::lock_guard lock(mutex);int token=next();preparing.insert(token);return token;}
    void endPreparation(int token){std::lock_guard lock(mutex);preparing.erase(token);}
    bool holdCatalog(){
        std::lock_guard lock(mutex);
        if(!handle&&preparing.empty())return false;
        heldCatalog=true;
        return true;
    }
    bool holdStats(){
        std::lock_guard lock(mutex);
        if(!handle)return false;
        heldStats=true;return true;
    }
    bool takeStats(){
        std::lock_guard lock(mutex);
        if(handle||!heldStats)return false;
        heldStats=false;return true;
    }
    bool takeCatalog(){
        std::lock_guard lock(mutex);
        if(handle||!preparing.empty()||pausedLoad!=-1||!heldCatalog)return false;
        heldCatalog=false;
        return true;
    }
    bool continueCatalog(bool current,int load,int sync){
        std::lock_guard lock(mutex);
        if(!current||(!handle&&preparing.empty()))return current;
        heldCatalog=true;pausedLoad=load;pausedSync=sync;
        return false;
    }
    void catalogIdle(int load,int sync){
        std::lock_guard lock(mutex);
        if(load==pausedLoad&&sync==pausedSync)pausedLoad=pausedSync=-1;
    }
    bool holdPaint(){
        std::lock_guard lock(mutex);
        if(!handle)return false;
        ++heldPaint;
        return true;
    }
    unsigned takePaint(){
        std::lock_guard lock(mutex);
        if(handle)return 0;
        auto count=heldPaint;
        heldPaint=0;
        return count;
    }
    explicit SceneQueue(int seed=0):serial(seed){}
    void reset(){std::lock_guard lock(mutex);discard();heldPaint=0;heldStats=heldCatalog=false;pausedLoad=pausedSync=-1;preparing.clear();scene={-1,0,0};stopping=false;}
    void open(Scene s){
        std::lock_guard lock(mutex);
        if(handle&&scene==s)return;
        discard();scene=s;ending={};arithmetic=0;delivered=peak=externalCasts=collapsed=0;elapsedMs=longestMs=castMs=longestCastMs=0;
        queuedRoster=appliedRoster=fastReceipts=normalReceipts=0;queueMs=longestQueueMs=0;
        stopping=processingRoster=auditedStop=auditedEnd=false;handle=next();
    }
    int current(Scene s){std::lock_guard lock(mutex);return scene==s?handle:0;}
    void forget(Scene s){std::lock_guard lock(mutex);if(scene==s){discard();stopping=false;}}
    int reserve(int h,int actor){
        std::lock_guard lock(mutex);if(!h||h!=handle||!actor)return 0;
        return append(actor);
    }
    bool observe(int ticket,int count){
        std::lock_guard lock(mutex);return observeAt(find(ticket),count);
    }
    bool offer(int ticket,int count,int paid){
        std::lock_guard lock(mutex);auto pos=find(ticket);
        if(pos==events.end()||(count<=paid&&!processingRoster&&pos->rosterVersion==appliedRoster))return false;
        return observeAt(pos,count);
    }
    bool stableBefore(int ticket){
        std::lock_guard lock(mutex);auto pos=find(ticket);
        return pos!=events.end()&&!processingRoster&&pos->rosterVersion==appliedRoster;
    }
    bool currentRoster(int ticket){
        std::lock_guard lock(mutex);auto pos=find(ticket);
        return pos!=events.end()&&pos->rosterVersion==queuedRoster;
    }
    int audit(int h,bool final){
        std::lock_guard lock(mutex);
        bool& checked=final?auditedEnd:auditedStop;
        if(!h||h!=handle||checked)return 0;
        checked=true;return append(-1);
    }
    void publish(int ticket,int flags,float time){
        std::lock_guard lock(mutex);auto pos=find(ticket);if(pos==events.end()||pos->ready)return;
        if(flags<0||!std::isfinite(time)||!elect(pos)){tickets.erase(ticket);events.erase(pos);return;}
        pos->flags=flags;pos->time=(std::max)(time,0.f);pos->ready=true;
        if(!tickets.empty()&&pos->count>0)published.insert(identity(*pos));
    }
    void roster(int h){
        std::lock_guard lock(mutex);if(!h||h!=handle||(!events.empty()&&!events.back().actor))return;
        ++queuedRoster;append(0,true);
    }
    void releaseWorker(int owner){
        std::lock_guard lock(mutex);
        if(owner&&owner==worker){worker=0;processingRoster=false;}
    }
    bool busy(int h){std::lock_guard lock(mutex);return h&&h==handle&&(worker||!events.empty());}
    int acquire(int h){
        std::lock_guard lock(mutex);
        if(!h||h!=handle||worker||events.empty()||!events.front().ready)return 0;
        return worker=next();
    }
    bool pop(int owner,Receipt& out){
        std::lock_guard lock(mutex);
        return popLocked(owner,out);
    }
    bool popSame(int owner,int actor,Receipt& out){
        std::lock_guard lock(mutex);
        if(!owner||owner!=worker||actor==0||active.actor!=actor||events.empty())return false;
        const auto& next=events.front();
        if(!next.ready||next.actor!=actor||next.rosterVersion!=active.rosterVersion||next.flags!=active.flags)return false;
        return popLocked(owner,out);
    }
private:
    bool popLocked(int owner,Receipt& out){
        if(!owner||owner!=worker)return false;
        const auto now=Clock::now();
        if(active.actor){
            const auto ms=std::chrono::duration<double,std::milli>(now-dispatched).count();
            const double queued=std::chrono::duration<double,std::milli>(dispatched-active.arrived).count();
            const double total=queued+ms;
            ++completed;
            totalReceiptMs+=total;
            worstReceiptMs=(std::max)(worstReceiptMs,total);
            if(timings.size()==32)timings.pop_front();
            timings.push_back({active.ticket,active.actor,active.count,queued,ms,total});
            elapsedMs+=ms;longestMs=(std::max)(longestMs,ms);active={};
        }
        if(events.empty()||!events.front().ready){worker=0;processingRoster=false;return false;}
        out=events.front();
        if(!tickets.empty()&&out.count>0)published.erase(identity(out));
        tickets.erase(out.ticket);events.pop_front();processingRoster=!out.actor;
        if(processingRoster){appliedRoster=out.rosterVersion;}
        else {
            active=out;dispatched=now;++delivered;
            if(out.flags&64)++fastReceipts;else ++normalReceipts;
            const double ms=std::chrono::duration<double,std::milli>(now-out.arrived).count();
            queueMs+=ms;longestQueueMs=(std::max)(longestQueueMs,ms);
        }
        return true;
    }
public:
    float separateTime(Scene s,int actor){
        std::lock_guard lock(mutex);
        return scene==s&&handle&&worker&&actor&&active.actor==actor&&active.flags>=128&&active.flags<256?active.time:-1.f;
    }
    void recordCast(Scene s,float ms){
        std::lock_guard lock(mutex);
        if(scene==s&&handle&&std::isfinite(ms)&&ms>=0){
            ++externalCasts;castMs+=ms;longestCastMs=(std::max)(longestCastMs,double(ms));
        }
    }
    struct Metrics {std::uint64_t receipts, maxQueued; double dispatchMs, longestMs; std::uint64_t fast, normal; double queueMs, worstQueueMs; std::uint64_t casts;double castMs,longestCastMs; std::uint64_t completed; double totalReceiptMs,worstReceiptMs; std::vector<ReceiptTiming> timings;};
    Metrics metrics(Scene s){
        std::lock_guard lock(mutex);
        return scene==s?Metrics{delivered,peak,elapsedMs,longestMs,fastReceipts,normalReceipts,queueMs,longestQueueMs,externalCasts,castMs,longestCastMs,completed,totalReceiptMs,worstReceiptMs,{timings.begin(),timings.end()}}:Metrics{};
    }
    bool close(Scene s){
        std::lock_guard lock(mutex);if(!handle)return true;
        if(!(s==scene))return false;
        if(worker||!events.empty())return false;
        handle=0;stopping=false;return true;
    }
    bool stop(int h){
        std::lock_guard lock(mutex);if(!h||h!=handle||stopping||worker||!events.empty())return false;
        stopping=true;return true;
    }
};
}

