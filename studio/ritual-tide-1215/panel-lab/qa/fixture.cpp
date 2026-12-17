// Offline-only: compile production layouts with a deterministic game state.
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <string>
#include <chrono>
#include <mutex>
#include <unordered_map>
#include <utility>
#include <optional>
#include <set>
#include <functional>
#include <format>
#include <iostream>
#include "Panel46.h"
#include "PanelSpellTree.h"
#include "ScarletPolicy.h"
namespace RE {
 using FormID=uint32_t;
 struct TESQuest{};
 struct AlchemyItem{const char* label="浓缩精液药剂";const char* GetName()const{return label;}};
 struct PlayerCharacter{
    static PlayerCharacter* GetSingleton(){static PlayerCharacter p;return &p;}
    auto GetActorBase(){return this;}int GetSex(){return 1;}
 };
}
int testFamily=0;
template<class...A> int IsUBEActor(A...){return testFamily;}
int GameplayQuest(RE::TESQuest*){return 1;}
template<class...A> std::vector<float> TransformBonuses(A...){return {180,180,180,90};}
namespace weilong {
 #include "WeiLongBundles.inc"
 template<class T>T* form(int k){static T t[2];return t+(k%2);}
 bool ready(){return true;}
}
namespace scarlet{
 using namespace psq::scarlet;
 #include "ScarletCatalog.inc"
 State saved;
 InkHistory inkHistory;
 State get(){return saved;}
 template<class F>void update(F f){f(saved);}
}
namespace appearance22{
 template<class T>void Invalidate(T&){}
 template<class...A>void QueueSatietyPaint(A...){}
 std::mutex jobsLock;
 std::string tattooStatus="Active",tattooNodes="Body [Ovl5]";
 int bodySlotLimit=24;
}
namespace panelKeys{
 constexpr int count=4;
 int capture=-1;
 const char* title(){return "快捷键";}
 std::string name(int n){return "F"+std::to_string(3+n);}
 const char* label(int n){return "打开魅魔面板";}
}
namespace tattooVisibility42{bool transformOnly=true;}
namespace external33{bool HasNiOverride(void*){return true;}}
namespace potion42{
 struct Context{bool enabled=true,script=true,autoMode=false,manualMode=true;int percent=62,threshold=51;double efficiency=1.25;RE::PlayerCharacter* player=RE::PlayerCharacter::GetSingleton();};
 Context Read(){return {};}
 constexpr int perBottle=5000,tiers=8;
 int storedNow=27700;
 int balance(){return storedNow;}
 int bottles(int n){return n/perBottle;}
 int remainder(int n){return n%perBottle;}
 bool automatic(bool,int a,int b){return a>b;}
 RE::AlchemyItem A{"精液药剂（小）"},B{"浓缩精液药剂"};
 struct Info{int max=5,cost=4,owned=20;RE::AlchemyItem *input=&A,*output=&B;};
 Info RecipeInfo(RE::PlayerCharacter*,int){return {};}
 struct Spec{int output;};
 Spec recipe(int n){return {n};}
 int count(RE::PlayerCharacter*,RE::AlchemyItem*){return 20;}
}
namespace transform47{
 #include "common.inc"
 void Cancel(int=0){}
 bool IsDrawing(int){return true;}
 namespace gear50{
 #include "seed.inc"
 }
 namespace snapshot50{
 struct Job{int q=0;RE::TESQuest* quest{}; RE::PlayerCharacter* actor=RE::PlayerCharacter::GetSingleton();
 std::unordered_map<std::string,int> fields;std::string key;
 bool flag(std::string s){if(s=="UninstallPrepared"||s=="UninstallCleanupBusy")return false;return fields.contains(s)?fields.at(s):true;}
 int integer(std::string s){return fields.contains(s)?fields.at(s):s=="HenshinBuffMode"?1:0;}
 auto& field(std::string s){key=s;return *this;}
 void SetBool(bool v){fields[key]=v;}void SetSInt(int i){fields[key]=i;}
 float GetFloat(){return 1;}};
 #include "page.inc"
 }
 namespace runtime34{int Rank(snapshot50::Job&){return 9;}}
 namespace ink50{scarlet::Ink defaults(snapshot50::Job&){scarlet::Ink a;a.mode=2;a.colorByEnergy=1;return a;}}
 #include "ink.inc"
}
#include "view.inc"
namespace souls37{constexpr int open=77; const char* title(){return "吸收龙魂";}}
std::ofstream out("qa/views.tsv",std::ios::binary);
using Row=transform47::Row;
using Page=transform47::snapshot50::Page;
void sampleSummary(Settings& t){
 auto& page=t.pages[0];page=std::vector<Row>{};
 for(auto [tag,value]:std::vector<std::pair<std::string,std::string>>{{"TransformPart0","为龙 · 原色裙装"},{"TransformPart1","海伦娜魅魔"},{"TransformPart2","海伦娜魅魔"},{"TransformPart3","紫龙角 · +4"},{"TransformPart4","DX魅魔"},{"SwitchWings","黑羽毛之翼"}})
     page->push_back({tag,"menu",tag,value,0});
 t.pages[1]=std::vector<Row>{{"BodySelection","menu","身形预设","3BA · Natural",0}};
 t.pages[4]=std::vector<Row>{{"PlayerSuccubusSchlong","menu","魅魔装备","TRX 普通",0},{"SuccubusHeight","slider","身高","100%",0}};
}
void render(std::string name,Settings settings,int transform,int pg=0){
 panel46::Report visibleReport;visibleReport.rank=9;visibleReport.xp=2930;visibleReport.threshold=8200;visibleReport.energy=830;visibleReport.capacity=1530;visibleReport.transformed=1;visibleReport.acquired=7;visibleReport.records={7,56,12,2,19};visibleReport.attributes={42,23,50,12};visibleReport.canStrengthen=true;
 std::vector<panel46::Op> ops;
 bool purchaseChoice=false,soulDialog=false;
 if(!transform){
    panel46::State state{};
    ops=panel46::layout(visibleReport,state);
    #include "home.inc"
 } else {
    settings.tab=transform;
    if(transform==1)sampleSummary(settings);
    ops.push_back({"header",0,0,1280,86,-1,"$PSQPanel_Title",""});
    pg=transform==1?6:4;
    settings.paint(ops,&visibleReport);
    ops.push_back({"option",1084,20,144,43,92,"$PSQPanel_Close","×","close"});
 }
 #include "ops.inc"
 out<<'@'<<name<<'\t'<<pg<<"\t-1\n";
 for(int i=0;i<int(ops.size());++i){
    auto& o=ops[i];for(auto* v:{&o.a,&o.b})for(char& c:*v)if(c=='\n'||c=='\r'||c=='\t')c=' ';
    out<<o.kind<<'\t'<<o.x<<'\t'<<o.y<<'\t'<<o.w<<'\t'<<o.h<<'\t'<<o.id<<'\t'<<o.a<<'\t'<<o.b<<'\t'<<roles[i]<<'\n';
 }
}
int main(){
 render("home",{},0);
 Settings t;t.tab=1;t.category=4;t.transformPart=3;
 Page p;p.add("PlayerSuccubusSchlong","变身配件","TRX 普通",0,"menu");
 p.add("PlayerHumanSchlong","人形配件","TRX 普通",0,"menu");
 p.toggle("HenshinPenis","变身时切换装备",true);
 p.toggle(Settings::gateKeys[0],"变身尺寸",true);p.toggle(Settings::gateKeys[1],"独立下部",true);
 p.slider(Settings::scaleKeys[0],"主部件",1.25f);p.slider(Settings::scaleKeys[1],"下部",1.f);
 t.rows=p.rows;
 render("TRX",t,1);
 {
    auto copy=t;
    assert(copy.moveScale(260,-1,true,false,true)&&copy.axisValue(0)==124);
    assert(copy.pending&&copy.accepts(260)&&!copy.accepts(265));
    assert(copy.moveScale(260,99,false,true,true)&&copy.axisValue(0)==300);
    assert(copy.moveScale(261,-99,false,true,true)&&copy.axisValue(1)==25);
    assert(copy.scaleQueue[0]==300&&copy.scaleQueue[1]==25);
    transform47::Result done{};done.task=transform47::Task::commit;
    for(int expected:{0,1,-1}){copy.pending=0;assert(copy.finishScale(done));assert(copy.scaleInFlight==expected);}
    assert(copy.bothAxes(false)&&copy.axisValue(0)==100&&copy.axisValue(1)==100);
    assert(copy.bothAxes(true)&&copy.axisValue(0)==300&&copy.axisValue(1)==25);
 }
 {
    auto copy=t;
    assert(copy.startEntry(Settings::firstScaleText));render("type",copy,1);
    for(char ch:std::string("3.01"))copy.entryChar(ch);
    assert(!copy.entered());assert(!copy.inputAction(Settings::acceptEntry));
    assert(copy.inputAction(Settings::cancelEntry)&&copy.axisValue(0)==125);
    assert(copy.startEntry(Settings::firstScaleText+1));
    for(char ch:std::string("2.71"))copy.entryChar(ch);
    assert(copy.inputAction(Settings::acceptEntry));assert(copy.axisValue(1)==271&&copy.axisValue(0)==125);
    assert(copy.pending&&copy.scaleInFlight==1);
 }
 t.rows[0].value="关闭";render("off",t,1);
 t={};t.tab=1;t.category=5;t.transformSide=Settings::TransformSide::tattoo;
 transform47::snapshot50::Job j;
 transform47::ink50::rows(j,t.rows);render("ink",t,1);
 t.tattooSection=1;render("color",t,1);
 t.tattooSection=2;render("links",t,1);
 t.tattooSection=0;t.inkArea=3;render("hands",t,1);
 {
    using namespace transform47;
    using namespace transform47::ink50;
    transform47::Dialog d;
    auto doIt=[&](const std::string& what,int i,int s,double val=0){
       Row r{"Ink:"+what,"","test","",0,i,0,{},s};return run(j,Task::commit,r,val,d);
    };
    auto build=[&](){t.rows.clear();rows(j,t.rows);};
    const auto saved=scarlet::get();
    assert(!doIt("design",0,0,18));
    assert(doIt("design",0,0,17)&&j.integer("SuccubusTattooSelection")==18);
    assert(doIt("tint",3,1,0x332211));
    auto after=scarlet::get();
    assert(after.ink[3].tint==0x332211 && after.manualMark==18);
    for(int i:{0,1,2,4})assert(after.ink[i]==saved.ink[i]);
    assert(!doIt("undo",2,1));assert(!doIt("undo",3,0));
    t.tattooSection=1;build();assert(t.inkUndo());render("inkHistory",t,1);
    assert(doIt("undo",3,1));assert(scarlet::get().ink==saved.ink);
    assert(!doIt("undo",3,1));
    assert(doIt("active",3,0)&&scarlet::get().regionMask==13);
    assert(!doIt("tint",3,1,0xff00));
    assert(doIt("active",2,0)&&scarlet::get().regionMask==5);
    assert(doIt("active",4,0)&&scarlet::get().regionMask==1);
    assert(doIt("active",1,0)&&scarlet::get().regionMask==0&&!j.flag("HenshinTattoo"));
    assert(doIt("all",0,0)&&scarlet::get().regionMask==15);
    assert(doIt("undo",0,0)&&scarlet::get().regionMask==0);
    assert(doIt("all",3,0)&&scarlet::get().regionMask==15);
    assert(doIt("tint",3,1,0x314151)&&doIt("high",3,2,0x555511));
    assert(doIt("captureLow",3,2)&&scarlet::get().ink[3].low==0x314151);
    assert(doIt("captureHigh",3,2)&&scarlet::get().ink[3].high==0x314151);
    assert(doIt("undo",3,2)&&scarlet::get().ink[3].high==0x555511);
    assert(doIt("reset",3,1)&&scarlet::get().ink[3].tint==0xffffff&&scarlet::get().ink[3].high==0x555511);
    assert(doIt("reset",3,2)&&scarlet::get().ink[3].active==0);
    assert(doIt("reset",3,0)&&scarlet::get().regionMask==13);
    testFamily=1;j.fields["SuccubusTattooSelection"]=19;build();
    assert(t.bellyIcon()==0);
    t.tattooSection=0;render("ube",t,1);
    for(auto& r:t.rows)if(r.key=="Ink:active"||r.key=="Ink:all"){
        assert(!r.toggleState.value_or(true));
        if(r.key=="Ink:active" && r.slot==0)assert(!(r.flags&1));
        else assert(r.flags&1);
    }
    render("retired",t,1);
    assert(!doIt("active",2,0)&&!doIt("all",0,0)&&!doIt("design",0,0,18));
    assert(doIt("design",0,0,0)&&j.integer("SuccubusTattooSelection")==1);
    assert(scarlet::get().regionMask==13);
    testFamily=0;scarlet::saved=saved;scarlet::inkHistory={};j.fields.clear();build();
    std::cout<<"ink undo/old saves/5 areas/UBE and dial queue OK\n";
 }
 t.screen=Settings::Screen::choices;t.selected={"Ink:design","menu","腹部 · 纹身图案","",0};
 static_assert(std::size(scarlet::designs)==19);
 for(int i=1;i<int(std::size(scarlet::designs));++i){
    t.dialog.options.push_back(scarlet::designs[i]);
    assert(t.markId(scarlet::designs[i])==i);
 }
 assert(t.dialog.options.size()==18);
 t.dialog.start=16;t.positionChoice(16);render("gallery",t,1);
 t.screen=Settings::Screen::color;t.selected={"Ink:tint","color","基础颜色","",0};t.value=0xff689c;
 render("picker",t,1);
 assert(t.startEntry(Settings::showEntry));
 for(char ch:std::string("5CF53D"))t.entryChar(ch);
 render("hex",t,1);assert(t.inputAction(Settings::acceptEntry));assert(t.value==0x5CF53D);
 t={};t.tab=1;t.category=0;t.transformPart=5;t.transformSection=1;
 t.rows={{"TransformPart3","menu","恶魔角","为龙 · 紫龙角",0},{"SG:p3","menu","头饰组合","自选 · 4 件",0,3},
 {"SG:h0","menu","头冠","黄金 · 头环",0,3},{"SG:h1","menu","耳饰","Casual · 圣罗兰耳坠",0,3},
 {"SG:h2","menu","面纱","面纱（紫）",0,3},{"SG:h3","menu","眼罩","Basics · 蕾丝眼罩-单层款A",0,3},
 {"SG:x3","menu","清空头饰","›",0,3}};
 assert(t.filtered().size()==6);
 render("head",t,1);
 {
    using namespace psq::scarlet;
    WardrobeSelection was{0,101,0x13746},live=was;
    was.ids={0x860,0x820,0,0};
    live.ids={0x860,pieceKey(1,0x812),0,pieceKey(1,0x859)};
    WardrobeHistory h;h.remember(was,live);
    assert(h.available(live));assert(!h.available(was));
    auto changed=live;changed.ids[0]=0;assert(!h.available(changed));
    changed=live;changed.race++;assert(!h.available(changed));
    changed=live;changed.family=1;assert(!h.available(changed));h.remember(live,changed);assert(!h.available(changed));
    assert(conflicts(14,0,0x87c,0x88a)&&conflicts(0,14,0x88a,0x87c)&&!conflicts(0,14,0x88a,0x81a));
    assert(!t.gearUndo());
    auto copy=t;copy.rows.push_back({"GearUndo50","read","","",1,3,0x13746});
    assert(copy.gearUndo() && copy.gearUndo()->slot==3 && copy.filtered().size()==t.filtered().size());
    render("gearHistory",copy,1);
    copy.transformPart=1;assert(!copy.gearUndo());copy.transformPart=5;copy.transformSection=0;assert(!copy.gearUndo());
    std::cout<<"wardrobe undo guards OK\n";
 }
 t.transformSection=0;render("horn",t,1);
 assert(t.filtered().size()==1 && t.filtered()[0]->key=="TransformPart3");
 for(const auto& [part,name]:std::vector<std::pair<int,std::string>>{{1,"chest"},{2,"glove"},{4,"boot"},{7,"tail"}}){
    auto copy=t;
    int g=transform47::gear50::partAt[part];
    assert(copy.changeTransformSection(Settings::partFirst+part));
    assert(!copy.changeTransformSection(Settings::subsectionFirst+1));
    assert(copy.transformSection==0);
    auto key="TransformPart"+std::to_string(g);
    // Old split rows must not leak into the single combined selector.
    for(const auto* prefix:{"SG:p","SG:s","SG:x"})copy.rows.push_back({std::string(prefix)+std::to_string(g),"menu","obsolete","stale",0,g});
    copy.rows.push_back({key,"menu",transform47::translate("$PSQ_"+key),std::string("为龙 · ")+weilong::wlBundles[g][0].name,0,g});
    assert(copy.filtered().size()==1 && copy.filtered()[0]->key==key);
    render(name,copy,1);
    copy.rows.push_back({"GearUndo50","read","","",1,g,0x13746});
    assert(copy.gearUndo() && copy.gearUndo()->slot==g && copy.filtered().size()==1);
    if(g==0)render("chestUndo",copy,1);
    copy.screen=Settings::Screen::choices;
    copy.selected=*copy.filtered()[0];
    copy.dialog.options={"关闭","DX魅魔","海伦娜魅魔","龙之公主","凤蝶深渊","TERA魅魔2","信浓魅魔","吸血鬼","X 魅魔"};
    for(const auto& pack:weilong::wlBundles[g])copy.dialog.options.push_back(std::string("为龙 · ")+pack.name);
    copy.dialog.start=9;copy.positionChoice(9);
    render(name+"List",copy,1);
 }
 t.transformPart=5;t.transformSection=2;t.category=1;
 t.screen=Settings::Screen::choices;t.selected={"SuccubusEyeMaterial","menu","眼睛材质","",0};t.dialog.options={"关闭"};
 for(auto name:Settings::eyeNames)t.dialog.options.push_back(name);
 render("eyes",t,1);assert(t.startEntry(Settings::showEntry));
 for(char c:std::string("TGHEARTEYE02"))t.entryChar(c);
 assert(t.findEye()==2);render("lookup",t,1);
 assert(t.inputAction(Settings::acceptEntry));assert(t.focus==12);
 {
    auto copy=t;copy.tab=1;copy.selected.key="SwitchWings";copy.selected.label="翅膀";
    copy.dialog.options={"关闭","黑羽毛之翼","束缚冰霜龙之翼","灵魂猎犬白之翼"};
    copy.dialog.start=0;copy.positionChoice(0);
    render("wingList",copy,1);
    assert(copy.startEntry(Settings::showEntry));
    for(char c:std::string("HYM"))copy.entryChar(c);
    assert(copy.findEye()==1);copy.typed="BINGSHUANG";assert(copy.findEye()==2);
    render("wingFind",copy,1);
    copy.typed="4";assert(copy.findEye()==3);
    assert(copy.inputAction(Settings::acceptEntry));assert(copy.focus==13);
    copy=t;assert(copy.startEntry(Settings::showEntry));copy.typed="AIXIN";assert(copy.findEye()==27);copy.typed="TGAX";assert(copy.findEye()==1);
    copy.typed="NONEXISTENT";assert(copy.findEye()<0);
    copy=t;copy.screen=Settings::Screen::rows;copy.tab=4;copy.category=4;
    assert(copy.editPref(Settings::wheelDevice)&&scarlet::get().wheel==1);
    assert(copy.editPref(Settings::wheelDevice)&&scarlet::get().wheel==2);
    assert(copy.editPref(Settings::wheelDevice)&&scarlet::get().wheel==0);
    copy.category=1;copy.rows={{"Header","read","魅魔夜视","",1,-1,0,{},1},{"SuccubusNightEyeStrength","slider","夜视强度","60%",0,-1,0,{},1},{"HotkeyNightEye","read","热键","",1,-1,0,{},1}};
    render("night",copy,4);
    copy.category=2;copy.rows={{"Header","read","互动框架","",1,-1,0,{},2},{"AutoGenderSwitch","toggle","在 SexLab 中将扶她视为男性","开启",0,-1,0,{},2}};
    copy.rows.back().toggleState=true;render("sexlab",copy,4);
 }
 t.selected.key="ThrallEyes0";render("allEyes",t,3);
 t={};t.tab=4;t.category=5;render("audio",t,4);
 t.category=4;render("ui",t,4);
 t.category=3;render("keys",t,4);
 t={};t.tab=3;t.memberSlot=0;t.memberOwner=1234;
 p={};p.read("$PSQ_ThrallCapacity","2 / 3");
 for(int i=0;i<2;i++){
    p.slot=i;p.actor=1234+i;p.member=i?"莱迪亚":"瑟拉娜";
    p.read("$PSQ_ThrallLevel","39");p.read("$PSQ_ThrallRace","诺德人");p.read("$PSQ_ThrallJoined","34 天");
    p.read("$PSQ_ThrallHealth","520 / 710");p.read("$PSQ_ThrallMagicka","350 / 400");p.read("$PSQ_ThrallStamina","302 / 570");p.read("$PSQ_ThrallSkillRate","+50%");p.read("$PSQ_ThrallStatus","健在");
    p.add("ThrallTattoo"+std::to_string(i),"眷属纹身",scarlet::designs[10],0,"menu");
    p.add("ThrallEyes"+std::to_string(i),"眼睛材质","猩红",0,"menu");
    for(auto k:{"ThrallSkillDetails","ThrallRecall","ThrallRelease"})p.add(k+std::to_string(i),k,"",0,"text");
 }
 t.rows=p.rows;render("roster",t,3);
 t={};t.tab=2;p={};p.header("$PSQ_DrainSettings");
 for(auto k:{"AllowKill","ProtectLovedFromDrainKill","PSQPartnerRoles042","AllowDrainFromFemale","AllowDrainFromBeast","AllowDrainFromUndead","FastMode"})p.toggle(k,k,true);
 p.add("SkillDrainMode","技能吸取","最高技能 · 至多 9 级",1,"read");p.add("AttributeDrainMode","属性吸取","三项各 20 点",1,"read");
 p.add("RacialTraitDrainMode","种族特性夺取","永久",0,"menu");p.slider("DrainValueMultipliers","倍率",1.25f);p.slider("FastModeTime","时间",12);p.slider("AutoExtractSemenPotionThreshold","阈值",50,true);
 p.header("$PSQ_PanelAlchemy");t.rows=p.rows;
 render("drain",t,2);
 potion42::storedNow=14998;render("full",t,2);
 potion42::storedNow=15000;t.category=3;t.potionGroup=2;render("synth",t,2);
 return 0;
}
