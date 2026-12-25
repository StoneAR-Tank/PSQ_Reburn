static void choiceContracts(){
    using namespace psq::inkChoice;
    for(int sex:{-1,0,1})for(int family:{-1,0,1}){
        const bool ok=eligible(sex,family);
        assert(ok==(sex==1&&family==0));
        for(bool saved:{false,true}){
            assert(resolve(0,ok,saved)==(ok&&!saved?20:0));
            for(int i=1;i<=20;++i)assert(resolve(i,ok,saved)==i);
        }
        for(int pos=-1;pos<=21;++pos){
            auto id=fromMenu(pos,ok);
            if(pos<0||pos>18+int(ok)){assert(id==-1);continue;}
            assert(id!=19 && menuIndex(id,ok)==pos);
            assert(id==(ok&&!pos?20:pos-int(ok)));
        }
        assert(fromMenu(0,ok)==(ok?20:0));
        assert(menuIndex(19,ok)==-1);
    }
    for(unsigned v=0;v<3;++v)for(unsigned n=0;n<3;++n)for(unsigned got=0;got<3;++got)for(unsigned flag=0;flag<3;++flag)
        assert(loadLegacy(v,n,got,flag)==(v==1&&n==1&&got==1&&flag==1));
    std::cout<<"V5 defaults, 18 fixed IDs, classic selection, incompatible bodies and save record passed\n";
}
static void faceContracts(){
    // A real configured layer, a shared property and the real head fail closed.
    for(unsigned bits=0;bits<64;++bits){
        LayerProof layer{bool(bits&1),bool(bits&2),bool(bits&4),bool(bits&8),bool(bits&16),bool(bits&32),1.f};
        assert(layer.suppress()==((bits&15)==15&&(bits&48)!=0));
        for(float hidden:{-1.f,0.f,1.01f,std::numeric_limits<float>::quiet_NaN()}){
            layer.alpha=hidden;assert(!layer.suppress());
        }
    }
    FaceWindow watch{45,12};
    assert(watch.accepts(45,12)&&!watch.accepts(46,12)&&!watch.accepts(45,14)&&!watch.accepts(45,13));
    assert(watch.next(0)==250&&watch.next(249)==1&&watch.next(250)==700);
    assert(watch.next(1700)==550&&watch.next(24000)==0&&!watch.accepts(45,12));
    assert(watch.next(27000)==0&&!FaceWindow{}.accepts(0,0));
    static_assert(sameFaceEdit(0,0)&&sameFaceEdit(84,84));
    static_assert(!sameFaceEdit(85,85)&&!sameFaceEdit(84,85)&&!sameFaceEdit(84,86));
    FaceKey key{7,13746,0x14000C61,4000,1,100};
    std::vector<Vec> baseline(key.count),work(key.count);
    for(unsigned i=0;i<key.count;++i)baseline[i]={-7.f+(i%80)*.16f,3*std::sin(i*.3f),134.f+(i/80)*.15f};
    work=baseline;
    auto diff=[&](FaceKey next){return compareFace<Vec>(key,next,baseline,work);};
    assert(diff(key)==FaceDiff::Same);
    work[200].x+=.00001f;
    assert(diff(key)==FaceDiff::Same);
    work[401].z+=.3f;
    assert(diff(key)==FaceDiff::Changed);
    for(unsigned i=0;i<6;++i){
        auto other=key;
        switch(i){
            case 0:other.base++;break;
            case 1:other.race++;break;
            case 2:other.part++;break;
            case 3:other.count++;break;
            case 4:other.sex=0;break;
            case 5:other.weight=0;break;
        }
        assert(diff(other)==FaceDiff::Unknown);
    }
    work[811].y=std::numeric_limits<float>::quiet_NaN();
    assert(diff(key)==FaceDiff::Unknown);
    work.resize(799);assert(diff(key)==FaceDiff::Unknown);
    work=baseline;baseline.pop_back();assert(diff(key)==FaceDiff::Unknown);
    std::cout<<"Head part, actor, race, weight, vertex identity, finite and tolerance tests passed\n";
}
static void skinContracts(){
    for(int direction:{1,2})for(int owner:{23,24,25,26}){
        const bool enter=direction==1;
        SkinKey k{0x24012345,0x14,0x888,owner,3,direction};
        SkinWindow state{k};
        assert(!state.permits(k,0,true,enter));
        state.note(k,owner,0);
        assert(!state.permits(k,owner,false,enter));
        assert(!state.permits(k,owner,true,!enter));
        assert(!state.permits(k,owner+8,true,enter));
        assert(state.permits(k,owner,true,enter));
        for(int i=0;i<6;++i){
            auto wrong=k;
            switch(i){
                case 0:wrong.epoch++;break;
                case 1:wrong.quest++;break;
                case 2:wrong.actor++;break;
                case 3:wrong.race++;break;
                case 4:wrong.owner++;break;
                case 5:wrong.direction=3-direction;break;
            }
            assert(!state.permits(wrong,owner,true,enter));
            assert(!state.permits(wrong,owner,true,!enter));
            auto snapshot=state;state.note(wrong,owner,4);
            assert(snapshot.stages==state.stages&&!state.closed);
        }
        state.note(k,owner,1);state.note(k,owner,2);
        assert(state.permits(k,0,true,enter));
        state.note(k,owner,5);
        for(int end:{3,4,6}){
            auto trial=state;trial.note(k,owner,end);
            assert(trial.closed&&!trial.permits(k,0,true,enter));
            trial.note(k,owner,0);assert(!trial.permits(k,owner,true,enter));
        }
        state.note(k,owner+1,0);
        assert(!state.permits(k,owner,true,enter)&&!state.permits(k,owner+1,true,enter));
        state={};state.note(k,owner,0);assert(!state.permits(k,0,true,enter));
    }
    std::cout<<"Early skin ticket tests passed for both directions, late, duplicate, interruption and load\n";
}
static void accentContracts(){
    unsigned checked54=0;
    for(int level=0;level<=11;++level)for(unsigned ready=0;ready<8;++ready)
    for(unsigned worn=0;worn<8;++worn){
        unsigned expected=(level<1||level>10)?0:level==1?1:level==2?3:7;
        auto pending=pendingInk54(20,level,worn,ready,8,8,true);
        assert(pending==(expected&ready&~worn));
        assert(!(pending&worn));
        assert(!pendingInk54(20,level,worn,ready,8,8,false));
        assert(!pendingInk54(20,level,worn,ready,8,9,true));
        assert(!pendingInk54(20,level,worn,ready,8,10,true));
        assert(!pendingInk54(20,level,worn,ready,9,9,true));
        assert(!pendingInk54(0,level,worn,ready,8,8,true));
        assert(!pendingInk54(7,level,worn,ready,8,8,true));
        for(float t:{0.f,.09f,.18f,1.44f,3.55f,5.96f,6.08f,6.20f}){
            auto frame=sample(Direction::Enter,t);
            auto acc=rankAccent(frame,20,level,worn|pending);
            assert(acc.regions==((t>0&&t<6.2f)?expected&(ready|worn):0));
            if(acc.regions&&t>.18f&&t<5.9f)assert(acc.intensity==1.f);
            if(acc.regions&&t>6.f)assert(acc.intensity>0&&acc.intensity<1);
            ++checked54;
        }
    }
    std::cout<<checked54<<" temporary ink states, edit barriers, owned layers, transfer and end fade passed\n";

    for(bool daily:{false,true})for(bool pulse:{false,true})for(bool flow:{false,true})for(bool ours:{false,true}){
        unsigned refs=1u+daily+pulse+flow+ours;
        assert(ownInkReferences(refs,daily,pulse,flow,ours)==!(flow&&ours));
        assert(!ownInkReferences(refs+1,daily,pulse,flow,ours));
        assert(!ownInkReferences(refs-1,daily,pulse,flow,ours));
    }
    unsigned cases=0;
    for(int k=1;k<=10;++k)for(unsigned mask=0;mask<8;++mask)for(int i=0;i<=620;++i){
        auto f=sample(Direction::Enter,.01f*i);
        auto old=rankAccent(f,0,k,mask),v5=rankAccent(f,20,k,mask);
        const unsigned valid=(i&&i!=620)?mask:0;
        assert(old.regions==(valid&1u)&&old.at(1)==0&&old.at(2)==0);
        assert(v5.regions==(valid&(k==1?1u:k==2?3u:7u)));
        assert(rankAccent(f,4,k,mask).regions==0);
        f.direction=Direction::Restore;
        assert(!rankAccent(f,0,k,mask).regions&&!rankAccent(f,20,k,mask).regions);
        ++cases;
    }
    assert(!tattooCompatible(0,0,1,false)&&tattooCompatible(0,0,1,true));
    assert(!tattooCompatible(20,1,1,true)&&!tattooCompatible(20,-1,1,true));
    assert(!tattooCompatible(0,1,0,true)&&!tattooCompatible(5,0,1,true));
    std::cout<<cases<<" original/V5 ownership, timing and region comparisons passed\n";
}
static void verifySeam(const SkinPatch& p){
    SurfaceBasis basis;
    if(p.points.empty()){assert(p.compact.empty());return;}
    assert(basis.prepare(p.points,p.compact));
    assert(basis.axes.size()==p.points.size());
    Transform rig[2]{};rig[1].x={0,-1,0};rig[1].y={1,0,0};
    double total=0;
    for(unsigned round=0;round<10;++round){
        auto start=std::chrono::steady_clock::now();
        for(size_t i=0;i<p.points.size();++i){
            auto q=p.points[i];
            auto& a=basis.axes[i];
            assert(std::isfinite(dot(a.n,a.n))&&std::abs(length(a.n)-1)<.001f);
            assert(std::abs(dot(a.n,a.t))<.002f);
            q.weight={.68f,.32f,0,0};q.joint={0,1,0,0};
            auto v=SurfaceBasis::vertex(pose(q,rig),q,a,rig);
            assert(v.color==0xffffffffu&&std::abs(v.bitangent)<1.001f&&usable(v.pos));
            auto unpack=[](uint32_t s){return Vec{float(s&255u),float((s>>8)&255u),float((s>>16)&255u)}/127.5f-Vec{1,1,1};};
            auto n=unpack(v.normal),t=unpack(v.tangent);
            assert(std::abs(length(n)-1)<.011f&&std::abs(dot(n,t))<.021f);
        }
        total+=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
    }
    std::cout<<"non-emissive basis & pose including assertions, average ms "<<total/10<<std::endl;
    assert(!basis.prepare(p.points,{0,1}));
    assert(!basis.prepare(p.points,{1,2,65535}));
}
