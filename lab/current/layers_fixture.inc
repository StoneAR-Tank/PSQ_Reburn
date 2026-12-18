namespace staged {
void siblings(){
    // Cuirass with its own sleeves, a separately selected glove, and an
    // extra armband. The three bits of cloth share a zone but not an ARMO.
    for(bool dcf:{false,true})for(bool gallery:{false,true})for(bool soft:{false,true}){
        continuity::Assembly a(false,gallery);
        outfits::dynamicCover=dcf;fixture::gentle=soft;
        outfits::Geo cuff,sleeve; cuff.name="Elbow"; sleeve.name="Sleeve";
        outfits::RE::TESObjectARMO extra{0x019417,rc::nth(4)};
        auto& w=a.w;
        auto& d=w.director;auto& q=w.dressing;
        w.stripIssued=true;a.p.set(2,nullptr,nullptr);
        a.torso.set({&a.skin,&a.corset,&a.neck,&sleeve});
        w.chosen.insert(extra.id);w.extra.emplace_back(extra.id,wrist);
        CHECK(q.add(12,a.gloves.id,8,wrist,false));
        CHECK(q.add(12,extra.id,extra.slots,wrist,false));
        CHECK(q.add(12,a.top.id,4,chest,false));
        q.arm(d,2.4f);
        CHECK(!q.take(d,d.wave.begin(chest)-.001f).form&&q.take(d,d.wave.begin(chest)).form==a.top.id);
        equip(a,chest);a.sample(2.92f,gallery);
        CHECK(!sleeve.hidden&&sleeve.mat.effectData&&d.has(chest)&&!d.has(wrist));
        CHECK(q.take(d,3.16f).form==a.gloves.id);
        a.sample(3.18f,gallery);
        CHECK(!d.has(wrist)&&!q.rows[1].lit&&q.rows[1].attached<0);
        CHECK(!q.take(d,3.32f).form);
        equip(a,wrist);a.sample(3.40f,gallery);
        CHECK(d.has(wrist)&&d.contact[wrist]==3.40f&&q.rows[1].lit&&q.rows[1].attached==3.40f);
        CHECK(!q.take(d,3.48f).form&&q.take(d,3.51f).form==extra.id);
        CHECK(!q.rows[2].lit);a.p.set(4,&cuff,&extra);
        a.sample(3.64f,gallery);
        CHECK(d.contact[wrist]==3.40f&&q.rows[2].lit&&q.rows[2].attached==3.64f&&cuff.mat.effectData);
        CHECK(cuff.mat.effectData->baseTextureProjectedUVs&&!a.glove.mat.effectData->baseTextureProjectedUVs);
        CHECK(!sleeve.hidden&&!a.hidden()&&!cuff.hidden&&!w.selfCull);
        w.release();a.sample(4.29f,gallery);
        CHECK(!cuff.mat.effectData->baseTextureProjectedUVs&&q.rows[2].attached==3.64f);
        a.sample(5.65f,gallery);a.clean();
        CHECK(!cuff.mat.effectData&&!sleeve.mat.effectData&&!cuff.hidden&&!sleeve.hidden);
    }
}
void closures(){
    Outfit o;auto& j=o.j;
    // A conflicting pair of independent ARMO records must retain its
    // original ordering. The rest of the disjoint set can still play.
    o.arm.mask|=o.top.mask;
    CHECK(PrimeRose31(j,false)==1&&gc::schedule.count==3);
    for(unsigned i=0;i<gc::schedule.count;++i)CHECK(!(gc::schedule.rows[i].slots&12));
    gear::reset();gear::appearance22::active=&j;o.arm.mask=8;
    gear::snap.parts.push_back(&o.top);j.roseSelected=gear::snap.parts;
    CHECK(PrimeRose31(j,false)==1&&gc::schedule.count==5);
    auto& q=gc::schedule;auto& d=gc::director;
    CHECK(q.take(d,1.96f).form==o.head.id);
    CHECK(!q.take(d,6.f).form&&!q.pending()&&q.count==1);
    CHECK(!q.find(o.arm.id,wrist)&&!q.find(o.top.id,chest));
    CHECK(!d.lit&&!d.assigned);
    // Ineligible, changed or invalid requests are never inserted.
    Dressing other;
    CHECK(!other.add(0,1,4,chest,false)&&!other.add(1,1,0,chest,false)&&!other.add(1,0,4,chest,false));
    CHECK(!other.add(1,1,8,none,false));
    CHECK(other.add(1,1,4,chest,false)&&!other.add(2,2,8,wrist,false));
    Director late;
    other.arm(late,5.42f);CHECK(!other.pending()&&!late.guided);
    Dressing revoked;Director sibling;
    CHECK(revoked.add(11,1,8,wrist,false)&&revoked.add(11,2,16,wrist,false));
    revoked.arm(sibling,2.8f);
    CHECK(revoked.take(sibling,3.16f).form==1);
    revoked.declined(sibling);
    CHECK(!sibling.sent&&!revoked.find(1,wrist)&&sibling.guided==nth(wrist));
    CHECK(revoked.take(sibling,3.31f).form==2);
    revoked.declined(sibling);
    CHECK(!revoked.pending()&&!sibling.sent&&!sibling.guided&&!sibling.assigned);
    CHECK(!revoked.find(2,wrist));
}
void descentCurve(){
    unsigned points=0;
    for(unsigned flags=0;flags<64;++flags)for(float latency:{0.f,.016f,.039f,.088f,.2166f,.39f,1.5f,8.f}){
        Director d;
        for(unsigned k=0;k<none;++k)if(flags&nth(k))d.guide(k,strike[k]);
        float last=0;
        for(int i=0;i<=1550;++i){
            const float t=i*.004f;unsigned ready=0;
            for(unsigned k=0;k<none;++k)if(flags&nth(k)){
                if(t>=strike[k])d.sent|=nth(k);
                if(t>=strike[k]+latency)ready|=nth(k);
            }
            d.receive(t,ready);
            auto z=d.descent(t);
            CHECK(z>=last&&z<=t&&z>=t-.21f);
            if(!flags||t>4.53f)CHECK(z==t);
            last=z;++points;
        }
        if(latency>finish)CHECK(!d.assigned&&!d.lit);
    }
    std::cout<<"ring sweep: "<<points<<" samples, no reverse or duration extension\n";
}
}
