#include <iostream>
#include <fstream>
#include <cassert>
#include <array>
#include <chrono>
#include <cstring>
#include "atelier/Corona.h"
#include "atelier/PatchSkin.h"
#include "atelier/FaceBoundary.h"
#include "atelier/InkChoice.h"
#include "atelier/SurfaceBasis.h"
#include "atelier/SkinCue.h"
#include "atelier/Reserved.h"
#include "atelier/ProviderCurve.h"
#include "atelier/Capacity.h"
#include "Coronation.h"
namespace rc=psq::coronation;
using namespace psq::atelier;
#include "appearance.inc"
static Mesh readSkin(std::ifstream& in){
    uint32_t nv,nt;
    in.read(reinterpret_cast<char*>(&nv),4);in.read(reinterpret_cast<char*>(&nt),4);
    Mesh data;
    assert(in&&nv>100&&nv<65536&&nt<100000);
    data.points.resize(nv);data.tri.resize(nt*3);
    for(auto& v:data.points){
        in.read((char*)&v.p,12);in.read((char*)&v.u,4);in.read((char*)&v.v,4);
    }
    in.read((char*)data.tri.data(),nt*12);
    assert(in);return data;
}
static void patches(){
    std::ifstream file("skin.dat",std::ios::binary);
    auto body=readSkin(file),mage=readSkin(file),newBody=readSkin(file);
    auto hands=readSkin(file),newHands=readSkin(file),feet=readSkin(file),boot=readSkin(file);
    auto run=[](const Mesh& full,const Mesh* part,bool needed){
        SkinPatch p;
        auto a=std::chrono::steady_clock::now();
        assert(p.fit(full,part));
        double cost=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a).count();
        assert(p.compact.empty()==!needed);
        verifySeam(p);
        for(auto j:p.compact)assert(j<p.points.size()&&usable(p.points[j].p));
        if(part)assert(p.compact.size()+part->tri.size()<=full.tri.size()+180);
        if(needed)std::cout<<"fill "<<full.points.size()<<" - "<<(part?part->points.size():0)
          <<" patches "<<p.points.size()<<'/'<<p.compact.size()/3<<" fitMs "<<cost<<std::endl;
    };
    run(body,&mage,true);run(body,&newBody,false);run(hands,&newHands,false);
    run(feet,&boot,true);run(feet,nullptr,true);
}
static void provider(){
    OBLayer52 last,next;
    last.accept("Waist","OBody",.65f);last.accept("Hip","OBodyNG",-.08f);
    next.accept("Waist","OBody",-.35f);next.accept("Arm","OBodyNG",.65f);
    last.accept("Ignore","SLIF",13);
    next.accept("Ignore","OClothe",5);next.accept("obody_processed","OBody",1);
    psq::morph50::Plan plan;
    assert(last.difference(next,plan)&&plan.channels.size()==3);
    for(bool reverse:{false,true}){
        auto window=cue::change(reverse?Direction::Restore:Direction::Enter);
        for(float delay:{-.03f,.0f,.11f,.22f}){
            ReceiptWindow52 w;
            assert(w.arm(window.start+delay,reverse));
            assert(w.at(w.start)==0&&w.at(window.end)==1);
            for(auto& x:plan.channels){
                float a=last.values[x.name],b=next.values[x.name];
                assert(std::abs(b+x.at(1)-a)<1.e-5f);
                assert(std::abs(b+x.at(0)-b)<1.e-5f);
                for(int step=0;step<=80;++step){
                    float t=mix(w.start,w.end,step/80.f);
                    assert(std::abs(b+x.at(1-w.at(t))-mix(a,b,w.at(t)))<1.e-5f);
                }
            }
            assert(!w.arm(window.end-.004f,reverse));
        }
    }
    last.accept("Arm","BodyChangeNGPreview",-1.f);
    assert(!last.difference(next,plan));
    std::cout<<"provider transitions, cancellation guards and foreign layers passed\n";
}
static void inkChecks(){
    for(int k=1;k<=10;++k)for(int i=0;i<=620;++i){
        auto f=sample(Direction::Enter,.01f*i);
        ink::Equipped e{20,k,true,true,ink::forRank(k)};
        auto a=ink::accent(f,e);
        assert(a.regions==(i==0||i==620?0:k==1?1:k==2?3:7));
        if(i>=18&&i<=596)assert(std::abs(a.intensity-1)<.001f);
        assert(ink::accent(sample(Direction::Restore,f.time),e).regions==0);
        auto activity=ink::layers(f,e,0,{.38f,1.2f,true});
        auto muted=ink::layers(f,e,0,{.95f,.1f,false});
        assert(activity.accent==muted.accent&&muted.flow==0);
        e.owned[0]=0;assert(!ink::accent(f,e).at(0));
        e.enabled=false;assert(!ink::accent(f,e).regions);
    }
    assert(!tattooCompatible(18,0,1,true)&&!tattooCompatible(20,1,1,true)&&!tattooCompatible(20,0,0,true));
    std::cout<<"6210 ink samples plus reverse, satiety and unavailable regions passed\n";
}
static void score(){
    size_t countCases=0;
    for(unsigned mask=0;mask<64;++mask)for(float dt:{1/24.f,1/60.f,1/144.f}){
        rc::Director d;d.wave.mask=mask;
        rc::Dressing queue;
        for(unsigned k=0;k<6;++k)if(mask&(1u<<k))assert(queue.add(11,32+k,1u<<k,k,false));
        queue.arm(d,1.64f);
        d.wave.calibrate({148,119,112,108,87,26});
        queue.alignPending(d,1.68f);
        unsigned attached=0;
        float prior=200;
        for(float t=1.68f;t<cue::duration;t+=dt){
            float level=d.wave.level(t,false);
            assert(level<=prior+.001f&&level>=-10);prior=level;
            if(auto issue=queue.take(d,t);issue.form){
                assert(mask&(1u<<issue.group));attached|=1u<<issue.group;
                assert(t<=rc::strike[issue.group]+.001f);
            }
            d.receive(t,attached);
            d.update(t,attached,d.lit);
            for(unsigned k=0;k<6;++k)if(d.has(k)){
                assert(t>=rc::strike[k]&&d.contact[k]>=rc::strike[k]);
                assert(d.contact[k]<=rc::strike[k]+dt+.001f);
                d.lit|=1u<<k;
            }
            ++countCases;
        }
        assert(!queue.pending()&&d.lit==mask&&attached==mask&&d.shatter==rc::burst);
    }
    std::cout<<"all equipment combinations at 24/60/144 Hz, "<<countCases<<" director samples\n";
}
static void late(){
    Placement placement{};
    Fabric fabric;
    for(int hz:{24,60,144})for(float delay:{0.f,.035f,.11f,.21f,.4f,.62f,5.f}){
        Coronation52 fx{};
        Coronation52::Cues c{};c.aim=4;c.hit=rc::strike;c.height=90;
        c.ends[2]={Vec{-7.f,9.f,90.f},Vec{7.f,9.f,90.f}};
        bool lit=false;unsigned launches=0;
        auto predicted=rc::strike[2];
        float at=-1.f;
        for(int tick=0;tick<hz*2;++tick){
            c.t=predicted-.32f+tick/float(hz);
            if(c.t>=predicted+delay){
                if(at<0)at=c.t;
                c.hit[2]=at;c.receipt=tick%11==3?0:4;
            }
            fx.run(c,placement,fabric);
            if(fx.drawn&&!lit)++launches;
            lit=fx.drawn;
            if(c.t>predicted+.181f)assert(!lit);
            if(c.t<predicted+delay)assert(!fx.contacts);
            if(fx.contacts)assert(at>=0&&fx.pulse[2]>=at&&fx.pulse[2]<=at+1.01f/hz);
        }
        assert(launches==1&&fx.contacts==(delay<2?4u:0u));
    }
    std::cout<<"21 delayed/missing mount tests, one flight and no duplicate impact"<<std::endl;
}
static void preview54(){
    Placement where;Fabric surface;
    Coronation52 fx;
    for(bool reverse:{false,true})for(float fit:{.78f,1.f,1.24f}){
        where.fit=fit;where.floor=-3;
        where.goal[3]={Vec{-12,16,99},Vec{12,16,99}};
        for(int i=0;i<6;++i){
            Coronation52::Cues c{};c.reverse=reverse;c.height=147;
            c.t=(reverse?.25f:.35f)+i*(reverse?.43f:1.12f);
            fx.run(c,where,surface);
            assert(!fx.seal.indices.empty()&&!fx.drawn);
            auto lim=PageBudget::limits(PageBudget::cloth);
            assert(fx.seal.vertices.size()<=lim.v&&fx.seal.indices.size()<=3*lim.t);
            for(auto id:fx.seal.indices)assert(id<fx.seal.vertices.size());
        }
    }
    assert(length(where.goal[3][0]-Vec{-12,16,99})==0);
    std::cout<<"actual wrist coordinates, 3 scales, no equipment, both directions passed\n";
}
static void beams(){
    preview54();
    Coronation52 fx;
    Placement where; Fabric surface;
    std::vector<double> costs;
    std::array<size_t,2> peakV{},peakT{};
    for(bool reverse:{false,true})for(bool low:{false,true}){
        fx.shards={};
        for(int i=0;i<=int(120*(reverse?2.5:6.2));++i){
            Coronation52::Cues now{};
            now.t=i/120.f;now.low=low;now.reverse=reverse;
            now.aim=now.receipt=63;now.hit=rc::strike;now.shatter=rc::burst;
            now.height=rc::Wave{}.level(now.t,reverse);
            for(int k=0;k<6;++k)for(int j=0;j<2;++j)now.ends[k][j]={j?4.f:-4.f,5.f,150-20.f*k};
            fx.camera.face(radial(now.t*2.1f)+axisZ*std::sin(now.t));
            surface.edgeCount=120;
            surface.strokeCount=unsigned(surface.strokes.size());
            for(auto& s:surface.strokes)s={Vec{1,0,0},Vec{2,0,0}};
            for(unsigned j=0;j<surface.edgeCount;++j)surface.edge[j]={Vec{5,4,88},2,.74f};
            auto start=std::chrono::steady_clock::now();
            fx.run(now,where,surface);
            double cost=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
            costs.push_back(cost);
            for(int j=0;j<2;++j){
                const Stream& s=j?fx.motes:fx.seal;
                auto limit=PageBudget::limits(PageBudget::cloth+j);
                peakV[j]=std::max(peakV[j],s.vertices.size());
                peakT[j]=std::max(peakT[j],s.indices.size()/3);
                assert(s.vertices.size()<=limit.v&&s.indices.size()<=3*limit.t);
                for(auto& v:s.vertices)assert(usable(v.pos));
                for(auto ix:s.indices)assert(ix<s.vertices.size());
            }
            if(reverse)assert(!fx.drawn);
            for(unsigned k=0;k<6;++k){
                auto src=fx.socket(k,-1,rc::strike[k]);
                auto other=fx.socket(k,1,rc::strike[k]);
                assert(length(src+other-axisZ*(fx.z+1.1f)*2)<.0003f);
                assert(std::abs(length(src-axisZ*src.z)-(fx.r+1.f))<.0001f);
                auto frame=sample(Direction::Enter,rc::strike[k]);
                auto b=beam(frame,Slot(k),1,src,now.ends[k][1],1);
                assert(length(b.point(0)-src)==0&&length(b.point(1)-now.ends[k][1])==0);
            }
        }
    }
    std::sort(costs.begin(),costs.end());
    std::cout<<"seal v/t "<<peakV[0]<<"/"<<peakT[0]<<" chips v/t "<<peakV[1]<<"/"<<peakT[1]
             <<" costMs p95 "<<costs[costs.size()*95/100]<<std::endl;
}
static void reserved(){
    assert(deviceKeyword("zad_DeviousBelt")&&deviceKeyword("ZaD_InventoryDevice"));
    assert(deviceKeyword("zad_RenderedDevice")&&deviceKeyword("ZAD_Lockable"));
    assert(!deviceKeyword("zAp_Devious")&&!deviceKeyword("ArmorHeavy")&&!deviceKeyword("zad"));
    Reserve locks;
    locks.note(1,0x80000008u,false);locks.note(2,0xcu,false);locks.note(3,4,true);
    locks.note(4,0x40,false);locks.note(5,0,true);locks.note(0,0xffffffff,true);
    locks.propagate();
    assert(locks.occupied==0x8000000cu&&locks.protects(1,0)&&locks.protects(5,0));
    assert(locks.protects(999,0x80000000u)&&!locks.protects(4,0x40)&&!locks.protects(99,1));
    std::cout<<"reserved slots: protected multi-slot chain, bit 31 and zero-mask devices verified"<<std::endl;
}
int main(){
    choiceContracts();faceContracts();skinContracts();accentContracts();
    reserved();
#ifdef PSQ_REAL_OUTFITS
    patches();
#endif
    provider();inkChecks();score();late();beams();
}
