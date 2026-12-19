// Execute PrimeRose31 and the actual prepare52 coroutine with deterministic
// engine/VM boundaries. The numbers below are delays, never predicted frame times.
namespace gear {
struct Input{int owner,head,body;float wait;int headLag,suitLag,oldIssue;};
constexpr Input inputs[]{
#include "TraceUnderTest.inc"
};
using Mask=std::uint32_t;
namespace SKSE::log{void info(auto&&...){}void warn(auto&&...){}}
namespace RE {
struct BGSBipedObjectForm{enum BipedObjectSlot:Mask{};};
struct TESObjectARMO{
    unsigned id;Mask mask;auto GetFormID(){return id;}
    struct Bits{Mask m;auto underlying(){return m;}};
    Bits GetSlotMask(){return {mask};}
    template<class T>T* As(){return this;}
};
struct Actor{
    std::array<TESObjectARMO*,32> items{};
    static Actor* GetSingleton(){static Actor player;return &player;}
    TESObjectARMO* GetWornArmor(BGSBipedObjectForm::BipedObjectSlot b){
        return items.at(std::countr_zero(unsigned(b)));
    }
};
using PlayerCharacter=Actor;struct SpellItem{};
}
using Player=RE::Actor;
namespace weilong { RE::TESObjectARMO* selected{}; static auto* selectedHead(){return selected;} }
using Forms=std::vector<RE::TESObjectARMO*>;
using Clock=std::chrono::steady_clock;
using Clock31=Clock;
double Ms31(Clock::time_point a,Clock::time_point b){return std::chrono::duration<double,std::milli>(b-a).count();}
double ms(Clock::time_point a){return Ms31(a,Clock::now());}
const char* trace="lab";
using Name=std::string_view;
struct Value{
    int v=0;bool valid=true;
    bool IsBool()const{return valid;}bool GetBool()const{return v!=0;}
    bool IsInt()const{return valid;}int GetSInt()const{return v;}
    bool await_ready()const noexcept{return true;}
    void await_suspend(std::coroutine_handle<>)const noexcept{}
    Value await_resume()const noexcept{return *this;}
};
struct Reply:Value{
    bool wait;
    bool await_ready()const noexcept{return !wait;}
};
using Task=playback::Task;
struct Job{
    int id=135,status=2;bool busy=true;
    Player* actor=Player::GetSingleton();int quest=1,owner=476,epoch=160,action=7,race=42,roseRevision=6,q=4;
    bool valid=true,rosePlayed=true,option=true,diagnostics=true,ledger=true,roseSkipTRX=false;
    int has=0,keep=0,revision=6,saveCalls=0,legacyCalls=0,equipCalls=0;
    bool off06=false,legacy=false,want=false,pending=false,unreadable=false,saveFailed=false;
    Forms roseSelected;
    RE::TESObjectARMO* reserved=nullptr;
    bool current()const{return valid;}
    bool flag(Name k)const{return k=="HenshinPenis"?want:ledger;}
    int integer(Name k)const{return k=="AWUWingID"?0:revision;}
    template<class T>T* prop(Name k){
        if constexpr(std::is_same_v<T,Player>)return actor;
        else if constexpr(std::is_same_v<T,RE::TESObjectARMO>)return k=="PSQSuccubusHorns"?roseSelected.at(0):k=="OrgSlot52"?reserved:nullptr;
        else return nullptr;
    }
    auto form(){return this;}
    Value global(Name n,Name f,Job* self,Name k,int v){
        CHECK(n=="StorageUtil"&&f=="SetIntValue"&&self==this&&k=="PSQ_StillEquipPenis");
        ++saveCalls;keep=v;return {v,!saveFailed};
    }
    Reply method(int z,Name f,Player* p,bool mode=false){
        CHECK(z==q&&p==actor);
        if(f=="RemoveLegacyFutaItems"){CHECK(!mode);++legacyCalls;return {{1},false};}
        CHECK(f=="EquipTRXFuta"&&mode);++equipCalls;return {{1},pending};
    }
};
namespace timeline49{std::mutex mutex;struct T{bool matches(int,int){return true;}double elapsed(){return 100.;}}run;}
namespace coronation{
using gear::trace;
rc::Dressing schedule;
rc::Director director;
float now{};
bool armed=true;
bool worthPreparing(Job&){return armed;}
bool stagePart(Job& j,unsigned form,unsigned slots,bool headOnly){
    const auto* proxy=weilong::selectedHead();
    return schedule.add(j.id,form,slots,proxy&&proxy->id==form?rc::crown:rc::adapter::bySlot(std::countr_zero(slots)),headOnly);
}
void armParts(Job&){schedule.arm(director,now);}
bool manual(const Job&){return true;}
int id(const Job& j){return j.owner;}
bool matches(int i){return i!=0;}
float actorMs(const Job&){return 0;}
void observeBatch(Job&){}
}
namespace externalFormCompat{bool SceneBlocked(Player*){return false;}}
struct Snapshot{int race=42,family=1;Forms parts;};
Snapshot snap;
Forms protectedItems;
std::vector<unsigned> writes;
std::set<unsigned> Convert(Forms list){std::set<unsigned> r;for(auto f:list)if(f)r.insert(f->id);return r;}
namespace execution21{
int EquipBatch(void*,Player* p,int,int,int,int,bool busy,bool main,bool,float,Forms batch,Forms protection,int,int){
    CHECK(busy&&!main&&protection==protectedItems);
    for(auto f:batch){
        if(p->items[std::countr_zero(f->mask)]==f)continue;
        for(unsigned i=0;i<32;++i)if(f->mask&rc::nth(i))p->items[i]=f;
        writes.push_back(f->id);
    }
    return 1;
}
}
namespace appearance22{
enum{stages31=7};
Job* active{};
Job* Find(int i){return active&&active->id==i?active:nullptr;}
struct SlotReads49{std::array<Value,3> values;};
enum class LegacySlot43{empty,present};
struct Inspection{LegacySlot43 state;};
Inspection InspectLegacy43(Job& j){return {j.legacy?LegacySlot43::present:LegacySlot43::empty};}
Snapshot* CurrentPlan31(Player*,int,int,int,bool){return &snap;}
Forms ReadProtectedArmor42(void*,Player*){return protectedItems;}
#include "CoronationLanes.inc"
}
Value readSlot(Job& j,const std::shared_ptr<appearance22::SlotReads49>& s){
    s->values[0]={j.has,!j.unreadable};s->values[1]={j.keep};s->values[2]={int(j.off06)};return {1};
}
using coronation::manual;
namespace tide52{inline Task enter(Job&){co_return 0;}}
Task joinDressing(Job&,unsigned m){CHECK(m==(4u|524288u));co_return 1;}
int IsUBEActor(void*,Player*){return 0;}
#include "PrepareUnderTest.inc"
void reset(){
    weilong::selected=nullptr;writes.clear();Player::GetSingleton()->items={};protectedItems.assign(13,nullptr);
    coronation::schedule={};coronation::director={};coronation::now=0;coronation::armed=true;
    appearance22::active=nullptr;
}
int issue(Job& j,float t){
    using namespace coronation;
    now=t;
    auto r=schedule.take(director,t);
    if(!r.form)return 0;
    return appearance22::IssueRose31(schedule.job,j.owner,j.epoch,r.form,r.slots,r.headOnly);
}
void run(){
    using appearance22::PrimeRose31;
    using Armor=RE::TESObjectARMO;
    for(auto [id,mask]:{std::pair{0x3000cc3bu,nth(24)|nth(25)},std::pair{0x3000cc3cu,nth(13)}}){
        reset();Job j;Armor horns{0x30009fad,nth(14)},accessory{id,mask},armor{0x30009f8f,4};
        j.roseSelected=snap.parts={&horns,&accessory,&armor};
        appearance22::active=&j;weilong::selected=&accessory;
        coronation::director.wave.mask=nth(rc::crown)|nth(rc::chest);
        CHECK(appearance22::PlanRose31(j,false,0,0,true)==1&&coronation::schedule.count==1);
        CHECK(coronation::schedule.rows[0].group==rc::chest);
        CHECK(PrimeRose31(j,false)==1&&coronation::schedule.count==3);
        reset();j.roseSelected=snap.parts={&horns,&accessory,&armor};
        appearance22::active=&j;weilong::selected=&accessory;
        coronation::director.wave.mask=nth(rc::crown)|nth(rc::chest);
        CHECK(PrimeRose31(j,true)==1&&coronation::schedule.count==2);
        CHECK(coronation::schedule.rows[1].group==rc::crown);
        CHECK(issue(j,2.10f)==1&&writes.size()==1);
        CHECK(!coronation::schedule.readyToConfirm(~0u,0));
        CHECK(issue(j,2.18f)==0);
        CHECK(issue(j,2.25f)==1&&writes.size()==2&&writes[1]==id);
        CHECK(!coronation::schedule.readyToConfirm(~0u,mask));
        CHECK(coronation::schedule.readyToConfirm(~0u,0));
        CHECK(PrimeRose31(j,false)==1&&coronation::schedule.count==3);
        CHECK(issue(j,3.5f)==1&&writes.size()==3&&writes.back()==armor.id);
        CHECK(!coronation::schedule.readyToConfirm(~0u,4));
        CHECK(coronation::schedule.readyToConfirm(~0u,0));
        reset();j.roseSelected=snap.parts={&horns,&accessory,&armor};
        appearance22::active=&j;weilong::selected=&accessory;protectedItems[0]=&accessory;
        CHECK(PrimeRose31(j,true)==1&&coronation::schedule.count==1);
    }
    reset();
    std::ofstream record("validation/gear-replay.tsv");
    record<<"owner\theadMs\tbodyMs\tproviderMs\tcheckedAfterMs\tformsBeforeCallback\twritesAfterFinal\n";
    for(auto row:inputs){
        reset();Job j;j.owner=row.owner;
        Armor head{0x30009fad,nth(14)},top{0x30009f8f,4},arm{0x30009f87,8},tail{0x30009f8b,nth(10)},shoe{0x30009f91,nth(7)};
        j.roseSelected=snap.parts={&head,&top,&arm,&tail,&shoe};
        appearance22::active=&j;
        coronation::now=row.head*.001f;
        CHECK(PrimeRose31(j,true)==1&&writes.empty());
        CHECK(issue(j,1.95f)==0&&writes.empty());
        CHECK(issue(j,1.96f)==1&&writes.size()==1&&writes[0]==head.id);
        coronation::now=row.body*.001f;
        CHECK(PrimeRose31(j,false)==1&&writes.size()==1);
        j.has=1;j.pending=true;
        auto op=prepare52(j);op.frame.resume();
        CHECK(!op.frame.done()&&j.equipCalls==1&&!j.roseSkipTRX&&writes.size()==1);
        CHECK(row.body<row.oldIssue&&row.head<row.body&&row.body+row.suitLag<4000);
        int t=row.body;
        for(;t<row.body+row.wait&&t<5700;t+=16)CHECK(issue(j,t*.001f)>=0);
        auto before=writes.size();
        op.frame.resume();
        CHECK(op.frame.done()&&op.await_resume()==1&&j.roseSkipTRX&&j.keep==1);
        for(;t<5700;t+=16)CHECK(issue(j,t*.001f)>=0);
        CHECK((writes==std::vector<unsigned>{head.id,top.id,arm.id,tail.id,shoe.id}));
        CHECK(!PrimeRose31(j,false)&&!coronation::schedule.pending());
        CHECK(execution21::EquipBatch(nullptr,j.actor,0,0,0,0,true,false,false,0,snap.parts,protectedItems,0,0)==1&&writes.size()==5);
        record<<j.owner<<'\t'<<row.head<<'\t'<<row.body<<'\t'<<row.wait<<'\t'<<row.body+row.wait<<'\t'<<before<<"\t0\n";
        reset();j.actor->items[22]=j.actor->items[3]=j.reserved=&arm;arm.mask|=rc::lanes::slot52;
        top.mask|=8;
        appearance22::active=&j;
        CHECK(PrimeRose31(j,false)==1&&writes.empty());
        for(int tick=0;tick<5500;tick+=16)CHECK(issue(j,tick*.001f)>=0);
        CHECK(writes.size()==3);
        CHECK(std::find(writes.begin(),writes.end(),top.id)==writes.end()&&j.actor->items[22]==&arm);
        reset();j.reserved=nullptr;arm.mask=8;top.mask=4;
        protectedItems[0]=&head;
        CHECK(!PrimeRose31(j,true)&&writes.empty());
        j.revision++;CHECK(!PrimeRose31(j,false)&&writes.empty());
        j.revision--;snap.parts.pop_back();CHECK(!PrimeRose31(j,false)&&writes.empty());
        j.valid=false;CHECK(PrimeRose31(j,true)==-1);
    }
    {Job j;j.want=true;j.off06=true;
     auto task=prepare52(j);task.frame.resume();
     CHECK(task.frame.done()&&task.await_resume()==1&&j.roseSkipTRX&&!j.equipCalls);}
    for(int has:{0,1,2})for(int keep:{-1,0,1})for(bool legacy:{true,false})for(bool want:{true,false}){
        Job j;j.has=has;j.keep=keep;j.legacy=legacy;j.want=want;
        auto task=prepare52(j);task.frame.resume();
        CHECK(task.frame.done()&&task.await_resume()==1&&j.roseSkipTRX&&j.keep==int(has==1));
        CHECK(j.legacyCalls==int(legacy)&&j.equipCalls==int(want||has==1)&&j.saveCalls==int(keep!=int(has==1)));
    }
    for(int i=0;i<4;++i){
        Job j;j.unreadable=i==0;j.saveFailed=i==1;j.has=1;j.pending=true;j.rosePlayed=i!=2;
        auto task=prepare52(j);task.frame.resume();
        if(i==3){CHECK(!task.frame.done());j.valid=false;task.frame.resume();}
        CHECK(task.frame.done()&&task.await_resume()==(i==3?-1:0)&&!j.roseSkipTRX&&!j.legacyCalls&&j.equipCalls==int(i==3));
    }
    reset();
}
}
