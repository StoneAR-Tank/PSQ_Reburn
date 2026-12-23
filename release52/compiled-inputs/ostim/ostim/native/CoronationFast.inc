namespace coronation {
// Only read the mode already returned by the ledger's StorageUtil getter. No policy result
// survives a cache change. Recompute race/family/sex on the same validated actor every time.
static int policy(Job* parent,int kind){
    if(!parent||!parent->roseArmed||!parent->option||parent->action!=appearance22::stages31||
       parent->roseMode<0||parent->roseRevision<0||!parent->current()||
       parent->roseRevision!=parent->integer("AppearanceCacheRevision"))return -1;
    return external33::RacePolicy(nullptr,parent->actor,parent->roseMode,kind);
}
static Job::Request readSlot(Job& j,std::shared_ptr<appearance22::SlotReads49> state){
    return {j,[&j,state](Callback& cb){
        state->completion=cb;state->pending=3;
        for(size_t i=0;i<3;++i){
            Callback reply{new appearance22::SlotReply49(state,i)};
            auto request=j.global("StorageUtil","GetIntValue",j.form(),Name(i==2?"PSQ_B06_TRX_SuccubusOff":i?"PSQ_StillEquipPenis":"PSQ_HasPenis"),i==1?-1:0);
            if(!request.submit(reply))state->receive(i,Value{});
        }
        return true;
    }};
}
// Split only the verified player branch. The original entry is used before
// the first mutation on a missing provider. A failed provider is never retried
// after mutating inventory. Callbacks resume exclusively in the owner's Job.
static Task prepare52(Job& j){
    using namespace appearance22;
    using Steps=rc::lanes::Entry52;
    j.roseSkipTRX=false;
    if(!j.current())co_return -1;
    if(!j.rosePlayed||!j.option||j.action!=stages31||!manual(j)||j.actor!=Player::GetSingleton()||
       j.actor!=j.prop<RE::Actor>("PlayerRef")||externalFormCompat::SceneBlocked(Player::GetSingleton()))co_return 0;
    auto begin=Clock::now();
    auto stamp=begin;
    auto lap=[&](){auto t=Clock::now();double d=std::chrono::duration<double,std::milli>(t-stamp).count();stamp=t;return d;};
    auto read=std::make_shared<SlotReads49>();
    bool answered=false;
    try {co_await readSlot(j,read);answered=true;}catch(const std::exception&){}
    if(!j.current())co_return -1;
    auto& a=read->values[0];auto& b=read->values[1];
    if(!answered||!a.IsInt()||!b.IsInt()||!manual(j)||j.actor!=j.prop<RE::Actor>("PlayerRef")){
        SKSE::log::warn("{} slot52 owner={} epoch={} route=original readMs={:.3f}",trace,j.owner,j.epoch,ms(begin));
        co_return 0;
    }
    auto& off=read->values[2];
    if(!off.IsInt())co_return 0;
    const bool disabled=off.GetSInt()==1&&IsUBEActor(nullptr,j.actor)==0;
    const double readMs=lap();
    const int has=a.GetSInt(),keep=b.GetSInt();
    auto steps=Steps::plan(true,has,keep,j.flag("HenshinPenis"),false);
    if(steps.save){
        const auto saved=co_await j.global("StorageUtil","SetIntValue",j.form(),Name("PSQ_StillEquipPenis"),int(steps.had));
        if(!j.current())co_return -1;
        if(!saved.IsInt()||saved.GetSInt()!=int(steps.had)){
            // Same idempotent setter in the original provider; no gear mutated yet.
            SKSE::log::warn("{} slot52 owner={} epoch={} route=original no save receipt",trace,j.owner,j.epoch);
            co_return 0;
        }
    }
    const double saveMs=lap();
    bool empty=false;
    try{empty=InspectLegacy43(j).state==LegacySlot43::empty;}catch(const std::exception&){}
    const double checkMs=lap();
    if(!empty){
        co_await j.method(j.q,"RemoveLegacyFutaItems",j.actor);
        if(!j.current())co_return -1;
    }
    const double legacyMs=lap();
    // Re-read the option after cleanup, exactly as the verified provider does.
    steps=Steps::plan(true,has,keep,j.flag("HenshinPenis"),empty);
    int equipped=-1;
    if(disabled && !steps.had){
        j.roseSkipTRX=true;
        SKSE::log::info("[PSQ-B06] slot52 owner={} succubus=off",j.owner);
        co_return 1;
    }
    if(steps.apply){
        SKSE::log::info("{} slot52 owner={} epoch={} action=EquipTRXFuta beginMs={:.3f} had={} wanted={}",trace,j.owner,j.epoch,ms(begin),steps.had,j.flag("HenshinPenis"));
        int direct=0;
        if(!steps.had&&empty){
            // The short provider path can outrun the breastplate or lower
            // garment. Observe the actual worn state *after* their requests.
            // No wait for boots, unrelated jewelry or the end of the seal.
            constexpr unsigned covering=(1u<<2)|(1u<<19);
            if((co_await joinDressing(j,covering))<0||!j.current())co_return -1;
            if(!j.flag("HenshinPenis")){j.roseSkipTRX=true;co_return 1;}
            if(externalFormCompat::SceneBlocked(Player::GetSingleton()))co_return 0;
            direct=co_await tide52::enter(j);
        }
        if(direct<0)co_return -1;
        if(!direct){
            auto value=co_await j.method(j.q,"EquipTRXFuta",j.actor,true);
            equipped=value.IsBool()?int(value.GetBool()):0;
        }else equipped=direct==1;
        if(!j.current())co_return -1;
    }
    const double equipMs=lap();
    j.roseSkipTRX=true;
    SKSE::log::info("{} slot52 owner={} epoch={} route={} readMs={:.3f} writeMs={:.3f} inspectMs={:.3f} legacyRan={} legacyMs={:.3f} equipRan={} equipOk={} equipMs={:.3f} totalMs={:.3f}",
        trace,j.owner,j.epoch,!steps.apply&&!steps.clear?"empty":"split",readMs,saveMs,checkMs,steps.clear,legacyMs,steps.apply,equipped,equipMs,ms(begin));
    co_return 1;
}
}
namespace appearance22 { static int PrimeRose31(Job&,bool); }
