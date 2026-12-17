static int exercise(int argc,wchar_t** argv){
    const bool video=wstring(argv[1])==L"--film";
    auto run=make_unique<Player>();auto& player=*run;auto& lab=player.lab;auto& m=player.m;
    fs::path folder=argc>2?argv[2]:L"tests";fs::create_directories(folder);
    int w=argc>3?_wtoi(argv[3]):1440,h=argc>4?_wtoi(argv[4]):900;
    lab.open(nullptr,w,h);auto& g=*lab.gpu;
    auto start=Clock::now();size_t peak=0;int count=0;
    m.audio.load();
    ofstream log(folder/L"smoke.txt");
    log<<"audioTracks="<<m.audio.sound.size()<<" fkError="<<lab.bank.worstFK<<" msaa="<<g.ms<<" warp="<<g.warp<<endl;
    if(video){
        require(argc>=8,"--film folder width height camera layout instantaneous [fpsFactor]");
        m.view=_wtoi(argv[5]);m.layout=_wtoi(argv[6]);g.dial.step=_wtoi(argv[7])!=0;
        g.regalia.actual=false;
        double ratio=argc>8?_wtof(argv[8]):1;
        m.tools=false;
        g.dial.yarin7=argc>9&&_wtoi(argv[9])!=0;
        if(argc>10)g.dial.target=clamp(_wtoi(argv[10]),90,116);
        if(argc>11)g.dial.weight=clamp(_wtoi(argv[11]),0,100);
        if(argc>12)g.dial.pose=clamp(float(_wtof(argv[12])),0.f,6.2f);
        int frames=int(round(960*ratio));
        ofstream times(folder/L"frames.csv");times<<"i,t,alt,az,zoom,k,x,y,z,lhand,rhand,body,height,jumpbody,jumpheight,clock\n";
        for(int j=0;j<frames;j++){
            // Keep integer-second cue boundaries exact even at contact-sheet
            // rates, e.g. 18/3 vs the rounded-down value of 18/60/0.05.
            double wall=double(j)/(60.*ratio);
            g.ink.seconds=float(wall);
            m.cursor=wall<6.8?wall:wall<12?6.8+(wall-6.8)*1.2/5.2:wall-4;player.draw();player.hud.plate(g,m);
            const auto pane=g.dial.pane(m.layout,1);
            auto p=pane.at(m.time(),false),y=pane.at(m.time(),true);
            const auto& body=lab.stage.lane[0].abs;
            times<<j<<","<<setprecision(8)<<m.time()<<","<<lab.cam.alt<<","<<lab.cam.az<<","<<lab.cam.zoom<<","<<g.fire.lines.size()<<","<<body[4].p.x<<","<<body[4].p.y<<","<<body[4].p.z<<","<<body[38].p.z<<","<<body[39].p.z<<","<<p.shape<<","<<p.height<<","<<y.shape<<","<<y.height<<","<<g.time<<endl;
            wchar_t name[32];swprintf_s(name,L"%04d.jpg",j);g.save(folder/name);
            peak=max(peak,g.fire.lines.size());count++;
        }
    }else{
        bool sound=m.audio.open(true);
        log<<"silentDevice="<<sound<<endl;
        require(m.audio.sound.size()==12,"Tracks");
        if(sound){
            for(int k=0;k<=8;k++){m.audio.bus=k;require(m.audio.play(.10*k,.5f,true,true),"Stem seek");}
            m.audio.bus=0;require(m.audio.play(5.6,1,true,false),"No wings");
            m.audio.game=true;
            for(bool wings:{true,false})require(m.audio.play(3.,1.f,true,wings),"Game audio");
            m.audio.game=false;m.audio.halt();
        }
        m.cursor=2.48;player.draw();g.save(folder/"desk.png");
        auto& hud=player.hud;require(hud.keys.size()>16,"UI targets");
        for(auto& a:hud.keys){
            auto r=a.r;
            require(hud.hit(hud.scale*(r.left+r.right)/2,hud.scale*(r.top+r.bottom)/2)==a.key,"UI hit");
            for(auto& b:hud.keys)if(&a!=&b){
                require(r.right<=b.r.left||r.left>=b.r.right||r.bottom<=b.r.top||r.top>=b.r.bottom,"Button overlap");
            }
        }
        log<<"buttons="<<hud.keys.size()<<endl;
        require(m.layout==4&&m.view==2&&g.dial.weight==100&&!g.dial.yarin7&&g.dial.trace,"Initial proof");
        player.key('G');require(!g.dial.trace,"Comparison off");player.key('G');
        player.key('Z');require(g.dial.pose>5.8f,"Second pose");player.key('Z');
        for(int a:{0,1,2}){
            g.dial.profile=a;
            for(bool rev:{false,true})for(int i=0;i<=100;++i){
                m.cursor=rev?8:4;
                player.seekShape(.01f*i);
                auto p=g.dial.pane(4,1).at(m.time(),false);
                require(!m.running&&abs(p.shape-.01f*i)<.00001f&&p.height==1.f,"Exact slider");
                require(g.dial.pane(4,0).at(m.time(),false).shape==0.f&&g.dial.pane(4,2).at(m.time(),false).shape==1.f,"Anchors");
            }
        }
        player.key('0');player.key('F');require(!m.running&&abs(m.cursor-3)<.001,"Halfway");
        player.key('V');require(m.layout==6&&!m.running,"Three-angle lock");
        for(int i=0;i<3;i++){
            const auto p=g.dial.pane(m.layout,i).at(m.time(),false);
            require(abs(p.shape-.5f)<.00001f&&p.height==1.f,"All angles at one blend");
        }
        player.draw();g.save(folder/"three-static.png");
        player.key('V');require(m.layout==4&&abs(m.cursor-3)<.001,"Preserve slider");
        player.key('Q');require(m.layout==5,"Single");player.draw();g.save(folder/"solo.png");
        player.key(VK_DOWN);require(g.dial.weight==95,"Weight down");player.key('D');
        player.key('E');player.key('Q');player.draw();g.save(folder/"alternate.png");player.key('E');
        player.key(VK_TAB);require(m.running&&m.layout==0&&m.view==6&&g.dial.weight==100,"Into performance");
        m.cursor=2.48;player.draw();
        log<<"slider=606 anchored samples PASS"<<endl;
        player.command(Toggle);require(!m.running,"Pause");
        player.command(Next);auto cursor=m.cursor;player.command(Prev);
        require(abs(cursor-m.cursor-1./60)<.00001,"Single step");
        player.command(Next,true);require(abs(m.time()-1.96)<.001,"Next event");
        player.command(Prev,true);require(abs(m.time()-1.75)<.001,"Previous event");
        const double saved=m.cursor;
        player.key('O');require(!m.marked,"No out before in");
        player.seek(4.5);player.command(SetRange);player.seek(4.53);player.command(SetRange);
        require(m.marked==1&&m.hi==12,"Reject micro loops");
        player.seek(5.88);player.key('O');player.advance(1.40);
        require(m.marked==2&&m.repeat&&m.running&&abs(m.cursor-4.52)<.00001,"In/out loop");
        player.command(Restart);require(abs(m.cursor-4.5)<.00001,"Replay range");
        player.advance(.38);player.draw();g.save(folder/"loop.png");
        player.command(Toggle);player.key('P');player.seek(saved);
        require(!m.marked&&m.hi==12&&m.lo==0,"Restore full range");
        log<<"review range=PASS"<<endl;
        player.key('D');require(g.dial.target==100,"Equal scale");player.key(VK_DOWN);player.key(VK_DOWN);
        require(g.dial.target==98,"Height down");
        player.key(VK_UP);require(g.dial.target==99,"Height up");
        player.key(VK_OEM_4);require(g.dial.body==95,"Reduce the mesh range");
        player.key(VK_OEM_6);require(g.dial.body==100,"Full mesh range");
        player.key('T');require(g.dial.profile==2,"Long morph");player.key('T');require(g.dial.profile==0,"Short morph");
        player.key('0');require(g.dial.profile==1&&g.dial.target==108&&m.layout==0,"Reset");
        player.key('E');require(g.dial.yarin7,"Yarin 7");player.key('E');require(!g.dial.yarin7,"Yarin 8");
        player.key('F');player.advance(3.535);require(m.marked==2&&abs(m.cursor-1.205)<.0001,"Morph focus");
        player.key('F');require(!m.marked&&m.hi==12,"Exit focus");
        player.key('J');require(m.running&&abs(m.cursor-7.8)<.0001,"Return time");
        player.key('A');player.key('A');player.key('B');require(g.dial.step,"Instant");
        player.key('C');require(!g.dial.step&&m.layout==2,"A/B");
        player.key('3');require(m.layout==2&&m.view==2,"Keep camera locked for A/B");
        m.cursor=saved;player.draw();g.save(folder/"compare.png");
        player.key('X');require(m.layout==3&&m.view==2&&!g.dial.step,"Fixed camera breakdown");
        player.draw();g.save(folder/"isolation.png");
        player.key('X');require(m.layout==0&&m.view==2&&g.dial.body==100&&g.dial.target==108,"Unchanged settings");
        player.key('V');player.draw();g.save(folder/"three.png");
        player.command(Info);player.draw();g.save(folder/"help.png");player.command(Info);
        player.command(Flash);player.command(Wings);player.command(BodyType);
        require(g.dial.step&&!(g.parts&2)&&g.amount<.6,"Alternate flags");
        m.cursor=5.9;player.draw();g.save(folder/"no-wing.png");
        player.key('0');
        player.command(Restart);player.advance(12.019);require(m.cursor<.03&&m.running,"Loop");
        player.command(Loop);player.advance(12.002);require(m.cursor==12&&!m.running,"One shot");
        player.command(Slow);require(m.speed==.5f,"Speed");
        for(int width:{1024,1920,2352}){
            g.resize(width,width==2352?960:width*9/16);player.draw();
            require(player.hud.tx1>player.hud.tx0,"Track width");
        }
        g.resize(896,560);m.tools=false;g.parts=63;g.amount=1;m.view=6;
        float minDistance=10000,maxDistance=0,minLift=1e4f;
        for(int i=0;i<=720;i++){
            m.cursor=i/60.;player.draw();
            peak=max(peak,g.fire.lines.size());count++;
            auto& body=lab.stage.lane[0];
            auto t=m.time();auto d=len(body.abs[38].p-body.abs[39].p);
            if(t>1.2&&t<4.1){
                minDistance=min(minDistance,d);maxDistance=max(maxDistance,d);
                minLift=min(minLift,min(body.foot(lab.bank,0).z,body.foot(lab.bank,1).z));
                require(d<10&&d>5,"Prayer");
            }
            if(t>1.6f&&t<4.2f)require(Fire::level(g.time-.01f)>=Fire::level(g.time),"Circle direction");
            for(const auto& v:g.fire.lines)require(isfinite(v.p.x+v.p.y+v.p.z+v.c.x+v.c.y+v.c.z+v.c.w),"Particle values");
        }
        require(peak<GPU::maxVertices,"Buffer capacity");
        log<<"heldWrists="<<minDistance<<".."<<maxDistance<<" minFootZ="<<minLift<<" passEnd="<<Fire::level(3.9f)<<endl;
        int sweeps=0;
        float md=0,ms=0;
        for(int f:{15,24,30,60,90,120,144,240})for(int gain:{0,25,60,100})for(int size:{90,100,108,116})for(int preset:{0,1,2}){
            g.dial={size,gain,false,preset};
            auto prior=g.dial.at(-.6f,false);
            float before=-.6f;
            for(int i=0;i<=12*f;i++){
                float t=i/float(f)-.60f;
                auto p=g.dial.at(t,false);
                const auto shape=g.dial.pane(3,0),height=g.dial.pane(3,1),both=g.dial.pane(3,2);
                const auto a=shape.at(t,shape.step),b=height.at(t,height.step),c=both.at(t,both.step);
                require(a.height==1.f&&a.shape==p.shape&&b.shape==0.f&&b.height==p.height&&
                    c.shape==p.shape&&c.height==p.height&&c.raw==p.raw,"Independent split channels");
                float fx=bloom::fxTime(t);
                require(isfinite(fx)&&isfinite(p.shape+p.height),"Finite");
                bool back=t>=bloom::startBack;
                float sign=back?-1.f:1.f;
                require((p.shape-prior.shape)*sign>=-1.e-5f,"Monotonic body");
                require((p.height-prior.height)*sign*(size-100)>=-1.e-5f,"Monotonic height");
                require((fx-before)*sign>=-.004f,"Monotonic effect");
                if(t>5.5f&&t<7.40f)require(abs(p.height-size*.01f)<1.e-5f&&abs(p.shape-gain*.01f)<1.e-5f,"Hold");
                if(t<=0||t>=bloom::landBack)require(p.height==1&&p.shape==0,"Rest");
                if(f==60&&gain==100&&size==108&&preset==1){
                    md=max(md,abs(prior.shape-p.shape));ms=max(ms,abs(prior.height-p.height));
                }
                before=fx;prior=p;
            }
            sweeps++;
        }
        require(md<.03f&&ms<.002f,"Default 60fps increments");
        log<<"monotoneSweeps="<<sweeps<<" maxBodyStep="<<md<<" maxHeightStep="<<ms<<endl;
    }
    log<<count<<" frames, "<<w<<"x"<<h<<" maxVertices="<<peak
    <<" wall="<<chrono::duration<double>(Clock::now()-start).count()<<endl;
    return 0;
}
