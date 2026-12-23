#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <optional>
#include <cstdio>
#include <string_view>
#include <string>
#include <vector>
#include "PanelLocale.h"

namespace panel46 {
struct Trait { std::string name,race; int status; };
struct Report {
    int rank{}, acquired{}; bool canStrengthen{};
    float xp{}, threshold{}, energy{}, capacity{}, daily{}, cooldown{}, cost{}, walk{}, transformed{};
    std::array<float,4> attributes{};
    std::array<float,18> skills{};
    float skillTotal{};
    std::array<int,5> records{};
    std::vector<std::string> unlocks;
    struct Projection {
        float cooldown, cost, walk, transformed;
        int members;
    };
    int members{};
    std::optional<Projection> next;
};
constexpr std::array skillNames{"单手武器","双手武器","弓术","格挡","锻造","重甲","轻甲","扒窃","开锁","潜行","炼金","口才","变幻","召唤","毁灭","幻术","恢复","附魔"};
constexpr std::array titles{"尚未成为魅魔","初级魅魔","下等魅魔","次等魅魔","中等魅魔","高等魅魔","魅魔贵族","魅魔公主","魅魔皇后","魅魔女帝","魅魔女神"};
inline std::string number(float x) {
    if (!std::isfinite(x)) return "—";
    char buf[64]; snprintf(buf,sizeof(buf),"%.1f",static_cast<double>(x));
    std::string s(buf); if(s.ends_with(".0"))s.resize(s.size()-2); return s;
}
struct BodyProportionSlider {
    std::string_view key;
    int id;
    double low,high,step,displayFactor;

