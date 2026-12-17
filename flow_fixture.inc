namespace playback {
void stagedFlow(){
    for(int fps:{15,24,60,144}){
        resetFixture();Job j;CHECK(begin(j));
        std::vector<unsigned> sent;
        appearance22::issue=[&](int,int,int,unsigned item,unsigned,bool){sent.push_back(item);return 1;};
        step(1.54);beforeStrip(j);
        CHECK(stagePart(j,4,4,false)&&stagePart(j,8,8,false)&&stagePart(j,128,128,false));
        armParts(j);
        auto noLeg=joinDressing(j,1u<<19);noLeg.frame.resume();
        CHECK(noLeg.frame.done()&&noLeg.await_resume()==1&&!j.waiting);
        auto cover=joinDressing(j,4u|(1u<<19));cover.frame.resume();CHECK(j.waiting);
        for(int i=0;i<fps*4&&j.waiting;++i)step(1./fps);
        CHECK(!j.waiting&&w.replies==1&&sent==std::vector<unsigned>{4});
        cover.frame.resume();CHECK(cover.frame.done()&&cover.await_resume()==1);
        auto remaining=joinDressing(j);remaining.frame.resume();CHECK(j.waiting);
        for(int i=0;i<fps*4&&j.waiting;++i)step(1./fps);
        CHECK(!j.waiting&&w.replies==2&&(sent==std::vector<unsigned>{4,8,128}));
        remaining.frame.resume();CHECK(remaining.frame.done()&&remaining.await_resume()==1);
        while(live)step(1./fps);
        appearance22::issue={};
    }
    unsigned sequences=0;
    for(int fps:{15,30,60,144})for(int callback:{0,50,480,1250,3100,10310})for(bool lag:{false,true}){
        resetFixture();Job j;CHECK(begin(j));
        std::vector<unsigned> writes;
        appearance22::issue=[&](int job,int owner,int epoch,unsigned item,unsigned slots,bool early){
            CHECK(j.current()&&job==j.id&&owner==j.owner&&epoch==j.epoch);
            CHECK(item==slots&&early==(slots==rc::nth(14)));writes.push_back(item);
            return 1;
        };
        const double period=1./fps;
        CHECK(!stagePart(j,1,1,true));
        step(1.55);beforeStrip(j);CHECK(stagePart(j,rc::nth(14),rc::nth(14),true));armParts(j);
        while(live->timing.local<2.49f)step(period);
        CHECK(writes.size()==1&&writes.front()==rc::nth(14));
        for(unsigned slot:{7,10,3,2})CHECK(stagePart(j,rc::nth(slot),rc::nth(slot),false));
        CHECK(!stagePart(j,rc::nth(14),rc::nth(14),false));armParts(j);
        const float handoff=live->timing.local+float(callback)/1000.f;
        if(lag)step(.91);
        while(live&&live->timing.local<handoff)step(period);
        auto joined=joinDressing(j);joined.frame.resume();
        const bool held=j.waiting;
        if(!callback&&!lag)CHECK(held);
        if(callback>=3100)CHECK(!held);
        if(held){
            const auto previous=writes;
            w.paused=true;step(1.5);step(9.0);w.paused=false;step(.35);
            CHECK(writes==previous&&j.waiting&&w.replies==0);
            for(int i=0;i<fps*6&&j.waiting;++i){
                auto n=writes.size();step(period);CHECK(writes.size()<=n+1);
            }
            CHECK(!j.waiting&&w.replies==1);
            joined.frame.resume();
        }
        CHECK(joined.frame.done()&&joined.await_resume()==1);
        CHECK((writes==std::vector<unsigned>{rc::nth(14),4,8,rc::nth(10),128}));
        observeGear(j);
        while(live)step(period);
        CHECK(writes.size()==5&&w.replies==int(held)&&w.starts==1&&!w.attached&&!w.marks&&!w.leaves);
        appearance22::issue={};++sequences;
    }
    std::cout<<"stage joins: "<<sequences<<" timing profiles, including late TRX, pause and 910ms hitch\n";
}
void interruptStage(){
    for(int test=0;test<16;test++){
        resetFixture();Job j;CHECK(begin(j));step(2.52);beforeStrip(j);
        CHECK(stagePart(j,11,4,false)&&stagePart(j,12,128,false));armParts(j);
        unsigned issued=0;
        appearance22::issue=[&](int,int,int,unsigned,unsigned,bool){
            ++issued;
            if(test==11)close(id(j),true,"synchronous cancellation");
            return test==12?-1:1;
        };
        auto join=joinDressing(j);join.frame.resume();CHECK(j.waiting);
        const auto n=w.scheduled;
        switch(test){
        case 0:w.combat=true;break;case 1:++w.owner;break;case 2:++w.epoch;break;
        case 3:w.third=false;break;case 4:++j.actor->cell.id;break;case 5:++j.actor->race.id;break;
        case 6:w.air=true;break;case 7:w.scene=true;break;case 8:w.uninstall=true;break;
        case 9:w.recovery=true;break;case 10:cancel(j.owner,j.epoch,"cancel");break;
        case 13:w.killing=true;break;case 14:step(7.5);break;
        case 15:reset();break;
        }
        for(int f=0;f<80&&live;++f)step(.016);
        CHECK(!live&&!w.marks&&!w.leaves&&!w.attached);
        CHECK(issued==unsigned(test==11||test==12));
        if(test==15)CHECK(w.replies==0); // no callback into the old save
        else{
            CHECK(!j.waiting&&w.replies==1);
            join.frame.resume();CHECK(join.frame.done()&&join.await_resume()==(j.current()?1:-1));
        }
        appearance22::issue={};
        resetFixture();Job next;CHECK(begin(next));
        auto after=w.schedules;tick(n);CHECK(live&&w.schedules==after&&!live->suit.dressing.pending());
        resetFixture();
    }
}
}
