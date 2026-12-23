#pragma once
#include "Panel46.h"
#include "Localization33.h"

namespace spellpanel {
using psq::localization::Display;
constexpr int open=84, previous=85, next=86, learn=87, back=88, firstSchool=300, firstNode=320;
enum class Status { unavailable, known, rank, skill, energy, ready };
enum School { destruction, illusion, alteration, restoration };
struct Spell {
    const char* property;
    School school;
    int column, tier, rank, skill, cost;
};
// These are the existing PSQ learning menu's properties and requirements.
// Tier and column are visual groupings only.
inline constexpr Spell spells[] = {
    {"SuccuFirebolt",destruction,0,0,2,15,1000},
    {"SuccuIceSpike",destruction,1,0,2,15,1000},
    {"SuccuLightningBolt",destruction,2,0,2,15,1000},
    {"SuccuFireball",destruction,0,1,4,40,2000},
    {"SuccuIceStorm",destruction,1,1,4,40,2000},
    {"SuccuChainLightning",destruction,2,1,4,40,2000},
    {"SuccuIncinerate",destruction,0,2,5,65,3000},
    {"SuccuIcySpear",destruction,1,2,5,65,3000},
    {"SuccuThunderbolt",destruction,2,2,5,65,3000},
    {"SuccuFireStorm",destruction,0,3,6,90,5000},
    {"SuccuBlizzard",destruction,1,3,6,90,5000},
    {"RoseStorm",destruction,2,3,6,90,5000},
    {"SuccuCourage",illusion,0,0,1,0,500},
    {"SuccuCalm",illusion,1,0,2,15,1000},
    {"SuccuFear",illusion,2,0,2,15,1000},
    {"SuccuFury",illusion,3,0,1,0,500},
    {"SuccuRally",illusion,0,1,3,30,1500},
    {"SuccuPacify",illusion,1,1,4,45,2000},
    {"SuccuRout",illusion,2,1,4,30,2000},
    {"SuccuFrenzy",illusion,3,1,3,45,1500},
    {"SuccuCallToArms",illusion,0,2,6,90,5000},
    {"SuccuHarmony",illusion,1,2,6,90,5000},
    {"SuccuHysteria",illusion,2,2,6,90,5000},
    {"SuccuMayhem",illusion,3,2,6,90,5000},
    {"SuccuOakflesh",alteration,0,0,1,0,500},
    {"SuccuStoneflesh",alteration,0,1,3,30,1500},
    {"SuccuIronflesh",alteration,0,2,4,45,2000},
    {"SuccuEbonyflesh",alteration,0,3,5,65,3000},
    {"SuccuDragonhide",alteration,0,4,6,90,5000},
    {"SuccuParalyze",alteration,1,3,5,65,3000},
    {"SuccuFastHealing",restoration,0,0,2,15,1000},
    {"SuccuCloseWounds",restoration,0,1,4,40,2000},
    {"SuccuHealOther",restoration,1,1,4,40,2000},
    {"SuccuGrandHealing",restoration,1,2,5,65,3000},
};
inline constexpr std::array schoolKeys{"Destruction","Illusion","Alteration","Restoration"};
inline constexpr std::array columns{3,4,2,2};
inline constexpr std::array tiers{4,3,5,3};
inline constexpr int roseStorm=11;
inline const char* title(){return Display("法术学习","Learn spells","呪文習得","法術學習", "주문 학습");}
inline const char* school(int i){
    switch(i){
    case destruction:return Display("毁灭系","Destruction","破壊","毀滅系", "파괴마법");
    case illusion:return Display("幻术系","Illusion","幻惑","幻術系", "환영마법");
    case alteration:return Display("变化系","Alteration","変性","變化系", "변화마법");
    default:return Display("恢复系","Restoration","回復","恢復系", "회복마법");
    }
}
inline const char* branch(int s,int col){
    if(s<0 || s>=int(columns.size()) || col<0 || col>=columns[s])return "";
    const std::array names{
        std::array{Display("火焰","Fire","炎","火焰", "화염"),Display("冰霜","Frost","冷気","冰霜", "냉기"),Display("闪电","Shock","雷撃","閃電", "번개"),""},
        std::array{Display("鼓舞","Courage","勇気","鼓舞", "격려"),Display("平静","Calm","鎮静","平靜", "진정"),Display("恐惧","Fear","恐怖","恐懼", "공포"),Display("狂怒","Fury","激昂","狂怒", "분노")},
        std::array{Display("护甲","Protection","防護","護甲", "방어"),Display("控制","Control","拘束","控制", "제어"),"",""},
        std::array{Display("自身恢复","Self-healing","自己回復","自身恢復", "스스로 회복하기"),Display("盟友与范围","Allies and area","味方・範囲","盟友與範圍", "아군 및 범위"),"",""}
    };
    return names[s][col];
}
inline const char* tierName(int s,int tier){
    if(s<0 || s>=int(tiers.size()) || tier<0 || tier>=tiers[s])return "";
    if(s==alteration && tier==0)return Display("新手级","Novice","素人","新手級", "초보자");
    if(s==illusion){
        const std::array names{Display("单体法术","Single target","単体呪文","單體法術", "단일 대상 주문"),
            Display("范围法术","Area spells","範囲呪文","範圍法術", "범위 주문"),Display("大师级","Master","達人","大師級", "달인")};
        return names[tier];
    }
    const std::array names{Display("学徒级","Apprentice","見習い","學徒級", "견습생"),
        Display("精通级","Adept","精鋭","精通級", "숙련자"),Display("专家级","Expert","熟練者","專家級", "전문가"),
        Display("大师级","Master","達人","大師級", "달인")};
    return names[tier-(s==alteration?1:0)];
}
inline const char* status(Status s){
    switch(s){
    case Status::known:return Display("已学会","Known","習得済み","已學會", "습득 완료");
    case Status::rank:return Display("魅魔等级不足","Rank too low","ランク不足","魅魔等級不足", "서큐버스 등급 부족");
    case Status::skill:return Display("法系技能不足","Skill too low","スキル不足","法系技能不足", "마법 숙련도 부족");
    case Status::energy:return Display("魅魔能量不足","Not enough energy","エネルギー不足","魅魔能量不足", "서큐버스 에너지 부족");
    case Status::ready:return Display("学习法术","Learn spell","呪文を習得","學習法術", "주문 습득");
    default:return Display("法术不可用","Spell unavailable","習得不可","法術不可用", "사용할 수 없는 주문");
    }
}
struct Node {
    std::string name;
    Status condition=Status::unavailable;
    int rank{};
    float skill{},energy{};
};
inline std::string requirement(float current,int needed){
    const auto rounded=panel46::number(current);
    const auto required=std::to_string(needed);
    if(current<float(needed) && rounded==required)return "< "+required+" / "+required;
    return rounded+" / "+required;
}
inline const char* receipt(int result){
    switch(result){
    case 1:return Display("法术已学会","Spell learned","呪文を習得しました","法術已學會", "주문을 습득했습니다");
    case -2:return status(Status::known);
    case -3:return status(Status::rank);
    case -4:return status(Status::skill);
    case -5:return status(Status::energy);
    case -6:return Display("未能授予法术","Spell grant failed","呪文を付与できませんでした","未能授予法術", "주문 지급에 실패했습니다");
    default:return Display("学习未完成","Could not learn spell","呪文を習得できませんでした","學習未完成", "주문 습득 실패");
    }
}
using Nodes=std::array<Node,std::size(spells)>;
struct Tree {
    int page=destruction, selected=-1;
    bool update=true;
    void flip(int step){
        constexpr auto total=int(schoolKeys.size());
        page=(std::clamp(page,0,total-1)+total+step%total)%total;
        selected=-1;update=true;
    }
    void select(int id){selected=id;}
    bool valid(int index,const Nodes& nodes)const{
        return index>=0 && index<int(nodes.size()) && spells[index].school==page && !nodes[index].name.empty();
    }
    bool canLearn(const Nodes& nodes)const{return valid(selected,nodes) && nodes[selected].condition==Status::ready;}
    // Preserve the user's selection through a reply, including a just-learned spell.
    // On a new school prefer a ready node, then the nearest unmet requirement.
    void resolve(const Nodes& nodes){
        if(valid(selected,nodes))return;
        selected=-1;
        for(auto state:{Status::ready,Status::energy,Status::skill,Status::rank,Status::known,Status::unavailable}){
            for(int i=0;i<int(nodes.size());++i)if(valid(i,nodes) && nodes[i].condition==state){
                if(selected<0 || spells[i].cost<spells[selected].cost)selected=i;
            }
            if(selected>=0)return;
        }
    }
};
inline void entry(std::vector<panel46::Op>& ops){
    constexpr int center=panel46::growthCardCenter-panel46::growthIconSpacing;
    ops.push_back({"spellIcon",center-30,164,60,60,open,"book|ready",""});
    ops.push_back({"centerSmall",center-55,228,110,26,-1,title(),""});
}
inline std::vector<panel46::Op> layout(const Tree& tree,const Nodes& nodes,bool working,std::string_view message){
    const auto s=std::clamp(tree.page,0,int(schoolKeys.size())-1);
    std::vector<panel46::Op> ops{{"header",0,0,1280,86,-1,"魅魔面板",title()}};
    auto add=[&](const char* k,int x,int y,int w,int h,int id,std::string a={},std::string b={}){
        ops.push_back({k,x,y,w,h,id,std::move(a),std::move(b)});
    };
    int known=0,ready=0,shown=0;
    for(size_t i=0;i<nodes.size();++i)if(spells[i].school==s && !nodes[i].name.empty()){
        ++shown;known+=nodes[i].condition==Status::known;ready+=nodes[i].condition==Status::ready;
    }
    add("head",80,104,212,36,-1,title());
    add("centerSmall",303,104,550,31,-1,
        std::string(status(Status::known))+"  "+std::to_string(known)+" / "+std::to_string(shown)+"    ·    "+
        Display("可学习","Ready","習得可能","可學習","습득 가능")+"  "+std::to_string(ready));
    add("spellIcon",54,148,43,43,previous,"left|ready");
    add("spellIcon",814,148,43,43,next,"right|ready");
    for(int i=0;i<4;++i)add("tab",105+i*174,147,172,42,firstSchool+i,school(i),i==s?"active":"");
    const int span=672/columns[s], step=330/tiers[s];
    for(int col=0;col<columns[s];++col)add("centerSmall",155+col*span,208,span,25,-1,branch(s,col));
    for(int tier=0;tier<tiers[s];++tier)
        add("small",54,257+(tiers[s]-1-tier)*step,96,27,-1,tierName(s,tier));
    auto y=[&](int tier){return 244+(tiers[s]-1-tier)*step;};
    for(int col=0;col<columns[s];++col){
        const int x=155+col*span;
        int previousTier=-2;
        bool previousKnown=false;
        for(size_t i=0;i<nodes.size();++i){
            const auto& spell=spells[i];
            if(spell.school!=s || spell.column!=col || nodes[i].name.empty())continue;
            if(spell.tier==previousTier+1){
                const bool learned=previousKnown && nodes[i].condition==Status::known;
                add("spellLink",x+span/2,y(spell.tier)+22,1,step,-1,
                    learned?"known":nodes[i].condition==Status::ready?"ready":"");
            }
            previousTier=spell.tier;previousKnown=nodes[i].condition==Status::known;
        }
    }
    for(size_t i=0;i<nodes.size();++i){
        const auto& spell=spells[i];const auto& node=nodes[i];
        if(spell.school!=s || node.name.empty())continue;
        const int x=155+spell.column*span;
        const std::array keys{"fire","frost","shock"};
        std::string glyph=s==destruction?keys[spell.column]:s==illusion?"illusion":s==alteration?"alteration":"restoration";
        auto appearance=node.condition==Status::known?"known":node.condition==Status::ready?"ready":"locked";
        add("spellNode",x,y(spell.tier),span,62,firstNode+int(i),glyph+"|"+appearance+(int(i)==tree.selected?"|active":""),node.name);
    }
    add("spellDivider",880,143,1,471,-1);
    const int i=tree.selected;
    if(i>=0 && static_cast<size_t>(i)<nodes.size() && spells[i].school==s && !nodes[i].name.empty()){
        const auto& spell=spells[i];const auto& node=nodes[i];
        const std::array glyphs{"fire","frost","shock"};
        const char* glyph=s==destruction?glyphs[spell.column]:s==illusion?"illusion":s==alteration?"alteration":"restoration";
        add("spellIcon",1010,158,85,85,-1,std::string(glyph)+"|"+(node.condition==Status::known?"known":node.condition==Status::ready?"ready":"locked"));
        add("spellName",900,251,308,48,-1,node.name);
        add("centerSmall",900,303,308,30,-1,std::string(school(s))+" · "+tierName(s,spell.tier));
        add("row",916,359,281,26,-1,Display("魅魔等级","Succubus rank","ランク","魅魔等級", "서큐버스 레벨"),requirement(float(node.rank),spell.rank));
        add("row",916,399,281,26,-1,school(s),requirement(node.skill,spell.skill));
        add("row",916,439,281,26,-1,Display("魅魔能量","Succubus energy","エネルギー","魅魔能量", "서큐버스 에너지"),requirement(node.energy,spell.cost));
        add("small",916,474,281,22,-1,Display("当前 / 所需","Current / required","現在 / 必要","目前 / 所需", "현재 / 필요"));
        const bool available=!working && node.condition==Status::ready;
        add(available?"button":"disabled",916,500,281,43,available?learn:-1,
            working?Display("正在学习…","Learning…","習得中…","正在學習…", "습득 중…"):status(node.condition),"");
        if(!message.empty())add("centerSmall",900,553,308,29,-1,std::string(message));
    }else if(!shown)add("centerSmall",900,303,308,30,-1,status(Status::unavailable));
    add("button",996,604,231,35,back,Display("返回概览","Back to overview","概要に戻る","返回概覽", "현황으로 돌아가기"),"‹");
    add("option",1084,20,144,43,92,"$PSQPanel_Close","×");ops.back().role="close";
    return ops;
}
}
