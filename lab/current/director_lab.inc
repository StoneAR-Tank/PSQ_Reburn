// Compile the production draw and suspend/resume code directly. The lab's
// only substitutes are ephemeral objects standing in for the game and VM.
namespace lab {
using Clock=std::chrono::steady_clock;
using Name=std::string;
using ScriptObject=int;
static double ms(Clock::time_point start){
    return std::chrono::duration<double,std::milli>(Clock::now()-start).count();
}
struct Key{int owner{},epoch{};bool operator==(const Key&)const=default;};
struct Value {
    std::string text;
    float number{};
    std::vector<Value>* list{};
    bool IsFloat()const{return true;}
    float GetFloat()const{return number;}
    bool IsArray()const{return list!=nullptr;}
    auto* GetArray()const{return list;}
    bool IsString()const{return !text.empty();}
    std::string_view GetString()const{return text;}
};
struct AV;
struct Node;
struct Player;
template<class T>struct Ref{
    T* p{};
    explicit operator bool()const{return p;}
    void reset(T* ptr){p=ptr;}
    T* get()const{return p;}
    T* operator->()const{return p;}
};
namespace SKSE::log{
template<class...T>void info(T&&...){}
template<class...T>void warn(T&&...){}
}
namespace RE{
using FormID=unsigned;
enum class SEX{kFemale,kMale};
namespace SEXES{constexpr int kFemale=1;}
struct NiUpdateData{};
struct NiExtraData{std::string name="BODYTRI";};
struct NiStringExtraData:NiExtraData{const char* value="PSQ\\SmoothMorph\\RoyalCurve.tri";};
namespace BSScript{
    struct IStackCallbackFunctor{
        virtual ~IStackCallbackFunctor()=default;
        virtual void operator()(Value)=0;
        virtual void SetObject(const ScriptObject&)=0;
    };
}
struct RaceSexMenu{static constexpr int MENU_NAME=1;};
struct UI{
    static UI* GetSingleton(){static UI mock;return &mock;}
    bool open{};
    bool IsMenuOpen(int)const{return open;}
};
struct TESObjectARMO{
    unsigned GetFormID() const{return 0x777;}
    template<class T>T* As(){return this;}
};
using PlayerCharacter=Player;
struct BSResource{enum class ErrorCode{kNone};};
struct BSModelDB{static BSResource::ErrorCode Demand(const char*,Ref<Node>&,int);};
}
using Callback=std::shared_ptr<RE::BSScript::IStackCallbackFunctor>;
template<class T>T netimmerse_cast(RE::NiExtraData* d){return static_cast<T>(d);}
struct AV{
    struct {float scale=1.f;}local;
    Name name;
    std::vector<RE::NiExtraData*> extras;
    std::vector<Ref<AV>> children;
    struct Geo{unsigned vertexCount{},triangleCount{};} geo;
    unsigned updates{};
    AV()=default;
    AV(std::string n,unsigned v,unsigned t):name(std::move(n)),geo{v,t}{}
    const Geo& GetTrishapeRuntimeData(){return geo;}
    auto& GetChildren(){return children;}
    AV* AsTriShape(){return geo.vertexCount?this:nullptr;}
    AV* AsNode(){return !geo.vertexCount?this:nullptr;}
    RE::NiExtraData* GetExtraData(const Name& key){for(auto* e:extras)if(e->name==key)return e;return nullptr;}
    bool HasExtraData(const Name& key){return GetExtraData(key)!=nullptr;}
    unsigned GetExtraDataSize(){return unsigned(extras.size());}
    auto* GetExtraDataAt(unsigned i){return extras.at(i);}
    bool AddExtraData(RE::NiExtraData* d){extras.push_back(d);return true;}
    void RemoveExtraDataAt(unsigned i){extras.erase(extras.begin()+i);}
    AV* GetObjectByName(const Name& key){
        if(key==name)return this;
        for(auto& c:children)if(c&&c->name==key)return c.get();
        return nullptr;
    }
    void Update(RE::NiUpdateData){updates++;}
};
struct Node:AV{};
RE::BSResource::ErrorCode RE::BSModelDB::Demand(const char*,Ref<Node>& arg,int){
    static Node donor;
    static RE::NiStringExtraData record;
    donor.extras={&record};arg.reset(&donor);return RE::BSResource::ErrorCode::kNone;
}
struct Model{
    std::string path=R"(armor\aokili\ShatteredRoyalArmor\Cuirass_1.nif)";
    const char* GetModel(){return path.c_str();}
};
struct Addon{Model bipedModels[2];};
struct Part{RE::TESObjectARMO* item{};Addon* addon{};Model* part{};Ref<AV> partClone;};
struct Biped{std::array<Part,32> objects{};};
struct Base{
    unsigned id=7;float weight=72;
    RE::SEX GetSex()const{return RE::SEX::kFemale;}
    float GetWeight()const{return weight;}
    unsigned GetFormID()const{return id;}
};
struct Player:Actor{
    static inline Player* current;
    static Player* GetSingleton(){return current;}
    Node* graph{};
    Biped rig{};
    Base base;
    RE::TESObjectARMO skin;
    bool Is3DLoaded()const{return graph;}
    Base* GetActorBase(){return &base;}
    Node* Get3D(bool first){require(!first);return graph;}
    RE::TESObjectARMO* GetSkin(){return &skin;}
    Biped* rigView{};
    Biped*& GetBiped(bool first){require(!first);rigView=&rig;return rigView;}
    int GetRace(){return 1;}
};
namespace morphRace50 {
struct Capture{m::Snapshot snapshot;};
struct Body:Fake{
    void VisitMorphValues(Player*,Capture& dest){dest.snapshot=capture();}
    unsigned paints{},attached{};
    void ApplyBodyMorphs(Player* p,bool defer){
        paints++;
        auto obj=p->rig.objects[2].partClone;
        if(obj&&obj->HasExtraData("BODYTRI"))++attached;
        Fake::ApplyBodyMorphs(p,defer);
    }
};
static Body* api{};
}
namespace external33 {
inline int level=4;
bool HasResource(const char*){return true;}
bool HasNiOverride(void*){return true;}
int BodyCandidate(void*){return level;}
}
namespace appearance22 {
constexpr int stages31=10;
constexpr std::array scaleNodes41{"NPC","NPC L Butt","NPC R Butt"};
namespace transformBreastScale{
std::atomic<int> percent{115};
constexpr std::array names{"NPC L PreBreast","NPC R PreBreast"};
}
}
struct Vars{
    std::map<std::string,Value> data;
    Value* GetVariable(const char* key){auto it=data.find(key);return it==data.end()?nullptr:&it->second;}
};
struct Wake final:RE::BSScript::IStackCallbackFunctor{
    unsigned* count{};
    explicit Wake(unsigned* c):count(c){}
    void operator()(Value)override{++*count;}
    void SetObject(const ScriptObject&)override{}
};
struct Job{
    int owner=13,epoch=99,race=1,action=appearance22::stages31,observedRequest=1,roseFamily=0,morphTicket50=0;
    bool option=true,rosePlayed=true,valid=true;
    Player* actor{};
    Vars* q{};
    Name preset;
    std::map<std::string,bool> flags;
    std::map<std::string,int> ints;
    std::map<std::string,float> old;
    std::vector<std::pair<Callback,float>> queued;
    unsigned signals{};
    bool current()const{return valid;}
    Value& field(const char* n)const{return q->data.at(n);}
    Player* ref()const{return actor;}
    bool flag(const char* name){return flags[name];}
    int integer(const char* name){return ints[name];}
    struct ScaleRequest{
        Job& j;float val;
        bool submit(Callback& cb){j.queued.emplace_back(cb,val);return true;}
    };
    ScaleRequest global(Name,Name fn,Player* p,bool first,bool female,Name bone,Name key){
        require(p==actor&&!first&&female&&fn=="GetNodeTransformScale");
        require(key==(bone.contains("Breast")?"PSQ_TransformBreastScale":"PSQ"));
        return {*this,old[bone]};
    }
    void respond(){for(auto&[fn,v]:queued)(*fn)(Value{"",v});queued.clear();}
    struct Request{
        Job& j;std::function<bool(Callback&)> submit;
        bool await_ready()const noexcept{return false;}
        bool await_suspend(std::coroutine_handle<>){
            Callback cb(new Wake(&j.signals));
            return submit(cb);
        }
        Value await_resume(){return {};}
    };
};
struct Task{
    struct promise_type {
        int result=0;
        auto get_return_object(){return Task{std::coroutine_handle<promise_type>::from_promise(*this)};}
        std::suspend_never initial_suspend(){return {};}
        std::suspend_always final_suspend()noexcept{return {};}
        void return_value(int value){result=value;}
        void unhandled_exception(){std::terminate();}
    };
    std::coroutine_handle<promise_type> h;
    Task(std::coroutine_handle<promise_type> x):h(x){}
    Task(const Task&)=delete;
    Task(Task&& other)noexcept:h(std::exchange(other.h,{})){}
    ~Task(){if(h)h.destroy();}
    bool done(){return h.done();}
    int get(){require(done());return h.promise().result;}
    void resume(){require(!done());h.resume();}
};
static int preserve=0;
namespace morph54 {static std::atomic<unsigned> outfitRevision50{};}
#include "MorphPerformance50.inc"
static int policy(Job*,int kind){require(kind==2);return preserve;}
struct Run{
    MorphPerformance50 morph;
    Key key{13,99};
    bool anticipating{},reversing{};
    struct{float local{};}timing;
};
static Run* live;
static Key id(const Job& j){return {j.owner,j.epoch};}
static bool matches(Key k){return live&&live->key==k;}
#include "MorphBoundary50.inc"
struct Skeleton{
    Node root;
    AV scales[5];
    Skeleton(){
        for(unsigned i=0;i<5;++i){scales[i].name=MorphPerformance50::bones[i];root.children.push_back({&scales[i]});}
    }
};
struct Case{
    Player p;
    Skeleton a,b;
    Addon addon;
    RE::TESObjectARMO armor;
    Node plate;
    RE::NiExtraData unrelated{"SMP"};
    AV meshes[5]{{"3BA1",17346,33576},{"Chains_32",2427,2808},{"Cuirass_32",12540,19354},{"Sleeves_32",3321,6400},{"Cuirass_Col",63,72}};
    Job j;
    Run run;
    Vars vars;
    std::vector<Value> ids;
    morphRace50::Body body;
    m::Values from,to;
    std::array<float,5> natural{.95f,.93f,.93f,1.025f,1.025f},preset{1.12f,.97f,.97f,1.15f,1.15f};
    void wear(){p.rig.objects[2]={&armor,&addon,nullptr,{&plate}};}
    void change(bool transformed,Skeleton& skel){
        for(unsigned i=0;i<5;++i)skel.scales[i].local.scale=natural[i]*(transformed?preset[i]:1.f);
    }
    Case(bool reverse=false){
        external33::level=4;
        preserve=0;
        live=&run;p.current=&p;p.graph=&a.root;morphRace50::api=&body;
        royal50::warm();
        for(auto& item:meshes)plate.children.push_back({&item});
        plate.extras={&unrelated};
        j.actor=&p;j.q=&vars;j.option=!reverse;run.reversing=reverse;
        j.preset=reverse?"":"BONOBODY SE ver.3.xml\x1f" "BONOBODY SE ver.3";
        ids.push_back(Value{j.preset});
        vars.data["BCNGSelectedPresetId"].text=j.preset;
        vars.data["BCNGBodyPresetIds"].list=&ids;
        vars.data["SuccubusHeight"].number=reverse?1.31f:preset[0]; // changed menu value on exit
        vars.data["SuccubusButt"].number=preset[1];
        j.flags={{"HenshinBody",true},{"EnableHeightChangeSuccubus",true},{"EnableButtChangeSuccubus",true},
           {"TransformBodyCatalogReady",true},{"IsHenshined",true}};
        j.ints={{"BCNGBodyRequest",0},{"SuccubusBodySelection",1},{"TransformPresetCatalogVersion",2}};
        for(unsigned i=0;i<5;++i)j.old[MorphPerformance50::bones[i]]=reverse?preset[i]:1.f;
        const fs::path studio("Data/CalienteTools/BodySlide/SliderPresets");
        to=*m::readPreset(studio,{"BONOBODY SE ver.3.xml","BONOBODY SE ver.3"},p.base.weight,false);
        from=*m::readPreset(studio,{"Yarin8 no v2 Muscle.xml","Yarin 8 no v2 Muscle"},p.base.weight,false);
        for(auto&[n,v]:from)body.SetMorph(&p,n.c_str(),"BodyChangeNG",v);
        body.SetMorph(&p,"Custom","SLIF",.31f);
        change(reverse,a);
        if(reverse)apply(true);else wear();
    }
    void apply(bool enabled){
        auto gate=[](){return true;};
        auto refresh=[&](){body.ApplyBodyMorphs(&p,false);};
        if(enabled){
            auto deltas=bc::Deltas(bc::Values(to.begin(),to.end()),bc::Values(from.begin(),from.end()));
            require(bc::Apply(body,&p,deltas,gate,refresh)==bc::applied);
        }else require(bc::Clear(body,&p,gate,refresh)==bc::cleared);
    }
    void begin(){
        run.morph.begin(j,&p,&a.root,!j.option);
        j.respond();
    }
    void frame(float t){
        run.timing.local=t;
        run.morph.frame(&p,p.graph,t);
        require(!body.HasBodyMorphKey(&p,m::renderKey));
        require(!body.HasBodyMorphName(&p,m::probeName));
        require(plate.extras.size()==1&&plate.extras[0]==&unrelated);
        same(body.GetMorph(&p,"Custom","SLIF"),.31f);
    }
    ~Case(){live=nullptr;Player::current=nullptr;morphRace50::api=nullptr;lateBody50.reset();}
};
void labNormal(bool reverse,int fps,int late,bool slowRemoval=false){
    Case c(reverse);
    auto& j=c.j;auto& d=c.run.morph;
    c.begin();require(d.admit.active&&d.activeScale);
    require(parkable50(j,j.option,j.preset));
    auto req=bodyWindow50(j);
    require(!req.done());
    const float duration=reverse?2.55f:6.2f;
    bool switched=false,done=false;
    for(int n=0;n<=std::ceil(duration*fps);++n){
        const float seconds=float(n)/fps;
        if(!switched&&seconds>=(reverse?.85f:slowRemoval?1.34f:1.15f)){
            c.change(false,c.b);
            if(!d.pose[0].started)c.change(reverse,c.b);
            c.p.graph=&c.b.root;switched=true;
            if(reverse)c.wear();else c.p.rig.objects[2]={};
        }
        if(!d.pose[0].started&&seconds>=(reverse?.32f:3.57f)){
            scaleEdge50(j,false);c.change(!reverse,switched?c.b:c.a);scaleEdge50(j,true);
        }
        c.frame(seconds);
        auto roots18=d.rootUpdates;
        auto count=d.rate.samples;
        if(n==int(fps*(reverse?1.60f:1.50f))){
            morph54::outfitRevision50.fetch_add(1);
            d.rebind(&c.p,c.p.graph,seconds);
            require(d.rate.samples==count+1);
            ++count;
        }
        d.rebind(&c.p,c.p.graph,seconds);
        require(d.rate.samples==count);
        require(d.rootUpdates==roots18&&d.stackedUpdates==0);
        auto w=m::timing(reverse);
        if(seconds<w.shape.end)require(j.signals==0);
        if(j.signals&&!req.done()){
            require(seconds>=w.shape.end);
            req.resume();
            require(req.get()==1);
        }
        if(!done&&late==0&&seconds>=w.shape.end+.08f){
            c.apply(!reverse);done=true;
        }
        for(unsigned i=0;i<5;++i){
            const auto val=(i?w.shape:w.height).at(seconds);
            const auto truth=c.natural[i]*m::blend(1.f,c.preset[i],reverse?1.f-val:val);
            same((switched?c.b:c.a).scales[i].local.scale,truth);
        }
    }
    require(j.signals==1&&d.admit.submitted&&req.done()&&d.deferrals==1);
    const auto interval=m::timing(reverse).shape;
    const unsigned minDraws=unsigned((interval.end-interval.begin)*std::min(fps,30));
    if(d.rate.samples<minDraws+1||d.rate.previous!=1||d.rate.rebound<2)
        std::printf("rate reverse=%d fps=%d actual=%u goal=%u final=%f rebound=%u\n",int(reverse),fps,d.rate.samples,minDraws+1,d.rate.previous,d.rate.rebound);
    require(d.rate.samples>=minDraws+1&&minDraws>=5&&d.rate.previous==1&&d.rate.rebound>=2);
    if(late==0)std::printf("G018 reverse=%d fps=%d samples=%u calls=%u roots=%u stacked=%u\n",int(reverse),fps,unsigned(d.rate.samples),d.nodeCalls,d.rootUpdates,d.stackedUpdates);
    // The outgoing outfit is normally gone before the first body sample.
    // A late detach and a returning outfit must exercise the temporary TRI.
    require((c.body.attached>0)==(reverse||slowRemoval));
    require(c.body.attached==d.royalSamples);
    d.end(c.run.key,false,true,duration);
    require(bool(lateBody50)==bool(late));
    const auto paints=c.body.paints;
    if(late){
        reconcile50({5,99});require(lateBody50&&c.body.paints==paints);
        if(late==1)c.apply(!reverse);
        reconcile50(c.run.key);require(!lateBody50);
        require(c.body.paints==paints+1);
    }else require(d.admit.accepted);
    require(!c.body.HasBodyMorphKey(&c.p,m::renderKey));
    require(c.body.HasBodyMorphKey(&c.p,m::providerKey)==(late==2?reverse:!reverse));
}
void interrupts(){
    for(int mode=0;mode<8;++mode){
        Case c;auto& j=c.j;auto& d=c.run.morph;
        c.begin();require(parkable50(j,true,j.preset));
        auto r=bodyWindow50(j);
        c.frame(1.43f);require(d.rate.samples==1);
        if(mode==0)j.valid=false;
        if(mode==1)j.flags["UninstallPrepared"]=true;
        if(mode==2)j.flags["HenshinBody"]=false;
        if(mode==3)j.q->data["BCNGSelectedPresetId"].text="changed";
        if(mode==4)j.race=2;
        if(mode==5)j.flags["UninstallCleanupBusy"]=true;
        if(mode==6){dispatchResult50(j,false);c.frame(1.5f);require(!d.visibleSample&&d.admit.failed);}
        bool world=mode==7;
        d.end(c.run.key,true,!world,1.6f);
        require(!lateBody50);
        if(world){require(j.signals==0);continue;}
        require(j.signals==1);r.resume();
        if(mode<6)require(r.get()==-1);
        same(c.a.scales[0].local.scale,c.natural[0]);
        require(!c.body.HasBodyMorphKey(&c.p,m::renderKey));
        for(auto&[n,v]:c.from)same(c.body.drawn[n],v);
    }
    for(int reason=0;reason<8;++reason){
        Case c;
        if(reason==0)c.j.flags["HenshinBody"]=false;
        if(reason==1)c.ids[0].text="wrong";
        if(reason==2)c.j.ints["SuccubusBodySelection"]=0;
        if(reason==3)c.j.ints["BCNGBodyRequest"]=9;
        if(reason==4)c.body.average=true;
        if(reason==5)external33::level=2;
        if(reason==6)preserve=1;
        if(reason==7)c.body.SetMorph(&c.p,"Waist","BodyChangeNGPreview",.5f);
        c.begin();c.frame(2.27f);
        require(!c.run.morph.admit.active&&c.run.morph.pose[0].samples>0);
        require(!parkable50(c.j,true,c.j.preset)&&c.body.paints==0);
        auto req=bodyWindow50(c.j);require(req.done()&&req.get()==1);
        c.run.morph.end(c.run.key,true,true,2.3f);
        same(c.a.scales[0].local.scale,c.natural[0]);
    }
    for(int scenario=0;scenario<6;++scenario){
        Case c;auto& d=c.run.morph;
        if(scenario==0)c.meshes[2].geo.vertexCount++;
        if(scenario==1)c.addon.bipedModels[1].path="Armor\\other\\Cuirass_1.nif";
        RE::NiStringExtraData existing;
        if(scenario==2)c.meshes[0].extras.push_back(&existing);
        if(scenario==3)c.p.rig.objects[2].item=c.p.GetSkin();
        if(scenario==4)c.plate.children.pop_back();
        if(scenario==5)c.plate.children[1]=c.plate.children[0];
        c.begin();c.frame(1.50f);
        require(d.royalSamples==(scenario==4?1u:0u));
        const bool safe=scenario==2||scenario==3||scenario==4;
        require(d.safePreview==safe);
        c.body.throws=true;c.frame(1.6f);require(safe?d.admit.failed:!d.visibleSample);
        c.body.throws=false;c.frame(1.7f);require(!d.visibleSample);
        d.end(c.run.key,true,true,2.f);
    }
    Case c;
    c.j.flags["EnableHeightChangeSuccubus"]=false;
    c.begin();c.frame(1.9f);
    require(!c.run.morph.pose[0].ready&&c.run.morph.rate.samples);
    same(c.a.scales[0].local.scale,c.natural[0]);
    c.p.base.weight=33;c.frame(2.1f);
    require(c.run.morph.admit.failed&&!c.run.morph.visibleSample);
}
void testAll(){
    auto cwd=fs::current_path();
    auto studio=cwd/"validation/fixtures/presets";
    auto dir=cwd/"validation/director";
    auto data=dir/"Data/CalienteTools/BodySlide/SliderPresets";
    fs::create_directories(data);
    for(auto name:{"Yarin8 no v2 Muscle.xml","BONOBODY SE ver.3.xml"})
        fs::copy_file(studio/name,data/name,fs::copy_options::overwrite_existing);
    fs::current_path(dir);
    for(bool reverse:{false,true})for(int fps:{15,30,60,90,144})for(int late:{0,1,2})
    {
        labNormal(reverse,fps,late);
        if(!reverse)labNormal(false,fps,late,true);
    }
    interrupts();
    fs::current_path(cwd);
}
} // namespace lab
