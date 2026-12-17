// Only actor data and the VM are fixtures. Include the production settlement,
// rank, scene, relationship and kiss implementations from this build.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <stdexcept>
#include <vector>
#include "DrainPolicy.h"
#include "Nonlethal.h"
#include "SceneQueue.h"
#include "SceneRules.h"
std::uint64_t assertions=0;
#define CHECK(c) do{++assertions;if(!(c))throw std::runtime_error(std::string(#c)+" line "+std::to_string(__LINE__));}while(false)
static bool closeTo(float a,float b){return std::isfinite(a)&&std::abs(a-b)<=.0001f*(std::max)(1.f,std::abs(b));}
namespace RE {
struct StaticFunctionTag{};
struct TESFaction{};
struct TESNPC{bool lover{};template<class T>T* As(){return static_cast<T*>(this);}};
struct ExtraLeveledCreature {TESNPC *originalBase{},*templateBase{};};
struct BGSRelationship{
    enum class RELATIONSHIP_LEVEL{kLover};
    struct Level{RELATIONSHIP_LEVEL get()const{return RELATIONSHIP_LEVEL::kLover;}}level;
    static BGSRelationship* GetRelationship(TESNPC* a,TESNPC*){static BGSRelationship rel;return a->lover?&rel:nullptr;}
};
enum class ActorValue{kHealth,kStamina,kMagicka};
struct ActorValueOwner{
    float hp=30.f,stamina=200.f,mag=0.f;
    float GetActorValue(ActorValue){return hp;}
    void DamageActorValue(ActorValue key,float value){(key==ActorValue::kHealth?hp:stamina)-=value;}
    void RestoreActorValue(ActorValue,float value){mag+=value;}
};
struct Actor{
    ActorValueOwner av;
    TESNPC npc;
    bool essential{},protectedActor{},child{},married{},dead{},deleted{},disabled{},noModel{},noBase{},noValues{};
    float maxHp=100;
    struct Extra{ExtraLeveledCreature* leveled{};template<class T>T* GetByType(){return leveled;}}extraList;
    auto* GetActorBase(){return noBase?nullptr:&npc;}
    bool IsDead(){return dead;}
    bool Is3DLoaded(){return !noModel;}
    bool IsEssential(){return essential;}
    bool IsProtected(){return protectedActor;}
    bool IsChild(){return child;}
    bool IsDeleted(){return deleted;}
    bool IsDisabled(){return disabled;}
    bool IsInFaction(TESFaction*){return married;}
    void RemoveFromFaction(TESFaction*){}
    ActorValueOwner* AsActorValueOwner(){return noValues?nullptr:&av;}
    float GetActorValueMax(ActorValue){return maxHp;}
    template<class T>T* As(){return static_cast<T*>(this);}
};
struct PlayerCharacter:Actor{
    static PlayerCharacter* GetSingleton(){static PlayerCharacter p;return &p;}
};
struct TESQuest{
    std::array<Actor*,4> slots{};
    struct Ref{Actor* ref;Actor* get(){return ref;}};
    Ref GetAliasedRef(int i){return {slots.at(i)};}
    int GetFormType(){return 1;}
};
TESQuest holder,quest;
TESFaction spouse;
struct TESDataHandler{
    bool noHolder{},noSpouse{};
    static inline bool absent=false;
    static TESDataHandler* GetSingleton(){static TESDataHandler d;return absent?nullptr:&d;}
    template<class T>T* LookupForm(int id,std::string_view key){
        if constexpr(std::is_same_v<T,TESQuest>)return !noHolder && id==41485 && key=="PSQ PlayerSuccubusQuest.esm"?&holder:nullptr;
        else return !noSpouse && id==0xc6472 && key=="Skyrim.esm"?&spouse:nullptr;
    }
};
template<class T>using BSTSmartPointer=std::shared_ptr<T>;
namespace BSScript{
struct Variable{
    int n{};
    bool IsInt(){return true;}
    int GetSInt(){return n;}
};
struct Object{
    Variable variables[3]{{7},{2},{3}};
    Variable* GetVariable(std::string_view name){
        return &variables[name=="PPlusThreadID"?0:name=="PSQSexSceneEpoch"?1:2];
    }
};
namespace Internal{
struct VirtualMachine{
    BSTSmartPointer<Object> obj=std::make_shared<Object>();
    int staleAt=-1;
    static VirtualMachine* GetSingleton(){static VirtualMachine vm;return &vm;}
    VirtualMachine* GetObjectHandlePolicy(){return this;}
    int GetHandleForObject(int,TESQuest*){return 1;}
    bool FindBoundObject(int,const char*,BSTSmartPointer<Object>& out){out=obj;return true;}
    bool GetVariableValue(BSTSmartPointer<Object> from,unsigned i,Variable& value){
        value=from->variables[i];if(i==0 && staleAt--==0)++value.n;return true;
    }
};
}
}
}
using Tag=RE::StaticFunctionTag;
struct Value{
    float f{};
    bool valid=true;
    bool IsFloat()const{return valid;}
    float GetFloat()const{return f;}
    int GetSInt()const{return int(f);}
    bool GetBool()const{return f!=0;}
    void SetFloat(float n){f=n;}
};
bool bound=true;
bool GameplayQuest(RE::TESQuest* q){return bound && q;}
namespace runtime34{
std::map<std::string,Value> fields;
struct Job{
    RE::TESQuest* quest{};bool q{};
    Value& field(const char* key){return fields[key];}
    bool flag(const char* key){return field(key).GetBool();}
    int integer(const char* key){return field(key).GetSInt();}
};
float Global(Job& j,const char* key){return j.field(key).GetFloat();}
}
using Job=runtime34::Job;
using Ints=std::vector<int>;
using Floats=std::vector<float>;
using Bools=std::vector<int>;
int IntOp(int a,int b,char op){CHECK(op=='+');return a+b;}
#include "gameplay-live.inc"
#include "CommitNonlethal048.inc"
namespace d=psq::drain;
using namespace RE;
auto& player=*PlayerCharacter::GetSingleton();
auto& settings=runtime34::fields;
void reset(){
    player={};holder={};settings.clear();bound=true;TESDataHandler::absent=false;
    *TESDataHandler::GetSingleton()={};
    settings["AllowKill"]={1};settings["SuccubusRank"]={10};settings["DrainValueMultipliers"]={1};
    d::resetState();
}
int prices{},kisses{},receipts{},protection{},multi{};
void pricing(){
    const float boost[]{1.f,1.10f,1.20f,1.35f,1.50f,1.67f,1.86f,2.06f,2.33f,2.6f};
    const float percent[]{0,0,.1f,.2f,.3f,.45f,.6f,.8f,1.f,1.25f};
    const float floor[]{.15f,.25f,.35f,.45f,.55f,.68f,.8f,.9f,1.f,1.f};
    const float kissPct[]{0,0,0,0,0,0,0,.08f,.12f,.16f};
    for(int i=0;i<10;++i){
        const float rank=float(i+1);
        for(float mult:{.25f,1.f,5.f}){
            d::syncCachedMultiplier(mult);
            for(float amount:{0.f,23.5f,1000.f})for(float avail:{0.f,30.f,300.f})for(float exp:{.75f,2.f}){
                auto paid=DrainSettlement(nullptr,amount,avail,rank,exp);
                auto want=(std::min)(amount*boost[i]*mult,avail);
                CHECK(paid.size()==2 && closeTo(paid[0],want) && closeTo(paid[1],want/(rank*100.f*boost[i])*exp));
                CHECK(closeTo(d::scaledDamage(amount,avail,rank,mult),amount>0?(amount*boost[i]+avail*percent[i])*mult:0.f));
                for(float arousal:{-1.f,0.f,35.f,100.f})
                    CHECK(closeTo(d::adjustArousal(amount,arousal,rank),amount*(arousal<0?1.f:(std::max)(arousal*arousal/10000.f,floor[i]))));
                ++prices;
            }
            for(float hp:{1.f,12.f,60.f,300.f})for(float energy:{0.f,5.f,400.f})
            for(bool allow:{false,true})for(bool loved:{false,true})for(bool protect:{false,true}){
                reset();Actor target;target.av.hp=hp;target.npc.lover=loved;
                d::protectLoved=protect;
                settings["AllowKill"]={float(allow)};
                settings["SuccubusRank"]={rank};settings["DrainValueMultipliers"]={mult};
                auto actual=DrainTick(nullptr,&quest,&target,energy);
                const bool lethal=i>=7 && allow && !(loved && protect);
                float req=rank*6.f*boost[i]*mult;
                float taken=(std::min)(req,energy),loss=lethal?req*.5f+(std::max)(hp,100.f)*kissPct[i]*mult:(std::min)(hp-1.f,taken*.5f);
                float reward=taken+(lethal?.5f*(std::min)(req-taken,(std::min)(loss,hp)):0.f);
                CHECK(actual.size()==3 && closeTo(actual[0],energy-taken) && closeTo(actual[1],reward));
                CHECK(actual[2]==float(lethal && loss>=hp));
                CHECK(closeTo(target.av.hp,hp-loss) && closeTo(target.av.stamina,200.f-(lethal?req:taken)) && closeTo(player.av.mag,reward));
                ++kisses;
            }
        }
    }
    const float cutoffs[]{10,50,100,250,500,1000,2000};
    for(int i=0;i<7;++i){
        CHECK(PromotionRank(nullptr,i+1,std::nextafter(cutoffs[i],0.f),false)==i+1);
        CHECK(PromotionRank(nullptr,i+1,cutoffs[i],false)==i+2);
    }
    for(int i:{8,9,10})for(float xp:{3999.f,4000.f,7999.f,8000.f})
        CHECK(PromotionRank(nullptr,i,xp,true)==(xp>=8000?10:xp>=4000?(std::max)(i,9):i));
    CHECK(!d::computeKissTick(1,100,500,7.999f,5,true,false,false).kill);
    CHECK(d::computeKissTick(1,100,500,8.f,5,true,false,false).kill);
    for(float bad:{INFINITY,-INFINITY,NAN}){
        CHECK(d::sanitizeMultiplier(bad)==1);
        CHECK(!d::settle(10,30,bad,1,1).amount);
        CHECK(!d::settle(10,30,1,bad,1).reward);
        CHECK(!d::settle(bad,30,1,1,1).amount);
        CHECK(!d::settle(10,bad,1,1,1).amount);
        CHECK(!d::scaledDamage(bad,5,1,1));
        CHECK(!d::computeKissTick(20,30,100,bad,5,true,false,false).kill);
    }
}
void safety(){
    for(int which=0;which<=15;++which)for(bool protect:{false,true}){
        reset();Actor a;TESNPC lover{true};ExtraLeveledCreature leveled{};
        switch(which){
            case 0:break;
            case 1:a.npc.lover=true;break;
            case 2:a.married=true;break;
            case 3:case 4:case 5:case 6:holder.slots[which-3]=&a;break;
            case 7:leveled.originalBase=&lover;a.extraList.leveled=&leveled;break;
            case 8:leveled.templateBase=&lover;a.extraList.leveled=&leveled;break;
            case 9:TESDataHandler::absent=true;break;
            case 10:TESDataHandler::GetSingleton()->noHolder=true;break;
            case 11:TESDataHandler::GetSingleton()->noSpouse=true;break;
            case 12:player.noBase=true;break;
            case 13:a.noBase=true;break;
            case 14:a.essential=true;break;
            case 15:a.protectedActor=true;break;
        }
        d::protectLoved=protect;
        const bool lethal=which<14 && (!protect || which==0);
        CHECK(CanDrainKill50(&a,true)==lethal && !CanDrainKill50(&a,false));
        auto tick=DrainTick(nullptr,&quest,&a,300);
        CHECK(tick.size()==3 && tick[2]==float(lethal) && (lethal?a.av.hp<=0:a.av.hp>=1));
        a.av={};CHECK(FlushDrainDamage(nullptr,&a,200,30,true));
        CHECK(a.av.hp==(lethal?-170.f:1.f) && a.av.stamina==170.f);
        ++protection;
    }
    for(int which=0;which<16;++which){
        reset();Actor a;Actor* target=&a;auto* psq=&quest;
        switch(which){
            case 0:a.deleted=true;break;case 1:a.disabled=true;break;case 2:a.dead=true;break;
            case 3:a.noModel=true;break;case 4:a.noValues=true;break;case 5:player.noValues=true;break;
            case 6:player.dead=true;break;case 7:psq=nullptr;break;case 8:target=nullptr;break;
            case 9:target=&player;break;case 10:bound=false;break;case 11:settings["UninstallPrepared"]={1};break;
            case 12:settings["UninstallCleanupBusy"]={1};break;case 13:settings["SuccubusRank"]={NAN};break;
            case 14:settings["DrainValueMultipliers"].valid=false;break;case 15:a.child=true;break;
        }
        auto answer=DrainTick(nullptr,psq,target,111.f);
        CHECK(answer==Floats({111.f,0.f,0.f}) && a.av.hp==30 && a.av.stamina==200 && player.av.mag==0);
        ++protection;
    }
}
void groups(){
    reset();
    for(int n=1;n<=16;++n)for(int stale=-1;stale<n;++stale){
        std::vector<Actor> subjects(n);std::vector<Actor*> roster;
        Floats health,stamina;
        for(int i=0;i<n;++i){
            auto& actor=subjects[i];actor.av.hp=10.f+i;
            if(i%6==1)actor.dead=true;
            if(i%6==2)actor.disabled=true;
            if(i%6==3)actor.essential=true;
            roster.push_back(i%6==4?nullptr:i%6==5?&player:&actor);
            health.push_back(i%2?100.f:1.f);stamina.push_back(2.f);
        }
        BSScript::Internal::VirtualMachine::GetSingleton()->staleAt=stale;
        auto stop=CommitNonlethal048(nullptr,&quest,roster,health,stamina,0,n,7,2,3,nullptr);
        CHECK(stop==(stale==-1?n:stale));
        for(int i=0;i<n;++i){
            bool hit=i<stop && (i%6==0||i%6==3);
            CHECK(subjects[i].av.hp==(hit?(i%2?1.f:9.f+i):10.f+i));
            CHECK(subjects[i].av.stamina==(hit?198.f:200.f));
        }
        CHECK(player.av.hp==30.f);
        ++multi;
    }
    for(int n=1;n<=16;++n){
        psq::SceneQueue q;psq::Scene s{2,5,7};q.open(s);auto h=q.current(s);
        std::vector<int> submitted;
        for(int wave=1;wave<=3;++wave)for(int i=1;i<=n;++i){
            auto ticket=q.reserve(h,i);CHECK(q.observe(ticket,wave));q.publish(ticket,64,float(wave));submitted.push_back(i);
        }
        int worker=q.acquire(h);CHECK(worker!=0);
        psq::Receipt entry;std::vector<int> actual;
        while(q.pop(worker,entry)){actual.push_back(entry.actor);++receipts;}
        CHECK(actual==submitted && q.metrics(s).completed==submitted.size());
        q.open({2,5,8});CHECK(!q.reserve(h,5)&&!q.current(s)&&!q.pop(worker,entry));
    }
    CHECK(psq::uniqueMembers(Ints{1,2,1,0,3,2})==Ints({1,2,3}));
    CHECK(psq::previousSlots(Ints{3,1,4},Ints{1,2,3})==Ints({2,0,-1}));
    CHECK(psq::departedSlots(Ints{1,2,3,2,0},Ints{3,4},1)==Ints({1}));
}
int main(){
    try{
        pricing();safety();groups();
        std::cout<<"{\"assertions\":"<<assertions<<",\"prices\":"<<prices<<",\"kissTicks\":"<<kisses
                 <<",\"safety\":"<<protection<<",\"groups\":"<<multi<<",\"receipts\":"<<receipts<<"}\n"<<std::flush;
        std::cout.precision(9);
        std::string op;
        while(std::cin>>op){
            if(op=="step"){
                Job j;int pc;float rank,manual;std::cin>>pc>>rank>>manual;
                settings["SuccubusRank"]={rank};settings["ManualDigestionMode"]={manual};settings["CumInflationValue"]={0};
                Ints i(5);Floats f(9);Bools b(11);
                for(auto& v:i)std::cin>>v;
                for(auto& v:f)std::cin>>v;
                for(auto& v:b)std::cin>>v;
                std::cout<<SuccubusDrain(j,pc,i,f,b,nullptr);
                for(auto v:i)std::cout<<' '<<v;
                for(auto v:f)std::cout<<' '<<v;
                for(auto v:b)std::cout<<' '<<v;
            }else if(op=="price"){
                float amount,avail,rank,exp,mult;std::cin>>amount>>avail>>rank>>exp>>mult;
                d::syncCachedMultiplier(mult);
                auto x=DrainSettlement(nullptr,amount,avail,rank,exp);std::cout<<x[0]<<' '<<x[1];
            }else if(op=="flush"){
                float hp,h,s;int loved,lethal;std::cin>>hp>>h>>s>>loved>>lethal;
                reset();Actor a;a.npc.lover=bool(loved);a.av.hp=hp;
                CHECK(FlushDrainDamage(nullptr,&a,h,s,bool(lethal)));
                std::cout<<a.av.hp<<' '<<a.av.stamina;
            }else return 2;
            std::cout<<'\n'<<std::flush;
        }
    }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
}
