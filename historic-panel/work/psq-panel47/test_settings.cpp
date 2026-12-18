#include <utility>
#include "native/Panel46.h"
#include <cassert>
#include <fstream>
#include <iomanip>
#include <memory>
namespace transform47 {
struct Row {std::string key,kind,label,value;int flags;};
enum class Task {draw,open,commit,info};
struct Dialog {std::vector<std::string> options; double start{},def{},step=1,low{},high=100;};
struct Result {Task task;std::string message;std::vector<Row> rows;Dialog dialog;bool error{};};
std::shared_ptr<Result> queued;int seq{};double received{};std::string key;
int send(Task t,const Row& item,double v){queued=std::make_shared<Result>();queued->task=t;key=item.key;received=v;return ++seq;}
void Cancel(int){queued.reset();}
auto take(int){return std::exchange(queued,{});}
}
#include "native/TransformView47.inc"
int main(){
    Settings ui;
    using Row=transform47::Row;
    std::vector<Row> saved{
        {"BodySelection","menu","变身身形","UBE",0},{"BCNGTransformSkin","menu","变身皮肤","保持当前皮肤",0},
        {"HenshinSkin","toggle","变身时更换肤色","开启",0},{"PSQSkinColor","color","肤色","#D8B9B1",0},
        {"HenshinSkinColorfulness","slider","肤色浓度","60",0},{"TransformHairMenu","menu","发型","当前发型",0},
        {"TransformPart0","menu","切换胸甲","海伦娜魅魔",0},{"TransformPart1","menu","切换长靴","龙之公主",0},
        {"TransformPart2","menu","切换手套","海伦娜魅魔",0},{"TransformPart3","menu","切换恶魔角","关闭",0},
        {"TransformPart4","menu","切换尾部","关闭",0},{"SwitchWings","menu","切换翅膀","关闭",0},
        {"TransformBuffMode","menu","变身强化模式","按等级",0},{"HenshinBuffRateHealth","slider","生命上限","0%",1},
        {"ArmorCurrent","read","变身护甲加成","200 点",1},{"HenshinConsumeEnergy","slider","变身能耗","5",0}
    };
    std::ofstream f("test/settings.json",std::ios::binary);bool first=true;f<<"{";
    auto emit=[&](std::string name){
        std::vector<panel46::Op> ops={{"header",0,0,1280,86,-1,"魅魔面板",""}};
        ui.paint(ops);
        ops.push_back({"tab",318,21,173,43,90,"成长概览",""});ops.push_back({"tab",508,21,173,43,91,"变身设置","active"});
        ops.push_back({"option",1084,20,144,43,92,"关闭","×"});
        if(!first)f<<",";first=false;f<<std::quoted(name)<<":[";
        bool comma=false;for(auto& o:ops){
            if(comma)f<<",";comma=true;
            f<<std::quoted(o.kind)<<","<<o.x<<","<<o.y<<","<<o.w<<","<<o.h<<","<<o.id<<","<<std::quoted(o.a)<<","<<std::quoted(o.b);
        }f<<"]";
    };
    ui.enter();transform47::queued->rows=saved;assert(ui.poll());emit("appearance");
    ui.choose(1);emit("gear");ui.choose(11);assert(transform47::key=="TransformPart1");
    transform47::queued->dialog.options={"关闭","海伦娜魅魔","龙之公主"};transform47::queued->dialog.start=2;
    assert(ui.poll()&&ui.screen==Settings::Screen::choices);emit("boots");
    ui.choose(11);assert(transform47::received==1&&transform47::key=="TransformPart1");
    ui.poll();transform47::queued->rows=saved;ui.poll();ui.choose(0);ui.choose(13);
    transform47::queued->dialog.start=0xD8B9B1;ui.poll();assert(ui.screen==Settings::Screen::color);emit("color");
    ui.choose(41,0.5);ui.choose(45);ui.choose(31);assert(transform47::key=="PSQSkinColor"&&transform47::received==0x80BAB1);
    ui.poll();transform47::queued->rows=saved;ui.poll();ui.choose(14);
    transform47::queued->dialog={ {},60,100,1,0,100};ui.poll();ui.choose(41,.349);assert(ui.value==35);
    ui.choose(29);assert(!ui.pending);ui.choose(2);emit("buff");ui.choose(11);assert(!ui.pending);
    ui.choose(3);emit("cost");ui.choose(10);transform47::queued->dialog={{},5,2,.1,0,20};ui.poll();
    ui.choose(41,.25);ui.choose(42);ui.choose(31);assert(std::abs(transform47::received-5.1)<.000001);
    f<<"}";assert(f.good());
}
