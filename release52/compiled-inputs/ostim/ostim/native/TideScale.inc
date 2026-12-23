// Included in appearance22. The live settings menu, save recovery and a
// currently worn TRX attachment keep the fully general provider path.
Task TideScale(Job& j,bool tracked){
    using namespace transformBreastScale;
    using Clock=std::chrono::steady_clock;
    auto begin=Clock::now();
    if(!j.current())co_return -1;
    if(!tracked||!j.actor->Is3DLoaded())co_return 0;
    auto stored=co_await j.global("StorageUtil","GetFormValue",j.form(),String("PSQ_TRXFutaItem"),static_cast<RE::TESForm*>(nullptr));
    if(!j.current())co_return -1;
    auto* item=stored.IsObject()?stored.Unpack<RE::TESObjectARMO*>():nullptr;
    if(item&&j.actor->GetWornArmor(item->GetFormID())==item)co_return 0;
    if(!j.actor->Is3DLoaded()||j.flag("AppearanceRecoveryRequested")||j.flag("AppearanceRecoveryInProgress")||
       j.flag("AppearanceRecoveryPending")||j.flag("UninstallPrepared")||j.flag("UninstallCleanupBusy"))co_return 0;
    constexpr std::array enable{"EnableHeightChangeSuccubus","EnableButtChangeSuccubus","EnableButtChangeSuccubus","EnableGenitalsChangeSuccubus","EnableScrotumChangeSuccubus"};
    constexpr std::array sizeKeys{"SuccubusHeight","SuccubusButt","SuccubusButt","SuccubusGenitals","SuccubusScrotum"};
    const auto* base=j.actor->GetActorBase();
    const auto pct=percent.load();
    const bool breast=j.option&&pct!=100&&base&&base->GetSex()==RE::SEX::kFemale;
    const String scaleKey("PSQ"),chestKey("PSQ_TransformBreastScale");
    const auto node=[](unsigned i){return String(i<10?scaleNodes41[i/2]:transformBreastScale::names[(i-10)/2]);};
    const auto first=[](unsigned i){return i<10?!(i&1):bool(i&1);};
    TideBatch write,update,read;
    unsigned touched=0,adds=0,dirty=0,refresh=0,confirmed=0,visible=0;
    int stamp=0;
    for(unsigned i=0;i<14;++i){
        const unsigned bit=1u<<i;
        bool add=breast;float desired=pct/100.f;
        if(i<10){
            add=j.option;
            if(add&&!j.flag(enable[i/2]))continue;
            if(add)desired=j.field(sizeKeys[i/2]).GetFloat();
            scaleHints49[i]={};
            std::scoped_lock g(exit41::lock);
            if((!add||desired==1.f)&&!exit41::scales.needed(bit))continue;
            if(add)exit41::scales.add(bit);
            else{
                stamp=exit41::scales.version;
                dirty|=exit41::scales.needsUpdate&bit;
                exit41::scales.needsUpdate|=bit;
            }
        }else{
            auto* root=j.actor->Get3D(first(i));
            if(root&&root->GetObjectByName(node(i)))visible|=bit;
        }
        const auto& key=i<10?scaleKey:chestKey;
        if(add)write.add(j.global("NiOverride","AddNodeTransformScale",j.ref(),first(i),true,node(i),key,desired));
        else write.add(j.global("NiOverride","RemoveNodeTransformScale",j.ref(),first(i),true,node(i),key));
        touched|=bit;if(add)adds|=bit;
    }
    if(!write.empty())co_await write.issue(j);
    if(!write.ok()||!j.current())co_return -1;
    for(unsigned i=0,n=0;i<14;++i){
        const unsigned bit=1u<<i;
        if(!(touched&bit))continue;
        const auto& receipt=write[n++];
        if(!(adds&bit)&&!receipt.IsBool())co_return -1;
        if(!(adds&bit)&&!receipt.GetBool()&&!(dirty&bit))continue;
        if((adds&bit)&&i<10){
            std::scoped_lock g(exit41::lock);exit41::scales.add(bit);
            auto* root=j.actor->Get3D(first(i));
            if(root&&!root->GetObjectByName(node(i)))continue;
        }
        refresh|=bit;
        update.add(j.global("NiOverride","UpdateNodeTransform",j.ref(),first(i),true,node(i)));
    }
    if(!update.empty())co_await update.issue(j);
    if(!j.current()||!update.ok())co_return -1;
    if(!j.option){
        std::scoped_lock g(exit41::lock);
        for(unsigned i=0;i<10;++i)if(touched&(1u<<i))exit41::scales.finish(1u<<i,stamp);
    }
    if(j.diagnostics){
        for(unsigned i=10;i<14;++i)
            read.add(j.global("NiOverride",breast?"GetNodeTransformScale":"HasNodeTransformScale",j.ref(),first(i),true,node(i),chestKey));
        co_await read.issue(j);
        if(!j.current())co_return -1;
        for(unsigned i=0;i<4;++i){
            const auto& v=read[i];
            if(breast?(v.IsFloat()&&std::abs(v.GetFloat()-pct/100.f)<.0001f):(v.IsBool()&&!v.GetBool()))confirmed|=1u<<i;
        }
    }
    if(j.diagnostics||(breast&&(visible>>10&5)!=5))
        SKSE::log::info("[PSQ-BREAST] phase={} race={:08X} factor={:.2f} visible={:#x} updated={:#x} verified={:#x}",
            j.option?"enter":"exit",j.race->GetFormID(),breast?pct/100.f:1.f,visible>>10,refresh>>10,confirmed);
    SKSE::log::info("[PSQ-ROSE] scaleBatch owner={} epoch={} enter={} mask={:04X} refreshed={:04X} ms={:.2f}",
        j.owner,j.epoch,j.option,touched,refresh,std::chrono::duration<double,std::milli>(Clock::now()-begin).count());
    co_return 1;
}
