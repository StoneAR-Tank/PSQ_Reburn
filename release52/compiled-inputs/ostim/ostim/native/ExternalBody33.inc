// Called inside appearance22 on the game thread. Public Papyrus callers and the native
// transformation share the same request registry, receipt numbers and saved ownership.
Task BodyDispatch33(Job& j) {
    const int ticket=StartJob(nullptr,j.actor,j.quest,nullptr,j.owner,j.epoch,true,bodyRequest,j.option,0.f,
        j.option?j.preset:String{},j.waitForBody,0,{}, {},0,true);
    if(ticket<2){
        coronation::dispatchResult50(j,false);
        co_return 0;
    }
    if(PendingForPump(ticket,j.owner,j.epoch))co_await Await31(j,-ticket);
    const int result=Poll(nullptr,ticket,j.quest,j.owner,j.epoch);
    coronation::dispatchResult50(j,result==1);
    co_return result==1;
}
Task JoinExternal33(Job& j,int request) {
    int ticket=StartJob(nullptr,j.actor,j.quest,nullptr,j.owner,j.epoch,true,bodyJoin,false,0.f,{},true,request,{}, {},0,true);
    if (ticket<2) co_return 0;
    if (PendingForPump(ticket,j.owner,j.epoch)) co_await Await31(j,-ticket);
    co_return Poll(nullptr,ticket,j.quest,j.owner,j.epoch)==1;
}
