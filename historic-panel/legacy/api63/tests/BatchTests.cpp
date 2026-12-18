#include <vector>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <iostream>
#include <stdexcept>
#include <string>
namespace RE {
struct StaticFunctionTag {};
enum class ActorValue { kHealth, kMagicka, kStamina };
struct TESRace {};
struct EffectSetting {bool active{true};};
struct Effect {EffectSetting* baseEffect{};struct {float magnitude{};} effectItem;};
struct SpellItem {std::vector<Effect*> effects;};
struct Actor {
 std::array<float,3> current{40,50,60}, maximum{100,200,300};
 TESRace* race{};int kind{};bool owns{true};
 Actor* AsActorValueOwner(){return this;} Actor* AsMagicTarget(){return this;}
 float GetActorValue(ActorValue v){return current[static_cast<int>(v)];}
 float GetActorValueMax(ActorValue v){return maximum[static_cast<int>(v)];}
 bool HasSpell(SpellItem*){return owns;}
 bool HasMagicEffect(EffectSetting* e){return e->active;}
 TESRace* GetRace(){return race;}
};
}
bool ready=true;
bool IsReady(RE::StaticFunctionTag*){return ready;}
int IsUBEActor(RE::StaticFunctionTag*,RE::Actor* a){return a->kind;}
// Generated verbatim from the shipped source, not a second implementation.
#include "batch-functions.inc"
int checks=0;
void check(bool result){++checks;if(!result)throw std::runtime_error("batch assertion "+std::to_string(checks));}
int main(){
 RE::Actor a;RE::TESRace race,other;a.race=&race;
 check(ReadPoolValues(nullptr,nullptr).empty());
 check(ReadPoolValues(nullptr,&a)==std::vector<float>({40,50,60,100,200,300}));
 for(int i=0;i<3;++i){
  auto old=a.current[i];a.current[i]=std::numeric_limits<float>::quiet_NaN();check(ReadPoolValues(nullptr,&a).empty());a.current[i]=old;
  old=a.maximum[i];a.maximum[i]=std::numeric_limits<float>::infinity();check(ReadPoolValues(nullptr,&a).empty());a.maximum[i]=old;
 }
 RE::EffectSetting base[3];RE::Effect effect[3];RE::SpellItem spell;
 for(int i=0;i<3;++i){effect[i].baseEffect=&base[i];effect[i].effectItem.magnitude=1;spell.effects.push_back(&effect[i]);}
 check(CheckStatEffects(nullptr,nullptr,&spell,{})==0);
 check(CheckStatEffects(nullptr,&a,nullptr,{})==0);
 for(unsigned active=0;active<8;++active)for(unsigned zero=0;zero<8;++zero){
  bool want=true;std::vector<float> override(4,0);
  for(int i=0;i<3;++i){base[i].active=(active&(1<<i))!=0;effect[i].effectItem.magnitude=(zero&(1<<i))?0:5;override[i]=effect[i].effectItem.magnitude;if(!base[i].active&&effect[i].effectItem.magnitude!=0)want=false;}
  check(CheckStatEffects(nullptr,&a,&spell,{})==(want?1:0));
  for(int i=0;i<3;++i)effect[i].effectItem.magnitude=999;
  check(CheckStatEffects(nullptr,&a,&spell,override)==(want?1:0));
 }
 for(int i=0;i<3;++i){auto* saved=effect[i].baseEffect;effect[i].baseEffect=nullptr;check(CheckStatEffects(nullptr,&a,&spell,{0,0,0})==0);effect[i].baseEffect=saved;}
 a.owns=false;check(CheckStatEffects(nullptr,&a,&spell,{0,0,0})==0);a.owns=true;
 auto saved=spell.effects;spell.effects.resize(2);check(CheckStatEffects(nullptr,&a,&spell,{0,0,0})==0);spell.effects=saved;
 for(int kind=-1;kind<=1;++kind)for(int body=-1;body<=1;++body){a.kind=kind;check(CheckEquipmentContext(nullptr,&a,&race,&race,body)==(kind<0?-1:(body==kind?1:0)));}
 check(CheckEquipmentContext(nullptr,&a,&other,&race,1)==0);
 check(CheckEquipmentContext(nullptr,&a,&race,&other,1)==0);
 check(CheckEquipmentContext(nullptr,&a,nullptr,&race,1)==1);
 ready=false;check(ReadPoolValues(nullptr,&a).empty());check(CheckStatEffects(nullptr,&a,&spell,{})==-1);check(CheckEquipmentContext(nullptr,&a,&race,&race,1)==-1);
 std::cout<<"PASS "<<checks<<" native batch assertions\n";
}
