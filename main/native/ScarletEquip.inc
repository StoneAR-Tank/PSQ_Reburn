// Executes only inside the existing appearance ticket and equipment ledger.
Task SetAdornments(Job& j,int action,int legacy){
    using namespace psq::scarlet;
    const int family=IsUBEActor(nullptr,j.actor);
    if(family<0 || Admission(j,3,action)!=1 || !j.current())co_return 0;
    const int oldChoice=weilong::crownChoice();
    const auto oldHead=scarlet::current(legacy);
    auto h=oldHead;
    if(action==undoBase+3){
        const auto recent=scarlet::history(3);
        if(!recent.available(currentSet(j,3)))co_return 0;
        std::copy_n(recent.before.ids.begin(),4,h.piece.begin());
    }else if(action==clearBase+3)h={};
    else if(action>=headBase){
        int col=(action-headBase)/100, index=(action-headBase)%100;
        if(col<0 || col>=4)co_return 0;
        auto list=scarlet::headItems(col,family==1);
        if(index>=int(list.size()))co_return 0;
        h.piece[col]=list[index];
    }else{
        // An outfit preset leaves independently chosen blindfold and horns alone.
        h=scarlet::fromPreset(action-weilong::crownBase);
        h.piece[3]=oldHead.piece[3];
    }
    if(family==1)for(auto& item:h.piece)if(item<65536)item=0;
    if(!legacy && oldHead.piece==h.piece)co_return 1;
    h.proxy=h.empty()?0:oldChoice==12?11:12;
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
    scarlet::update([&](auto& state){state.head=h;});
    scarlet::customUsed=h.proxy!=0;
    weilong::write(32,h.proxy);
    if(live)co_await j.engine(j.actor,"Actor","QueueNiNodeUpdate");
    SKSE::log::info("[PSQ-UI] headwear preset={} proxy={} crown={:x} ears={:x} veil={:x} blindfold={:x} transformed={}",
        scarlet::preset(h),h.proxy,h.piece[0],h.piece[1],h.piece[2],h.piece[3],live);
    co_return 1;
}
