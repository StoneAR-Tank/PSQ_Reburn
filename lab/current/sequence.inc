namespace continuity {
using namespace outfits;
// No graphics emulation. A hidden flag on any coverage geometry is a failure
// even if a different piece happens to conceal the gap in one camera view.
struct Assembly {
    Player p;
    RE::TESObjectARMO top{0x30009f8f,4},gloves{0x30009f87,8},hose{0x30009f91,128},dress{0xfe1c9e56,4},tail{0x30009f8b,0x400},horn{0x30009fad,0x4000};
    Geo skin,neck,corset,arms,straps,glove,glow,feet,stocking,lace,heels,human,skirt,torsoSkin,beltPiece,horns;
    Node torso,hands,legs,original;
    Job j;
    Wardrobe w;
    std::array<Geo*,9> cloth{&neck,&corset,&arms,&straps,&glove,&glow,&stocking,&lace,&heels};
    explicit Assembly(bool reverse,bool gallery){
        Player::current=&p;
#ifdef PSQ_CONTINUITY_TEST
        dynamicCover=true;
#endif
        skin.body=feet.body=torsoSkin.body=true;
        skin.name="3BA";feet.name="Feet";
        corset.name="Corset";neck.name="Neck";arms.name="Arms";straps.name="Straps";
        glove.name="Gloves";glow.name="Glow";glow.mat.alpha=.60f;
        stocking.name="Stocking";lace.name="Lace";lace.mat.cutout=true;heels.name="Boots";
        human.name="Cuirass";skirt.name="Skirt";beltPiece.name="Tail";horns.name="Horns";
        torso.set({&skin,&corset,&neck});hands.set({&arms,&straps,&glove,&glow});
        legs.set({&feet,&stocking,&lace,&heels});original.set({&torsoSkin,&human,&skirt});
        j.actor=&p;j.list.items={&dress};
        j.q.group[0].item=&top;j.q.group[1].item=&hose;j.q.group[2].item=&gloves;
        j.q.group[3].item=&horn;j.q.group[4].item=&tail;
        appearance22::protect.assign(13,nullptr);
        galleryCompat::installed=gallery;
        if(reverse){mount();w.configureReturn(j);}
        else{p.set(2,&original,&dress);w.configure(j,{&top,&hose,&gloves,&horn,&tail},{&dress});}
        CHECK(w.safe);
    }
    void mount(){
        p.set(2,&torso,&top);p.set(3,&hands,&gloves);p.set(7,&legs,&hose);
        p.set(14,&horns,&horn);p.set(10,&beltPiece,&tail);
    }
    void sample(float t,bool gallery){
        const bool out=w.director.reverse;
        const Key key{out?483:482,161};
        w.deferPlans=gallery&&!out;
        w.refresh(&p,t,key);
        if(w.deferPlans){w.deferPlans=false;w.refresh(&p,t,key);}
        for(auto* g:{&skin,&feet,&torsoSkin})CHECK(!g->hidden&&!g->mat.effectData&&!g->mat.writes);
        CHECK(glow.mat.alpha==.60f);
        if(lace.mat.effectData)CHECK(!lace.mat.effectData->ignoreBaseGeomTexAlpha);
    }
    unsigned hidden()const{
        unsigned m=0;
        for(unsigned i=0;i<cloth.size();++i)if(cloth[i]->hidden)m|=nth(i<2?chest:i<6?wrist:boots);
        return m;
    }
    void clean(){
        w.release();
        for(auto* g:cloth)CHECK(!g->hidden&&!g->mat.effectData&&!g->mat.writes);
        for(auto* g:{&horns,&beltPiece,&human,&skirt,&feet,&torsoSkin,&skin})CHECK(!g->hidden&&!g->mat.effectData&&!g->mat.writes);
    }
    ~Assembly(){
        w.release();Player::current=nullptr;galleryCompat::installed=false;gentle=false;SKSE::log::attached=0;
#ifdef PSQ_CONTINUITY_TEST
        dynamicCover=false;
#endif
    }
};
void loggedCase(){
    // Isolate the visibility decision at actual game timestamps from the
    // coarse clock in the other tests. Use the receipt times from the log
    // with the documented zero seam fallback for unknown world bounds.
    struct CueTime { unsigned k,id;float contact,lit,shatter; };
    const CueTime cues482[]{
        {chest,0x30009f8fu,2.9549f,2.9767f,4.9300f},
        {wrist,0x30009f87u,3.1999f,3.2231f,5.0800f},
        {boots,0x30009f91u,4.0004f,4.0155f,4.6554f}
    };
    std::ofstream out("validation/log-cues.tsv");
    out<<"owner\tgroup\tlifetime_start_ms\thighlight_or_release_ms\thidden_samples\tchecked_samples\n";
    for(auto row:cues482)for(bool reverse:{false,true}){
        Director d;d.reverse=reverse;
        auto l=fixture::newLeaf(reverse,row.k);
        l.item=row.id;
        l.delay=adapter::stagger(row.id,row.k);
#ifdef PSQ_CONTINUITY_TEST
        l.bodyPart=adapter::retainCover(row.k==chest?2:row.k==wrist?3:7,0,0,row.k,true,true);
        CHECK(l.bodyPart);
#endif
        const float begin=reverse?0.f:2.7118f;
        const float end=reverse?returnEnd:row.lit;
        unsigned nSample=0,gaps=0;
        for(;begin+nSample/30.f<end;++nSample){
            const auto t=begin+nSample/30.f;
            if(!reverse&&t>=row.contact-.208f){d.assigned=nth(row.k);d.contact[row.k]=row.contact;d.shatter[row.k]=row.shatter;}
            l.apply(t,begin,&d);gaps+=l.geom->culled;
            CHECK(!l.prop->writes&&l.prop->alpha==1.f);
        }
        if(!reverse){
            l.apply(row.lit,begin,&d);
            CHECK(!l.geom->culled&&l.prop->effectData&&l.prop->effectData->baseFillAlpha>.95f);
        }
        l.retire();CHECK(!l.geom->culled&&!l.prop->effectData);
        out<<(reverse?483:482)<<'\t'<<row.k<<'\t'<<1000*begin<<'\t'<<1000*end<<'\t'<<gaps<<'\t'<<nSample<<'\n';
#ifdef PSQ_CONTINUITY_TEST
        CHECK(!gaps);
#else
        CHECK(gaps>0);
        if(reverse&&row.k==chest)CHECK(gaps==57);
        if(reverse&&row.k==boots)CHECK(gaps==52);
        // The 30-Hz simulation starts at the exact SKSE receipt, not at a
        // synchronized camera frame. One endpoint may straddle the capture.
        if(!reverse&&row.k==boots)CHECK(gaps>=38&&gaps<=40);
#endif
    }
}
void videoCase(){
    loggedCase();
    std::ofstream out("validation/continuity.tsv");
    out<<"owner\tfps\tgallery\tgentle\tsamples\ttorsoHidden\thandsHidden\tlegsHidden\tpriorDressHidden\tcrownHidden\ttailHidden\tfirstChestMs\tfirstGloveMs\tfirstBootMs\n";
    unsigned total=0,missing=0,missed[2][6]{},dressMissing=0,seq=0;
    for(bool reverse:{false,true})for(int fps:{15,24,30,45,60,90,120,144,240})
    for(bool post:{false,true})for(bool soft:{false,true}){
        Assembly a(reverse,post);gentle=soft;
        auto& w=a.w;
        unsigned gaps[6]{},prior=0,sampled=0;
        const auto end=reverse?returnEnd:finish;
        const auto start=reverse?0.f:2.7118f;
        if(!reverse){
            for(int i=0;float(i)/fps<1.23913f;++i){
                a.sample(float(i)/fps,post);prior+=a.human.hidden||a.skirt.hidden;
            }
            // A bare skin interval is owned by the biped, never by the FX.
            w.stripIssued=true;a.p.set(2,&a.torsoSkin,&a.p.skin);
            a.p.set(14,&a.horns,&a.horn);a.sample(1.6063f,post);
            for(int i=0;1.65f+float(i)/fps<2.5982f;++i)a.sample(1.65f+float(i)/fps,post);
            a.p.set(10,&a.beltPiece,&a.tail);a.sample(2.5982f,post);
            a.mount();
        }
        for(int i=0;;++i){
            const float t=start+float(i)/fps;
            if(t>=end)break;
            if(reverse&&t>=2.1241f)w.stripIssued=true;
            a.sample(t,post);
            auto hidden=a.hidden();
            if(hidden)++missing;
            if(a.horns.hidden)hidden|=nth(crown);
            if(a.beltPiece.hidden)hidden|=nth(belt);
            ++total;++sampled;
            for(unsigned k=0;k<6;++k)if(hidden&nth(k)){++gaps[k];++missed[reverse][k];}
            if(!reverse)for(auto k:{chest,wrist,boots}){
                if(!w.director.has(k)||t<w.director.contact[k]-.0001f)CHECK(!(w.director.lit&nth(k)));
            }
        }
        if(!reverse){
            CHECK((w.director.lit&0x3d)==0x3d);
            CHECK(w.firstLit[chest]<w.firstLit[wrist]&&w.firstLit[wrist]<w.firstLit[boots]);
            CHECK(w.firstLit[chest]>=strike[chest]&&w.firstLit[chest]<=strike[chest]+.13f&&w.firstLit[boots]>=3.97f);
        }
        out<<(reverse?483:482)<<'\t'<<fps<<'\t'<<post<<'\t'<<soft<<'\t'<<sampled<<'\t'
           <<gaps[chest]<<'\t'<<gaps[wrist]<<'\t'<<gaps[boots]<<'\t'<<prior<<'\t'<<gaps[crown]<<'\t'<<gaps[belt]<<'\t'
           <<w.firstLit[chest]*1000<<'\t'<<w.firstLit[wrist]*1000<<'\t'<<w.firstLit[boots]*1000<<'\n';
        dressMissing+=prior;++seq;
        a.clean();
    }
    std::cout<<"coverage sequences="<<seq<<" mountedSamples="<<total<<" torsoOrLimbsHidden="<<missing<<" outgoingDressHidden="<<dressMissing<<"\n";
    for(auto side:{0,1}){
        CHECK(missed[side][belt]>0);
#ifdef PSQ_CONTINUITY_TEST
        for(auto k:{chest,wrist,boots})CHECK(missed[side][k]==0);
        CHECK(!dressMissing&&!missing);
#else
        for(auto k:{chest,wrist,boots})CHECK(missed[side][k]>0);
        CHECK(dressMissing&&missing);
#endif
    }
}
}
using continuity::videoCase;
