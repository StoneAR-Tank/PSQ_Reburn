// Handset captures IMG_2131/2 and PSQ Appearance.log, 2026-12-14, owners 471 / 473.
// Real code for the wardrobe, classifier, clock and shader lease. Mock render tree.
void recordedScenes(){
    using namespace outfits;
    std::ofstream capture("validation/contact-clock.tsv"),tones("validation/contact-audio.tsv");
    capture<<"owner\tframe\tt\tpresent\tassigned\tlit\tvisible\texpired";
    for(auto label:{"contact","launch","shatter","opacity","edge","hidden"})for(unsigned k=0;k<6;k++)capture<<'\t'<<label<<k;
    capture<<'\n';
    std::ofstream audit("validation/visibility-replay.tsv");
    audit<<"owner\tfps\tmask\tform\tfirstMs\tburstMs\tholdMs\tlastMs\tpasses\talphaWrites\tresidual\n";
    for(int owner:{471,473,476,479})for(int hz:{15,24,30,45,60,90,120,144}){
        Player p;
        RE::TESObjectARMO helm{0x30009FAD,nth(14)},gloves{0x30009F87,nth(3)},top{0x30009F8F,4},hosiery{0x30009F91,128},tail{0x30009F8B,nth(10)};
        RE::TESObjectARMO dress{0xFE1C9E56,4},bracelet{0xFE1C9BD8,nth(4)};
        Geo a,b,gauntlet,straps,arms,trim,cuirass,skin,stocking,lace,heels,feet,belt,old,bangle;
        Node head,cuffs,corset,bootsNode;
        a.name="TR9DMSuccuCle:2";b.name="TR9DMSuccuCle:1";
        a.texture=b.texture="textures/terasss9dmrxzt/tera_ds1.dds";
        arms.name="Arms";arms.mat.alpha=.6f;gauntlet.name="Gloves";straps.name="Straps";trim.name="Glow";trim.mat.cutout=true;
        cuirass.name="Corset";skin.name="3BBB";stocking.name="Stocking";lace.name="Lace";lace.mat.cutout=true;heels.name="Boots";feet.name="Feet";belt.name="Tail";
        old.name="8_dress";old.mat.cutout=true;bangle.name="bracelet";
        head.set({&a,&b});cuffs.set({&arms,&straps,&gauntlet,&trim});corset.set({&cuirass,&skin});bootsNode.set({&stocking,&lace,&heels,&feet});
        for(Geo* g:{&a,&b,&gauntlet,&arms,&trim,&straps,&cuirass,&stocking,&lace,&heels,&belt,&old})g->mat.copyOnWrite=true;
        a.mat.material=b.mat.material;gauntlet.mat.material=straps.mat.material;
        Wardrobe w;
        w.mask=0x3d;w.before={dress.id,bracelet.id};w.chosen={helm.id,gloves.id,top.id,hosiery.id,tail.id};
        w.ids={helm.id,0,top.id,gloves.id,tail.id,hosiery.id};
        w.policy={0x448c,true};w.gallery=true;
        p.set(2,&old,&dress);p.set(4,&bangle,&bracelet);
        adapter::Clock clock; Session score;score.restart({owner,159},w.mask);
        unsigned lit=0;int events=0;
        std::array<float,6> actual{};
        float attached=owner==471?3.1297f:4.2557f;
        float first=owner==471?attached:4.0100f;
        for(auto row:gear::inputs)if(row.owner==owner){
            first=(row.head+row.headLag)*.001f;attached=(row.body+row.suitLag)*.001f;
        }
        const auto id=score.key;
        for(int frame=0;frame<hz*7 && clock.local<finish;frame++){
            const auto dt=clock.advance(frame?1.f/hz:0.f,false);
            const float t=clock.local;
            if(t>=1.225f&&!w.stripIssued){
                w.stripIssued=true;w.handover(&bangle);bangle.hidden=true;ownership.blocked=&bangle;
                p.set(2,nullptr,nullptr);
            }
            if(t>=first)p.set(14,&head,&helm);
            if(t>=attached){
                p.set(2,&corset,&top);p.set(3,&cuffs,&gloves);p.set(7,&bootsNode,&hosiery);p.set(10,&belt,&tail);
                if(frame%3==0)head.set({&b,&a});else head.set({&a,&b});
            }
            if(t>=first){
                head.hidden=true;
                if(t>=attached)cuffs.hidden=true;
            }
            w.deferPlans=true;w.refresh(&p,t,id,t);
            // Simulate Gallery's root cull placed before/after the pulse, then
            // reconcile in the same render interval. Never reveal the bangle.
            for(auto& part:p.objects)if(part.item && part.partClone && part.partClone->GetAppCulled() &&
                psq::gallery::reveal(true,w.chosen.contains(part.item->id),ownership.Contains(part.partClone.get())))
                part.partClone->SetAppCulled(false);
            w.deferPlans=false;w.refresh(&p,t,id,t);
            score.advance(id,dt,false,[&](unsigned i,const auto& cue){
                if(hz==60)tones<<owner<<'\t'<<frame<<'\t'<<i<<'\t'<<cue.name<<'\n';
            },[&](unsigned k,bool shatter){
                if(shatter){CHECK(!actual[k]);actual[k]=clock.local;++events;}
            },&w.director);
            if(hz==60){
                const auto& d=w.director;
                capture<<owner<<'\t'<<frame<<'\t'<<t<<'\t'<<d.present<<'\t'<<d.assigned<<'\t'<<d.lit<<'\t'<<w.visible<<'\t'<<d.expired;
                for(const auto& times:{d.contact,d.launch,d.shatter})for(float v:times)capture<<'\t'<<v;
                for(int col=0;col<3;col++)for(auto* g:{&a,(Geo*)nullptr,&cuirass,&arms,&belt,&stocking}){
                    auto* sh=g?g->mat.effectData.get():nullptr;
                    float v=col==2?(!g||g->hidden?1.f:0.f):sh?(col==0?sh->baseFillAlpha:sh->baseRimAlpha):0.f;
                    capture<<'\t'<<v;
                }
                capture<<'\n';
            }
            lit|=w.visible;
            CHECK(!skin.mat.effectData&&!feet.mat.effectData&&!skin.hidden&&!feet.hidden);
            if(t>=1.225f)CHECK(bangle.hidden);
            if(t>=first){
                CHECK(!head.hidden);
                if(!actual[crown])CHECK((a.hidden&&b.hidden)||(a.mat.effectData&&b.mat.effectData));
            }
            if(t>=attached){
                CHECK(!cuffs.hidden&&!corset.hidden&&!bootsNode.hidden);
                for(auto* piece:{&straps,&gauntlet,&arms,&trim,&cuirass,&stocking,&lace,&heels})CHECK(!piece->hidden);
                if(!actual[wrist])CHECK((straps.mat.effectData&&gauntlet.mat.effectData&&arms.mat.effectData&&trim.mat.effectData));
                if(!actual[chest])CHECK(cuirass.mat.effectData);
                if(arms.mat.effectData){
                    CHECK(arms.mat.effectData->ignoreBaseGeomTexAlpha&&!trim.mat.effectData->ignoreBaseGeomTexAlpha);
                    CHECK(arms.mat.effectData->fillColor.r>3.f&&arms.mat.effectData->rimColor.r>4.f);
                }
            }
            CHECK(std::abs(arms.mat.alpha-.6f)<1e-6f&&a.mat.alpha==1&&b.mat.alpha==1);
        }
        CHECK(clock.local==finish&&score.t==finish&&w.seen==w.mask&&lit==w.mask&&events==5);
        CHECK(w.director.assigned==0x3d&&!w.director.expired);
        for(unsigned k:{chest,wrist,rc::belt,boots}){
            auto prev=k==chest?0:k-1;
            CHECK(w.firstLit[k]-w.firstLit[prev]>.060f);
        }
        CHECK(owner!=473?w.director.lag<.25f:w.director.lag>0.f);
        CHECK(w.originalLit&nth(chest));
        for(unsigned k:{crown,chest,wrist,rc::belt,boots}){
            auto hold=actual[k]-w.firstLit[k];
            CHECK(hold>=(owner!=473?.54f:.15f)&&w.litPasses[k]>=3&&w.lastLit[k]>=actual[k]-.080f);
            audit<<owner<<'\t'<<hz<<'\t'<<nth(k)<<'\t'<<std::hex<<w.ids[k]<<std::dec<<'\t'
                 <<1000*w.firstLit[k]<<'\t'<<1000*actual[k]<<'\t'<<1000*hold<<'\t'
                 <<1000*w.lastLit[k]<<'\t'<<w.litPasses[k]<<"\t0\t0\n";
        }
        w.report(id,w.director.lag);
        for(Geo* g:{&a,&b,&gauntlet,&arms,&trim,&straps,&cuirass,&stocking,&lace,&heels,&belt,&old,&skin,&feet}){
            CHECK(!g->hidden&&!g->mat.effectData&&!g->mat.writes);
        }
        w.release();CHECK(bangle.hidden);ownership.blocked=nullptr;
    }
}
void immutableGear(){
    using namespace outfits;
    Player p;Geo target,child;
    RE::TESObjectARMO item{0x30009F87,nth(3)};
    Wardrobe w;w.chosen.insert(item.id);w.ids[wrist]=item.id;w.mask=nth(wrist);w.stripIssued=true;
    p.set(3,&target,&item);target.name="Gloves";target.mat.refs=2;
    auto at=[&](float t){w.refresh(&p,t,{12,35});};
    at(1.75f);CHECK(!target.hidden&&!target.mat.effectData);
    target.mat.refs=1;at(1.84f);CHECK(!target.hidden&&target.mat.effectData&&!w.visible);
    at(2.97f);CHECK(!target.hidden&&target.mat.effectData&&!w.visible);at(3.23f);CHECK(!target.hidden&&target.mat.effectData);
    auto foreign=RE::make_smart<RE::BSEffectShaderData>();
    target.mat.effectData=foreign;
    at(3.29f);CHECK(!w.visible&&target.mat.effectData==foreign);
    target.mat.effectData.reset();
    at(3.37f);CHECK(w.visible&&target.mat.effectData&&target.mat.effectData!=foreign);
    target.mat.alpha=.6f;target.mat.material=child.mat.material;
    at(3.49f);CHECK(w.visible&&target.mat.alpha==.6f&&target.mat.writes==0);
    target.mat.effectData=foreign;w.release();CHECK(target.mat.effectData==foreign&&!target.hidden);
    target.mat.effectData.reset();target.mat.alpha=.27f;
    for(bool outgoing:{false,true})for(unsigned k=0;k<6;++k)for(bool glass:{false,true}){
        auto l=fixture::newLeaf(outgoing,k);auto& p1=*l.prop;
        p1.alpha=.603f;p1.copyOnWrite=true;p1.cutout=glass;
        auto* initial=p1.material;l.apply(outgoing?.35f:4.25f,4.25f);
        CHECK(l.shell&&l.shell->ignoreBaseGeomTexAlpha==!glass);
        CHECK(l.shell->fillColor.g>3.f&&l.shell->rimColor.g<.1f);
        l.apply(outgoing?.94f:4.27f,4.25f);
        p1.alpha=.451f;l.retire();
        CHECK(p1.material==initial&&p1.alpha==.451f&&!p1.writes&&!p1.effectData);
    }
}
void releaseTests(){
    std::ofstream audit("validation/directed-audio.tsv");
    for(float readyAt:{1.25f,3.10f,4.256f})for(unsigned fps:{1000,15,24,30,45,60,90,120,144,240})for(unsigned mask=0;mask<=all;mask++){
        Session s;s.restart(entry,mask);
        Director d;adapter::Clock clock;
        unsigned events=0,hits=0,cuesSeen=0;
        std::array<float,18> at;at.fill(-1.f);
        for(unsigned frame=0;frame<fps*7&&clock.local<finish;frame++){
            const auto delta=clock.advance(frame?1.f/fps:0.f,false);
            const float t=clock.local;
            unsigned hot=0;
            d.update(t,t>=readyAt?mask:0,d.lit);
            for(unsigned k=0;k<6;++k)if(d.has(k)&&t>=d.contact[k])hot|=nth(k);
            d.lit|=hot;
            s.advance(entry,delta,false,[&](unsigned i,const auto& cue){
                CHECK(!(cuesSeen&nth(i)));cuesSeen|=nth(i);at[i]=t;
                CHECK(!cue.required||bool(mask&cue.required));
            },[&](unsigned k,bool releaseEvent){
                auto& table=releaseEvent?events:hits;CHECK(!(table&nth(k)));
                CHECK(t>=d.contact[k]&&t>=readyAt&&(!releaseEvent||t>=d.shatter[k]));table|=nth(k);
            },&d);
        }
        CHECK(s.t==finish&&clock.local==finish&&events==mask&&hits==mask);
        CHECK(d.assigned==mask&&!d.expired&&s.done==0x3ffff&&s.delivered==cuesSeen);
        float last=0;
        for(auto k:Director::order)if(mask&nth(k)){
            CHECK(d.shatter[k]>last+.099f&&d.shatter[k]>=d.contact[k]+.23f);
            last=d.shatter[k];
        }
        for(unsigned i=0;i<std::size(cues);++i)CHECK(bool(cuesSeen&nth(i))==(!cues[i].required||bool(cues[i].required&mask)));
        audit<<readyAt<<'\t'<<fps<<'\t'<<mask;
        for(float time:at)audit<<'\t'<<time;
        audit<<'\n';
    }
}
void galleryTests(){
    using namespace playback;
    resetFixture();Job job;CHECK(begin(job));
    live->suit.chosen={0x30009f87,0x30009fad,0x30009f8f};live->suit.protectedIds={0x30009f8f};
    CHECK(!requestedByRose(0x30009fad));beforeStrip(job);
    CHECK(requestedByRose(0x30009fad)&&requestedByRose(0x30009f87));
    CHECK(!requestedByRose(0x30009f8f)&&!requestedByRose(0xfe1c9bd8));
    auto frames=live->frames;auto now=live->session.t;int sounds=w.audio;
    for(int i=0;i<80;++i)afterGallery();
    CHECK(live->frames==frames&&live->session.t==now&&w.audio==sounds);
    auto* player=Player::GetSingleton();player->cell.id++;w.leaves=0;
    afterGallery();CHECK(w.leaves==0);player->cell.id--;
    w.epoch++;afterGallery();CHECK(!w.leaves);w.epoch--;
    w.uninstall=true;afterGallery();CHECK(!w.leaves);w.uninstall=false;
    w.third=false;afterGallery();CHECK(!w.leaves);w.third=true;
    cancel(w.owner,w.epoch,"gallery test");
    afterGallery();CHECK(!live&&!w.leaves&&!requestedByRose(0x30009fad));
    for(bool allowed:{true,false})for(bool blocked:{false,true}){
        CHECK(psq::gallery::reveal(true,allowed,blocked)==(allowed&&!blocked));
    }
    resetFixture();
}
