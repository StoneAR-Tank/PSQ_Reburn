#include <utility>
#include "Panel46.h"
#include <cassert>
#include <fstream>
#include <iomanip>
#include <memory>
namespace transform47 {
std::string translate(std::string key){return key;}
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
#include "TransformView47.inc"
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
        constexpr std::array tabs{"成长概览","变身设置","吸取设置","眷属信息","其他设置"};
        constexpr std::array ids{90,91,93,94,95};
        for(int i=0;i<5;++i)ops.push_back({"tab",309+i*152,21,145,43,ids[i],tabs[i],ui.tab==i?"active":""});
        ops.push_back({"option",1084,20,144,43,92,"关闭","×"});
        if(!first)f<<",";first=false;f<<std::quoted(name)<<":[";
        bool comma=false;for(auto& o:ops){
            if(comma)f<<",";comma=true;
            f<<std::quoted(o.kind)<<","<<o.x<<","<<o.y<<","<<o.w<<","<<o.h<<","<<o.id<<","<<std::quoted(o.a)<<","<<std::quoted(o.b);
        }f<<"]";
    };

    ui.enter(1);transform47::queued->rows=saved;ui.poll();emit("gear");
    ui.enter(2);transform47::queued->rows={
      {"SkillDrainMode","menu","技能吸取模式","按等级",0},{"AttributeDrainMode","menu","属性吸取模式","按等级",0},
      {"RacialTraitDrainMode","menu","种族特性夺取","按等级",0},{"AllowDrainFromFemale","toggle","允许吸取女性","开启",0},
      {"AllowDrainFromBeast","toggle","允许吸取野兽","关闭",0},{"AllowDrainFromUndead","toggle","允许吸取亡灵","关闭",0},
      {"FastMode","toggle","快速模式","开启",0},{"FastModeTime","slider","快速模式时长","15",0}
    };ui.poll();emit("drain");
    ui.enter(3);transform47::queued->rows={{"Read","read","眷属上限","2 / 4",1},
      {"Header","read","莉迪亚","",1,0,123,"莉迪亚"},{"Read","read","等级","46",1,0,123,"莉迪亚"},
      {"Read","read","生命上限","580",1,0,123,"莉迪亚"},{"Read","read","耐力上限","290",1,0,123,"莉迪亚"},
      {"ThrallSkills0","text","查看技能","›",0,0,123,"莉迪亚"},{"Header","read","瑟拉娜","",1,1,321,"瑟拉娜"}
    };ui.poll();ui.choose(61);emit("roster");
    ui.enter(4);transform47::queued->rows={
      {"EnergyBarDisplay","menu","能量条显示样式","简约",0},{"EnergyBarFillDirection","menu","填充方向","从左向右",0},
      {"EnergyBarX","slider","能量条横向位置","72",0},{"EnergyBarY","slider","能量条纵向位置","89",0},
      {"EnergyBarColor1A","color","低能量起始颜色","#C580A4",0},{"EnergyBarColor1B","color","低能量结束颜色","#E9AFCC",0}
    };ui.poll();emit("other");f<<"}";
}
