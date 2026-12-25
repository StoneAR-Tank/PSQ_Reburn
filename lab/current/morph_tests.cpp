#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>
#include <set>
#include <map>
#include "SmoothPose50.h"
#include "BodyChangeNG/TemporaryBodyPreset.h"
#include "shape_clock.hpp"

namespace m=psq::morph50;
namespace bc=bcn::temporary_body;
namespace fs=std::filesystem;
using namespace std::string_literals;
static unsigned long long checks=0;
static unsigned pairs=0, sampled=0, draws=0, clocks=0;
static float maxDiff=0.f;
#define require(e) do { ++checks; if(!(e))throw std::runtime_error(std::string("line ")+std::to_string(__LINE__)+": "+ #e); }while(0)
void same(float a,float b,float eps=3.e-6f){
    if(std::abs(a-b)>eps)std::cerr<<a<<" != "<<b<<'\n';
    require(std::abs(a-b)<=eps);
}
struct Actor{};
struct Fake {
    using Layers=std::map<std::string,float>;
    std::map<std::string,Layers,m::Fold> slots;
    m::Values drawn;
    bool average{},throws{},retainEmpty{};
    struct Keys {virtual void Visit(const char*,float)=0;};
    void VisitKeys(Actor*,const char* name,Keys& visitor)const{
        if(auto it=slots.find(name);it!=slots.end())
            for(auto& [k,v]:it->second)visitor.Visit(k.c_str(),v);
    }
    bool HasBodyMorphKey(Actor*,const char* key)const{
        for(const auto& [_,layer]:slots)if(layer.contains(key))return true;
        return false;
    }
    bool HasBodyMorphName(Actor*,const char* name)const{return slots.contains(name);}
    void SetMorph(Actor*,const char* name,const char* key,float value){slots[name][key]=value;}
    float GetMorph(Actor*,const char* name,const char* key)const{
        auto it=slots.find(name);
        if(it==slots.end()||!it->second.contains(key))return 0;
        return it->second.at(key);
    }
    void ClearBodyMorphKeys(Actor*,const char* key){
        for(auto it=slots.begin();it!=slots.end();){
            it->second.erase(key);
            if(!retainEmpty&&it->second.empty())it=slots.erase(it);else ++it;
        }
    }
    void ClearBodyMorphNames(Actor*,const char* name){slots.erase(name);}
    void ClearMorph(Actor*,const char* name,const char* key){
        if(auto i=slots.find(name);i!=slots.end()){
            i->second.erase(key);
            if(!retainEmpty&&i->second.empty())slots.erase(i);
        }
    }
    float GetBodyMorphs(Actor*,const char* name)const{
        auto it=slots.find(name);if(it==slots.end())return 0;
        float sum=0;
        for(const auto& [_,v]:it->second)sum+=v;
        return average?sum/float(it->second.size()):sum;
    }
    void ApplyBodyMorphs(Actor* p,bool deferred){
        require(!deferred);
        if(throws)throw std::runtime_error("simulated external failure");
        drawn.clear();
        for(const auto& [n,layer]:slots)drawn[n]=GetBodyMorphs(p,n.c_str());
    }
    m::Snapshot capture()const{
        m::Snapshot result;
        for(const auto&[n,layer]:slots)for(const auto&[k,v]:layer)result.accept(n.c_str(),k.c_str(),v);
        return result;
    }
};
void input(){
    for(auto& bad:{"","A.xml","../a.xml\x1fx","/root/a.xml\x1fx","x:\\p.xml\x1fp",
        "xx\\..\\a.xml\x1fp",".. /test.xml\x1fx","file.xml\x1fq\x1fz","bad.xml\x1f",
        "a//b.xml\x1ft","txt.txt\x1ft","\\\\share\\v.xml\x1ft"})require(!m::Selection::parse(bad));
    auto named=m::Selection::parse("系列\\体型.XML\x1f夏 & 冬");
    require(named&&named->file=="系列/体型.XML");
    fs::create_directories(fs::path(u8"validation/系列"));
    std::ofstream(fs::path(u8"validation/系列/体型.XML"),std::ios::binary)<<R"(<?xml version="1.0"?>
<SliderPresets><Preset name="夏 &amp; 冬" set="3BA">
<SetSlider name="Ab" size="big" value="135"/><SetSlider name="ab" size="big" value="140"/>
<SetSlider name="AB" size="small" value="0"/><SetSlider name="Ab" size="small" value="-10"/>
<SetSlider name="Missing" size="big" value="40"/></Preset><Preset name="Alt" set="COCO UNP">
<SetSlider name="Legs" size="big" value="25"/><SetSlider name="C" size="big" value="60"/>
</Preset><Preset name="Zero" set="UBE"/><Preset name="Bad"><SetSlider name="PSQ50_Bad" value="1"/></Preset></SliderPresets>)";
    auto a=m::readPreset("validation",*named,1,false);
    require(a&&a->size()==2);same(a->at("ab"),.0135f);same(a->at("MISSING"),.004f);
    require(!m::readPreset("validation",*named,-.01f,false));
    require(!m::readPreset("validation",*named,std::numeric_limits<float>::quiet_NaN(),false));
    named->name="Alt";a=m::readPreset("validation",*named,100,false);
    require(a);same(a->at("legs"),.75f);same(a->at("C"),.6f);
    same(m::cachedPreset("validation",*named,0,false)->at("Legs"),1.f);
    same(m::cachedPreset("validation",*named,50,false)->at("Legs"),.875f);
    same(m::cachedPreset("validation",*named,50,false)->at("Legs"),.875f);
    const auto changed=fs::path(u8"validation/系列/体型.XML");
    auto oldTime=fs::last_write_time(changed);
    auto extra=R"(<SliderPresets><Preset name="Alt" set="COCO UNP">
      <SetSlider name="Legs" size="small" value="100"/><SetSlider name="Legs" size="small" value="42"/>
      </Preset></SliderPresets>)";
    std::ofstream(changed,std::ios::binary|std::ios::app)<<" ";
    fs::last_write_time(changed,oldTime+std::chrono::seconds(5));
    same(m::cachedPreset("validation",*named,50,false)->at("Legs"),.875f);
    std::ofstream("validation/reload.XML")<<extra;
    auto other=*named;other.file="reload.XML";
    same(m::cachedPreset("validation",other,0,false)->at("Legs"),0.f);
    same(m::cachedPreset("validation",other,50,false)->at("Legs"),.5f);
    same(m::cachedPreset("validation",other,100,false)->at("Legs"),1.f);
    auto stamp=fs::last_write_time("validation/reload.XML");
    std::ofstream("validation/reload.XML")<<"<malformed>";
    fs::last_write_time("validation/reload.XML",stamp+std::chrono::seconds(5));
    require(!m::cachedPreset("validation",other,100,false));
    named->name="Zero";require(m::readPreset("validation",*named,99,true)->empty());
    require(m::cachedPreset("validation",*named,99,true)->empty());
    require(!m::cachedPreset("validation",*named,99,false));
    require(!m::readPreset("validation",*named,100,false));
    named->name="Bad";require(!m::readPreset("validation",*named,99,true));
    named->name="No";require(!m::readPreset("validation",*named,100,false));
    for(auto layer:{"BodyChangeNG","BodyChangerNG","BodyChangeNGEditorBaseline","BodyChangeNGEditorOffset",
           "OBody","OClothe","RaceMenuMorphsCBBE.esp","RaceMenuMorphsHIMBO.esp","UBE_RaceMenuMorphs.esp",
           "SLIF","RaceMenuMorphsBHUNP.esp","RaceMenuMorphsUUNP.esp","OBodyNG","BodyChangeNGOutfit","MyCustomKey","FHU","BodyChangeNGPreview",m::providerKey})
        require(m::baseLayer(layer)==bc::NormalBaseKey(layer));
    require(std::string_view(m::providerKey)==bc::key&&std::string_view(m::marker)==bc::marker);
    require(m::royalModel(R"(meshes\Armor\aokili\ShatteredRoyalArmor\CUIRASS_0.NIF)"));
    require(m::royalModel("armor/aokili/shatteredroyalarmor/cuirass_1.nif"));
    require(!m::royalModel("mods/armor/aokili/shatteredroyalarmor/cuirass_1.nif"));
    require(!m::royalModel("armor/aokili/shatteredroyalarmor/cuirass_1.nifx"));
    require(!m::royalModel("armor/aokili/shatteredroyalarmor/cuirass_2.nif"));
    require(!m::royalModel(nullptr));
    require(!m::royalPart("3BA1",17346,33575));
    require(m::royalPart("3BA1",17346,33576)==1);
    require(!m::royalPart("Chains_32",2426,2808));
    require(m::royalPart("Chains_32",2427,2808)==2);
    require(m::royalPart("Cuirass_32",12540,19354)==4);
    require(m::royalPart("Sleeves_32",3321,6400)==8);
}
void timeTests(){
    for(bool reverse:{false,true})for(int fps:{15,24,30,45,60,72,90,120,144,240})for(int pct:{80,97,100,106,119}){
        const auto w=m::timing(reverse);
        m::Cadence rate;
        bloom::Dial dial;dial.target=pct;
        float last=0;
        unsigned active=0;
        for(int n=0;n<=(reverse?3:7)*fps;++n){
            const float sec=float(n)/fps;
            float u=w.shape.at(sec),v=w.height.at(sec);
            auto demo=dial.at(sec+(reverse?bloom::startBack:0),false);
            require(u>=last-1.e-6f&&u<=1.f&&u>=0);
            require(v>=0&&v<=1);
            last=u;
            float shaped=reverse?1.f-u:u;
            maxDiff=(std::max)(maxDiff,std::abs(shaped-demo.shape));
            same(shaped,demo.shape);
            same(1+(pct-100)*.01f*(reverse?1-v:v),demo.height);
            const bool rebind=(sec>w.shape.begin&&n%37==0);
            if(rate.due(u,sec,rebind,1.5f)){
                if(rate.previous<1.f)++active;
                rate.record(u,sec,n%120==0?13.:1.,rebind);
            }
            if(rebind)require(rate.previous==u);
            ++clocks;
        }
        // Count only in-window updates (plus the exact endpoint), never later rebinds.
        // At 15 Hz the new 350 ms return has just five full frames.
        const unsigned target=unsigned((w.shape.end-w.shape.begin)*std::min(fps,30));
        require(last==1 && rate.previous==1 && active>=target && target>=5);
        draws+=rate.samples;
    }
    m::Attachments<65> t;m::Attachments<65>::Ids ids{};
    require(t.changed(ids)&&!t.changed(ids));
    for(unsigned i=0;i<ids.size();++i){ids[i]++;require(t.changed(ids)&&!t.changed(ids));}
    t.invalidate();require(t.changed(ids));
}
void scaleTests(){
    for(bool reverse:{false,true})for(int fps:{15,30,60,90,144})for(float size:{.71f,.9f,1.f,1.07f,1.35f})
    for(float support:{.88f,1.f,1.12f})for(float commit:{.07f,.52f,.95f}){
        float from=support*(reverse?size:1.f),to=support*(reverse?1.f:size);
        float live=from;
        m::Scale s;s.start(live,reverse?1.f:size,reverse?size:1.f);
        s.observe(1,10,live);s.baseline(reverse?size:1.f);
        unsigned root=1;
        for(int i=0;i<=fps*4;++i){
            float u=float(i)/(fps*4);
            if(u>=commit&&!s.started){s.commitBegin();live=to;s.commitEnd();}
            if(i==fps*3){++root;live=s.started?to:from;}
            if(auto val=s.draw(root,root*10,live,u))live=*val;
            same(live,m::blend(from,to,u));
            if(u>.4f&&u<.6f){
                auto undone=s.release(root,root*10,live);
                same(undone.value_or(live),s.started?to:from);
                require(!s.release(root,root*10,live+.111f));
                require(!s.release(8,10,live));
            }
        }
        same(live,to);require(!s.release(root,root*10,live));require(s.samples==0||size!=1);
    }
    m::Scale read;read.start(1.067f,1.f,1.30f);
    read.baseline(1.10f);same(read.to,.97f);
    m::Scale fail;fail.start(-2.f,1.1f,1.f);require(!fail.ready);
    require(!read.draw(0,1,1.067f,.4f));require(!read.draw(1,0,1.067f,.4f));
}
void safety(){
    for(bool reverse:{false,true}){
        m::Admission a;
        require(!a.matches(!reverse,"P","P")&&!a.hold(0));
        a.active=true;a.reverse=reverse;
        require(a.matches(!reverse,"P","P")&&!a.matches(reverse,"P","P"));
        require(a.matches(!reverse,"P","Q")==reverse);
        require(a.hold(m::timing(reverse).shape.end-.01f)&&!a.hold(m::timing(reverse).shape.end));
        auto other=a;other.reject();require(!other.hold(.1f)&&!other.canDraw());
        a.dispatch();require(!a.hold(0)&&!a.matches(!reverse,"P","P")&&a.canDraw());
        a.success();require(!a.canDraw());
    }
    Actor actor;Fake api;
    m::Plan plan;m::Snapshot snap;
    require(!plan.prepare(snap,{},true));
    snap.accept("Legs","FHU",.1f);require(!plan.prepare(snap,{},false));
    snap.accept("Legs","BodyChangeNGPreview",.1f);require(!plan.prepare(snap,{{"Legs",1.f}},false));
    snap={};snap.accept("Legs","BodyChangeNG",std::numeric_limits<float>::infinity());
    require(!plan.prepare(snap,{},false));snap={};
    require(plan.prepare(snap,{{"Legs",1.f}},false));
    {
        Fake live;live.retainEmpty=true;
        const char* why="";
        for(int i=0;i<1024;++i){
            require(m::additive(live,&actor,&why));
            require(std::string_view(why)==(i?"reused-empty":"clean"));
            require(live.slots.size()==1&&live.slots.at(m::probeName).empty());
        }
        live.average=true;
        require(!m::additive(live,&actor,&why)&&std::string_view(why)=="non-additive");
        live.average=false;
        live.SetMorph(&actor,m::probeName,"foreign",0.f);
        require(!m::additive(live,&actor,&why)&&std::string_view(why)=="probe-in-use");
        require(live.slots.at(m::probeName).contains("foreign"));
    }
    api.average=true;require(!m::additive(api,&actor));require(api.slots.empty());
    api.average=false;require(m::additive(api,&actor));require(api.slots.empty());
    api.throws=true;
    try{m::sample(api,&actor,plan,.25f,true);require(false);}catch(const std::runtime_error& e){
        require(std::string_view(e.what())=="simulated external failure");
    }
    require(api.slots.empty());
    api.SetMorph(&actor,"old",m::renderKey,.3f);
    require(!m::additive(api,&actor));
    require(api.HasBodyMorphKey(&actor,m::renderKey));
}
void roundtrip(const m::Values& from,const m::Values& to,int which,int weight,std::ofstream& csv){
    Actor actor;Fake api;
    for(const auto& [name,v]:from)api.SetMorph(&actor,name.c_str(),"BodyChangeNG",v);
    api.SetMorph(&actor,"Waist","SLIF",.08f);
    api.SetMorph(&actor,"Aux","FHU",.1f);
    api.SetMorph(&actor,"Waist","BodyChangeNGOutfit",.029f);
    const auto initial=api.slots;
    auto snap=api.capture();
    m::Plan fwd;
    require(fwd.prepare(snap,to,false));
    bc::Values human(from.begin(),from.end()),target(to.begin(),to.end());
    auto delta=bc::Deltas(target,human);
    for(const auto& c:fwd.channels) {
        same(delta.at(c.name),c.delta);
        csv<<which<<'\t'<<weight<<'\t'<<c.name<<'\t'<<c.delta<<'\n';
    }
    for(const auto& [name,v]:delta) {
        if(v==0.f)continue;
        require(std::ranges::any_of(fwd.channels,[&](auto& c){return m::equal(c.name,name);}));
    }
    for(bool reverse:{false,true}){
        m::Plan plan;
        require(plan.prepare(api.capture(),reverse?m::Values{}:to,reverse));
        const auto saved=api.slots;
        for(int i=0;i<=60;++i){
            float u=float(i)/60.f;
            m::sample(api,&actor,plan,u,true,reverse);
            require(!api.HasBodyMorphKey(&actor,m::renderKey));
            require(api.slots==saved);
            ++sampled;
            for(const auto& [name,v]:delta){
                auto ext=m::equal(name,"Waist")?.109f:0.f;
                const float live=human[name]+ext+v*(reverse?1.f-u:u);
                same(api.drawn[name],live);
                same(api.drawn["PSQ50_"+name],v*(reverse?1.f-u:u));
            }
            same(api.drawn["Aux"],.1f);
        }
        const auto gate=[](){return true;};
        auto refresh=[&](){api.ApplyBodyMorphs(&actor,false);};
        if(!reverse)require(bc::Apply(api,&actor,delta,gate,refresh)==bc::applied);
        else require(bc::Clear(api,&actor,gate,refresh)==bc::cleared);
    }
    require(initial==api.slots);++pairs;
}
#include <coroutine>
#include <functional>
#include <atomic>
#include <memory>
#include "director_lab.inc"
int main()try{
    m::ScaleSample a017{1,2,.5f,1.2f,1.4f,0,1};
    for(int i=0;i<6;++i)
        if(a017.repeat(1+(i==1),2+(i==2),.5f+(i==3),1.2f+(i==4),1.4f+(i==5),0,1)!=(i==0))throw std::runtime_error("scale invalidation");
    std::cout<<"PASS scale sample identity, graph, bone, progress, overwrite, goal\n";
    input();timeTests();scaleTests();safety();lab::testAll();
    std::ofstream csv("validation/channels.tsv");csv<<std::setprecision(10);
    auto root=fs::path("validation/fixtures/presets");
    for(int weight:{0,1,23,50,72,95,100}){
        for(int which:{7,8}){
            m::Selection start=which==7?m::Selection{"Yarin7 no v2.xml","Yarin7 no v2"}:
                m::Selection{"Yarin8 no v2 Muscle.xml","Yarin 8 no v2 Muscle"};
            auto from=m::readPreset(root,start,float(weight),false);
            auto to=m::readPreset(root,{"BONOBODY SE ver.3.xml","BONOBODY SE ver.3"},float(weight),false);
            require(from&&to);
            roundtrip(*from,*to,which,weight,csv);
        }
    }
    std::ostringstream summary;
    summary<<R"({"status":"ok","checks":)"<<checks<<R"(,"directorTests":68,"realPresetPairs":)"<<pairs
        <<R"(,"demoSamples":)"<<clocks<<R"(,"maxTimeCurveError":)"<<maxDiff
        <<R"(,"adaptiveSamples":)"<<draws<<R"(,"bodyCalls":)"<<sampled<<"}\n";
    std::ofstream("validation/morph-lab.json")<<summary.str();
    std::cout<<summary.str();return 0;
}catch(const std::exception& e){std::cerr<<"FAIL "<<e.what()<<'\n';return 1;}
