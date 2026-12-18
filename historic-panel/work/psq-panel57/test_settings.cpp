#include <utility>
#include "Panel46.h"
#include <cassert>
#include <fstream>
#include <iomanip>
#include <memory>
namespace transform47 {
struct Row {std::string key,kind,label,value;int flags;int slot=-1;unsigned owner{};std::string member;};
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
