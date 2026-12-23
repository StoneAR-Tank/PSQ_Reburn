bool CanBuy59(RE::StaticFunctionTag*, RE::TESQuest* owner, int choice, int ticket) {
    if(!owner || choice<1 || choice>int(panel46::offers.size()))return false;
    {
        std::scoped_lock lock(mutex);
        if(!current || current->owner!=owner->GetFormID() || current->ticket!=ticket || current->purchase!=choice)return false;
    }
    runtime34::Job j;j.quest=owner;j.q=GameplayQuest(owner);
    if(!j.q)return false;
    
    auto* player=RE::PlayerCharacter::GetSingleton();
    return player && runtime34::Rank(j)>=psq::rules::UnlockRank(10) && runtime34::Succubus(j) &&
           !j.flag("UninstallPrepared") && !j.flag("UninstallCleanupBusy");
}

// Called inside the existing purchase ticket, after reservation of the energy cost.
bool ApplyPool63(RE::StaticFunctionTag* tag,RE::TESQuest* owner,int choice,int ticket){
    if((choice!=4 && choice!=5) || !CanBuy59(tag,owner,choice,ticket))return false;
    auto* player=RE::PlayerCharacter::GetSingleton();
    auto* av=player?player->AsActorValueOwner():nullptr;
    if(!av)return false;
    auto type=choice==4?RE::ActorValue::kHealth:RE::ActorValue::kStamina;
    const float before=av->GetBaseActorValue(type);
    const float after=before+panel46::offers[choice-1].gain;
    if(!std::isfinite(after) || after-before!=panel46::offers[choice-1].gain)return false;
    av->SetActorValue(type,after);
    if(av->GetBaseActorValue(type)==after)return true;
    av->SetActorValue(type,before);
    return false;
}

class PurchaseReply59 final : public RE::BSScript::IStackCallbackFunctor {
    int ticket,choice;std::chrono::steady_clock::time_point sent=std::chrono::steady_clock::now();
    RE::BSTSmartPointer<RE::BSScript::Object> object;
public:
    PurchaseReply59(int t,int c):ticket(t),choice(c){}
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>& o)override{object=o;}
    void operator()(RE::BSScript::Variable result)override{
        SKSE::GetTaskInterface()->AddTask([t=ticket,c=choice,start=sent,v=result.IsInt()?result.GetSInt():0]{
            std::scoped_lock lock(mutex);
            if(!current || current->ticket!=t || current->purchase!=c)return;
            SKSE::log::info("[PSQ-PERF] panel.upgrade ticket={} choice={} result={} requestToReplyMs={:.1f}",t,c,v,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
            current->purchase=0;current->purchaseChanged=true;
            if(v!=c){
                current->purchaseMessage=v==-1?"魅魔能量不足":v==-2?"天赋点已满":v==-3?"负重强化暂不可用":"当前无法强化";
                return;
            }
            current->report.records[c-1]+=panel46::offers[c-1].gain;
            auto* q=RE::TESForm::LookupByID<RE::TESQuest>(current->owner);
            runtime34::Job j;j.quest=q;j.q=q?GameplayQuest(q):nullptr;
            if(j.q)current->report.energy=runtime34::Global(j,"SuccubusEnergy");
            current->purchaseMessage="强化成功";
        });
    }
};
bool StartPurchase59(const std::shared_ptr<Snapshot>& view,int choice){
    {
        std::scoped_lock lock(mutex);
        if(current!=view || view->purchase || view->learning)return false;
        view->purchase=choice;view->purchaseMessage="正在强化…";view->purchaseChanged=true;
    }
    SKSE::GetTaskInterface()->AddTask([t=view->ticket,id=view->owner,choice]{
        auto* q=RE::TESForm::LookupByID<RE::TESQuest>(id);
        auto* vm=transform47::VM::GetSingleton();
        transform47::Link reply;reply.reset(new PurchaseReply59(t,choice));
        if(q && vm && vm->DispatchStaticCall("PSQSettings59","Purchase",RE::MakeFunctionArguments(std::move(q),int(choice),int(t)),reply))return;
        (*reply)(RE::BSScript::Variable{});
    });
    return true;
}

