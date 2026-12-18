#include "../psq-panel46/native/Panel46.h"
#include <cassert>
#include <fstream>
#include <iomanip>

int main(){
    using namespace panel46;
    Report r;
    r.xp=113346;r.threshold=200000;r.energy=8364;r.capacity=8417;r.daily=84.2f;
    r.cooldown=30;r.cost=100;r.walk=12;r.transformed=24;
    r.attributes={630,10,10,650};r.skills={51,55,14,47,0,0,38,0,0,40,0,6,0,7,0,0,0,0};
    r.skillTotal=258;r.records={30,150,2,15};r.acquired=15;r.unlocks={"属性吸取 · 三项各 10 点"};
    std::ofstream f("test/views.json",std::ios::binary);
    f<<"{";int cases=0;
    State s;
    auto emit=[&](std::string key){
        if(cases++)f<<",";
        f<<std::quoted(key)<<":[";
        bool first=true;int buttons=0;
        for(auto& op:layout(r,s)){
            if(!first)f<<",";first=false;
            f<<std::quoted(op.kind)<<","<<op.x<<","<<op.y<<","<<op.w<<","<<op.h<<","<<op.id<<","<<std::quoted(op.a)<<","<<std::quoted(op.b);
            buttons+=op.kind=="button";
            assert(op.x>=0&&op.y>=0&&op.x+op.w<=1280&&op.y+op.h<=720);
        }
        assert(buttons==s.buttons());f<<"]";
    };
    for(r.rank=0;r.rank<=10;++r.rank)emit("home"+std::to_string(r.rank));
    r.rank=7;assert(s.choose(0)==Sound::accept&&s.page==Page::skills);emit("skills");
    assert(s.key("back")==Sound::back&&s.focus==0);
    assert(s.choose(1)==Sound::accept&&s.page==Page::traits);emit("loading");
    s.ready=true;
    s.traits.push_back({"灵鸟","木精灵",1});
    s.traits.push_back({"狩猎本能","木精灵",1});
    s.traits.push_back({"毒素适性","木精灵",1});
    s.traits.push_back({"要塞补给","兽人",1});
    s.traits.push_back({"坚韧之躯","兽人",1});
    s.traits.push_back({"风暴行者","兽人",1});
    s.traits.push_back({"游牧遗产","红卫人",1});
    s.traits.push_back({"灵剑之魂","红卫人",1});
    s.traits.push_back({"耐力","红卫人",1});
    s.traits.push_back({"腐蚀之血","亚龙人",1});
    s.traits.push_back({"两栖","亚龙人",1});
    s.traits.push_back({"杂食动物","亚龙人",1});
    s.traits.push_back({"探索文化","布莱顿人",1});
    s.traits.push_back({"盖伦之石","布莱顿人",1});
    s.traits.push_back({"龙皮","布莱顿人",1});
    s.traits.push_back({"先祖之护","暗精灵",0});
    s.traits.push_back({"炙血","暗精灵",0});
    s.traits.push_back({"灰烬之裔","暗精灵",0});
    s.traits.push_back({"魔法亲和","高精灵",0});
    s.traits.push_back({"精灵之光","高精灵",0});
    s.traits.push_back({"闪闪发光","高精灵",0});
    s.traits.push_back({"帝国金币","帝国人",0});
    s.traits.push_back({"西方之星","帝国人",0});
    s.traits.push_back({"纪律","帝国人",0});
    s.traits.push_back({"两月舞","虎人",0});
    s.traits.push_back({"沙漠行者","虎人",0});
    s.traits.push_back({"夜行本能","虎人",0});
    s.traits.push_back({"战意","诺德人",0});
    s.traits.push_back({"始源","诺德人",2});
    s.traits.push_back({"冰川","诺德人",2});
    emit("acquired");assert(s.pages()==2&&s.key("right")==Sound::flip&&s.sheet==1);emit("second");
    assert(s.key("right")==Sound::silent);s.choose(1);assert(s.group==0&&s.sheet==0);emit("missing");
    s.choose(2);assert(s.group==2);emit("other");
    assert(s.back()==Sound::back&&s.focus==1);assert(s.choose(2)==Sound::accept);emit("progress");
    assert(s.key("ok")==Sound::back&&s.focus==2);assert(s.key("down")==Sound::focus&&s.focus==3);
    assert(s.key("ok")==Sound::back&&s.close);
    assert(ease(0)==0 && ease(0.5f)==.5f && ease(1)==1 && fraction(5,0)==0 && fraction(4,2)==1);
    f<<"}";assert(f.good());
}
