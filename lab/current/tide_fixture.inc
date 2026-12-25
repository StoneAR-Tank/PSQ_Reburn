namespace tide_test {
using namespace staged;
static unsigned beams(const Frame& f){
    unsigned out=0;
    for(unsigned k=0;k<none;++k)for(unsigned i=0;i<2;++i)for(unsigned a=0;a<4;++a)
        if(f[19+14*k+7*i+3+a].enabled())out|=nth(k);
    return out;
}
static unsigned chips(const Frame& f){
    unsigned n=0;
    for(unsigned i=0;i<12;++i)if(f[19+7*i+2].enabled())++n;
    return n;
}
static void bandTests(){
    unsigned trials=0,segments=0;
    for(int fps:{15,24,30,60,90,144,240})for(bool gentle:{false,true})for(int skew:{-16,0,16})
    for(bool back:{false,true}){
        Director d;d.wave.mask=all;d.wave.fracture=nth(chest);d.reverse=back;
        auto aim=fallback();
        for(unsigned k=0;k<none;++k){
            for(int j=0;j<2;++j)aim[k][j].z+=skew;
            d.wave.anchor(k,aim[k][0].z);
            if(k)CHECK(d.wave.cross[k]>d.wave.cross[k-1]+.18f);
        }
        d.wave.calibrated=true;
        unsigned prior=0,seen=0;
        float zlast=back?-99.f:200.f;
        unsigned peak=0;
        for(unsigned i=0;i<=unsigned(fps*6.22f);++i){
            const float t=float(i)/fps;
            Frame f{};
            if(back)sampleReturn(f,t,all,aim,gentle?.47f:1.f,7,&d.wave,nth(chest));
            else sample(f,t,all,aim,0,gentle?.47f:1.f,7,0,&d);
            const unsigned now=beams(f),start=now&~prior;
            CHECK(!(start&seen));
            if(f[0].enabled()){
                float z=f[0].offset.z;CHECK(back?z>=zlast-.001f:z<=zlast+.001f);zlast=z;
            }
            for(unsigned k=0;k<none;++k){
                if(!(now&nth(k)))continue;
                const auto base=19+14*k;
                CHECK(f[0].enabled());
                CHECK(f[base+3].enabled()||f[base+4].enabled()||f[base+5].enabled()||f[base+6].enabled());
                CHECK(t<4.20f);
                float age=back?t-d.wave.reverseLaunch(k):t-d.wave.begin(k);
                CHECK(age>0&&age<Wave::flight+.12f);
                if(start&nth(k)){
                    auto before=back?(all&~(nth(k+1)-1)):(nth(k)-1);
                    // Two adjacent reverse beams can start in the same rendered frame.
                    CHECK(((seen|now)&before)==before);
                    CHECK(age<1.01f/fps+.012f);
                    // No late shower of rays from below the actor.
                    CHECK(k==boots||f[0].offset.z>63.f);
                    ++segments;
                }
                // An initial sub-pixel chord can be culled at 240 Hz while
                // the next segment is visible. Only sample a drawn origin.
                if(age<Wave::flight-.055f && f[base+3].enabled()){
                    auto origin=f[base+3].offset;
                    CHECK(std::abs(origin.z-(back?aim[k][0].z:f[0].offset.z+.52f))<.001f);
                }
            }
            if(back?t>=1.70f:t<1.74f)peak=(std::max)(peak,chips(f));
            seen|=now;prior=now;
        }
        CHECK(seen==all&&peak>=6);
        ++trials;
    }
    std::cout<<"wave phase: "<<trials<<" full sweeps, "<<segments<<" independent ray starts\n";
}
static void logReplay(){
    std::ofstream out("validation/485-486.tsv");
    out<<"direction\tfps\tbodyReadyMs\tgroup\tfirstRayMs\tringZ\tissueMs\tmeshMs\tlitMs\tcolorMs\n";
    int runs=0;
    for(int fps:{15,24,30,37,60,90,120,144,240})for(float bodyAt:{2.14f,4.195f,4.574f})
    for(bool gallery:{true,false})for(bool dcf:{false,true}){
        Outfit o;auto& j=o.j;continuity::Assembly a(false,gallery);outfits::dynamicCover=dcf;
        auto& w=a.w;auto& d=w.director;
        const std::array<float,6> lag{.092f,0.f,.273f,.202f,.126f,.176f};
        Session session;session.restart(entry,mask);
        std::array<float,6> ray{},z{},issue{},mesh{},hot{},cold{};
        bool top=false,body=false;
        unsigned sent=0,mounted=0,prior=0,fired=0,lit=0,fade=0;
        for(int i=0;i<=fps*6.21f;++i){
            float t=float(i)/fps;
            gc::now=t;gc::director=d;
            if(t>=1.119f&&!w.stripIssued){w.stripIssued=true;a.p.set(2,nullptr,nullptr);}
            if(!top&&t>=1.18f){CHECK(PrimeRose31(j,true)==1);top=true;}
            if(!body&&t>=bodyAt){CHECK(PrimeRose31(j,false)==1);body=true;}
            d=gc::director;
            auto next=gc::schedule.take(d,t);
            if(next.form){
                const auto k=next.group;
                CHECK(!(sent&nth(k))&&(k==crown||body));
                CHECK(IssueRose31(j.id,j.owner,j.epoch,next.form,next.slots,next.headOnly)==1);
                sent|=nth(k);issue[k]=t;
            }
            unsigned fresh=0;
            for(auto k:ids)if((sent&nth(k))&&!(mounted&nth(k))&&t>=issue[k]+lag[k]){
                equip(a,k);fresh|=nth(k);mounted|=nth(k);mesh[k]=t;
            }
            w.dressing=gc::schedule;a.sample(t,gallery);gc::schedule=w.dressing;
            CHECK(!a.hidden()&&!w.selfCull&&!(w.visible&~mounted));
            for(auto k:ids)if((mounted&nth(k))&&!(lit&nth(k))){
                // A physical mount may arrive before the ray. Do not light it early.
                CHECK(bool(w.visible&nth(k))==(t>=d.contact[k]));
            }
            Frame f;sample(f,t,mask,fallback(),0,1.f,7,w.visible,&d);
            unsigned now=beams(f);
            CHECK(!(now&~mask)&&!((now&~prior)&fired));
            for(auto k:ids)if((now&~prior)&nth(k)){
                ray[k]=t;z[k]=f[0].offset.z;
                CHECK(t>=d.wave.begin(k)&&t<strike[k]&&z[k]>0);
            }
            if(t>=land)CHECK(!now);
            fired|=now;prior=now;
            session.advance(entry,t-session.t,false,[](unsigned,Cue){},[&](unsigned k,bool fadeOut){
                CHECK(mounted&nth(k));
                if(fadeOut){CHECK(!(fade&nth(k))&&(lit&nth(k)));fade|=nth(k);cold[k]=t;}
                else {CHECK(!(lit&nth(k))&&(w.visible&nth(k)));hot[k]=t;lit|=nth(k);}
            },&d);
        }
        CHECK(sent==mask&&mounted==mask&&lit==mask&&fade==mask&&fired==mask&&!d.expired);
        for(auto k:ids){
            CHECK(hot[k]>=mesh[k]&&hot[k]==d.contact[k]&&cold[k]>=hot[k]+.2f);
            if(gallery&&dcf)out<<"enter\t"<<fps<<'\t'<<bodyAt*1000<<'\t'<<k<<'\t'<<ray[k]*1000<<'\t'<<z[k]<<'\t'<<issue[k]*1000<<'\t'<<mesh[k]*1000<<'\t'<<hot[k]*1000<<'\t'<<cold[k]*1000<<'\n';
        }
        a.clean();++runs;
    }
    std::cout<<"owner 485 replay: "<<runs<<" x 5 real mount deltas, late rays=0, first-light misses=0\n";
    for(int fps:{15,24,30,60,144}){
        Unweave u;u.job=12;
        for(unsigned k:{2,0,5,4,1,3}){CHECK(u.add(0x800u+k,1u<<k,k));CHECK(!u.add(0x800u+k,1u<<k,k));}
        CHECK(!u.add(0x777,nth(22)|nth(2),2));
        Wave wave;wave.mask=all;
        int next=boots;
        for(unsigned n=0;n<fps*3u;++n){
            float t=float(n)/fps;
            auto item=u.take(wave,t);
            if(!item.form)continue;
            CHECK(int(item.k)==next--&&t>=wave.reverseAt(item.k)&&t<wave.reverseAt(item.k)+1.01f/fps);
            auto z=Wave::height(t,true);
            out<<"exit\t"<<fps<<"\t0\t"<<item.k<<'\t'<<wave.reverseLaunch(item.k)*1000<<'\t'<<z<<'\t'<<t*1000<<"\t-\t-\t-\n";
        }
        CHECK(next==-1&&u.cursor==6);
    }
}
}
