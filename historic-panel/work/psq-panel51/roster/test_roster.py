"""Exercise the installed page builders with actor-value owner separate from Actor."""
from pathlib import Path
import os
import subprocess
import sys
import tempfile

from patch import apply

folder = Path(__file__).resolve().parent
work = folder.parents[1]
sys.path.insert(0, str(work/'psq-native-28-planner/tests'))
from test_outfit_catalog import compile_driver

if os.name == 'nt':
    os.environ['_CL_'] = (os.environ.get('_CL_', '') + ' /utf-8').strip()

source = (Path(sys.argv[1]).read_text('utf8') if len(sys.argv)>1 else
          apply((work/'psq-perf50/native/PanelSnapshot50.inc').read_text('utf8')))
page = source[source.index('struct Page {'):source.index('bool Transform(')]
roster = source[source.index('bool Thralls('):source.index('// The live widget')]
stub = r'''
#include <array>
#include <cassert>
#include <format>
#include <string>
#include <vector>
using String=std::string;
using Tag=int;
namespace RE {
using FormID=unsigned;
enum class ActorValue {kHealth,kMagicka,kStamina,kOneHanded,kSneak,kTotal};
struct ActorValueList {
  static ActorValue LookupActorValueByName(std::string name) {
    if(name=="OneHanded")return ActorValue::kOneHanded;
    if(name=="Sneak")return ActorValue::kSneak;
    return ActorValue::kTotal;
  }
};
struct SpellItem {const char* GetName(){return "Cloak";}};
struct ActorValueOwner {
  float current[3]={71,37,53};
  float GetActorValue(ActorValue av) const {return current[int(av)];}
  float GetBaseActorValue(ActorValue av) const {return av==ActorValue::kSneak?72.f:13.f;}
};
// Prevent the compiler from accepting calls with the build-time inheritance offset.
// The real multi-runtime actor must resolve its owner independently of the build.
struct Actor {
  int id=1; bool dead=false; bool race=true;
  ActorValueOwner values;
  const ActorValueOwner* AsActorValueOwner() const {return &values;}
  float GetActorValue(ActorValue) const = delete;
  float GetBaseActorValue(ActorValue) const = delete;
  float GetActorValueMax(ActorValue av) const {return values.GetActorValue(av)+10;}
  FormID GetFormID(){return id;}int GetLevel(){return 12;}
  const char* GetDisplayFullName(){return "Auri";}
  bool IsDead(){return dead;}bool HasSpell(SpellItem*){return true;}
  SpellItem* GetRace(){static SpellItem r;return race?&r:nullptr;}
};
}
struct Quest{};
struct Job {Quest* quest;bool q;template<class T>T* prop(const char*){static T t;return &t;}};
bool GameplayQuest(Quest*){return true;}
bool Valid(Tag*,int id){return id==5;}
std::string translate(std::string text){return text;}
namespace runtime34 {int AbilityMode(Job&){return 2;}int Rank(Job&){return 9;}float Global(Job&,const char*){return 10.f;}}
namespace panel46 {std::string number(float x){return std::to_string(int(x));}}
struct Row {std::string key,kind,label,value;int flags,slot;RE::FormID actor;std::string member;};
enum class Task{draw};struct Result{Task task=Task::draw;std::vector<Row> rows;};Result rendered;
template<class F> void edit(int id,F f){if(Valid(nullptr,id))f(rendered);}
'''
checks = r'''
const Row& read(unsigned owner,const char* label){
    for(const auto& row:rendered.rows)if(row.actor==owner&&row.label==label)return row;
    std::abort();
}
int main(){
    using namespace RE;
    Quest q;Actor a,b;a.id=94;b.id=108;b.dead=true;b.race=false;b.values.current[0]=0;
    std::vector<String> names(4,"");std::vector<float> dates(4,1);
    std::vector<int> settings{2,4,1,1};
    assert(Thralls(nullptr,5,&q,{nullptr,nullptr,nullptr,nullptr},names,names,dates,settings));
    assert(rendered.rows.size()==8);
    assert(Thralls(nullptr,5,&q,{nullptr,&a,nullptr,&b},names,names,dates,settings));
    assert(rendered.rows.size()==36);
    assert(read(a.id,"$PSQ_ThrallHealth").value=="71 / 81");
    assert(read(a.id,"$PSQ_ThrallMagicka").value=="37 / 47");
    assert(read(a.id,"$PSQ_ThrallStamina").value=="53 / 63");
    assert(read(a.id,"$PSQ_ThrallJoined").slot==1);
    assert(read(b.id,"$PSQ_ThrallHealth").value=="0 / 10");
    assert(read(b.id,"$PSQ_ThrallStatus").value=="$PSQ_ThrallDead");
    assert(read(b.id,"$PSQ_ThrallRace").value.empty());
    assert(Detail(nullptr,5,1,&a,{"Sneak","OneHanded"},{"Sneak","OneHanded"}));
    assert(read(a.id,"OneHanded").value=="13"&&read(a.id,"Sneak").value=="72");
    assert(!Detail(nullptr,5,1,&a,{"Unknown"},{"?"}));
    assert(!Detail(nullptr,5,3,nullptr,{},{}));
    assert(!Thralls(nullptr,0,&q,{nullptr,&a,nullptr,&b},names,names,dates,settings));
}
'''

with tempfile.TemporaryDirectory(dir=folder) as name:
    temp = Path(name)
    cpp = temp/'roster.cpp'
    cpp.write_text(stub+page+roster+checks, 'utf-8-sig')
    exe = temp/'roster.exe'
    compile_driver(cpp, exe)
    subprocess.run([str(exe)], check=True)
print('PASS roster current/max, skill detail, two companions, empty slots, dead target, missing race and invalid ticket/skill')
