// Portable fixture for the unmodified Live / open / tick / gate / close functions.
// A monotonic clock and scripted callbacks replace Skyrim. Use the same suspension
// protocol as appearance22, never load PSQAppearance.dll into a test process.
namespace playback {
using PlayerRef=std::uint32_t;
using Form=std::uint32_t;
using Key=rc::Key;
struct Clock {
    using time_point=std::chrono::steady_clock::time_point;
    inline static time_point current;
    static time_point now(){return current;}
    static void advance(double s){current+=std::chrono::duration_cast<time_point::duration>(std::chrono::duration<double>(s));}
};
double ms(Clock::time_point t){return std::chrono::duration<double,std::milli>(Clock::now()-t).count();}
struct World{
    int owner=101,epoch=44;
    bool valid=true, third=true,alive=true,mounted=false,killing=false,combat=false,external=false,scene=false,air=false;
    bool root=true,free=false,paused=false,safe=true,loaded=true,canMount=true,canPrepare=true,canPlay=true,uninstall=false;
    bool recovery=false,skinBusy=false,canWarm=false;
    int warmCalls=0,faceChecks=0;
    int created=0,attached=0,marks=0,starts=0,audio=0,pausedAudio=0,leaves=0,culls=0,schedules=0,artFrames=0;
    int acknowledges=0,arrivals=0,replies=0,menu=0,stopped=0;
    unsigned rank=7,frame=0;
    std::uint64_t scheduled=0;
    int actor=0;
} w;
struct Node{Node* AsNode(){return this;}};
using AV=Node;
namespace RE{
struct TESForm{
    Form id=99;
    Form GetFormID(){return id;}
    template<class T>static T* LookupByID(Form){static T q;return w.loaded?&q:nullptr;}
};
struct TESQuest:TESForm{};
struct TESIdleForm:TESForm{};
struct TESGlobal:TESForm{float value=6;};
struct BSTimer{
    float realTimeDelta=.016f,delta=.016f;
    static BSTimer* GetSingleton(){static BSTimer time;return &time;}
};
struct PlayerCamera{
    static PlayerCamera* GetSingleton(){static PlayerCamera cam;return &cam;}
    bool IsInThirdPerson(){return w.third;}bool IsInFirstPerson(){return !w.third;}
    bool IsInFreeCameraMode(){return false;}
};
struct UI{
    bool IsMenuOpen(const char*){return false;}
    static UI* GetSingleton(){static UI ui;return &ui;}
    bool GameIsPaused(){return w.paused;}
};
}
struct Process{bool PlayIdle(void*,void*,void*){if(w.canPlay)w.starts++;return w.canPlay;}};
struct Player{
    RE::TESForm race{},cell{};
    Node node{};
    Process process;
    Process* currentProcess=&process;
    static Player* GetSingleton(){static Player player;return &player;}
    bool IsDead(){return !w.alive;}bool IsOnMount(){return w.mounted;}
    bool IsInKillMove(){return w.killing;}bool IsInCombat(){return w.combat;}
    bool Is3DLoaded(){return w.root;}RE::TESForm* GetParentCell(){return &cell;}
    RE::TESForm* GetRace(){return &race;}
    Player* AsActorState(){return this;}
    bool GetCharController(){return w.root;}
    bool IsInMidair(){return w.air;}
    bool IsFlying(){return w.air;}
    bool IsSwimming(){return false;}
    Player& GetActorRuntimeData(){return *this;}
    Node* Get3D(bool){return w.root?&node:nullptr;}
};
struct ScriptObject{explicit operator bool()const{return w.valid;}};
namespace RE {
struct RaceSexMenu{static constexpr auto MENU_NAME="RaceSex Menu";};
inline int MakeFunctionArguments(){return 0;}
namespace BSScript::Internal {
struct VirtualMachine{
    static VirtualMachine* GetSingleton(){static VirtualMachine vm;return &vm;}
    bool DispatchMethodCall(auto&&...){return false;}
};
}
}
struct FaceBoundary52{
    bool armed{};float settleAt=-1;
    static bool allowed(Player*){return true;}
    bool take(Player*){return armed=true;}
    void inspect(auto&&...){}
    void discard(){armed=false;}
};
struct FaceLayers52{static void checkpoint(Player*,Key,const FaceBoundary52&){++w.faceChecks;}};
struct LateFaceFixture{int window{};void begin(auto&&...){}void follow(auto&&...){}};
static LateFaceFixture lateFace52;
namespace skinCue52{
struct Identity{int direction;bool valid(){return true;}};
struct Receipt{Identity key{};int ticket{},stages{};};
Receipt finish(int,int){return {};}
Identity identity(auto*,Player*,int,int,int n){return {n};}
void arm(Identity){}
}
struct Canvas52{bool armed{};};
bool field(ScriptObject,std::string_view name){
    if(name=="AppearanceRecoveryInProgress")return w.recovery;
    if(name=="UninstallPrepared")return w.uninstall;
    return false;
}
int GuardTransformWrite(Player*,RE::TESQuest*,RE::TESForm*,int o,int e,bool,ScriptObject*){
    return w.valid&&o==w.owner&&e==w.epoch?1:-1;
}
namespace externalFormCompat{
    std::mutex stateMutex;
    struct Machine{bool isFree(int,int){return w.free;}}machine;
    bool IsExternalTransformRace(void*){return w.external;}
    bool SceneBlocked(void*){return w.scene;}
}
namespace external33{int Airborne(void*,void*){return w.air?1:0;}}
namespace galleryCompat{bool installed=true,active=false;void select(bool){w.menu++;}}
namespace timeline49{
    std::mutex mutex;
    struct Run{double acquireMs=6;bool matches(int,int){return true;}double elapsed(){return 11.;}}run;
}
namespace SKSE::log{
    template<class...Args>void info(const char*,Args&&...){}
    template<class...Args>void warn(const char*,Args&&...){}
}
constexpr auto trace="[lab]";
bool white=true,installed=true,ready=true;
void warm(){++w.warmCalls;ready=installed&&w.canWarm;}
struct Value{};
using Callback=std::shared_ptr<std::function<void(Value)>>;
#include "TaskUnderTest.inc"
struct Job{
    int owner=w.owner,epoch=w.epoch,id=453;
    bool roseReturn{},option=true,roseArmed=true,rosePlayed=false,roseDeferred=true;
    ScriptObject q;
    Player* actor=Player::GetSingleton();
    RE::TESQuest questValue;
    RE::TESQuest* quest=&questValue;
    RE::TESForm* race=actor->GetRace();
    Clock::time_point created=Clock::now();
    template<class T>T* prop(const char*){static T v;return &v;}
    bool flag(const char*){return !roseReturn;}
    bool current(){return w.valid&&owner==w.owner&&epoch==w.epoch;}
    bool waiting=false;
    struct Request{
        Job& j;
        std::function<bool(Callback&)> submit;
        bool await_ready(){return false;}
        bool await_suspend(std::coroutine_handle<>){
            Callback cb=std::make_shared<std::function<void(Value)>>([obj=&j](Value){obj->waiting=false;w.replies++;});
            j.waiting=true;CHECK(submit(cb));return true;
        }
        void await_resume(){}
    };
};
static Key id(const Job& j){return {j.owner,j.epoch};}
static std::uint64_t serial=0;
struct Pulse{
    void schedule(std::uint64_t n,bool){w.scheduled=n;++w.schedules;}
};
static Pulse& pulse(){static Pulse p;return p;}
struct Markers{
    std::uint64_t active{};
    bool arm(Player*,uint64_t n){active=n;++w.marks;return true;}
    void disarm(uint64_t n){if(active&&active==n){--w.marks;active=0;}}
    unsigned read(uint64_t){return 0;}
}markerSink;
struct Rosette{
    Canvas52 canvas;
    struct Silent {
        void validateInk(auto&&){}
        bool started[3]{};
        void pause(bool) {}
        void release() {}
        void stop(bool) {}
        void configure(Job&,int,bool) {}
    } aura;
    unsigned drawn{};std::array<float,6> aimZ{};float drawZ{};
    rc::adapter::Contacts contacts;
    float fit=1,floor=0,wristSpan=-1.f,wristHeight{};
    bool attached{};
    bool prepare(){++w.created;return w.canPrepare;}
    bool mount(Node* p){if(!p||!w.canMount)return false;if(!attached)++w.attached;attached=true;return true;}
    void detach(){if(attached)--w.attached;attached=false;}
    void draw(Player*,Node*,float t,unsigned mask,unsigned,unsigned,const auto&){
        ++w.artFrames;
        if(t<0){CHECK(mask==0);++w.acknowledges;}
    }
};
void reportBook(rc::model::Book*,Key){}
void forgetModels(){}
void warmModel(Key){}
rc::model::Book* identifyModels(Job&,const auto&){return nullptr;}
struct Wardrobe{bool wingSpell{};Canvas52* canvas{};
    rc::adapter::Plan policy{};
    rc::model::Book* recipe{};
    unsigned mask=63,seen=0,late=0,visible=0,bound=0,skips=0,rebuilds=0;
    std::array<float,6> firstLit{};
    std::unordered_set<unsigned> chosen,protectedIds;
    void report(Key,float){}
    bool safe{},stripIssued{},equipped{};
    struct Part{bool hidden,retired;std::shared_ptr<AV> geom;};
    std::vector<Part> leases;
    rc::Director director;
    rc::Dressing dressing;
    unsigned classify(unsigned,unsigned i){return rc::adapter::bySlot(i);}
    unsigned readyToShed(const rc::ShedWindow&)const{return 0;}
    bool deferPlans{};
    void configure(Job&,const auto&,const auto&){safe=w.safe;}
    void configureReturn(Job&){safe=w.safe;director.reverse=true;}
    void handover(AV*){}
    void release(){w.leaves=0;leases.clear();}
    void refresh(Player*,float t,Key,float=-1.f){
        w.leaves=2;
        if(stripIssued&&equipped){
            seen=mask;director.update(t,seen,visible);visible=0;
            for(unsigned i=0;i<6;++i)if(director.has(i)&&t>=director.contact[i]&&t<=director.shatter[i]+.12f)visible|=rc::nth(i);
            director.lit|=visible;
        }
    }
};
struct Audio{
    std::array<bool,18> started{};
    void play(Player*,unsigned i,const rc::Cue&,unsigned){CHECK(!started[i]);started[i]=true;++w.audio;}
    void pause(bool on){w.pausedAudio+=on?1:-1;}
    void detach(){++w.stopped;}
};
static void tick(std::uint64_t);
bool actualWing(Job&){return false;}
namespace appearance22 {
struct {std::atomic_int epoch{};} inkCycle;
std::function<int(int,int,int,unsigned,unsigned,bool)> issue;
static int ShedRose52(int,int,int,unsigned){CHECK(false);return -1;}
static int IssueRose31(int id,int owner,int epoch,unsigned form,unsigned slots,bool early){
    CHECK(issue);return issue(id,owner,epoch,form,slots,early);
}
}
void prepareReturn(Job& j,Wardrobe& suit,rc::Unweave&){suit.configureReturn(j);}
bool unwear(int,Key,rc::Unweave::Item){CHECK(false);return false;}
#include "RunUnderTest.inc"
void resetFixture(){
    reset();
    CHECK(w.attached==0&&w.marks==0&&w.leaves==0);
    w={};installed=true;ready=true;white=true;
    auto* p=Player::GetSingleton();p->race.id=49;p->cell.id=77;
}
void step(double dt){
    auto n=w.scheduled;
    Clock::advance(dt);tick(n);
}
bool begin(Job& j){
    RE::TESIdleForm idle;
    return open(j,&idle,{},{});
}
void verify(){
    // First manual cast before the renderer has warmed its templates.
    {
        resetFixture();Job j;ready=false;w.canWarm=true;
        acknowledge(j);
        CHECK(ready&&w.warmCalls==1&&live&&begin(j)&&w.starts==1);
        resetFixture();
    }
    for(int i=0;i<18;i++){
        resetFixture();Job j;
        switch(i){
        case 0:w.free=true;break;case 1:w.third=false;break;case 2:w.combat=true;break;
        case 3:w.air=true;break;case 4:w.scene=true;break;case 5:w.mounted=true;break;
        case 6:w.external=true;break;case 7:w.killing=true;break;case 8:w.alive=false;break;
        case 9:w.recovery=true;break;case 10:w.uninstall=true;break;case 11:w.paused=true;break;
        case 12:installed=false;break;case 13:ready=false;break;case 14:w.root=false;break;
        case 15:w.canPrepare=false;break;case 16:w.canMount=false;break;case 17:w.valid=false;break;
        }
        acknowledge(j);CHECK(!begin(j)&&!live&&!w.attached&&!w.audio&&!w.starts);
    }
    for(int i=0;i<3;i++){
        resetFixture();Job j;acknowledge(j);
        CHECK(live&&live->anticipating&&w.attached==1&&!w.audio&&!w.leaves&&!w.starts);
        if(i==0)w.canPlay=false;if(i==1)w.safe=false;if(i==2)w.third=false;
        CHECK(!begin(j));beforeStrip(j);
        CHECK(!live&&!w.attached&&!w.marks&&!w.audio&&!w.leaves&&w.menu==1);
    }
    for(int i=0;i<15;++i){
        resetFixture();Job j;acknowledge(j);
        const auto old=w.scheduled;
        for(int k=0;k<i;++k)step(.087);
        CHECK(begin(j)&&live&&w.attached==1&&w.marks==1&&w.audio==1);
        CHECK(w.scheduled!=old&&w.created==1);
        auto scheduled=w.schedules;tick(old);CHECK(w.schedules==scheduled);
        auto task=gate(j,1.225f);task.frame.resume();CHECK(j.waiting);
        switch(i){
        case 0:w.third=false;break;case 1:w.mounted=true;break;case 2:w.recovery=true;break;
        case 3:w.alive=false;break;case 4:w.uninstall=true;break;case 5:w.valid=false;break;
        case 6:++w.epoch;break;case 7:++w.owner;break;case 8:++j.actor->cell.id;break;
        case 9:++j.actor->race.id;break;case 10:w.combat=true;break;case 11:w.loaded=false;break;
        case 12:w.scene=true;break;case 13:w.air=true;break;case 14:w.killing=true;break;
        }
        for(unsigned f=0;f<8&&live;f++)step(1./60);
        CHECK(!live&&!w.attached&&!w.marks&&!w.leaves&&w.replies==1&&w.stopped==1);
        task.frame.resume();CHECK(task.frame.done()&&task.await_resume()==(j.current()?1:-1));
    }
    for(double fps:{24.,30.,60.,144.}){
        resetFixture();Job j;acknowledge(j);
        for(int frame=0;frame<65;frame++)step(1./fps);
        CHECK(w.acknowledges==66&&!w.audio&&!w.starts&&!w.leaves);
        CHECK(begin(j)&&w.starts==1&&w.created==1);
        auto held=gate(j,1.225f);held.frame.resume();CHECK(j.waiting);
        w.paused=true;step(10);step(1);CHECK(w.pausedAudio==1&&live->session.t==0&&w.audio==1);
        w.paused=false;step(4);CHECK(!w.pausedAudio&&live->session.t==0);
        for(int f=0;f<int(2*fps)&&j.waiting;f++)step(1./fps);
        CHECK(!j.waiting&&w.replies==1&&live->session.t>=1.225f);
        held.frame.resume();CHECK(held.frame.done()&&held.await_resume()==1);
        beforeStrip(j);CHECK(!j.roseDeferred&&w.menu==1);
        w.root=false;step(1./fps);CHECK(!w.attached&&!w.leaves);
        w.root=true;step(1./fps);observeBatch(j);handover(nullptr);observeGear(j);CHECK(w.attached==1&&live->suit.equipped);
        auto end=gate(j,rc::finish);end.frame.resume();CHECK(j.waiting);
        for(int f=0;f<int(6*fps)&&live;f++){
            step(1./fps);
            if(live&&live->session.t>4.2f)CHECK(live->lit==rc::all);
        }
        CHECK(!live&&w.replies==2&&w.audio==18&&!w.leaves&&!w.attached&&!w.marks);
        end.frame.resume();CHECK(end.frame.done()&&end.await_resume()==1);
    }
    resetFixture();Job j;acknowledge(j);CHECK(begin(j));
    auto task=gate(j,rc::finish);task.frame.resume();CHECK(j.waiting);
    const auto n=w.scheduled;reset();CHECK(w.replies==0&&!w.leaves&&!w.marks&&!w.attached);
    ++w.epoch;Job later;acknowledge(later);CHECK(begin(later));
    tick(n);cancel(j.owner,j.epoch,"late cleanup");CHECK(matches(id(later)));
    CHECK(!protectedByRose(nullptr));
    resetFixture();
}
}