    double at(double ratio) const {
        if(!std::isfinite(ratio)||!(high>low)||!(step>0.))return low;
        return std::clamp(low+std::round(std::clamp(ratio,0.,1.)*(high-low)/step)*step,low,high);
    }
};
// Match the existing slider ranges and use the movie's three range input IDs.
inline constexpr std::array bodyProportionSliders{
    BodyProportionSlider{"SuccubusHeight",41,.01,6.,.01,100.},
    BodyProportionSlider{"TransformChestScale04",44,50.,200.,1.,1.},
    BodyProportionSlider{"SuccubusButt",47,.01,4.,.01,100.}
};
constexpr const BodyProportionSlider* bodyProportionSlider(std::string_view key) {
    for (const auto& slider:bodyProportionSliders)
        if (slider.key==key) return &slider;
    return nullptr;
}
constexpr int bodyAxis(int id){
    for(int i=0;i<int(bodyProportionSliders.size());++i)
        if(bodyProportionSliders[i].id==id)return i;
    return -1;
}
// The settings panel receives wheel detents and physical key states, not
// frame deltas. Ctrl is always one tick. Shift moves ten ticks on every rail.
constexpr int railTicks(int ticks,unsigned modifiers,bool reverse=false){
    return std::clamp(ticks,-64,64)*(reverse?-1:1)*((modifiers&12u)?1:(modifiers&3u)?10:1);
}
inline int inputInt(double v,int fallback=-1){
    return std::isfinite(v) && v>=-2147483648. && v<=2147483647. ? int(v) : fallback;
}
inline int moveQuantity(int amount,int limit,int ticks,bool reset){
    if(limit<1)return 0;
    if(reset)return 1;
    return int(std::clamp<std::int64_t>(std::int64_t(amount)+ticks,1,limit));
}
struct ProportionChanges {
    std::array<std::optional<double>,bodyProportionSliders.size()> latest{};
    std::array<std::optional<double>,bodyProportionSliders.size()> confirmed{};
    double sent{};
    int writing=-1;
    bool queued() const {return std::any_of(latest.begin(),latest.end(),[](const auto& n){return n.has_value();});}
    void clear(){latest={};confirmed={};sent=0.;writing=-1;}
    void set(int i,double v){if(i>=0 && i<int(latest.size()) && std::isfinite(v))latest[i]=v;}
    int pop(){
        if(writing>=0)return -1;
        for(int i=0;i<int(latest.size());++i)if(latest[i])return writing=i;
        return -1;
    }
};
constexpr double bodyProportionDisplayFactor(std::string_view key) {
    const auto* slider=bodyProportionSlider(key);
    return slider ? slider->displayFactor : 0.;
}
inline std::string sliderValueText(std::string_view key,double value,bool percent=false) {
    const double factor=bodyProportionDisplayFactor(key);
    if (!std::isfinite(value)) return "—";
    return number(float(value*(factor>0 ? factor : 1.))) + (factor>0 || percent ? "%" : "");
}
inline std::string sliderRangeText(std::string_view key,double value,double low,double high,double step) {
    const double factor=bodyProportionDisplayFactor(key);
    const double units=factor>0 ? factor : 1.;
    // Flash uses these display bounds for drag feedback. Native commits use the original bounds.
    return number(float(value*units))+"|"+std::to_string(high>low&&std::isfinite(value)?std::clamp((value-low)/(high-low),0.,1.):0.)
        +"|"+std::to_string(low*units)+"|"+std::to_string(high*units)+"|"+std::to_string(step*units);
}
inline float fraction(float value,float cap) {
    return std::isfinite(value)&&std::isfinite(cap)&&cap>0 ? std::clamp(value/cap,0.f,1.f) : 0.f;
}
inline float ease(float t) {t=std::clamp(t,0.f,1.f);return t*t*(3.f-2.f*t);}
enum class Page {home,skills,traits,progress};
enum class Sound {silent,focus,accept,back,flip,openPanel,closePanel,switchTab};
struct State {
    Page page=Page::home;
    int focus{}, group=1, sheet{};
    static constexpr int traitsPerColumn=12, traitsPerSheet=2*traitsPerColumn;
    bool close{};
    std::vector<Trait> traits;
    bool ready{},failed{};
    int count(int status) const {
        return static_cast<int>(std::count_if(traits.begin(),traits.end(),[=](auto& t){return t.status==status;}));
    }
    int pages() const {return (std::max)(1,(count(group)+traitsPerSheet-1)/traitsPerSheet);}
    int buttons() const {return page==Page::home?4:page==Page::traits?6:1;}
    Sound back() {
        if(page==Page::home)close=true;
        else {focus=page==Page::skills?0:page==Page::traits?1:2;page=Page::home;}
        return Sound::back;
    }
    Sound flip(int by) {
        int next=std::clamp(sheet+by,0,pages()-1);
        if(next==sheet)return Sound::silent;
        sheet=next;return Sound::flip;
    }
    Sound choose(int i) {
        if(i<0||i>=buttons())return Sound::silent;
        focus=i;
        if(page==Page::home && i<3) {
            page=std::array{Page::skills,Page::traits,Page::progress}[i];
            focus=0;group=1;sheet=0;return Sound::accept;
        }
        if(page==Page::traits && i<3) {
            int next=std::array{1,0,2}[i];
            if(next==group)return Sound::silent;
            group=next;sheet=0;return Sound::accept;
        }
        if(page==Page::traits && i<5)return flip(i==3?-1:1);
        return back();
    }
    Sound key(std::string_view key) {
        if(key=="back")return back();
        if(key=="ok")return choose(focus);
        if(page==Page::traits && (key=="left"||key=="right"))return flip(key=="left"?-1:1);
        if(key!="up"&&key!="down"&&key!="left"&&key!="right")return Sound::silent;
        int old=focus;focus=(focus+buttons()+(key=="up"||key=="left"?-1:1))%buttons();
        return focus==old?Sound::silent:Sound::focus;
    }
};
struct Op {std::string kind; int x,y,w,h,id;std::string a,b,role,key;};
// Divide the available span exactly, including the remainder pixel.
struct Grid {
    int left, span, gap, count;
    int x(int i) const { return left + i*(span+gap)/count; }
    int width(int i) const { return x(i+1)-x(i)-gap; }
};
inline bool controlKind(std::string_view k){
    constexpr std::array kinds{"upgradeIcon","tab","option","range","button","spellNode",
        "spellIcon","toggleOn","toggleOff","paletteChip","scrollThumb","transformPick","potionButton"};
    return std::find(kinds.begin(),kinds.end(),k)!=kinds.end();
}
struct Offer { const char* name; int gain,cost,button,attribute; };
inline constexpr std::array<Offer,5> offers{{
    {"法力上限",10,1000,70,1},{"负重上限",50,1000,71,-1},{"天赋点",1,3000,72,-1},
    {"生命上限",10,1000,75,0},{"耐力上限",10,1000,76,2}
}};
inline int choiceForButton(int button){
    for(size_t i=0;i<offers.size();++i)if(offers[i].button==button)return int(i+1);
    return 0;
}
inline void purchaseDialog(std::vector<Op>& ops,const Report& r,int choice){
    if(choice<1 || choice>int(offers.size()))return;
    const auto& offer=offers[choice-1];
    const bool enough=r.energy>=offer.cost;
    ops.push_back({"purchaseSheet",418,163,444,394,-1,std::to_string(choice),""});
    ops.push_back({"small",493,191,331,29,-1,std::string("强化")+offer.name,""});
    ops.push_back({"gainHero",446,238,388,75,-1,"+"+std::to_string(offer.gain),""});
    ops.push_back({"centerSmall",444,320,392,28,-1,psq::paneltext::Format("累计强化　+{}　→　+{}",r.records[choice-1],static_cast<long long>(r.records[choice-1])+offer.gain),""});
    ops.push_back({"row",455,386,370,28,-1,"消耗魅魔能量",number(float(offer.cost))});
    ops.push_back({"row",455,426,370,28,-1,enough?"强化后剩余":"尚缺能量",number(std::abs(r.energy-offer.cost))});
    ops.push_back({"option",556,492,91,39,74,"取消","","cancel"});
    ops.push_back({enough?"button":"disabled",669,492,156,39,enough?73:-1,enough?"确认强化":"能量不足","","primary"});
}
inline constexpr int growthCardCenter=244;
inline constexpr int growthIconSpacing=119;
inline std::vector<Op> layout(const Report& r,const State& s) {
    std::vector<Op> out;
    auto add=[&](std::string k,int x,int y,int w,int h,std::string a={},std::string b={},int id=-1){
        out.push_back({std::move(k),x,y,w,h,id,std::move(a),std::move(b)});
    };
    auto row=[&](int x,int y,int w,std::string a,std::string b){add("row",x,y,w,26,a,b);};
    auto btn=[&](int id,int x,int y,int w,std::string a,std::string b="›"){add("button",x,y,w,36,a,b,id);};
    auto head=[&](int x,int y,int w,std::string label){add("head",x,y,w,38,label);};
    auto gain=[](float v){return "+"+number(v);};
    const auto sub=s.page==Page::home?"成长概览":s.page==Page::skills?"全部技能":s.page==Page::traits?"种族特性":"等级与解锁";
    add("header",0,0,1280,86,"$PSQPanel_Title",sub);
    if(s.page==Page::home) {
        add("emblem",growthCardCenter-74,123,148,148,"","",r.rank);
        add("centerSmall",growthCardCenter-174,295,348,24,r.rank?psq::paneltext::Resolve("$PSQPanel_Rank")+"  "+std::to_string(r.rank):"魅魔身份");
        add("rankTitle",growthCardCenter-174,324,348,52,titles[std::clamp(r.rank,0,10)]);
        add("meter",75,401,338,46,"成长经验",number(r.xp)+(r.rank==10?"  ·  "+psq::paneltext::Resolve("满级"):r.threshold>0?" / "+number(r.threshold):""),0);
        add("meter",75,459,338,46,"魅魔能量",number(r.energy)+" / "+number(r.capacity),1);
        row(75,526,338,"距下一级",r.rank==10?"已满级":r.rank?number((std::max)(0.f,r.threshold-r.xp)):"—");
        row(75,560,338,"每日能量消耗",number(r.daily));btn(2,75,601,338,"等级加成与下一级解锁");
        head(474,114,348,"属性成长与强化");
        constexpr std::array purchaseOrder{4,1,5,2,3};
        float poolTotal=r.attributes[3];
        for(int i=0;i<int(purchaseOrder.size());++i){
            const int choice=purchaseOrder[i], y=171+75*i;
            const auto& offer=offers[choice-1];
            const int purchased=r.records[choice-1];
            const float drained=offer.attribute>=0?r.attributes[offer.attribute]:0.f;
            row(474,y,281,offer.name,gain(drained+purchased));
            if(offer.attribute>=0){
                add("small",474,y+30,270,24,psq::paneltext::Resolve("吸取")+" "+gain(drained)+"  "+psq::paneltext::Resolve("强化")+" "+gain(float(purchased)));
                poolTotal+=purchased;
            }
            add("upgradeIcon",772,y-8,50,49,std::to_string(choice),"",r.canStrengthen?offer.button:-1);
        }
        row(474,565,348,"三项合计",gain(poolTotal));
        if(!r.canStrengthen)add("small",474,608,348,25,"魅魔等级达到 4 级后可强化");
        head(866,114,356,"累计吸取技能");
        std::array<int,18> order{};
        for(int i=0;i<18;++i)order[i]=i;
        std::stable_sort(order.begin(),order.end(),[&](int a,int b){return r.skills[a]>r.skills[b];});
        for(int i=0;i<5;++i){
            int j=order[i];row(866,167+i*46,356,skillNames[j],gain(r.skills[j]));
            add("skillTrack",866,195+i*46,356,2,std::to_string(fraction(r.skills[j],r.skills[order[0]])));
        }
        row(866,409,356,"累计技能等级",number(r.skillTotal));btn(0,866,451,356,"查看全部技能");
        head(866,534,356,"种族特性");
        btn(1,866,597,356,"已获种族特性",psq::paneltext::Format("{} 项  ›",r.acquired));
        btn(3,1084,20,144,"$PSQPanel_Close","×");out.back().role="close";
    } else if(s.page==Page::skills) {
        head(54,135,1168,"累计吸取技能");
        for(int j=0;j<18;++j)row(54+j/6*407,215+j%6*54,349,skillNames[j],gain(r.skills[j]));
        row(54,567,350,"累计技能等级",number(r.skillTotal));btn(0,993,600,235,"返回概览","‹");
    } else if(s.page==Page::traits) {
        constexpr std::array filters{"已获取","未获取","其他来源持有"};
        constexpr std::array status{1,0,2};
        for(int i=0;i<3;++i){
            btn(i,54+i*401,136,365,filters[i],s.ready&&!s.failed?std::to_string(s.count(status[i])):"");
            if(s.group==status[i])out.back().role="selected";
        }
        if(!s.ready||s.failed||!s.count(s.group))add("small",58,270,800,38,!s.ready?"正在读取特性…":s.failed?"特性目录读取失败":"暂无此类特性");
        int n=0;
        for(const auto& t:s.traits)if(t.status==s.group){
            int i=n++-s.sheet*State::traitsPerSheet;
            if(i>=0&&i<State::traitsPerSheet)
                row(55+i/State::traitsPerColumn*603,190+i%State::traitsPerColumn*34,553,t.name,t.race);
        }
        btn(3,54,600,188,"上一页","‹");btn(4,267,600,188,"下一页");
        add("small",509,609,260,27,std::to_string(s.sheet+1)+" / "+std::to_string(s.pages()));
        btn(5,993,600,235,"返回概览","‹");
    } else {
        using psq::localization::Display;
        const bool preview=r.next && r.rank>0 && r.rank<10;
        head(54,128,475,preview?Display("当前等级 → 下一级","Current → next rank","現在 → 次のランク","目前等級 → 下一級","현재 등급 → 다음 등급"):"当前等级加成");
        auto compare=[&](std::string a,std::string b){return preview && a!=b ? a+" → "+b : a;};
        auto percent=[&](float v,float to,bool bonus=false){
            auto fmt=[&](float x){return (bonus?gain(x):number(x))+"%";};
            return compare(fmt(v),fmt(to));
        };
        const auto next=r.next.value_or(Report::Projection{});
        row(54,194,475,"龙吼冷却缩减",percent(r.cooldown,next.cooldown));
        row(54,241,475,"当前法术减耗",percent(r.cost,next.cost));
        row(54,288,475,"普通形态移速",percent(r.walk,next.walk,true));
        row(54,335,475,"变身形态移速",percent(r.transformed,next.transformed,true));
        row(54,382,475,Display("眷属上限","Thrall capacity","眷属の上限","眷屬上限","권속 한도"),compare(std::to_string(r.members),std::to_string(next.members)));
        if(preview && std::isfinite(r.threshold) && std::isfinite(r.xp) && r.threshold>0){
            add("meter",54,449,475,46,"成长经验",number(r.xp)+" / "+number(r.threshold),0);
            row(54,520,475,"距下一级",number((std::max)(0.f,r.threshold-r.xp)));
        }
        head(620,128,604,r.rank>0&&r.rank<10?psq::paneltext::Format("等级 {} 解锁",r.rank+1):"下一等级解锁");
        for(size_t i=0;i<r.unlocks.size();++i)add("small",623,192+int(i)*37,598,29,r.unlocks[i]);
        btn(0,993,600,235,"返回概览","‹");
    }
    if(s.page!=Page::home)out.push_back({"option",1084,20,144,43,92,"$PSQPanel_Close","×","close"});
    return out;
}
}

