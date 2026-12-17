void policyTest(){
    namespace a=rc::adapter;
    for(unsigned i=0;i<32;++i){
        CHECK((i==22)==(a::bySlot(i)==none));
        if(i!=22)CHECK(a::primary(nth(i),none)==a::bySlot(i));
        for(bool hide:{false,true}) for(unsigned k=0;k<32;k++){
            a::Plan p{nth(k),hide};
            bool accessory=psq::visibility::Eligible(nth(i),true,false,false,false);
            CHECK(p.outgoing(true,false,accessory,false,false,nth(i))==(i==k||(hide&&accessory)));
            CHECK(p.outgoing(true,false,accessory,true,false,nth(i))==(i==k||(hide&&accessory)));
            CHECK(p.outgoing(false,false,false,true,false,nth(i)));
            CHECK(p.outgoing(true,true,false,false,false,nth(i)));
            CHECK(p.outgoing(true,false,false,false,true,nth(i)));
        }
    }
    a::Fit rig;
    rig.sample(.43f,141,28,0);CHECK(!rig.measured);
    rig.sample(.9f,140.1f,27.4f,0);CHECK(rig.measured&&rig.fit==1.f);
    for(unsigned f=55;f<103;f++)rig.sample(f/60.f,140.1f+.65f*std::sin(float(f)),27.4f,0);
    CHECK(rig.fit==1.f);
    for(unsigned f=103;f<184;f++)rig.sample(f/60.f,151.f,31.f,-7.f);
    CHECK(rig.fit>1.10f&&rig.fit<1.15f&&rig.floor< -6.89f);
    const float f1=rig.fit;
    rig.sample(3.81f,std::numeric_limits<float>::quiet_NaN(),27.4f,0);
    rig.sample(3.84f,0,0,0);rig.sample(4.35f,139,45,0);
    CHECK(rig.fit==f1);
    CHECK(a::wipe(chest,4,3,.01f)==dissolve[chest]-.01f);
    CHECK(a::wipe(chest,112,9000,.01f)==dissolve[chest]-.01f);
    CHECK(a::wipe(chest,92,13,.01f)<a::wipe(chest,115,13,.01f));
    CHECK(a::bySlot(7)==boots&&a::bySlot(17)==wing&&a::bySlot(22)==none);
    CHECK(a::byLeaf("Cuisses_Left_54",chest)==belt&&a::byLeaf("Sabatons_37",chest)==boots);
    CHECK(a::byLeaf("Sleeves_32",chest)==wrist&&a::byLeaf("Vambraces_Right_58",belt)==wrist);
    CHECK(a::byLeaf("Gorget_45",crown)==chest&&a::byLeaf("helmet_2",chest)==crown);
    CHECK(a::byLeaf("custom_unknown",wing)==wing);
    CHECK(a::byLeaf("珠宝裙",chest)==belt);
    CHECK(!a::protectedShape("CBBE_3BA_Mage_Boots","textures/armor/common/boots.dds"));
    CHECK(a::protectedShape("some_armor","Textures/Actors/Character/female/FemaleBody_1.dds"));
    CHECK(a::protectedShape("3ba1","textures/mod/custom.dds"));
    CHECK(a::protectedShape("Body [Ovl12]","textures/PSQ/Effects/Star.dds"));
    CHECK(a::protectedShape("Unknown","")&&a::protectedShape("opaque","textures/Slavetats/custom.dds"));
}
void fadeTest(){
    namespace a=rc::adapter;
    for(bool gentleMode:{false,true})for(unsigned k=0;k<6;k++)for(unsigned form:{0u,9u,0xFE1121AAu}){
        float lag=a::stagger(form,k);
        bool gone=false,arrived=false;
        for(unsigned f=0;f<670;f++){
            float t=float(f)/120;
            auto x=a::surface(t,k,true,gentleMode,lag),y=a::surface(t,k,false,gentleMode,lag);
            CHECK(!gone||x.hide);
            if(t>=1.225f)CHECK(x.hide);
            if(t<strike[k]-.012f)CHECK(y.hide);
            CHECK(!arrived||!y.hide);
            if(t>=burst[k]+.18f)CHECK(!y.hide&&y.fill==0&&y.edge==0);
            gone=x.hide;arrived=!y.hide;
            if(t>=.59f&&!x.hide)CHECK(x.fill>=.48f&&x.edge>=.58f);
        }
    }
    auto l=fixture::newLeaf(true,chest);
    l.prop->alpha=.64f;l.apply(.88f);CHECK(l.prop->alpha==.64f&&!l.prop->writes&&l.shell);
    l.prop->alpha=.275f;l.apply(.95f);l.retire();CHECK(l.prop->alpha==.275f);
    auto s=fixture::newLeaf(true,boots);
    s.prop->alpha=.68f;s.apply(.62f);s.retire();CHECK(s.prop->alpha==.68f);
    auto r=fixture::newLeaf(true,boots);
    r.apply(.62f);int replace{};r.prop->material=&replace;r.prop->alpha=.3f;r.retire();CHECK(r.prop->alpha==.3f);
}
void rigTest(){
    using namespace outfits;
    Player player;
    RE::TESObjectARMO suit{232,4},earring{44,nth(13)},original{86,4},extra{287,nth(12)},ring{94,nth(6)};
    Node jacket;Geo plate,sleeve,skin,skirt,circlet,old,kept,saved;
    skin.name="3BA1";plate.name="Cuirass_32";sleeve.name="Sleeves_32";skirt.name="Miniskirt";
    jacket.set({&plate,&sleeve,&skin,&skirt});
    Wardrobe sw;sw.policy={4,false};sw.chosen={232,287};sw.before={44,86,94};sw.protectedIds.insert(44);
    sw.ids[chest]=232;sw.mask=nth(chest);sw.extra.emplace_back(287,crown);
    player.set(2,&old,&original);player.set(13,&kept,&earring);player.set(6,&saved,&ring);
    auto sample=[&](float t){sw.refresh(&player,t,{3,4});};
    sample(.42f);CHECK(old.mat.effectData&&!kept.mat.effectData&&!saved.mat.effectData);
    sample(1.17f);CHECK(!old.hidden&&old.mat.effectData&&!saved.hidden&&!kept.hidden);
    sw.policy.hideAccessories=true;sample(1.225f);
    CHECK(saved.hidden&&!kept.hidden);
    sw.handover(&saved);CHECK(!saved.hidden&&!saved.mat.effectData);
    ownership.blocked=&saved;saved.hidden=true;
    player.set(2,&jacket,&suit);player.set(12,&circlet,&extra);sw.stripIssued=true;
    sample(1.28f);
    CHECK(!plate.hidden&&!sleeve.hidden&&circlet.hidden&&!skin.hidden&&!skirt.hidden&&!sw.visible&&plate.mat.effectData&&sleeve.mat.effectData&&skirt.mat.effectData);
    CHECK(sw.seen==(nth(chest)|nth(crown)|nth(wrist)|nth(belt))&&!skin.mat.effectData);
    CHECK(!old.hidden&&!old.mat.effectData);
    sample(1.76f);sample(2.56f);sample(2.88f);CHECK(!plate.hidden&&!circlet.hidden&&!sleeve.hidden&&!skirt.hidden&&(sw.visible&nth(chest))&&!(sw.visible&(nth(wrist)|nth(belt))));
    sample(2.96f);sample(3.26f);CHECK(!sleeve.hidden&&!skirt.hidden&&(sw.visible&nth(wrist))&&!(sw.visible&nth(belt)));
    sample(3.36f);Property replacement;plate.shaderProperty.reset(&replacement);sample(3.68f);
    CHECK(!plate.mat.effectData&&replacement.effectData&&!skirt.hidden&&!skin.mat.effectData);
    plate.texture="textures/!ube/Body/femalebody_1_d.dds";int tex{};
    replacement.diffuse=&tex;sample(3.75f);CHECK(!replacement.effectData&&!plate.hidden);
    auto external=RE::make_smart<RE::BSEffectShaderData>();sleeve.mat.effectData=external;
    sample(3.91f);sw.release();
    CHECK(sleeve.mat.effectData==external&&saved.hidden&&!kept.hidden);
    CHECK(!plate.hidden&&!skin.hidden&&!circlet.hidden&&!skirt.hidden&&!sleeve.hidden);
    ownership.blocked=nullptr;
}
void catalogueTest(){
    std::ifstream f("validation/shapes.tsv");
    std::ofstream summary("validation/shape-audit.tsv");
    std::string ln;std::set<std::string> sources;unsigned skip=0,total=0,royal=0,royalSkin=0;
    while(std::getline(f,ln)){
        std::istringstream row(ln);
        std::string set,file,name,path,kind;
        std::getline(row,set,'\t');std::getline(row,file,'\t');std::getline(row,name,'\t');std::getline(row,path,'\t');std::getline(row,kind,'\t');
        const bool ignore=adapter::protectedShape(name,path);
        const auto zone=adapter::byLeaf(name,adapter::byLeaf(file,chest));
        CHECK(zone!=none);
        // Independent check against catalogue names actually present in the two projects.
        const bool safe=!path.empty()&&kind!="5"&&kind!="4"&&name!="EyesFemaleV2"&&name!="BaseShape"&&name!="Hands"&&name!="Feet"&&name!="BodySt"&&
            name!="3BA"&&name!="3BA1"&&name!="3BA_Anus"&&name!="3BA_Vagina";
        if(ignore==safe)std::cout<<"review classification "<<file<<" / "<<name<<" / "<<path<<"\n";
        CHECK(ignore!=safe);
        summary<<set<<"\t"<<file<<"\t"<<name<<"\t"<<(ignore?"EXCLUDED":"GARMENT")<<"\t"<<(ignore?6u:unsigned(zone))<<"\n";
        sources.insert(set+file);++total;skip+=ignore;royal+=set=="Royal";royalSkin+=set=="Royal"&&ignore;
    }
    CHECK(f.eof()&&sources.size()>=253&&total>=830&&royal>=60&&royalSkin>=14&&skip>royalSkin);
    std::cout<<"NIF files="<<sources.size()<<" shapes="<<total<<" clothing="<<total-skip<<" protected="<<skip
             <<" royalShapes="<<royal<<" royalExcluded="<<royalSkin<<"\n";
}

