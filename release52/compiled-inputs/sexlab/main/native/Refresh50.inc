// Scheduling receipts are transient. The provider ticket in StorageUtil remains authoritative.
namespace refresh50 {
enum Kind { transformSkin=0, trxSkin=1, trxSize=2 };
using Clock=std::chrono::steady_clock;
struct Receipt {
    RE::FormID quest{},actor{};
    int kind{},owner{},epoch{},ticket{};
    bool pending{},active{},diagnostics{};
    Clock::time_point start{},dispatch{};
    bool usedPark{},parked{},releasedEarly{},accepted{};
};
std::array<Receipt,3> latest;
std::mutex m;
void Reset(){std::scoped_lock g(m);latest={};}
bool Valid(int kind){return kind>=0 && kind<3;}
bool Epoch(float n,int& out);
bool Same(const Receipt& r,RE::TESQuest* q,RE::Actor* a,int owner,int epoch){
    return q && a && r.quest==q->GetFormID() && r.actor==a->GetFormID() &&
        r.owner==owner && r.epoch==epoch;
}
int Pending(RE::StaticFunctionTag*,RE::TESQuest* q,RE::Actor* a,int kind,int owner,int epoch){
    if(!Valid(kind)||!a||a!=RE::PlayerCharacter::GetSingleton())return -1;
    std::scoped_lock g(m);auto& r=latest[kind];
    return r.pending && Same(r,q,a,owner,epoch) && Clock::now()-r.start<std::chrono::seconds(4)?r.ticket:-1;
}
bool MergeImpl(RE::StaticFunctionTag*,RE::TESQuest* q,RE::Actor* a,int kind,int owner,int epoch,int actual,bool unlocking){
    if(!Valid(kind)||actual<0 || !a || a!=RE::PlayerCharacter::GetSingleton())return false;
    bool log,resume;
    {
        std::scoped_lock g(m);auto& r=latest[kind];
        if(!r.pending || !Same(r,q,a,owner,epoch) || actual!=r.ticket ||
           (unlocking?(!r.parked||r.releasedEarly):Clock::now()-r.start>=std::chrono::seconds(4)))return false;
        log=r.diagnostics;resume=r.parked && !r.releasedEarly;
        if(resume){r.releasedEarly=true;r.parked=false;}
    }
    if(resume){
        // Resume the existing ticket once. The saved fallback frame wakes harmlessly later.
        constexpr std::array handlers{"OnPSQBCNGTransformSkin","OnPSQBCNGFutaSkin","OnPSQTRXFutaSize"};
        constexpr std::array events{"PSQ_BCNGTransformSkin","PSQ_BCNGFutaSkin","PSQ_TRXFutaSize"};
        auto obj=GameplayQuest(q);auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
        vis50::Callback cb;
        RE::TESForm* sender=kind==transformSkin?static_cast<RE::TESForm*>(q):static_cast<RE::TESForm*>(a);
        if(!vm || !obj || !vm->DispatchMethodCall(obj,handlers[kind],RE::MakeFunctionArguments(
             RE::BSFixedString(events[kind]),RE::BSFixedString(std::to_string(actual)),float(epoch),std::move(sender)),cb)){
            std::scoped_lock g(m);auto& r=latest[kind];
            if(Same(r,q,a,owner,epoch) && r.ticket==actual){r.parked=true;r.releasedEarly=false;}
            return false;
        }
    }
    if(log)vis50::Trace(std::format("[PSQ-PERF] refresh50 owner={} epoch={} kind={} ticket={} phase=merged",owner,epoch,kind,actual));
    return true;
}
bool Merge(RE::StaticFunctionTag* t,RE::TESQuest* q,RE::Actor* a,int kind,int owner,int epoch,int ticket){
    return MergeImpl(t,q,a,kind,owner,epoch,ticket,false);
}
bool Epoch(float n,int& out){
    if(!std::isfinite(n) || n<0 || double(n)>double(INT_MAX))return false;
    out=static_cast<int>(n);return n==float(out);
}
bool Park(RE::StaticFunctionTag*,RE::TESQuest* q,RE::Actor* a,int kind,int ticket,float number){
    int epoch;
    if(!Valid(kind) || !a || a!=RE::PlayerCharacter::GetSingleton() || !Epoch(number,epoch))return false;
    auto obj=GameplayQuest(q);
    if(kind==transformSkin&&skinCue52::allow(q,a,ticket))return false;
    auto* busy=obj?AutoField(obj,"AppearanceEditBusy"):nullptr;
    auto* dir=obj?AutoField(obj,"AppearanceTransformDirection"):nullptr;
    auto* owner=obj?AutoField(obj,"AppearanceOperationId"):nullptr;
    if(!busy || !busy->IsBool() || !busy->GetBool() || !dir || !dir->IsInt() || (dir->GetSInt()!=2 && dir->GetSInt()!=1) ||
       !owner || !owner->IsInt())return false;
    std::scoped_lock g(m);auto& r=latest[kind];
    if(!r.pending || r.usedPark || !Same(r,q,a,owner->GetSInt(),epoch) || r.ticket!=ticket)return false;
    r.usedPark=r.parked=true;return true;
}
bool Due(RE::StaticFunctionTag*,RE::TESQuest* q,RE::Actor* a,int kind,int ticket,float number){
    int epoch;
    if(!Valid(kind)||!q||!a||!Epoch(number,epoch))return true;
    std::scoped_lock g(m);auto& r=latest[kind];
    if(r.quest!=q->GetFormID()||r.actor!=a->GetFormID()||r.ticket!=ticket||r.epoch!=epoch)return true;
    r.parked=false;
    return !r.releasedEarly;
}
// 0 queued; 1 provider work started; 2 actual apply call; 3 verified/processed;
// 4 VM handler returned (also handles manual takeover); 5 provider accepted; 6 timed out.
void Note(RE::StaticFunctionTag*,RE::TESQuest* q,RE::Actor* a,int kind,int ticket,float number,int phase){
    int epoch;
    if(!Valid(kind)||!q || !a || a!=RE::PlayerCharacter::GetSingleton() || !Epoch(number,epoch))return;
    auto obj=GameplayQuest(q);
    auto* load=obj?obj->GetVariable("PSQLoadEpoch"):nullptr;
    auto* op=obj?AutoField(obj,"AppearanceOperationId"):nullptr;
    if(!op || !op->IsInt() || !load || !load->IsInt() || load->GetSInt()!=epoch)return;
    auto* diag=AutoField(obj,"EnableEquipmentDiagnostics");
    const int owner=op->GetSInt();
    auto now=Clock::now();Receipt snapshot;
    {
        std::scoped_lock g(m);auto& r=latest[kind];
        if(phase==0)r={q->GetFormID(),a->GetFormID(),kind,owner,epoch,ticket,true,true,
                       diag && diag->IsBool() && diag->GetBool(),now,{}};
        else {
            if(!r.active || !Same(r,q,a,owner,epoch) || r.ticket!=ticket)return;
            if(phase==1 && !r.pending)return;
            if(phase==1 || phase==2){r.pending=false;if(r.dispatch==Clock::time_point{})r.dispatch=now;}
            if(phase==5)r.accepted=true;
            if(phase==3 || phase==4 || phase==6){r.pending=false;r.active=false;}
        }
        snapshot=r;
    }
    if(kind==transformSkin)skinCue52::note(q,a,owner,epoch,ticket,phase);
    if(snapshot.diagnostics){
        constexpr std::array labels{"queued","started","apply-call","processed","returned","accepted","timeout"};
        if(phase<0 || phase>=int(labels.size()))return;
        auto ms=[](auto first,auto last){return std::chrono::duration<double,std::milli>(last-first).count();};
        vis50::Trace(std::format("[PSQ-PERF] refresh50 owner={} epoch={} kind={} ticket={} phase={} sinceQueueMs={:.1f} sinceStartMs={:.1f}",
            owner,epoch,kind,ticket,labels[phase],ms(snapshot.start,now),
            snapshot.dispatch==Clock::time_point{}?-1.:ms(snapshot.dispatch,now)));
    }
}
bool CanRetry(RE::StaticFunctionTag*,RE::TESQuest* q,int kind,float number,int attempt){
    int epoch;
    if(!Valid(kind)||attempt<0 || attempt>=(kind==trxSkin?16:12) || !Epoch(number,epoch))return false;
    auto obj=GameplayQuest(q);auto* v=obj?obj->GetVariable("PSQLoadEpoch"):nullptr;
    return v && v->IsInt() && v->GetSInt()==epoch;
}
bool NeedsDelay(RE::StaticFunctionTag*,RE::TESQuest* q,RE::Actor* a,int kind){
    if(!q || !a || a!=RE::PlayerCharacter::GetSingleton() || !a->Is3DLoaded() || !Valid(kind))return true;
    auto obj=GameplayQuest(q);
    if(!obj)return true;
    if(kind==transformSkin&&skinCue52::allow(q,a))return false;
    for(const auto* name:{"AppearanceEditBusy","IsHenshinchu","AppearanceRecoveryPending","BodySelectionRefreshBusy"}){
        auto* field=AutoField(obj,name);
        if(!field)field=obj->GetVariable(name);
        if(!field || !field->IsBool() || field->GetBool())return true;
    }
    return false;
}
}

namespace appearance22 {
void ResumeSkin501(int owner,int epoch){
    std::array<refresh50::Receipt,3> work;
    {std::scoped_lock g(refresh50::m);work=refresh50::latest;}
    auto* p=RE::PlayerCharacter::GetSingleton();
    for(auto& r:work){
        if(!r.pending||!r.parked||r.owner!=owner||r.epoch!=epoch)continue;
        auto* q=RE::TESForm::LookupByID<RE::TESQuest>(r.quest);
        if(!p||!q||GuardTransformWrite(p,q,nullptr,owner,epoch,false)!=1)continue;
        refresh50::MergeImpl(nullptr,q,p,r.kind,owner,epoch,r.ticket,true);
    }
}
}
