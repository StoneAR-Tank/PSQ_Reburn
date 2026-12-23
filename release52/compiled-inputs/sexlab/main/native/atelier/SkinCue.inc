// The original quest owns all selections, recovery journals and provider calls.
// This narrow gate only permits its current transform-skin ticket during the
// existing change interval. Other appearance queues remain locked throughout.
namespace skinCue52 {
using Key=psq::atelier::SkinKey;
using State=psq::atelier::SkinWindow;
using Clock=std::chrono::steady_clock;
static std::mutex guard;
static State state;
static Clock::time_point expires{};
static Key identity(RE::TESQuest* q,RE::Actor* p,int owner,int epoch,int direction){
    return {q?q->GetFormID():0,p?p->GetFormID():0,p&&p->GetRace()?p->GetRace()->GetFormID():0,owner,epoch,direction};
}
static void arm(Key key){
    std::scoped_lock lock(guard);
    state={key};expires=Clock::now()+std::chrono::milliseconds(850);
}
static State finish(int owner,int epoch){
    std::scoped_lock lock(guard);
    if(state.key.owner!=owner||state.key.epoch!=epoch)return {};
    auto last=state;state={};return last;
}
static void note(RE::TESQuest* q,RE::Actor* p,int owner,int epoch,int id,int phase){
    auto k=identity(q,p,owner,epoch,0);
    std::scoped_lock lock(guard);
    k.direction=state.key.direction;
    state.note(k,id,phase);
}
static bool allow(RE::TESQuest* q,RE::Actor* p,int id=0){
    if(!q||!p||p!=RE::PlayerCharacter::GetSingleton())return false;
    State proof;
    {
        std::scoped_lock lock(guard);
        if(!state.ticket||state.closed||Clock::now()>expires)return false;
        proof=state;
    }
    if(!p->Is3DLoaded()||p->IsDead()||!p->Get3D(false))return false;
    auto obj=GameplayQuest(q);
    if(!obj)return false;
    auto* owner=AutoField(obj,"AppearanceOperationId");
    auto* dir=AutoField(obj,"AppearanceTransformDirection");
    auto* load=obj->GetVariable("PSQLoadEpoch");
    auto* active=AutoField(obj,"IsHenshined");
    if(!owner||!owner->IsInt()||!load||!load->IsInt()||!dir||!dir->IsInt()||!active||!active->IsBool())return false;
    const auto k=identity(q,p,owner->GetSInt(),load->GetSInt(),dir->GetSInt());
    for(auto name:{"BodySelectionRefreshBusy","AppearanceRecoveryPending","AppearanceRecoveryRequested",
                   "AppearanceRecoveryInProgress","UninstallPrepared","UninstallCleanupBusy"}){
        auto value=AutoField(obj,name);
        if(!value)value=obj->GetVariable(name);
        if(value&&(!value->IsBool()||value->GetBool()))return false;
    }
    const bool activeNow=active->GetBool();
    std::scoped_lock lock(guard);
    return Clock::now()<=expires&&proof.ticket==state.ticket&&state.permits(k,id,true,activeNow);
}
}
