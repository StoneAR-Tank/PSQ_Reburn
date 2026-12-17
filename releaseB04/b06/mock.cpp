
#include <cassert>
#include <map>
#include <mutex>
#include <cstdlib>
#include "mock.h"
#include "InkRepair.h"
namespace RE{
struct TESObjectREFR{};
using BSFixedString=std::string;
struct PlayerCharacter:TESObjectREFR {
 static PlayerCharacter* GetSingleton(){static PlayerCharacter p;return &p;}
 PlayerCharacter* GetActorBase(){return this;}
 int GetSex(){return 1;}
};
}
namespace REL{struct Version{int a,b,c,d;bool operator==(const Version&)const=default;};
struct Module{static Module get(){return {};} Version version(){return {1,5,97,0};}};}
namespace SKSE::log {template<class... T> void info(T...){}}
enum class Kind { texture, color, amount };
struct Attribute {int key,index;Kind kind;};
constexpr Attribute attributes[]={{9,0,Kind::texture},{7,-1,Kind::color},{8,-1,Kind::amount},{0,-1,Kind::color},{1,-1,Kind::amount}};

#include "InkNative.inc"
using namespace inkNative;
struct Old:V1{
    std::map<int,Raw> store,live;
    unsigned GetVersion()override{return 1;}
    void SetNodeProperty(RE::TESObjectREFR*,LegacyNodeName n,Raw* v,bool now)override{
       assert(now&&std::string(n.data)=="Body [Ovl4]");live[v->key]=*v;
    }
    void GetNodeProperty(RE::TESObjectREFR*,bool,LegacyNodeName,Raw* v)override{*v=live.at(v->key);}
    Raw* GetNodeOverride(RE::TESObjectREFR*,bool f,LegacyNodeName,uint16_t k,uint8_t x)override{
        assert(f&&x==(k==9?0:255));return store.contains(k)?&store.at(k):nullptr;
    }
    void RemoveNodeOverride(RE::TESObjectREFR*,bool,LegacyNodeName,uint16_t k,uint8_t)override{store.erase(k);}
    void AddNodeOverride(RE::TESObjectREFR*,bool,LegacyNodeName,Raw& v)override{store[v.key]=v;}
};
struct New:V2{
    std::map<int,Data> store,live;
    unsigned GetVersion()override{return 2;}
    bool HasNodeOverride(RE::TESObjectREFR*,bool,const char*,uint16_t k,uint8_t)override{return store.contains(k);}
    static bool visit(std::map<int,Data>& src,int k,GetVariant& v){
        if(!src.contains(k))return false;
        auto d=src[k];if(k==9)v.String(d.String());else if(k==8||k==1)v.Float(d.Float());else v.Int(d.Int());return true;
    }
    bool GetNodeProperty(RE::TESObjectREFR*,bool,const char*,uint16_t k,uint8_t,GetVariant& v)override{return visit(live,k,v);}
    bool GetNodeOverride(RE::TESObjectREFR*,bool,const char*,uint16_t k,uint8_t,GetVariant& v)override{return visit(store,k,v);}
    void SetNodeProperty(RE::TESObjectREFR*,bool,const char*,uint16_t k,uint8_t,SetVariant& d,bool now)override{
        assert(now);live[k]=dynamic_cast<Data&>(d);
    }
    void AddNodeOverride(RE::TESObjectREFR*,bool,const char*,uint16_t k,uint8_t,SetVariant& d)override{store[k]=dynamic_cast<Data&>(d);}
    void RemoveNodeOverride(RE::TESObjectREFR*,bool,const char*,uint16_t k,uint8_t)override{store.erase(k);}
};
int main(){
    for(int branch:{1,2})for(int test=0;test<6;++test){
        legacy=nullptr;modern=nullptr;Old o;New v;
        if(branch==1)connect(&o);else connect(&v);
        Entry e(true,"Body [Ovl4]");e.expected=e.before;
        e.expected[0].String("PSQ/Overlays/body_0.dds");e.expected[2].Float(.85f);
        e.present[2]=true;e.before[2].Float(.45f);e.present[0]=test==1;
        for(int i=0;i<5;++i){
            auto a=attributes[i];auto d=e.expected[i];
            v.live[a.key]=v.store[a.key]=d;
            o.live[a.key]=o.store[a.key]=i==0?Raw::String(9,0,d.String()):a.kind==Kind::color?Raw::Int(a.key,255,d.Int()):Raw::Float(a.key,255,d.Float());
        }
        if(test==2){o.store[6]={};v.store[6]={};}
        if(test==3){o.live[9]=Raw::String(9,0,"player.dds");v.live[9].String("player.dds");}
        if(test==4){o.store[8].data.f=.23f;v.store[8].Float(.23f);}
        if(test==5){o.store[9]=Raw::String(9,0,"player.dds");v.store[9].String("player.dds");}
        leases.emplace("player",e);
        suspend();
        Access a{RE::PlayerCharacter::GetSingleton(),e,e.node};
        if(test>=2){assert(!a.read(0,true).matches(e.before[0]) && a.read(2,true).matches(e.expected[2]));continue;}
        assert(a.read(0,true).matches(e.before[0])&&a.read(2).matches(e.before[2]));
        assert((test==1)==a.read(0).matches(e.before[0]));
        assert(a.read(1).kind==Data::Type::None);
    }
    puts("PASS 12 native V1/V2 mock cases for live and stored keys, explicit blanks, foreign diffuse, style and TXST");
}