void handoffTest(){
    using namespace outfits;
    using Armor=RE::TESObjectARMO;
    for(unsigned pass=0;pass<32;pass++){
        bool gallery=pass&1u,hide=pass&2u,awu=pass&4u,spell=pass&8u,withGuard=pass&16u;
        Player player;Player::current=&player;
        Job j;j.actor=&player;j.roseHide=hide;
        Armor ring{40,nth(6)},original{70,nth(2)},dest{85,nth(2)},addon{92,nth(12)},
              accessory{95,nth(15)},borrowed{120,nth(14)},keep{52,nth(22)},illusion{151,nth(7)};
        j.list.items={&original,&ring,&accessory,&keep};j.q.group[0].item=&dest;
        j.q.wings=awu;j.q.awu.awu=70;
        RE::TESDataHandler::GetSingleton()->awu=spell;
        Geo old,saved,off,shown,added,cosmetic,slot52,skin,other;
        player.set(2,&old,&original);player.set(6,&saved,&ring);
        player.set(7,&cosmetic,&illusion);player.set(15,&off,&accessory);
        player.set(22,&slot52,&keep);player.set(3,&skin,&player.skin);
        player.set(14,&other,&borrowed);player.real[14]=&borrowed;
        galleryCompat::installed=gallery;
        appearance22::protect.assign(13,nullptr);
        if(withGuard)appearance22::protect[2]=&accessory;
        Wardrobe w;w.configure(j,{&dest,&addon},{&accessory});
        CHECK(w.safe&&w.chosen.size()==2&&w.before.size()==4);
        CHECK(w.mask==(nth(chest)|nth(crown)|((awu&&spell)?nth(wing):0u)));
        CHECK(w.classify(92,3)==crown&&w.policy.replacing==(nth(2)|nth(12)));
        w.refresh(&player,1.225f,{7,2});
        CHECK(!slot52.hidden&&!skin.hidden&&!other.hidden&&!old.hidden&&old.mat.effectData&&saved.hidden==hide);
        CHECK(off.hidden==!withGuard&&!cosmetic.hidden&&bool(cosmetic.mat.effectData)==gallery);
        psq::visibility::Ownership<Ref<AV>> ledger;
        if(hide){
            w.handover(&saved);CHECK(!saved.hidden);
            ledger.Reconcile({Ref<AV>(&saved)},{});
            CHECK(ledger.Contains(&saved)&&saved.hidden);ownership.blocked=&saved;
        }
        w.stripIssued=true;player.set(2,&shown,&dest);player.set(12,&added,&addon);
        w.refresh(&player,1.32f,{7,2});
        CHECK(!cosmetic.hidden&&!old.hidden&&!shown.hidden&&shown.mat.effectData&&!w.visible&&added.hidden);
        w.refresh(&player,1.76f,{7,2});w.refresh(&player,2.06f,{7,2});
        CHECK(!shown.hidden&&shown.mat.effectData&&!(w.visible&nth(chest))&&!added.hidden&&added.mat.effectData);
        w.refresh(&player,2.56f,{7,2});w.refresh(&player,2.88f,{7,2});
        CHECK(!shown.hidden&&shown.mat.effectData&&!slot52.hidden);
        w.release();CHECK(saved.hidden==hide&&!shown.mat.effectData&&!added.mat.effectData);
        ownership.blocked=nullptr;ledger.Reset();CHECK(!saved.hidden);
        Player::current=nullptr;
    }
    Job lost;Wardrobe invalid;appearance22::protect.clear();invalid.configure(lost,{},{});
    CHECK(!invalid.safe);
    galleryCompat::installed=false;
}

