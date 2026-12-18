#include <cassert>
#include <chrono>
#include <climits>
#include <iostream>
#include <limits>
#include <set>
#include <string>
#include <utility>
#include "Panel46.h"
#include "PanelSpellTree.h"
#include "PotionReserve.h"
#include "ScarletPolicy.h"
namespace RE{using FormID=unsigned;}
namespace transform47{
struct Row{
    std::string key,kind,label,value;
    int flags=0,slot=-1;
    RE::FormID owner=0;
    std::string member;
    bool operator==(const Row&)const=default;
    std::optional<double> sliderValue;
};
#include "PanelRoster50.inc"
}
using transform47::Row;
using transform47::roster50::Rows;
enum class Task{draw,commit};
namespace transform47 {
struct Result {
    Task task=Task::commit;
    bool error=false;
    std::string key,message;
};
}
struct BodyPage {
    enum class TransformSide {part};
    enum class Screen {rows};
    TransformSide transformSide=TransformSide::part;
    Screen screen=Screen::rows;
    int transformPart=8,transformSection=0,tab=1,category=4,pending=0,focus=-1,editingProportion=-1;
    bool sidebarClosed=false,dirty=false;
    double value=0.,editedProportion=0.;
    std::string notice;
    Rows rows;
    Row selected;
    std::array<std::optional<Rows>,5> pages;
    std::vector<std::pair<std::string,double>> writes;
    int refreshes=0;
    BodyPage(){
        for(auto& spec:panel46::bodyProportionSliders){
            Row row;
            row.key=std::string(spec.key);
            row.sliderValue=100./spec.displayFactor;
            rows.push_back(row);
        }
    }
    double sidebarProgress(){return sidebarClosed?1.:0.;}
    std::string writeFailed(){return "error";}
    Row* byKey(std::string_view key){
        for(auto& r:rows)if(r.key==key)return &r;
        return nullptr;
    }
    void request(Task t,double v=0){
        assert(!pending);
        if(t==Task::draw)++refreshes;
        else{pending=1;writes.emplace_back(selected.key,v);}
    }
    void reply(bool error=false,bool stale=false){
        assert(pending);
        pending=0;
        assert(finishBody({Task::commit,error,stale?"mismatched":selected.key,{}}));
    }
    #include "body.inc"
};
void testBody(){
    using namespace panel46;
    BodyPage preview;
    assert(preview.nudgeBody(41,10,false) && preview.heightCard("100%")=="110%");
    preview.category=0;assert(preview.heightCard("100%")=="100%");preview.category=4;
    preview.transformPart=3;assert(preview.heightCard("100%")=="100%");preview.transformPart=8;
    preview.tab=3;assert(preview.heightCard("100%")=="100%");preview.tab=1;
    assert(preview.nudgeBody(41,5,false) && preview.heightCard("100%")=="115%");
    assert(preview.nudgeBody(44,20,false));
    preview.reply();
    assert(preview.heightCard("100%")=="115%" && preview.writes.size()==2);
    preview.reply(true);
    assert(preview.heightCard("100%")=="110%" && *preview.rows[1].sliderValue==100.);
    assert(preview.refreshes==1 && !preview.shapeChanges.queued());
    preview.editingProportion=41;preview.editedProportion=1.10;
    assert(preview.editBodyProportion("left",10) && preview.heightCard("110%")=="100%");
    assert(preview.editBodyProportion("back") && preview.heightCard("100%")=="110%");
    BodyPage page;
    assert(page.nudgeBody(41,1,false) && page.writes.size()==1);
    for(int k=0;k<10000;k++){
        int i=k%3;
        assert(page.commitBodyProportion(bodyProportionSliders[i],((k/3)&1)?.2:.9));
        assert(page.pending && page.refreshes==0 && page.writes.size()==1);
    }
    while(page.pending){page.reply();assert(page.writes.size()<=4);}
    assert(page.writes.size()==4 && page.refreshes==1);
    for(int i=0;i<3;i++){
        const auto& spec=bodyProportionSliders[i];
        assert(page.writes[1+i].first==spec.key && page.writes[1+i].second==page.rows[i].sliderValue.value());
        assert(page.nudgeBody(spec.id,0,true));page.reply();
        assert(std::abs(*page.rows[i].sliderValue*spec.displayFactor-100.)<.00001);
        page.editingProportion=spec.id;page.editedProportion=*page.rows[i].sliderValue;
        assert(page.editBodyProportion("right",railTicks(1,1)));
        assert(page.editBodyProportion("ok"));page.reply();
        assert(std::abs(*page.rows[i].sliderValue*spec.displayFactor-110.)<.00001);
        page.editingProportion=spec.id;page.editedProportion=*page.rows[i].sliderValue;
        assert(page.editBodyProportion("left",railTicks(1,4)));
        assert(page.editBodyProportion("back") && !page.pending);
    }
    for(bool stale:{false,true}){
        BodyPage failed;
        assert(failed.nudgeBody(41,1,false) && failed.nudgeBody(47,1,false));
        failed.reply(!stale,stale);
        assert(!failed.pending && !failed.writingShape() && !failed.shapeChanges.queued());
        assert(failed.writes.size()==1 && failed.refreshes==1 && failed.notice=="error");
    }
    for(auto& r:page.rows)r.flags=1;
    assert(!page.nudgeBody(41,10,false));
    page.rows.clear();
    assert(!page.nudgeBody(44,1,false) && !page.pending);
    std::cout<<"PASS body callback burst 10001 -> 4 writes + one refresh, missing/disabled/stale failures, live card, partial rollback, tab isolation and resets\n";
}
struct View {
    int tab=3,memberSlot=-1,focus{},draws{};
    unsigned memberOwner{};
    bool rosterSummary=true,lastDrawFailed=false,dirty=false;
    Rows rows;
    std::optional<Rows> memberPage,otherPage;
    void request(Task){++draws;}
    #include "poll.inc"
};
Rows members(int count,bool supplemental){
    Rows out;
    for(int k=0;k<count;++k){
        auto row=[&](std::string key,std::string value,std::string kind="read",bool locked=false){
            out.emplace_back(Row{key,kind,"",value,int(locked),k,100u+k,"Member"+std::to_string(k)});
        };
        const auto suffix=std::to_string(k);
        if(!supplemental)row("$PSQ_ThrallHealth","520 / 710");
        row("$PSQ_ThrallJoined",supplemental?"34":"...");
        row("ThrallEyes"+suffix,supplemental?"eyes":"...","menu",!supplemental);
        row("ThrallTattoo"+suffix,supplemental?"design":"...","menu",!supplemental || k==1);
        if(!supplemental)row("ThrallRecall"+suffix,"","text");
    }
    return out;
}
void testRoster(){
    using transform47::roster50::merge;
    using transform47::roster50::field;
    int requestedBefore=0,requestedNow=0;
    for(int n=0;n<=4;++n){
        auto live=members(n,false), captions=members(n,true);
        View cold;cold.rows=live;cold.enter();
        assert(cold.draws==int(n>0) && cold.rows==live && cold.memberSlot==(n?0:-1));
        Rows previous=live;
        assert(merge(previous,captions));
        for(auto& r:previous)if(r.key=="$PSQ_ThrallHealth")r.value="stale";
        for(int round=0;round<1000;++round){
            View v;v.rows=live;v.memberPage=previous;v.enter();
            assert(v.draws==0 && !v.rosterSummary && v.rows.size()==live.size());
#ifdef PSQ_HAS_ROSTER_BEFORE
            View old;old.rows=live;old.before();
            requestedBefore+=old.draws;
            requestedNow+=v.draws;
#endif
            for(const auto& r:v.rows){
                if(field(r)<0)assert(r.value!="stale");
                else {assert(r.value!="...");assert((r.flags!=0)==(field(r)==2 && r.slot==1));}
            }
        }
        View other;other.tab=4;other.otherPage=live;other.enter();
        assert(other.dirty && !other.draws && other.rows==live);
        if(!n)continue;
        for(int failure=0;failure<8;failure++){
            Rows bad=captions;
            if(failure==0)for(auto& r:bad)r.owner+=100;
            if(failure==1)for(auto& r:bad)r.member="renamed";
            if(failure==2)bad.resize(bad.size()-3);
            if(failure==3)bad.push_back(bad.back());
            if(failure==4)bad.pop_back();
            if(failure==5)bad.front().slot=4;
            if(failure==6)bad.back().kind="read";
            if(failure==7)bad.front().owner=0;
            auto copy=live;
            assert(!merge(copy,bad) && copy==live);
            View v;v.rows=live;v.memberPage=bad;v.enter();
            assert(!v.memberPage && v.rows==live && v.draws==1);
        }
    }
    auto duplicate=members(2,true);
#ifdef PSQ_HAS_ROSTER_BEFORE
    assert(requestedBefore==4000 && !requestedNow);
    std::cout<<"PASS nonempty unchanged roster re-entry, supplemental draws "<<requestedBefore<<" -> "<<requestedNow<<", native snapshots retained\n";
#endif
    for(auto& r:duplicate)r.owner=100;
    assert(!transform47::roster50::identity(duplicate));
    std::cout<<"PASS roster 5000 warm reads, 0-4 actors, fresh health, 32 stale/partial cases and settings cache\n";
}
void testRails(){
    using namespace panel46;
    assert(bodyAxis(41)==0 && bodyAxis(44)==1 && bodyAxis(47)==2 && bodyAxis(43)<0);
    assert(railTicks(1,1)==10 && railTicks(1,2)==10 && railTicks(1,4)==1 && railTicks(2,8)==2);
    assert(railTicks(-9,1,true)==90 && railTicks(1,5)==1 && railTicks(INT_MIN,3)==-640);
    assert(moveQuantity(INT_MAX,INT_MAX,20,false)==INT_MAX && moveQuantity(1,3,-10,false)==1);
    assert(moveQuantity(42,42,1,true)==1 && moveQuantity(1,0,-1,true)==0);
    assert(inputInt(NAN)==-1 && inputInt(INFINITY)==-1 && inputInt(1e75)==-1);
    assert(psq::scarlet::nextPercent(125,1,5,true,false)==126 && psq::scarlet::nextPercent(125,1,5,false,true)==135);
    ProportionChanges q;
    q.set(0,1.5);assert(q.pop()==0);q.latest[0].reset();
    std::array<double,3> expected{};
    for(int i=0;i<10000;++i){
        const auto axis=i%3;
        const auto& spec=bodyProportionSliders[axis];
        const auto v=spec.at((i%2000-500)/1000.);
        assert(v>=spec.low && v<=spec.high && std::isfinite(v));
        q.set(axis,expected[axis]=v);assert(q.pop()<0);
    }
    q.set(1,NAN);q.set(3,1.);q.set(-1,1.);
    for(int i=0;i<3;++i){
        q.writing=-1;
        assert(q.queued() && q.pop()==i && *q.latest[i]==expected[i]);
        q.latest[i].reset();
    }
    q.clear();assert(!q.queued() && q.pop()==-1);
    std::cout<<"PASS unified modifiers, malformed input, 10000 coalesced slider writes and soul limits\n";
}
void testTree(){
    using namespace spellpanel;
    Nodes nodes{};Tree t;
    for(int i=0;i<4;++i){
        t.page=i;
        t.selected=INT_MAX;t.resolve(nodes);
        assert(!t.canLearn(nodes) && t.selected<0);
        for(int j=0;j<int(nodes.size());++j){
            if(spells[j].school==i)nodes[j]={"spell",spells[j].tier==1?Status::ready:Status::known,5,80,4000};
        }
        t.resolve(nodes);assert(t.canLearn(nodes));
        const int first=t.selected;
        assert(spells[first].tier==1 && spells[first].school==i);
        for(bool pending:{true,false}){
            auto ops=layout(t,nodes,pending,{});
            assert(std::count_if(ops.begin(),ops.end(),[](const auto& o){return o.id==learn;})==int(!pending));
        }
        nodes[first].condition=Status::known;t.resolve(nodes);
        assert(!t.canLearn(nodes) && t.selected==first);
        nodes={};
    }
    t.page=INT_MIN;t.flip(INT_MIN);assert(t.page>=0&&t.page<4);
    t.page=destruction;
    nodes[0].name="A";nodes[6].name="B";
    for(auto& op:layout(t,nodes,false,{}))assert(op.kind!="spellLink");
    nodes[3].name="C";
    int links=0;for(auto& op:layout(t,nodes,false,{}))links+=op.kind=="spellLink";
    assert(links==2);
    panel46::Report r;r.rank=6;r.cooldown=25;r.next=panel46::Report::Projection{30,50,12,24,1};
    panel46::State st;st.page=panel46::Page::progress;
    auto ops=panel46::layout(r,st);
    assert(std::any_of(ops.begin(),ops.end(),[](const auto& op){return op.b=="25% → 30%";}));
    r.rank=10;for(auto& o:panel46::layout(r,st))assert(!o.b.contains("→"));
    std::cout<<"PASS four schools, 34 nodes, receipt/pending state, no bridge across absent spells, rank forecast and rank cap\n";
}
void testBrew(){
    using namespace psq::potions;
    Units base=0;
    assert(credit(base,50,200,false)==0 && credit(base,50,200,true)==5000);
    assert(credit(base,80,29,false)==5100 && bottles(base)==2 && remainder(base)==100);
    assert(credit(base,NAN,0,true)==0 && credit(base,1,INFINITY,true)==0);
    assert(!automatic(false,90,20) && !automatic(true,40,40) && automatic(true,41,40));
    assert(!recipe(-1).cost && !recipe(recipeCount).cost);
    for(int i=0;i<recipeCount;++i){auto r=recipe(i);assert(r.cost==(i==16?10:i==17?2:1) && r.input!=r.output);}
    std::cout<<"PASS brewing reserve, overflow, automatic thresholds and 18 original recipes\n";
}
int main(){testRoster();testRails();testBody();testTree();testBrew();}
