void laneTest(){
    using namespace rc::lanes;
    std::array<Part,5> selected{{{nth(14),true},{nth(2)},{nth(3)},{nth(10)},{nth(7)}}};
    std::array<Mask,32> worn{};
    Mask hot=closure(slot52,selected,worn);
    CHECK(hot==slot52&&classify(selected[0],hot,true)==Lane::afterStrip);
    for(auto& p:selected)CHECK(classify(p,hot,false)==Lane::afterBody);
    worn[0]=slot52|nth(3);
    selected[1].slots|=nth(3);
    selected[4].slots|=nth(2);
    hot=closure(slot52,selected,worn);
    CHECK(hot==(slot52|nth(2)|nth(3)|nth(7)));
    for(int i:{1,2,4})CHECK(classify(selected[i],hot,false)==Lane::finalCheck);
    selected[0].deferred=true;
    hot=closure(slot52,selected,worn);
    CHECK(classify(selected[0],hot,true)==Lane::finalCheck);
    CHECK(classify({},0,true)==Lane::finalCheck);
    CHECK(classify({nth(14)|nth(2),true},0,true)==Lane::afterBody);
    for(bool valid:{false,true})for(int has:{-1,0,1,2})for(int keep:{-1,0,1})for(bool want:{true,false})for(bool empty:{true,false}){
        auto p=Entry52::plan(valid,has,keep,want,empty);
        CHECK(p.read==valid&&p.apply==(valid&&(want||has==1)));
        CHECK(p.save==(valid&&int(has==1)!=keep)&&p.clear==(valid&&!empty));
    }
}
void returnTest(){
    using namespace playback;
    for(int o=0;o<10;++o){
        resetFixture();Job j;j.option=false;j.roseReturn=true;
        RE::TESIdleForm idle;
        if(o==0)w.combat=true;
        if(o==1)w.scene=true;
        if(o==2)w.air=true;
        if(o==3)w.recovery=true;
        if(o==4)w.free=true;
        if(o==5)w.third=false;
        if(o==6)w.uninstall=true;
        if(o==7)w.external=true;
        if(o==8)j.roseReturn=false;
        if(o==9)w.canPlay=false;
        CHECK(!openReturn(j,&idle)&&!live&&!w.starts&&!w.attached);
    }
    for(int fps:{15,30,60,144})for(bool interrupted:{false,true}){
        resetFixture();Job j;j.roseReturn=true;j.option=false;
        RE::TESIdleForm idle;
        CHECK(openReturn(j,&idle)&&openReturn(j,&idle)&&live->reversing&&w.starts==1&&!w.marks);
        CHECK(handbackTime(j)>=1.46f&&handbackTime(j)<=1.51f);
        CHECK(actorMs(j)==0.f);auto task=gate(j,.83f);task.frame.resume();CHECK(j.waiting);
        for(int i=0;i<fps&&j.waiting;++i)step(1./fps);
        CHECK(!j.waiting&&live&&live->timing.local>=.83f);
        task.frame.resume();CHECK(task.frame.done()&&task.await_resume()==1);
        beforeRestore(j);CHECK(live->suit.stripIssued&&!requestedByRose(0x100));
        auto end=gate(j,returnEnd);end.frame.resume();CHECK(j.waiting);
        if(interrupted)w.scene=true;
        for(int i=0;i<fps*2&&live;++i)step(1./fps);
        CHECK(!j.waiting&&!live&&!w.leaves&&!w.attached&&w.starts==1);
        CHECK(interrupted?w.stopped==1:w.audio==3);
        end.frame.resume();CHECK(end.frame.done()&&end.await_resume()==1);
    }
    for(int n=0;n<=2600;++n){
        Frame f;sampleReturn(f,.001f*n,all,fallback(),1.f,10);
        for(auto& d:f){
            CHECK(std::isfinite(d.s+d.alpha+d.offset.length())&&d.offset.length()<330.f);
            if(n>=2550)CHECK(!d.enabled());
        }
    }
    resetFixture();
}
void returnWardrobe(){
    using namespace outfits;
    Player p;Player::current=&p;
    RE::TESObjectARMO top{8,4},human{10,4},bracelet{16,nth(13)};
    Job j;j.actor=&p;j.list.items={&human,&bracelet};j.q.group[0].item=&top;
    appearance22::protect.assign(13,nullptr);
    Wardrobe w;w.configureReturn(j);
    Geo skin,cloth,restore,extra;skin.body=true;
    Node suit;suit.set({&skin,&cloth});p.set(2,&suit,&top);p.set(13,&extra,&bracelet);
    w.refresh(&p,.32f,entry);
    CHECK(cloth.mat.effectData&&!skin.mat.effectData&&!extra.mat.effectData);
    w.refresh(&p,.80f,entry);CHECK(!cloth.hidden&&cloth.mat.effectData&&!extra.hidden&&!skin.hidden);
    p.set(2,&restore,&human);w.stripIssued=true;
    w.refresh(&p,.93f,entry);CHECK(!cloth.hidden&&!cloth.mat.effectData&&!restore.hidden&&restore.mat.effectData&&!w.visible&&!extra.hidden);
    w.refresh(&p,1.67f,entry);CHECK(!restore.hidden&&restore.mat.effectData);
    w.refresh(&p,2.4f,entry);CHECK(!restore.mat.effectData&&!restore.hidden);
    w.release();CHECK(!restore.mat.writes&&!cloth.mat.writes&&!extra.mat.writes&&!skin.mat.writes);
    Player::current=nullptr;
}
void missingTest(){
    Director d;
    d.update(2.60f,nth(chest),0);
    CHECK(d.assigned==nth(chest)&&!d.has(crown));
    auto c=d.contact[chest];
    d.update(3.60f,0,nth(chest));d.update(3.9f,all,nth(chest));
    CHECK(d.contact[chest]==c&&d.has(crown));
    Director late;late.update(5.65f,all,0);
    CHECK(!late.assigned&&late.expired==all);
    auto x=adapter::surface(5.65f,crown,false,false,0,5.65f,&late);
    CHECK(!x.hide&&!x.edge&&!x.fill);
    auto y=adapter::sweep(.02f,1.f,38.f),z=adapter::sweep(.17f,1.f,38.f);
    CHECK(y.v<0&&z.v>1&&y.flash>z.flash&&y.diameter==38.f);
    auto l=fixture::newLeaf(false,crown);
    l.apply(1.965f,1.3f);CHECK(l.shell&&l.shell->baseTextureProjectedUVs&&l.shell->baseTexture==fixture::transfer);
    CHECK(l.prop->passChanges==1);
    l.apply(2.25f,1.3f);CHECK(l.prop->passChanges==2);
    l.apply(2.35f,1.3f);CHECK(l.prop->passChanges==2);
    CHECK(l.shell&&!l.shell->baseTextureProjectedUVs&&l.shell->baseTexture==fixture::white);
    l.retire();CHECK(!l.prop->writes&&!l.prop->effectData);
}
void modelsTest(){
    using namespace rc::model;
    Book book;Recipe key{160,3,4,7,0x7777,true,true,"user"};
    CHECK(path("Data/MESHES/Test/DRess.nif")==R"(meshes\test\dress.nif)");
    for(auto s:{R"(..\test.nif)",R"(c:\test.nif)","test.wav","data/meshes/../../other.nif",""})CHECK(path(s).empty());
    key.parts.push_back({11,4,42,path("a.nif")});
    key.parts.push_back({12,128,43,path("a.nif")});
    key.parts.push_back({13,8,44,path("b.nif")});
    book.bind(key);int calls=0;
    auto read=[&](const auto&){calls++;return calls!=1;};
    CHECK(!book.reused&&book.prefetch(read)&&book.prefetch(read)&&!book.prefetch(read)&&calls==2&&book.headers==1);
    CHECK(book.infer(11,"torso_sleeve",chest)==wrist);
    CHECK(book.infer(11,"plain",chest)==chest);
    CHECK(book.infer(11,"plain",boots)==boots);
    book.bind(key);
    CHECK(book.reused&&!book.prefetch(read)&&book.infer(11,"torso_sleeve",chest)==wrist&&book.hits==1);
    auto change=[&](const auto& transform){
        auto other=key;transform(other);book.bind(std::move(other));
        CHECK(!book.reused&&book.shapes.empty()&&book.pending.size()>=1);
        book.bind(key);book.infer(11,"belt",chest);
    };
    change([](auto& k){k.epoch++;});change([](auto& k){k.race++;});change([](auto& k){k.family++;});
    change([](auto& k){k.female=false;});change([](auto& k){k.revision++;});change([](auto& k){k.body+="2";});
    change([](auto& k){k.preset++;});change([](auto& k){k.parts[0].nif=path("mod/alt.nif");});
    change([](auto& k){k.parts[0].armor++;});change([](auto& k){k.parts[0].addon++;});change([](auto& k){k.parts[0].mask++;});
    for(unsigned i=0;i<500;i++)book.infer(i,"glove",chest);
    CHECK(book.shapes.size()==384);
    book.clear();CHECK(book.shapes.empty()&&book.key.parts.empty());
}
void wingReceiptTest(){
    using namespace outfits;
    for(bool active:{true,false})for(bool revoke:{true,false}){
        Player player;
        const auto bit=nth(wing);
        Wardrobe w;w.mask=bit;w.stripIssued=true;w.wingSpell=0x5202000;
        Session score;score.restart(entry,bit);
        unsigned hit=0,shard=0,vfx=0,beeps=0;
        for(int f=0;f<380;++f){
            float t=f/60.f;
            grantedWing=active&&(!revoke||f<129)?w.wingSpell:0;
            w.refresh(&player,t,entry,t);
            score.advance(entry,1.f/60,false,[&](unsigned,const auto& c){beeps+=c.required==bit;},
                [&](unsigned k,bool end){CHECK(k==wing);if(end)shard++;else hit++;},&w.director);
            Frame frame;sample(frame,t,bit,fallback(),0,1.f,9,0,&w.director);
            if(frame[103].enabled())++vfx;
            if(!grantedWing)CHECK(!frame[103].enabled());
            CHECK(!w.visible&&!w.seen&&!w.director.lit&&!w.director.present&&w.leases.empty());
        }
        const bool complete=active&&!revoke;
        CHECK(hit==unsigned(complete)&&shard==unsigned(complete));
        CHECK(beeps==unsigned(complete?3:0)&&bool(vfx)==complete);
        w.release();grantedWing=0;
    }
}
void longFrameTest(){
    const auto mask=nth(chest)|nth(wrist)|nth(belt)|nth(boots);
    Director d;d.update(3.31f,mask,0);
    d.update(4.02f,mask,0);CHECK(d.reflow==1&&d.expired==0&&d.has(boots));
    for(unsigned k=3;k<=5;++k)CHECK(d.contact[k]>=d.contact[k-1]+.131f);
    const auto old=d.contact;
    d.update(4.03f,mask,nth(chest));CHECK(old==d.contact);
    d.update(6.f,mask,nth(chest));
    CHECK(d.has(chest)&&!d.has(wrist)&&d.expired==(mask&~nth(chest)));
    for(unsigned k=3;k<=5;k++){
        auto p=adapter::surface(6.f,k,false,false,0,3.31f,&d);CHECK(!p.hide&&!p.edge&&!p.fill);
    }
}