void contactTest(){
    const auto ref=rc::fallback();
    for(unsigned fps:{24u,30u,60u,144u}){
        rc::adapter::Contacts c;
        auto pose=ref;
        c.begin();
        c.offer(pose,rc::none,{},2.f);
        c.offer(pose,boots,ref[boots][0],0.f);
        c.offer(pose,wing,ref[wing][0]+rc::P{-1,1,3},80.f);
        c.offer(pose,wing,ref[wing][0]+rc::P{40,0,50},10.f);
        c.offer(pose,chest,{0.f,0.f,std::numeric_limits<float>::infinity()},3.f);
        c.resolve(pose,1.21f);
        CHECK(!c.seen);
        for(unsigned f=1;f<=fps;++f){
            pose=ref;c.begin();
            c.offer(pose,boots,ref[boots][0]+rc::P{-2,0,4},2.f);
            c.offer(pose,wrist,ref[wrist][1]+rc::P{.5f,1,1},4.f);
            c.resolve(pose,1.21f+float(f)/fps);
            CHECK(c.seen==(nth(boots)|nth(wrist)));
            CHECK((pose[boots][0]-ref[boots][0]).length()<=5.f);
            CHECK((pose[boots][1]-ref[boots][1]).length()==0.f);
            CHECK((pose[wrist][0]-ref[wrist][0]).length()==0.f);
            CHECK((pose[wrist][1]-ref[wrist][1]).length()>.01f);
        }
        CHECK((pose[boots][0]-ref[boots][0]).length()>2.57f);
        for(unsigned f=1;f<=fps;++f){
            pose=ref;c.begin();
            c.offer(pose,chest,ref[chest][0]+rc::P{0,11,5},4.f);
            c.resolve(pose,2.21f+float(f)/fps);
            CHECK((pose[chest][0]-ref[chest][0]).length()<=3.51f);
        }
        CHECK((pose[boots][0]-ref[boots][0]).length()<.01f);
        CHECK((pose[wrist][1]-ref[wrist][1]).length()<.01f);
        CHECK((pose[chest][0]-ref[chest][0]).length()>3.f);
    }
}

