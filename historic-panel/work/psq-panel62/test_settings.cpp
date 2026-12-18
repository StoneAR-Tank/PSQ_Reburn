#include <set>
#include <utility>
#include "Panel46.h"
#include <cassert>
#include <fstream>
#include <iomanip>
#include <memory>
namespace transform47 {
inline std::string translate(std::string key){return key;}
struct Row {std::string key,kind,label,value;int flags;int slot=-1;unsigned owner{};std::string member;int settingsCategory=-1;};
enum class Task {draw,open,commit,info};
struct Dialog {std::vector<std::string> options; double start{},def{},step=1,low{},high=100;};
struct Result {Task task;std::string message;std::vector<Row> rows;Dialog dialog;bool error{};};
std::shared_ptr<Result> queued;int seq{};double received{};std::string key;
int lastTab;bool confirmed;
int send(Task t,const Row& item,double v,int tab,bool confirm){lastTab=tab;confirmed=confirm;queued=std::make_shared<Result>();queued->task=t;key=item.key;received=v;return ++seq;}
void Cancel(int){queued.reset();}
auto take(int){return std::exchange(queued,{});}
}
#include "native/TransformView47.inc"
int main(){
 Settings ui;
 using Row=transform47::Row;
 ui.enter(1); ui.poll();ui.choose(4);assert(transform47::lastTab==5);
 transform47::queued->rows={{"SuccubusHeight","slider","身高","1",0}};ui.poll();
 assert(ui.filtered().size()==1);ui.choose(10);assert(transform47::key=="SuccubusHeight");
 ui.poll();ui.choose(31);assert(transform47::lastTab==5);ui.poll();ui.poll();
 ui.choose(1);assert(transform47::lastTab==1);ui.poll();
 ui.enter(4);assert(transform47::lastTab==4);ui.poll();
 ui.enter(4);
 transform47::queued->rows={{"header","read","不同译名","",1},{"dragonbornsuccubustattoo","toggle","不同译名","",0},{"succubustattooselection","toggle","不同译名","",0},{"customtattooglowcolor","toggle","不同译名","",0},{"tattooglowmode","toggle","不同译名","",0},{"header","read","不同译名","",1},{"succubusnighteyestrength","toggle","不同译名","",0},{"hotkeydetectarousal","toggle","不同译名","",0},{"hotkeynighteye","toggle","不同译名","",0},{"header","read","不同译名","",1},{"enablepsqrape","toggle","不同译名","",0},{"rapehealththreshold","toggle","不同译名","",0},{"rapearousalthreshold","toggle","不同译名","",0},{"rapechance","toggle","不同译名","",0},{"header","read","不同译名","",1},{"enableautoaddflying","toggle","不同译名","",0},{"canflyinglevel","toggle","不同译名","",0},{"header","read","不同译名","",1},{"psq_lureeffectonfemale","toggle","不同译名","",0},{"psq_lureeffectonmale","toggle","不同译名","",0},{"psq_lureeffectonbeast","toggle","不同译名","",0},{"psq_lureeffectonundead","toggle","不同译名","",0},{"header","read","不同译名","",1},{"fluidneedarousal","toggle","不同译名","",0},{"requiredtofluid","toggle","不同译名","",0},{"allowhybrid","toggle","不同译名","",0},{"header","read","不同译名","",1},{"henshintattoo","toggle","不同译名","",0},{"enablebodypainttintchangesatiation","toggle","不同译名","",0},{"enablebodypaintalphachangesatiation","toggle","不同译名","",0},{"enablebodypaintglowtintchangesatiation","toggle","不同译名","",0},{"enablebodypaintglowalphachangesatiation","toggle","不同译名","",0},{"getcurrentcolorasmax","toggle","不同译名","",0},{"getcurrentcolorasmin","toggle","不同译名","",0},{"header","read","不同译名","",1},{"chargefull","toggle","不同译名","",0},{"chargevalueauto","toggle","不同译名","",0},{"header","read","不同译名","",1},{"energybardisplay","toggle","不同译名","",0},{"energybarfilldirection","toggle","不同译名","",0},{"energybarx","toggle","不同译名","",0},{"energybary","toggle","不同译名","",0},{"colorchangethreshould01","toggle","不同译名","",0},{"colorchangethreshould02","toggle","不同译名","",0},{"colorchangethreshould03","toggle","不同译名","",0},{"energybarcolor1a","toggle","不同译名","",0},{"energybarcolor1b","toggle","不同译名","",0},{"energybarcolor2a","toggle","不同译名","",0},{"energybarcolor2b","toggle","不同译名","",0},{"energybarcolor3a","toggle","不同译名","",0},{"energybarcolor3b","toggle","不同译名","",0},{"energybarcolor4a","toggle","不同译名","",0},{"energybarcolor4b","toggle","不同译名","",0}};
 ui.poll();
 const int expected[]{15,14,15};
 std::set<std::string> seen;
 for(int group=0;group<3;group++){
   ui.choose(group);int count=0;auto rows=ui.filtered();
   for(auto* r:rows)if(r->key!="Header"){assert(seen.insert(r->key).second);count++;}
   assert(count==expected[group]);std::vector<panel46::Op> ops;ui.paint(ops);
   assert(std::count_if(ops.begin(),ops.end(),[](auto& x){return x.kind=="head";})>0);
 }
 assert(seen.size()==44);
 panel46::Report report;panel46::State state;
 for(bool enabled:{false,true}){
   report.canStrengthen=enabled;auto ops=panel46::layout(report,state);
   assert(std::count_if(ops.begin(),ops.end(),[](const auto& o){return o.id>=70 && o.id<=72;})==(enabled?3:0));
 }
 ui.enter(3);
 std::vector<Row> roster{{"Read","read","容量","2 / 4",1},{"Header","read","A","",1,0,123,"A"},
 {"ThrallRelease0","text","解除契约","",0,0,123,"A"},{"Header","read","B","",1,2,456,"B"},
 {"ThrallRelease2","text","解除契约","",0,2,456,"B"}};
 transform47::queued->rows=roster;ui.poll();assert(ui.filtered().size()==1);
 ui.choose(63);assert(ui.filtered().size()==1 && ui.filtered()[0]->owner==456);
 std::vector<panel46::Op> out;ui.paint(out);
 assert(std::any_of(out.begin(),out.end(),[](const auto& x){return x.id==63 && x.a=="B";}));
 ui.choose(10);assert(ui.screen==Settings::Screen::confirm && ui.selected.owner==456);
 ui.choose(29);ui.choose(61);ui.choose(10);ui.choose(33);assert(transform47::confirmed && transform47::key=="ThrallRelease0");
 ui.poll();transform47::queued->rows={};ui.poll();assert(ui.memberSlot==-1);
}

