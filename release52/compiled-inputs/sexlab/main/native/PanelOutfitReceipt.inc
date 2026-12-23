// The quest still acquires and settles the same guarded edit. Only the menu
// owns the receipt, so there is no Papyrus loop waiting for the native job.
using AppearanceEditClock = appearance22::Clock24;
enum class LiveAppearanceEdit { outfit, breast, height, hips };
const char* BreastScaleReceipt(bool live) {
    return live?"胸部比例已应用。":"胸部比例已保存，当前形态未能刷新，下次变身生效。";
}
void CompleteLiveAppearance(int id, LiveAppearanceEdit kind, int result){
    if(kind==LiveAppearanceEdit::breast){
        edit(id,[&](Result& r){r.message=BreastScaleReceipt(result==1);r.done=true;});
    }else if(kind==LiveAppearanceEdit::height || kind==LiveAppearanceEdit::hips){
        edit(id,[&](Result& r){
            r.error=result!=1 && result!=4;
            r.message=result==1?"比例已应用。":result==4?"比例已保存，当前形态未能刷新。":"未能应用比例。";
            r.done=true;
        });
    }else{
        appearance22::Value accepted;
        accepted.SetBool(result==1);
        Reply(id,true)(std::move(accepted));
    }
}

class AppearanceSettled final : public RE::BSScript::IStackCallbackFunctor {
    int id, result, owner;
    LiveAppearanceEdit kind;
    AppearanceEditClock::time_point started;
    RE::BSTSmartPointer<RE::BSScript::Object> object;
public:
    AppearanceSettled(int request,int status,int operation,LiveAppearanceEdit editType,AppearanceEditClock::time_point start):
        id(request),result(status),owner(operation),kind(editType),started(start){}
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>& o) override {object=o;}
    void operator()(appearance22::Value) override {
        CompleteLiveAppearance(id,kind,result);
        SKSE::log::info("[PSQ-PERF] {}.receipt native owner={} result={} requestToSettleMs={:.1f}",
            kind==LiveAppearanceEdit::outfit?"outfit":kind==LiveAppearanceEdit::breast?"breast":"shape",owner,result,appearance22::Millis24(started));
    }
};

void FinishLiveAppearance(RE::FormID questID,int owner,int epoch,int id,int result,LiveAppearanceEdit kind,AppearanceEditClock::time_point started) {
    auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(questID);
    auto* actor=RE::PlayerCharacter::GetSingleton();
    auto* vm=VM::GetSingleton();
    ScriptObject script;
    if(vm && actor && GuardTransformWrite(actor,quest,nullptr,owner,epoch,true,&script)==1){
        Link reply{new AppearanceSettled(id,result,owner,kind,started)};
        if(vm->DispatchMethodCall(script,"EndAppearanceEdit",RE::MakeFunctionArguments(int(owner)),reply))return;
        SKSE::log::warn("PSQ appearance receipt: quest rejected settlement for owner {}",owner);
    }
    AppearanceSettled(id,-1,owner,kind,started)(appearance22::Value{});
}

class AppearanceEditResult final : public RE::BSScript::IStackCallbackFunctor {
    RE::FormID questID;
    int owner, epoch, id, job;
    LiveAppearanceEdit kind;
    AppearanceEditClock::time_point started;
public:
    AppearanceEditResult(RE::FormID quest,int operation,int load,int request,int ticket,LiveAppearanceEdit editType,AppearanceEditClock::time_point start):
        questID(quest),owner(operation),epoch(load),id(request),job(ticket),kind(editType),started(start){}
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>&) override {}
    void operator()(appearance22::Value) override {
        auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(questID);
        const int result=appearance22::Poll(nullptr,job,quest,owner,epoch);
        FinishLiveAppearance(questID,owner,epoch,id,result,kind,started);
    }
};