void lateTest(){
    namespace a=rc::adapter;
    for(unsigned k=0;k<6;++k) for(unsigned lag=0;lag<7;++lag){
        const float offset=lag*.007f;
        for(const float arrived:{1.35f,strike[k]+.21f,burst[k]-.026f,burst[k]+.086f,a::latestArrival,a::latestArrival+.01f}){
            auto will=a::surface(arrived,k,false,false,offset,arrived);
            if(arrived>a::latestArrival){
                CHECK(!will.hide&&!will.edge&&!will.fill);continue;
            }
            if(arrived>strike[k]){
                CHECK(!will.hide&&will.fill>.98f&&will.edge>.98f);
                CHECK(a::radiance(false).r>3.0f);
            }
            auto lit=a::surface(arrived+.073f,k,false,true,offset,arrived);
            if(arrived>strike[k])CHECK(lit.fill>.72f&&lit.edge>.55f);
            auto final=a::surface(finish-.009f,k,false,false,offset,arrived);
            CHECK(!final.hide&&!final.fill&&!final.edge);
        }
    }
    using namespace outfits;
    RE::TESObjectARMO item{91,4};Player p;Geo first,next;
    Wardrobe w;w.ids[chest]=item.id;w.chosen.insert(item.id);
    w.stripIssued=true;w.mask=nth(chest);p.set(2,&first,&item);
    auto tick=[&](float t){w.refresh(&p,t,{22,25});};
    tick(4.83f);tick(4.861f);CHECK(!first.hidden&&first.mat.effectData&&!w.visible);tick(5.12f);CHECK(w.visible==nth(chest)&&first.mat.alpha==1.f&&!first.mat.writes&&first.mat.effectData);
    tick(5.15f);CHECK(first.mat.alpha==1.f&&first.mat.effectData);
    p.set(2,&next,&item);
    tick(5.18f);CHECK(!first.mat.effectData&&next.mat.effectData&&next.mat.alpha==1.f);
    tick(5.22f);CHECK(w.visible==nth(chest)&&next.mat.effectData);tick(5.64f);CHECK(!w.visible&&!next.mat.effectData&&next.mat.alpha==1.f);
    w.release();tick(5.76f);
    CHECK(w.firstAttach[chest]==4.83f&&!next.mat.effectData);
    w.release();
}
