// Replay the production reservation/issue path against actual wardrobe and
// effect code. Only the engine inventory, mesh availability and VM are fake.
namespace staged {
using gear::appearance22::PrimeRose31;
using gear::appearance22::IssueRose31;
using Armor=gear::RE::TESObjectARMO;
namespace gc=gear::coronation;
struct Outfit{
    gear::Job j;
    Armor head{0x30009fad,nth(14)},top{0x30009f8f,4},arm{0x30009f87,8},tail{0x30009f8b,nth(10)},shoe{0x30009f91,128};
    Outfit(){
        gear::reset();
        gear::appearance22::active=&j;j.owner=482;j.epoch=161;
        j.roseSelected=gear::snap.parts={&shoe,&tail,&arm,&top,&head};
        // PSQSuccubusHorns is the first mock property, independently of
        // the deliberately reversed published order for body pieces.
        std::swap(j.roseSelected.front(),j.roseSelected.back());gear::snap.parts=j.roseSelected;
    }
    ~Outfit(){gear::reset();}
};
struct Scenario{
    float ready,headLag,suitLag,tailLag;
};
constexpr Scenario recorded{2.4952f,.0677f,.2166f,.1030f};
constexpr unsigned ids[]{crown,chest,wrist,belt,boots};
constexpr unsigned mask=0x3d;
static void equip(continuity::Assembly& a,unsigned k){
    switch(k){
    case crown:a.p.set(14,&a.horns,&a.horn);break;
    case chest:a.p.set(2,&a.torso,&a.top);break;
    case wrist:a.p.set(3,&a.hands,&a.gloves);break;
    case belt:a.p.set(10,&a.beltPiece,&a.tail);break;
    case boots:a.p.set(7,&a.legs,&a.hose);break;
    default:CHECK(false);
    }
}
static void playbackCase(const Scenario& s,int fps,bool gallery,bool dcf,bool soft,std::ostream* report){
    Outfit o;auto& j=o.j;
    continuity::Assembly a(false,gallery);
    outfits::dynamicCover=dcf;fixture::gentle=soft;
    auto& w=a.w;auto& score=w.director;
    Session seq;seq.restart({482,161},mask);
    unsigned issued=0,arrived=0,rays=0,audio=0,hits=0,restores=0;
    float earlier=0,prevSweep=0.f;bool primed=false,body=false;
    float request[6]{},arrival[6]{},start[6]{},remove[6]{};
    for(int i=0;i<=fps*7;++i){
        const float t=(std::min)(float(i)/float(fps),finish);
        gc::now=t;gc::director=score;
        if(t>=1.23913f&&!w.stripIssued){w.stripIssued=true;a.p.set(2,nullptr,nullptr);}
        if(!primed&&t>=1.5386f){
            primed=true;CHECK(PrimeRose31(j,true)==1&&gear::writes.empty());
        }
        if(!body&&t>=s.ready){
            body=true;
            const auto prev=gear::writes.size();
            CHECK(PrimeRose31(j,false)==1&&gear::writes.size()==prev);
        }
        score=gc::director;
        auto cmd=gc::schedule.take(score,t);
        if(cmd.form){
            const auto k=cmd.group,b=nth(k);
            CHECK((mask&b)&&!(issued&b)&&t>=score.wave.begin(k)&&t>=cmd.due&&t-earlier>=.1449f);
            CHECK(k==crown||body);
            CHECK(IssueRose31(j.id,j.owner,j.epoch,cmd.form,cmd.slots,cmd.headOnly)==1);
            issued|=b;request[k]=t;earlier=t;
            CHECK(gear::writes.size()==size_t(std::popcount(issued))&&gear::writes.back()==cmd.form);
        }
        unsigned fresh=0;
        for(auto k:ids){
            const auto b=nth(k);
            float lag=k==crown?s.headLag:k==belt?s.tailLag:s.suitLag;
            if((issued&b)&&!(arrived&b)&&t>=request[k]+lag){
                equip(a,k);arrived|=b;fresh|=b;arrival[k]=t;
            }
        }
        w.dressing=gc::schedule;
        a.sample(t,gallery);
        gc::schedule=w.dressing;
        const float sweep=score.descent(t);
        CHECK(sweep>=prevSweep&&sweep<=t&&t-sweep<.21f);
        prevSweep=sweep;
        CHECK(!a.hidden()&&!w.selfCull);
        // heldNew is a cumulative diagnostic, not the current visibility.
        CHECK(!(w.heldNew&~arrived));
        for(auto& leaf:w.leases)if(!leaf.original&&leaf.holding){
            CHECK(leaf.bodyPart && !leaf.hidden && t<score.contact[leaf.group]);
            CHECK(!(w.visible&nth(leaf.group)));
        }
        CHECK(!(w.visible&~arrived)&&!(score.assigned&~arrived));
        // First eligible frame: both the contact cue and the mesh must be present.
        unsigned due=0;
        for(auto k:ids)if((arrived&nth(k))&&!(hits&nth(k))){
            if(t>=score.contact[k])due|=nth(k);
            else CHECK(!(w.visible&nth(k)));
        }
        CHECK((due&w.visible)==due);
        // Confirm the shader on the geometry, not only the reported mask.
        for(auto& leaf:w.leases){
            if(leaf.original||!(due&nth(leaf.group)))continue;
            CHECK(!leaf.hidden&&!leaf.holding&&leaf.shell&&leaf.prop->effectData.get()==leaf.shell.get());
            CHECK(leaf.shell->baseFillAlpha>=(soft?.73f:.99f)&&leaf.shell->baseRimAlpha>0.f);
        }
        for(auto k:ids)if(due&nth(k))CHECK(score.contact[k]==t&&score.has(k));
        Frame picture{};
        rc::sample(picture,t,mask,fallback(),0.f,1.f,7,w.visible,&score);
        for(auto k:ids)if(t>score.wave.begin(k)&&t<score.wave.begin(k)+Wave::flight){
            auto base=19+14*k;
            if(picture[base+3].enabled())rays|=nth(k);
        }
        seq.advance({482,161},t-seq.t,false,[&](unsigned n,const Cue& cue){
            CHECK(!(audio&nth(n)));audio|=nth(n);
            CHECK(!cue.required||(cue.required&arrived));
        },[&](unsigned k,bool releaseColor){
            auto b=nth(k);CHECK(arrived&b);
            if(releaseColor){CHECK((hits&b)&&!(restores&b));restores|=b;remove[k]=t;}
            else {CHECK(!(hits&b)&&w.visible&b);hits|=b;start[k]=t;}
        },&score);
        if(t>=finish)break;
    }
    CHECK(!gc::schedule.pending()&&issued==mask&&arrived==mask&&rays==mask);
    for(unsigned i=0;i<5;++i){
        auto& row=gc::schedule.rows[i];
        CHECK(row.issued>=row.due&&row.attached>=row.issued&&row.lit);
        if(i)CHECK(row.attached>gc::schedule.rows[i-1].attached);
    }
    CHECK(hits==mask&&restores==mask&&!score.expired&&gear::writes.size()==5);
    CHECK((gear::writes==std::vector<unsigned>{o.head.id,o.top.id,o.arm.id,o.tail.id,o.shoe.id}));
    CHECK(!w.visible&&!a.hidden());
    for(auto k:ids){
        CHECK(start[k]>=arrival[k]&&start[k]==score.contact[k]&&remove[k]>start[k]+.2f&&remove[k]<finish);
        CHECK(audio&nth(3+k));
        if(report){
           const auto z=ringHeight(score.wave.begin(k)+Wave::approach);
           CHECK(std::abs(z-ringHeight(strike[k]))<11.f);
           *report<<k<<'\t'<<score.wave.begin(k)*1000<<'\t'<<request[k]*1000<<'\t'
              <<arrival[k]*1000<<'\t'<<start[k]*1000<<'\t'<<remove[k]*1000<<'\t'<<z<<'\t'<<ringHeight(strike[k])<<'\n';
        }
    }
    a.clean();
}
void contacts(){
    std::ofstream report("validation/staged.tsv");
    report<<"group\tlaunchMs\trequestMs\tmeshMs\tfirstLitMs\tcolorMs\trayMidZ\tidealZ\n";
    playbackCase(recorded,60,true,true,false,&report);
    unsigned total=0;
    for(int fps:{15,24,30,37,60,90,120,144,240})for(bool gallery:{false,true})
    for(bool dcf:{false,true})for(bool soft:{false,true})
    for(auto p:{recorded,Scenario{1.74f,0,0,0},Scenario{2.609f,.08f,.356f,.356f},
        Scenario{3.033f,.08f,.356f,.356f},Scenario{3.789f,.035f,.18f,.30f}}){
        playbackCase(p,fps,gallery,dcf,soft,nullptr);++total;
    }
    std::cout<<"first visible = first light: "<<total<<" scenarios, "<<5*total<<" independent pieces\n";
}
void ownership(){
    for(int i=0;i<12;++i){
        Outfit o;auto& j=o.j;
        gc::now=2.3f;CHECK(PrimeRose31(j,false)==1&&gc::schedule.count==5);
        CHECK(PrimeRose31(j,false)==0&&gc::schedule.count==5);
        auto t=gc::schedule.take(gc::director,2.8f);CHECK(t.form==o.head.id);
        int anchor=j.id,owner=j.owner,epoch=j.epoch;
        switch(i){
        case 0:++anchor;break;case 1:++epoch;break;case 2:--owner;break;
        case 3:j.valid=false;break;case 4:j.busy=false;break;
        case 5:j.status=0;break;case 6:gc::armed=false;break;
        case 7:++j.revision;break;case 8:gear::protectedItems[1]=&o.head;break;
        case 9:gear::snap.parts.erase(gear::snap.parts.begin());break;
        case 10:o.head.mask|=nth(22);break;case 11:o.head.mask|=nth(3);break;
        }
        int r=IssueRose31(anchor,owner,epoch,t.form,t.slots,t.headOnly);
        CHECK(r==(i<7?-1:0)&&gear::writes.empty());
    }
}
}