class AppearanceAcquired final : public RE::BSScript::IStackCallbackFunctor {
    RE::FormID questID, raceID;
    int part, choice, id;
    LiveAppearanceEdit kind;
    float ratio;
    AppearanceEditClock::time_point started=AppearanceEditClock::now();
    RE::BSTSmartPointer<RE::BSScript::Object> object;
public:
    AppearanceAcquired(RE::FormID quest,RE::FormID race,int slot,int selection,int request,LiveAppearanceEdit editType,float scale):
        questID(quest),raceID(race),part(slot),choice(selection),id(request),kind(editType),ratio(scale){}
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>& o) override {object=o;}
    void operator()(appearance22::Value value) override {
        auto ticket=value.IsArray()&&value.GetArray()?value.Unpack<std::vector<int>>():std::vector<int>{};
        if(ticket.size()!=2 || ticket[0]<=0){
            CompleteLiveAppearance(id,kind,-1);
            return;
        }
        SKSE::GetTaskInterface()->AddTask([questID=questID,raceID=raceID,part=part,choice=choice,id=id,kind=kind,ratio=ratio,
                owner=ticket[0],epoch=ticket[1],started=started]{
            auto* actor=RE::PlayerCharacter::GetSingleton();
            auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(questID);
            if(!actor || !actor->GetRace() || actor->GetRace()->GetFormID()!=raceID || !Valid(nullptr,id)){
                FinishLiveAppearance(questID,owner,epoch,id,-1,kind,started);
                return;
            }
            const auto acquiredMs=appearance22::Millis24(started);
            const auto operation=kind==LiveAppearanceEdit::outfit?appearance22::menuOutfit40:
                kind==LiveAppearanceEdit::breast?appearance22::menuBreastScale04:appearance22::menuBodyScale04;
            const int slot=operation==appearance22::menuBodyScale04?int(kind==LiveAppearanceEdit::hips):part;
            const int job=appearance22::StartJob(nullptr,actor,quest,nullptr,owner,epoch,true,operation,
                false,ratio,{},false,0,{},{},0,true,slot,choice);
            auto editJob=job>=2?appearance22::Find(job):nullptr;
            if(!editJob){
                FinishLiveAppearance(questID,owner,epoch,id,-1,kind,started);
                return;
            }
            if(editJob->diagnostics && kind==LiveAppearanceEdit::outfit)SKSE::log::info("[PSQ-PERF] outfit.receipt acquired owner={} part={} choice={} acquiredMs={:.1f}",
                owner,part,choice,acquiredMs);
            Link receipt{new AppearanceEditResult(questID,owner,epoch,id,job,kind,started)};
            if(editJob->status==2)editJob->observers.push_back(receipt);
            else (*receipt)(appearance22::Value{});
        });
    }
};

bool StartLiveAppearance(RE::TESQuest* quest,int id,LiveAppearanceEdit kind,int part=-1,int choice=0,float ratio=0.f){
    if(!quest)return false;
    auto script=GameplayQuest(quest);
    auto* transformed=script?AutoField(script,"IsHenshined"):nullptr;
    auto* actor=RE::PlayerCharacter::GetSingleton();
    auto* race=actor?actor->GetRace():nullptr;
    auto* vm=VM::GetSingleton();
    if(!transformed || !transformed->IsBool() || (!transformed->GetBool() && part!=5) || !race || !vm)return false;
    Link acquired{new AppearanceAcquired(quest->GetFormID(),race->GetFormID(),part,choice,id,kind,ratio)};
    return vm->DispatchMethodCall(script,"AcquireAppearanceEditTicket",RE::MakeFunctionArguments(),acquired);
}

bool StartLiveOutfit(RE::TESQuest* quest,int part,int choice,int id){
    // Original wardrobe, older catalogs and the WeiLong bundle retain the
    // compatibility route. This route covers normal live outfit selections.
    if(choice<0 || choice>8 || outfitPlanner28::MissingPart42(choice,part) ||
        menu40::Check(nullptr,quest,part,choice)!=1)return false;
    return StartLiveAppearance(quest,id,LiveAppearanceEdit::outfit,part,choice);
}
