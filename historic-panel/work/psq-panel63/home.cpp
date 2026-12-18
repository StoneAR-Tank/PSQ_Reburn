#include "Panel46.h"
#include <cassert>
#include <fstream>
#include <iomanip>

int main(){
    using namespace panel46;
    Report r;
    r.xp=113346;r.threshold=200000;r.energy=8364;r.capacity=8417;r.daily=84.2f;
    r.cooldown=30;r.cost=100;r.walk=12;r.transformed=24;
    r.attributes={630,10,10,650};r.skills={51,55,14,47,0,0,38,0,0,40,0,6,0,7,0,0,0,0};
    r.canStrengthen=true;r.skillTotal=258;r.records={30,150,2,0,0};r.acquired=12;r.unlocks={"属性吸取 · 三项各 10 点"};
    std::ofstream f("test/views.json",std::ios::binary);
    f<<"{";int cases=0;
    State s;
    auto emit=[&](std::string key){
        if(cases++)f<<",";
        f<<std::quoted(key)<<":[";
        bool first=true;int buttons=0;
        auto ops=layout(r,s);if(key.starts_with("purchase"))purchaseDialog(ops,r,key.back()-48);for(auto& op:ops){
            if(!first)f<<",";first=false;
            f<<std::quoted(op.kind)<<","<<op.x<<","<<op.y<<","<<op.w<<","<<op.h<<","<<op.id<<","<<std::quoted(op.a)<<","<<std::quoted(op.b);
            buttons+=op.kind=="button";
            assert(op.x>=0&&op.y>=0&&op.x+op.w<=1280&&op.y+op.h<=720);
        }
        if(!key.starts_with("purchase"))assert(buttons==s.buttons());f<<"]";
    };
    for(r.rank=0;r.rank<=10;++r.rank)emit("home"+std::to_string(r.rank));
    r.rank=7;for(int i=1;i<=5;++i)emit("purchase"+std::to_string(i));assert(s.choose(0)==Sound::accept&&s.page==Page::skills);emit("skills");
    assert(s.key("back")==Sound::back&&s.focus==0);
    assert(s.choose(1)==Sound::accept&&s.page==Page::traits);emit("loading");
    s.ready=true;for(int i=0;i<31;++i)s.traits.push_back({"特性 "+std::to_string(i),"布莱顿",1});
    s.traits.push_back({"疾病与毒素抗性","亚龙人",0});s.traits.push_back({"灵鸟","木精灵",2});
    for(int sheet=0;sheet<2;++sheet){
        s.sheet=sheet;int rowCount=0;
        for(auto& op:layout(r,s))if(op.kind=="row"){
            assert(op.a=="特性 "+std::to_string(24*sheet+rowCount));
            ++rowCount;
        }
        assert(rowCount==(sheet==0?24:7));
    }
    s.sheet=0;emit("acquired");assert(s.pages()==2&&s.key("right")==Sound::flip&&s.sheet==1);emit("second");
    assert(s.key("right")==Sound::silent);s.choose(1);assert(s.group==0&&s.sheet==0);emit("missing");
    s.choose(2);assert(s.group==2);emit("other");
    assert(s.back()==Sound::back&&s.focus==1);assert(s.choose(2)==Sound::accept);emit("progress");
    assert(s.key("ok")==Sound::back&&s.focus==2);assert(s.key("down")==Sound::focus&&s.focus==3);
    assert(s.key("ok")==Sound::back&&s.close);
    assert(ease(0)==0 && ease(0.5f)==.5f && ease(1)==1 && fraction(5,0)==0 && fraction(4,2)==1);
    f<<"}";assert(f.good());
}

