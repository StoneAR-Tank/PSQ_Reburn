// Handset captures IMG_2131/2 and PSQ Appearance.log, 2026-12-14, owners 471 / 473.
// Real code for the wardrobe, classifier, clock and shader lease. Mock render tree.
void recorded52(){
    using namespace outfits;
    std::ofstream audit("validation/entry52.tsv");
    audit<<"mode\tfps\tlit\temission\tmainCues\tcatchUp\tmountOnly\n";
    // Measured stalls around dress removal and Cuirass (first two manual
    // entries). Exercise the normal, dynamic wing and all-foreign paths.
    for(auto jump:{.34239f,.28685f})for(int hz:{15,24,30,60,90,144}){
        Director d;d.wave.mask=all;d.wave.fitted=true;
        Session s;s.restart({525,170},all);
        unsigned played=0;
        bool first=false,second=false;
        for(int f=0;s.t<finish&&f<1600;f++){
            float dt=f?1.f/hz:0.f;
            if(s.t>=1.1f&&!first){dt=jump;first=true;}
            if(s.t>=2.615f&&!second){dt=.27604f;second=true;}
            const float t=s.t+dt;
            unsigned now=0;
            for(unsigned k=0;k<6;++k)if(k!=wing&&t>=strike[k]-.04f)now|=nth(k);
            d.observeMounts(t,now,0);
            d.spell=t>=1.64f?nth(wing):0u;
            d.update(t,now,now);d.lit|=d.assigned&now;
            s.advance(s.key,dt,false,[&](unsigned i,const auto&){
                CHECK(!(played&nth(i)));played|=nth(i);
            },[](unsigned,bool){},&d);
        }
        CHECK(played==0x3ffffu&&s.delivered==played&&s.muted==0&&s.expiredSound==0);
        CHECK((s.caughtUp&nth(2))&&(played&nth(10)));
        audit<<"full\t"<<hz<<"\t"<<d.lit<<"\t0\t"<<std::popcount(played)<<'\t'<<s.caughtUp<<'\t'<<s.mountSound<<'\n';
    }
    constexpr unsigned mask=0x2e;
    constexpr unsigned slot[]{14,17,2,3,10,7};
    constexpr float mount[]{0.f,2.377f,2.726f,2.996f,0.f,3.82f};
    const auto oldCover=dynamicCover;
    dynamicCover=true;
    for(int mode:{0,1,2,3,4})for(int hz:{15,24,30,60,90,144}){
        Player p;Wardrobe w;Geo cloth[6],skin;
        Node torso;skin.body=true;torso.set({&cloth[chest],&skin});
        RE::TESObjectARMO item[6]{};
        Property::Tint colors[6]{};
        const auto foreign=RE::make_smart<RE::BSEffectShaderData>();
        Property::Tint bodyTint{.1f,.1f,.1f};skin.mat.emissiveColor=&bodyTint;
        skin.mat.effectData=foreign;
        w.stripIssued=true;w.safe=true;w.mask=mask;
        auto& d=w.director;d.wave.mask=mask;d.wave.fitted=true;
        d.wave.cross={1.955f,2.4639f,2.6561f,3.0561f,3.510f,3.8961f};
        Session score;score.restart({9,0},mask);
        for(unsigned k=0;k<6;++k)if(mask&nth(k)){
            unsigned id=0x2f000000+k+1;
            item[k]={id,nth(slot[k])};w.ids[k]=id;w.chosen.insert(id);
            cloth[k].name="ArmorFx";
            auto& p=cloth[k].mat;
            colors[k]={.125f,.25f,.375f};p.emissiveMult=.5f;
            if(mode!=1)p.emissiveColor=&colors[k];
            if(mode==2)p.accepts=false;
            else p.effectData=foreign;
            if(mode==3)p.refs=2;
            d.guide(k,d.wave.cross[k]);d.sent|=nth(k);
            auto& row=w.dressing.rows[w.dressing.count++];
            row.form=id;row.group=k;row.slots=item[k].slots;row.issued=mount[k]-.02f;
        }
        w.dressing.cursor=w.dressing.count;
        unsigned played=0,flashed=0;bool gap=false;
        for(int f=0;score.t<finish&&f<1600;f++){
            float dt=f?1.f/hz:0.f;
            if(!gap&&score.t>=2.61f){dt=.11249f;gap=true;}
            const float t=(std::min)(score.t+dt,finish);
            for(unsigned k=0;k<6;++k)if((mask&nth(k))&&t>=mount[k])
                p.set(slot[k],k==chest?static_cast<AV*>(&torso):&cloth[k],&item[k]);
            w.refresh(&p,t,score.key);
            score.advance(score.key,dt,false,[&](unsigned i,const auto& cue){
                CHECK(!(played&nth(i)));played|=nth(i);
                if(cue.required)CHECK((cue.required&d.mounted)!=0);
            },[](unsigned,bool){},&d);
            for(unsigned k=0;k<6;++k)if(mask&nth(k)){
                const auto& prop=cloth[k].mat;
                CHECK(!cloth[k].hidden&&prop.writes==0&&prop.passChanges==0);
                CHECK(prop.effectData.get()==(mode==2?nullptr:foreign.get()));
                if(prop.emissiveMult>.5f)flashed|=nth(k);
            }
            CHECK(skin.mat.emissiveMult==0.f&&bodyTint.red==.1f&&skin.mat.effectData==foreign);
            if(mode==4&&t>4.13f){cloth[chest].mat.emissiveMult=.74f;break;}
        }
        if(mode==1||mode==3)CHECK(!flashed&&!d.lit&&score.mountSound);
        else CHECK(flashed==mask&&w.emissionLit==mask&&d.lit==mask);
        if(mode!=4)CHECK(std::popcount(played)==14&&score.expiredSound==0);
        audit<<mode<<'\t'<<hz<<'\t'<<d.lit<<'\t'<<flashed<<'\t'<<std::popcount(played)<<'\t'<<score.caughtUp<<'\t'<<score.mountSound<<'\n';
        w.release();w.release();
        for(unsigned k=0;k<6;++k)if(mask&nth(k)){
            CHECK(colors[k].red==.125f&&colors[k].green==.25f&&colors[k].blue==.375f);
            CHECK(cloth[k].mat.emissiveMult==((mode==4&&k==chest)?.74f:.5f));
        }
    }
    dynamicCover=oldCover;
    Director missing;Session absent;absent.restart({10,1},all);
    for(int i=0;i<400;++i)absent.advance(absent.key,.016f,false,[](unsigned,const auto& c){
        CHECK(!c.required);
    },[](unsigned,bool){},&missing);
    CHECK(std::popcount(absent.delivered)==5);
    // Return uses only materials that were present before the transfer.
    // Verify the same return when a foreign shader prevents all highlights,
    // including a long frame during the hand-back.
    for(unsigned parts:{0x3du,mask,0u})for(int hz:{15,24,30,60,90,144}){
        Director back;back.reverse=true;
        Session s;s.restart({10,2},all);
        back.observeMounts(0,0,parts);
        unsigned played=0,heardGroups=0;
        bool hitch=false;
        for(int frame=0;s.t<returnEnd&&frame<600;++frame){
            float dt=1.f/hz;
            if(s.t>=.56f&&!hitch){dt=.34239f;hitch=true;}
            back.observeMounts(s.t,0,0);
            auto receive=[&](unsigned i,const Cue& c){
                CHECK(!(played&nth(i)));played|=nth(i);
                if(c.required){CHECK(c.required&parts);heardGroups|=c.required;}
            };
            s.withdraw(s.key,s.t+dt,back,receive);
            s.withdraw(s.key,s.t,back,receive);
        }
        CHECK(heardGroups==parts&&std::popcount(played)==3+std::popcount(parts)&&!s.expiredSound);
    }
}
void reservations52(){
    using namespace outfits;
    CHECK(castPriority(0,false,false)&&castPriority(683000,true,false));
    CHECK(!castPriority(380000,false,false)&&!castPriority(1600000,true,false)&&
          !castPriority(-1,true,false)&&!castPriority(3520,true,true));
    CHECK(sameStripInputs(1,1,0,0,52,52,false,false));
    CHECK(!sameStripInputs(0,0,0,0,52,52,false,false)&&!sameStripInputs(2,3,0,0,52,52,false,false));
    CHECK(!sameStripInputs(1,1,-1,-1,0,0,true,true)&&!sameStripInputs(1,1,2,3,0,0,true,true));
    CHECK(!sameStripInputs(1,1,1,1,52,99,false,false)&&!sameStripInputs(1,1,1,1,52,52,true,false));
    ShedWindow window;CHECK(!window.open(.94f));window.job=23;
    CHECK(!window.open(.85f)&&window.open(.90f)&&!window.open(1.12f));
    for(unsigned i:{0,1,2,11,12,22})CHECK(!window.allowed(nth(7)|nth(i)));
    CHECK(!window.allowed(0)&&window.allowed(nth(7)));
    Wardrobe w;w.safe=true;w.before.insert(211);
    Geo g,h;
    for(auto* obj:{&g,&h})w.leases.push_back({Ref<Geo>(obj),Ref<Property>(&obj->mat),{},boots,true,false,false,0.f,211,true});
    w.leases[0].holding=true;CHECK(w.readyToShed(window)==0);
    w.leases[1].holding=true;w.protectedIds.insert(211);CHECK(w.readyToShed(window)==0);
    w.protectedIds.clear();CHECK(w.readyToShed(window)==211);
    window.mark(211,.94f);CHECK(w.readyToShed(window)==0&&!window.open(.96f));
    window.mark(211,1.0f);CHECK(window.count==1);
    window.mark(212,1.0f);window.mark(213,1.06f);
    CHECK(window.count==3&&!window.open(1.07f));w.release();
}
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
