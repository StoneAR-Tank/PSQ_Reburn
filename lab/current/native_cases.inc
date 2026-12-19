namespace scenarios {
using namespace appearance22;
using namespace RE;
void init(Job& j){
    kind=0;assets=true;*j.actor={};*TESDataHandler::GetSingleton()={};
    protectedItem=nullptr;currentJob=&j;
}
void exiting(Job& j){j.flags["IsHenshined"]=false;j.roseReturn=true;j.option=false;}
void roundTrip(int flags){
    Job j;init(j);auto& actor=*j.actor;
    j.reverse=(flags&1);
    const bool existing=!!(flags&2),autoGender=!!(flags&4),baseMale=!!(flags&8),gtSpecial=!!(flags&16),
       clothes=flags&32,belt=flags&64,prev=flags&128,skin=flags&256,scales=flags&512;
    kind=(flags>>10)&1;
    j.gender=baseMale?0:1;
    j.flags["AutoGenderSwitch"]=autoGender;
    TESDataHandler::GetSingleton()->legacy=(flags&2048);
    auto* want=flags&4096?&heavy:&regular;
    j.properties["PlayerSuccubusSchlong"]=want;
    if(kind)want=&ube;
    if(existing)actor.qty[want]=1;
    if(clothes)actor.clothes.insert(gtSpecial?&gt:&top);
    if(belt)actor.clothes.insert(&pants);
    if(prev){actor.clothes.insert(&old);actor.qty[&old]=1;}
    const auto saved=actor.clothes;
    CHECK(j.execute(tide52::enter(j))==1);
    const auto hidden=prev||belt||(clothes&&!gtSpecial);
    CHECK(actor.qty[want]==1&&actor.grants==int(!existing));
    CHECK(actor.clothes.contains(want)==!hidden&&actor.equips==int(!hidden));
    CHECK(j.data.at("PSQ_TRXFutaItem").ptr==want&&j.data.at("PSQ_TRXFutaClothed").i==int(hidden));
    CHECK(!j.counts["QueueBCNGFutaSkin"]&&!j.counts["QueueTRXFutaSize"]&&!j.counts["GetGender"]);
    CHECK(staged501>0);--staged501;
    j.flags["AppearanceEditBusy"]=true;CHECK(!tide52::ready501(j));
    j.flags["AppearanceEditBusy"]=false;j.valid=false;CHECK(!tide52::ready501(j));
    j.valid=true;j.flags["IsHenshined"]=false;CHECK(!tide52::ready501(j));
    j.flags["IsHenshined"]=true;CHECK(j.execute(tide52::providers501(j))==1);
    CHECK(j.counts["QueueBCNGFutaSkin"]==int(!hidden)&&j.counts["QueueTRXFutaSize"]==int(!hidden));
    CHECK(tide52::stillCovered(j,want)==hidden);
    ++j.epoch;CHECK(!tide52::stillCovered(j,want));--j.epoch;
    ++j.owner;CHECK(!tide52::stillCovered(j,want));--j.owner;
    if(hidden){
        auto rest=actor.clothes;actor.clothes.clear();
        CHECK(!tide52::stillCovered(j,want));actor.clothes=rest;
        CHECK(!tide52::stillCovered(j,&gt));
    }
    CHECK(j.gender==(autoGender||baseMale?0:1));
    CHECK(j.counts["TreatAsMale"]==int(autoGender&&!baseMale));
    const auto calls=j.wakes;
    CHECK(j.execute(tide52::enter(j))==0&&j.wakes==calls+1&&actor.grants==int(!existing));
    if(scales)j.data["PSQ_TRXFutaSizeOwned"]=Value::integer(1);
    if(skin)j.data["PSQ_BCNGFutaOwned"]=Value::integer(1);
    actor.hasPower=true;exiting(j);
    CHECK(j.execute(tide52::leave(j))==1);
    if(autoGender&&!baseMale){
        CHECK(exits18>0&&j.counts["ClearForcedGender"]==0);--exits18;
        j.valid=false;CHECK(j.execute(tide52::clearGender18(j))<0);j.valid=true;
        CHECK(j.execute(tide52::clearGender18(j))==1);
    }
    CHECK(j.counts["RestoreBCNGFutaSkin"]==int(skin));
    CHECK(j.counts["RemoveNodeTransformScale"]==4*scales);
    CHECK(actor.takes==int(!existing)&&actor.qty[want]==int(existing)&&saved==actor.clothes);
    CHECK(j.gender==int(!baseMale)&&j.counts["ClearForcedGender"]==int(autoGender&&!baseMale));
    CHECK(j.data.at("PSQ_HasPenis").i==0&&!actor.hasPower);
    CHECK(!j.data.contains("PSQ_TRXFutaTransformed")&&!j.data.contains("PSQ_TRXFutaGenderOwned")&&!j.data.contains("PSQ_TRXFutaItem")&&!j.data.contains("PSQ_TRXFutaOriginal52"));
    CHECK(j.execute(tide52::leave(j))==0&&actor.takes==int(!existing));
}
void guards(){
    for(bool loaned:{false,true}){
        Job j;init(j);
        if(!loaned)j.actor->qty[&regular]=1;
        CHECK(j.execute(tide52::enter(j))==1);
        j.actor->allow=false;exiting(j);
        CHECK(j.execute(tide52::leave(j))<0);
        CHECK(j.actor->takes==0&&j.actor->qty[&regular]==1&&j.actor->clothes.contains(&regular));
        CHECK(j.data.at("PSQ_TRXFutaItem").ptr==&regular&&j.data.at("PSQ_HasPenis").i==1);
        j.actor->allow=true;
        CHECK(j.execute(tide52::leave(j))==1&&j.actor->takes==int(loaned));
        CHECK(j.actor->qty[&regular]==int(!loaned)&&!j.actor->clothes.contains(&regular));
    }
    for(auto* failed:{"SetFormValue","SetIntValue"})for(int flags=0;flags<8;++flags){
        Job j;init(j);
        const bool own=flags&1,clothed=flags&2;
        j.reverse=flags&4;j.fail=failed;
        if(own)j.actor->qty[&regular]=1;
        if(clothed)j.actor->clothes.insert(&top);
        CHECK(j.execute(tide52::enter(j))==-1);
        CHECK(j.actor->grants==int(!own)&&j.actor->takes==int(!own)&&j.actor->qty[&regular]==int(own));
        CHECK(!j.actor->clothes.contains(&regular)&&j.actor->clothes.contains(&top)==clothed);
        CHECK(!j.data.contains("PSQ_TRXFutaItem")&&!j.data.contains("PSQ_TRXFutaAdded")&&!j.data.contains("PSQ_HasPenis"));
        CHECK(!j.counts["QueueBCNGFutaSkin"]&&!j.counts["QueueTRXFutaSize"]);
    }
    {
        Job j;init(j);j.actor->clothes.insert(&old);j.actor->qty[&old]=1;
        CHECK(j.execute(tide52::enter(j))==1);
        j.actor->clothes.erase(&old);j.actor->allow=false;exiting(j);
        CHECK(j.execute(tide52::leave(j))==-1);
        CHECK(j.data.at("PSQ_TRXFutaOriginal52").ptr==&old&&!j.data.contains("PSQ_TRXFutaItem"));
        CHECK(j.actor->takes==1&&j.actor->qty[&old]==1&&!j.actor->clothes.contains(&old));
        CHECK(!j.execute(tide52::leave(j))&&j.actor->takes==1);
    }
    for(int i=0;i<12;++i){
        Job j;init(j);
        switch(i){
        case 0:assets=false;break;
        case 1:j.actor->sex=SEX::kMale;break;
        case 2:j.flags["UninstallPrepared"]=true;break;
        case 3:j.flags["AppearanceRecoveryRequested"]=true;break;
        case 4:j.data["PSQ_TRXFutaItem"]=Value::obj(&old);break;
        case 5:j.data["PSQ_TRXFutaAdded"]=Value::integer(2);break;
        case 6:j.data["PSQ_StillEquipPenis"]=Value::integer(1);break;
        case 7:regular.slots|=4;break;
        case 8:j.fail="GetFormValue";break;
        case 9:j.flags["HenshinPenis"]=false;break;
        case 10:j.valid=false;break;
        case 11:kind=-1;break;
        }
        CHECK(j.execute(tide52::enter(j))==0);
        CHECK(!j.actor->grants&&!j.actor->equips&&!j.counts["SetIntValue"]);
        regular.slots=slot52;
    }
    {
        Job j;init(j);
        CHECK(j.execute(tide52::enter(j),1)<0&&!j.actor->grants);
    }
    {
        Job j;init(j);j.actor->allow=false;
        CHECK(j.execute(tide52::enter(j))==2);
        CHECK(j.actor->grants==1&&j.actor->takes==1&&j.data.empty()&&j.counts["Notification"]==1);
    }
    {
        Job j;init(j);j.flags["AutoGenderSwitch"]=true;j.sl=false;
        CHECK(j.execute(tide52::enter(j))==1);
        CHECK(j.gender==1&&j.counts["TreatAsMale"]==0);
        exiting(j);j.data["PSQ_StillEquipPenis"]=Value::integer(1);
        CHECK(!j.execute(tide52::leave(j))&&j.actor->takes==0);
        j.data["PSQ_StillEquipPenis"]=Value::integer(0);
        j.actor->qty[&regular]=2;
        CHECK(!j.execute(tide52::leave(j))&&j.actor->takes==0);
    }
    {
        Job j;init(j);j.actor->clothes.insert(&old);j.actor->qty[&old]=1;
        CHECK(j.execute(tide52::enter(j))==1);
        j.actor->clothes.erase(&old);
        exiting(j);
        CHECK(j.execute(tide52::leave(j))==1&&j.actor->clothes.contains(&old));
    }
    {
        Job j;init(j);j.actor->clothes.insert(&old);j.actor->qty[&old]=1;
        CHECK(j.execute(tide52::enter(j))==1);
        j.actor->clothes.erase(&old);j.actor->clothes.insert(&borrowed);
        exiting(j);
        CHECK(j.execute(tide52::leave(j))==1&&j.actor->clothes.contains(&borrowed)&&!j.actor->clothes.contains(&old));
    }
}
void returns(){
    for(unsigned branch=0;branch<18;++branch){
        Job j;init(j);exiting(j);
        j.ledger={&cap,&top,&hands,&foot,&old};j.baseline={0,1,0,0,0};j.added={1,0,1,1,1};
        for(auto* a:j.ledger){j.actor->clothes.insert(a);j.actor->qty[a]=1;}
        coronation::Wardrobe w;rc::Unweave u;coronation::prepareReturn(j,w,u);
        CHECK(!coronation::independentReturn(j));
        const auto request=u.take(w.director.wave,.35f);CHECK(request.form==foot.id);
        CHECK(u.count==4&&u.cursor==1&&u.job==j.id);
        j.ledger.pop_back();j.baseline.pop_back();j.added.pop_back();
        CHECK(coronation::independentReturn(j));
        rc::Key key{j.owner,j.epoch};
        switch(branch){
        case 1:j.valid=false;break;case 2:key.owner++;break;case 3:key.epoch++;break;
        case 4:j.flag("AppearanceSnapshotReady");j.flags["AppearanceSnapshotReady"]=false;break;
        case 5:j.status=1;break;
        case 6:protectedItem=&foot;break;
        case 7:j.flags["UninstallCleanupBusy"]=true;break;
        case 8:j.original.forms={&foot};break;
        case 9:j.properties["OrgBoots"]=&foot;break;
        case 10:j.added[3]=2;break;
        case 11:j.ledger[2]=&foot;break;
        case 12:j.actor->clothes.erase(&foot);break;
        case 13:j.ledger[3]=&old;break;
        case 14:j.baseline.pop_back();break;
        case 15:foot.slots|=slot52;break;
        case 16:j.rosePlayed=false;break;
        case 17:j.flags["TransformInventoryLedgerReady"]=false;break;
        }
        CHECK(coronation::unwear(u.job,key,request)==!branch);
        CHECK(!coronation::unwear(u.job,key,request));
        CHECK(!j.actor->takes&&!j.actor->grants&&j.actor->unwears==int(!branch));
        foot.slots=128;
    }
}
void batches(){
    TideBatch group;
    int done=0;
    auto r=group.receipts;
    r->completion=std::make_shared<Ticket>(done,[](Value){});
    r->pending=16;
    {
        std::vector<std::jthread> threads;
        for(unsigned i=0;i<16;++i)threads.emplace_back([i,r]{
            r->accept(i,Value::integer(i+4),i!=13);
            r->accept(i,Value::integer(0),true);
        });
    }
    CHECK(done==1&&r->failed==(1<<13)&&r->pending==0&&r->done==65535);
    for(int i=0;i<16;++i)CHECK(group[i].GetSInt()==i+4);
    for(bool rev:{false,true})for(int pct:{80,100,120}){
        Job j;init(j);j.reverse=rev;transformBreastScale::percent=pct;
        exit41::scales={};
        for(auto name:{"EnableHeightChangeSuccubus","EnableButtChangeSuccubus","EnableGenitalsChangeSuccubus","EnableScrotumChangeSuccubus"})j.flags[name]=true;
        CHECK(j.execute(TideScale(j,true))==1&&j.wakes==4);
        CHECK(j.counts["AddNodeTransformScale"]==(pct==100?10:14)&&j.counts["UpdateNodeTransform"]==14);
        exiting(j);
        CHECK(j.execute(TideScale(j,true))==1&&j.wakes==8);
        CHECK(!exit41::scales.pending&&!exit41::scales.needsUpdate);
        CHECK(j.counts["UpdateNodeTransform"]==28);
    }
    Job j;init(j);j.actor->clothes.insert(&regular);
    j.data["PSQ_TRXFutaItem"]=Value::obj(&regular);
    CHECK(!j.execute(TideScale(j,true))&&!j.counts["AddNodeTransformScale"]);
}
}
int main(){
    try{
        scenarios::batches();scenarios::guards();scenarios::returns();
        for(unsigned i=0;i<8192;++i)scenarios::roundTrip(i);
        std::cout<<"PASS attachment round trips=8192 (out of order, GT, covered, gender, claims, skin, NiOverride), guards, cancellation, 18 reverse ownership cases and batch barriers\n";
        return 0;
    }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
}
