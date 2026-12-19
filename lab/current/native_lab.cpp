#include <atomic>
// Test build: actual provider batching, TRX and withdrawal code with fake
// inventory/StorageUtil/VM. No imports from the game, DLL or scripts.
#include <algorithm>
#include <array>
#include <map>
#include <set>
#include <vector>
#include <deque>
#include <memory>
#include <mutex>
#include <chrono>
#include <coroutine>
#include <string>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <cstdint>
#include <thread>
#include "Coronation.h"
#define CHECK(x) do{if(!(x))throw std::runtime_error(std::string("line ")+std::to_string(__LINE__)+" "+#x);}while(false)
namespace rc=psq::coronation;
using String=std::string;
using ScriptObject=int;
struct Value{
    enum Kind{bad,object,number,flag,dec}kind=bad;
    void* ptr{};int i{};float f{};
    bool IsInt()const{return kind==number;}int GetSInt()const{return i;}
    bool IsBool()const{return kind==flag;}bool GetBool()const{return i!=0;}
    bool IsFloat()const{return kind==dec;}float GetFloat()const{return f;}
    bool IsObject()const{return kind==object;}bool IsNoneObject()const{return kind==object&&!ptr;}
    int GetObject()const{return ptr?2:0;}
    template<class T>T Unpack()const{
        if constexpr(std::is_pointer_v<T>)return static_cast<T>(ptr);
        else return *static_cast<T*>(ptr);
    }
    static Value obj(void* p){return {object,p};}
    static Value integer(int n){return {number,nullptr,n};}
    static Value boolean(bool b){return {flag,nullptr,int(b)};}
    static Value scale(float f){return {dec,nullptr,0,f};}
};
namespace SKSE::log {void info(auto&&...){}void warn(auto&&...){}}
namespace RE{
struct BSScript{
    struct IStackCallbackFunctor{virtual void operator()(Value)=0;virtual void SetObject(const ScriptObject&)=0;virtual ~IStackCallbackFunctor()=default;};
};
enum class SEX{kFemale,kMale};enum class ITEM_REMOVE_REASON{kRemove};
struct BGSBipedObjectForm{enum BipedObjectSlot:unsigned{kModPelvisSecondary=1u<<22};};
using BIPED_MODEL=BGSBipedObjectForm;
struct TESForm{
    unsigned id{},slots{};
    template<class T>T* As(){return static_cast<T*>(this);}
    template<class T>static T* LookupByID(unsigned form);
    unsigned GetFormID(){return id;}
    struct Mask{unsigned slots;unsigned underlying()const{return slots;}};
    Mask GetSlotMask()const{return {slots};}
};
using TESObjectARMO=TESForm;
struct TESRace:TESForm{};
struct SpellItem:TESForm{};
struct BGSListForm:TESForm{
    std::vector<TESForm*> forms;
    bool HasForm(TESForm* f){return std::find(forms.begin(),forms.end(),f)!=forms.end();}
};
constexpr unsigned slot52=1u<<22;
TESForm regular{224269,slot52},heavy{224265,slot52},lite{224267,slot52},old{111,slot52},borrowed{112,slot52},
    gt{2074,4},top{113,4},pants{114,524288},ube{115,slot52},cap{116,1},hands{117,8},foot{118,128};
TESRace race{42};SpellItem power{};
std::array allForms{&regular,&heavy,&lite,&old,&borrowed,&gt,&top,&pants,&ube,&cap,&hands,&foot};
template<class T>T* TESForm::LookupByID(unsigned form){for(auto* a:allForms)if(a->id==form)return a;return nullptr;}
struct Actor:TESForm{
    SEX sex=SEX::kFemale;
    std::map<TESForm*,int> qty;std::set<TESForm*> clothes;
    int grants{},takes{},equips{},unwears{};
    bool allow=true,hasPower=false;
    SEX GetSex()const{return sex;}Actor* GetActorBase(){return this;}
    bool HasSpell(SpellItem*){return hasPower;}void RemoveSpell(SpellItem*){hasPower=false;}
    auto GetRace(){return &race;}
    TESForm* GetWornArmor(unsigned form){for(auto* a:clothes)if(a->id==form)return a;return nullptr;}
    TESForm* GetWornArmor(BGSBipedObjectForm::BipedObjectSlot slot){for(auto* a:clothes)if(a->slots&unsigned(slot))return a;return nullptr;}
    void AddObjectToContainer(TESForm* a,void*,int n,void*){qty[a]+=n;grants+=n;}
    void RemoveItem(TESForm* a,int n,ITEM_REMOVE_REASON,void*,void*){CHECK(qty[a]>=n);qty[a]-=n;takes+=n;clothes.erase(a);}
    bool Is3DLoaded(){return true;}Actor* Get3D(bool){return this;}
    bool GetObjectByName(String){return true;}
    static Actor* GetSingleton(){static Actor actor;return &actor;}
    TESForm* GetSkin(){return nullptr;}
};
using PlayerCharacter=Actor;
struct TESDataHandler{
    bool support=true,legacy=false;
    static TESDataHandler* GetSingleton(){static TESDataHandler d;return &d;}
    template<class T>T* LookupForm(unsigned k,String file){
        if(file=="HDT SMP Object - Simple.esp"&&(k==2053||k==2080||k==2074))return &gt;
        if(file!="SOS - TRX - Futanari Addon.esp"||!support)return nullptr;
        if(k==(legacy?2114u:224269u))return &regular;
        if(k==(legacy?2112u:224267u))return &lite;
        if(k==(legacy?2110u:224265u))return &heavy;
        return nullptr;
    }
};
struct ActorEquipManager{
    static ActorEquipManager* GetSingleton(){static ActorEquipManager m;return &m;}
    void EquipObject(Actor* p,TESForm* a,void*,int,void*,bool,bool,bool,bool){
        CHECK(p->qty[a]>0);++p->equips;
        if(!p->allow)return;
        std::erase_if(p->clothes,[a](auto* other){return (other->slots&a->slots)!=0;});p->clothes.insert(a);
    }
    bool UnequipObject(Actor* p,TESForm* a,void*,int,void*,bool,bool,bool,bool){
        ++p->unwears;return p->allow&&bool(p->clothes.erase(a));
    }
};
}
bool assets=true;int kind{};
namespace outfitPlanner28{bool Loaded(RE::TESDataHandler&,String){return true;}}
namespace external33{bool HasResource(String){return assets;}bool HasNiOverride(void*){return true;}}
namespace ubeFuta{RE::TESForm* Resolve(void*,RE::Actor*){return assets?&RE::ube:nullptr;}}
int IsUBEActor(void*,RE::Actor*){return kind;}
auto ReadArmorState(void*,RE::Actor* p,RE::TESForm* a){
    return std::vector<int>{p->qty[a],int(p->clothes.contains(a))};
}
using Callback=std::shared_ptr<RE::BSScript::IStackCallbackFunctor>;
namespace appearance22{
using Forms=std::vector<RE::TESForm*>;
using SlotClock49=std::chrono::steady_clock;
double SlotMs49(auto a,auto b){return std::chrono::duration<double,std::milli>(b-a).count();}
#include "TaskUnderTest.inc"
struct Ticket:RE::BSScript::IStackCallbackFunctor{
    int* log;
    std::function<void(Value)> cb;
    Ticket(int& i,std::function<void(Value)> f):log(&i),cb(f){}
    void SetObject(const ScriptObject&)override{}
    void operator()(Value v)override{++*log;if(cb)cb(v);}
};
enum {stages31=10};
struct Job{
    int owner=485,epoch=162,serial{},id=5,status=2,action=stages31,q=1;
    bool option=true,busy=true,roseReturn{},rosePlayed=true,valid=true,diagnostics=true,sl=true;
    RE::Actor* actor=RE::Actor::GetSingleton();RE::TESRace* race=&RE::race;
    RE::BGSListForm original;
    Forms ledger,pending;std::vector<int> baseline,added;
    std::map<String,bool> flags{{"HenshinPenis",true},{"IsHenshined",true},{"TransformInventoryLedgerReady",true},{"AppearanceSnapshotReady",true}};
    std::map<String,RE::TESForm*> properties{{"PlayerSuccubusSchlong",&RE::regular}};
    std::map<String,Value> data;
    std::map<String,int> counts;
    String fail;
    int gender=1;
    bool current() const{return valid;}
    int integer(String)const{return option?1:2;}
    bool flag(String k)const{return flags.contains(k)&&flags.at(k);}
    template<class T>T* prop(String k)const{
        if constexpr(std::is_same_v<T,RE::Actor>)return actor;
        else if constexpr(std::is_same_v<T,RE::TESRace>)return race;
        else if constexpr(std::is_same_v<T,RE::BGSListForm>)return const_cast<RE::BGSListForm*>(&original);
        else if constexpr(std::is_same_v<T,RE::SpellItem>)return &RE::power;
        else return properties.contains(k)?properties.at(k):nullptr;
    }
    Value field(String k){
        if(k=="SexLab")return Value::obj(sl?this:nullptr);
        if(k=="TransformInventoryItems")return Value::obj(&ledger);
        if(k=="TransformEquipmentRecoveryItems")return Value::obj(&pending);
        if(k=="TransformInventoryBaseline")return Value::obj(&baseline);
        if(k=="TransformInventoryAdded")return Value::obj(&added);
        return Value::scale(1.15f);
    }
    auto* form(){return actor;}auto* ref(){return actor;}
    std::deque<std::pair<Callback,Value>> callbacks;
    int wakes=0;
    std::coroutine_handle<> waiting;
    struct Request{
        Job& j;std::function<bool(Callback&)> submit;
        bool await_ready()const noexcept{return false;}
        void await_suspend(std::coroutine_handle<> h){
            CHECK(!j.waiting);
            Callback cb=std::make_shared<Ticket>(j.wakes,[this,h](Value v){CHECK(!j.waiting);j.waiting=h;answer=v;});
            if(!submit(cb))throw std::runtime_error("rejected");
        }
        Value answer{};
        Value await_resume()const{return answer;}
    };
    bool reverse=false;
    int execute(Task task,int cancel=-1){
        int rounds=0;
        task.frame.resume();
        while(!task.frame.done()){
            CHECK(!callbacks.empty());CHECK(++rounds<35);
            if(rounds==cancel)valid=false;
            if(reverse)std::reverse(callbacks.begin(),callbacks.end());
            auto calls=std::move(callbacks);callbacks.clear();
            auto old=wakes;
            for(auto& [cb,v]:calls)(*cb)(v);
            CHECK(wakes==old+1&&waiting);
            auto go=std::exchange(waiting,{});go.resume();
        }
        return task.await_resume();
    }
    Request ticket(String name,std::function<Value()> resolve){
        return {*this,[=,this](Callback& cb){
            ++counts[name];if(name==fail)return false;
            callbacks.emplace_back(cb,resolve());return true;
        }};
    }
    template<class... A>Request global(String cls,String fn,A... a){
        return ticket(fn,[=,this](){
            auto args=std::make_tuple(a...);
            if(cls=="NiOverride"){
                if(fn=="GetNodeTransformScale")return Value::scale(1.20f);
                return Value::boolean(fn!="HasNodeTransformScale");
            }
            if(cls=="Debug")return Value{};
            if constexpr(sizeof...(A)>=2){
                if constexpr(std::is_same_v<std::tuple_element_t<1,decltype(args)>,String>){
                    auto key=std::get<1>(args);
                    if(fn=="UnsetIntValue"||fn=="UnsetFormValue")return Value::boolean(!!data.erase(key));
                    if constexpr(sizeof...(A)==3){
                        auto v=std::get<2>(args);
                        auto value=Value{};
                        if constexpr(std::is_pointer_v<decltype(v)>)value=Value::obj(v);
                        else if constexpr(std::is_integral_v<decltype(v)>)value=Value::integer(v);
                        if(fn=="GetIntValue"||fn=="GetFormValue")return data.contains(key)?data[key]:value;
                        if(fn=="SetIntValue"||fn=="SetFormValue")return data[key]=value;
                    }
                }
            }
            throw std::runtime_error("unexpected global "+fn);
        });
    }
    Request method(int,String fn,RE::Actor*){
        return ticket(fn,[=,this](){
            if(fn=="GetGender")return Value::integer(gender);
            if(fn=="TreatAsMale")gender=0;
            if(fn=="ClearForcedGender")gender=1;
            if(fn=="RestoreBCNGFutaSkin")data.erase("PSQ_BCNGFutaOwned");
            return Value{};
        });
    }
};
Job* currentJob{};
RE::TESForm* protectedItem{};
Job* Find(int){return currentJob;}
bool NormalSlotExit43(Job& j){return j.valid&&!j.option&&!j.flag("AppearanceRecoveryInProgress");}
enum class LegacySlot43{empty};
struct NoLegacy{LegacySlot43 state=LegacySlot43::empty;};
NoLegacy InspectLegacy43(Job&){return {};}
Forms ReadProtectedArmor42(void*,RE::Actor*){Forms a(13);a[0]=protectedItem;return a;}
Forms ListContents(RE::BGSListForm* f){return f->forms;}
}
#include "TideBatch.inc"
namespace psq::paneltext {inline std::string Resolve(const char* key){return key;}}
namespace appearance22{
#include "TideAttachment.inc"
static int staged501=0;
int exits18=0;void tide52::stage501(Job&,bool exit){if(exit)++exits18;else ++staged501;}
namespace transformBreastScale{std::array names{"left","right"};std::atomic<int> percent{100};}
std::array scaleNodes41{"height","buttL","buttR","genA","genB"};
int scaleHints49[10]{};
namespace exit41{
std::mutex lock;
struct {int version{};unsigned needsUpdate{},pending=1023;
void add(unsigned bit){pending|=bit;++version;}
void finish(unsigned bit,int stamp){if(stamp==version){pending&=~bit;needsUpdate&=~bit;}}
bool needed(unsigned bit){return pending&bit;}
} scales;
}
#include "TideScale.inc"
}
namespace coronation{
using Job=appearance22::Job;
using Player=RE::PlayerCharacter;
struct Wardrobe{
    bool safe=true;unsigned mask{};rc::Director director;
    std::set<unsigned> outgoingIDs;
    void configureReturn(Job&,appearance22::Forms set){for(auto* a:set)outgoingIDs.insert(a->id);}
    unsigned classify(unsigned,unsigned slot){return slot==7?rc::boots:slot==2?rc::chest:rc::crown;}
};
}
#include "TideReturn.inc"
#include "native_cases.inc"
