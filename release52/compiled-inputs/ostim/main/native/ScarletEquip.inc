// Executes only inside the existing appearance ticket and equipment ledger.
Task SetAdornments(Job& j,int action,int legacy){
    using namespace psq::scarlet;
    const int family=IsUBEActor(nullptr,j.actor);
    if(family<0 || Admission(j,3,action)!=1 || !j.current())co_return 0;
    const int oldChoice=weilong::crownChoice();
    auto planned=headPlan18(j,action,legacy,family);
    if(!planned)co_return 0;
    auto h=*planned;
    if(!legacy&&scarlet::current(legacy).piece==h.piece)co_return 1;
    auto* old=weilong::crown(oldChoice);
    auto* next=h.proxy?scarlet::compose(h):nullptr;
    if(!next && h.proxy)co_return 0;
    const bool live=j.flag("IsHenshined");
    if(live){
        if(next){
            int equipped=EquipLedgerPart(nullptr,j.actor,next,j.race,j.quest,j.owner,j.epoch,j.busy);
            if(equipped<0)co_return -1;
            if(!equipped){
                co_await j.method(j.q,"EnsurePlannedTransformEquipment",next,j.owner,j.busy);
                auto state=ReadArmorState(nullptr,j.actor,next);
                if(state.size()!=2||!state[1])co_return 0;
            }
        }
        if(!j.current())co_return -1;
        if(old && old!=next && (co_await Release(j,old))<=0){
            if(j.current() && next)co_await Release(j,next);
            if(j.current() && old)co_await j.method(j.q,"EnsurePlannedTransformEquipment",old,j.owner,j.busy);
            co_return 0;
        }
    }
    if(!j.current() || family!=IsUBEActor(nullptr,j.actor))co_return -1;
    commitHead18(h);
    if(live)co_await j.engine(j.actor,"Actor","QueueNiNodeUpdate");
    SKSE::log::info("[PSQ-UI] headwear preset={} proxy={} crown={:x} ears={:x} veil={:x} blindfold={:x} transformed={}",
        scarlet::preset(h),h.proxy,h.piece[0],h.piece[1],h.piece[2],h.piece[3],live);
    co_return 1;
}
