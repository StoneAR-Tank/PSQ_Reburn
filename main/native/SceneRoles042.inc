namespace sceneRoles42 {
using Tag=RE::StaticFunctionTag;
std::atomic<RE::FormID> claimed{},gear{};
#if !defined(PSQ_TARGET_OSTIM)
std::atomic_uint64_t loadGeneration{};
#endif // PSQ_TARGET_OSTIM
RE::BSScript::Variable* Option(const ScriptObject& script){
    return script?script->GetVariable("PSQPartnerRoles042"):nullptr;
}
bool Enabled(Tag*){
    auto* data=RE::TESDataHandler::GetSingleton();
    auto* quest=data?data->LookupForm<RE::TESQuest>(0xd62,"PSQ PlayerSuccubusQuest.esm"):nullptr;
    auto object=quest?GameplayQuest(quest):nullptr;
    auto* value=Option(object);
    return value && value->IsBool() && value->GetBool();
}
int WantedSlot(Tag*,int sex,int first,int second){
    if(sex<0||sex>1||first==second)return -1;
    const int wanted=1-sex;
    return first==wanted?0:second==wanted?1:-1;
}
bool ClaimStage(Tag*,RE::TESQuest* thread){
    return thread && claimed.exchange(thread->GetFormID())!=thread->GetFormID();
}
bool ClaimGear(Tag*,RE::TESQuest* thread){return thread && gear.exchange(thread->GetFormID())!=thread->GetFormID();}
#if defined(PSQ_TARGET_OSTIM)
// OStim supplies PSQSceneRoles042.Handle as a no-op. PSQOStimBridge invokes
// Enabled and WantedSlot directly; no SexLab listener is installed.
#else // PSQ_TARGET_OSTIM
void Send(RE::TESQuest* thread,int phase){
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> reply;
    if(vm)vm->DispatchStaticCall("PSQSceneRoles042","Handle",RE::MakeFunctionArguments(std::move(thread),std::move(phase)),reply);
}
struct Events final : RE::BSTEventSink<SKSE::ModCallbackEvent>{
    RE::BSEventNotifyControl ProcessEvent(const SKSE::ModCallbackEvent* e,RE::BSTEventSource<SKSE::ModCallbackEvent>*)override{
        if(!e || !e->sender)return RE::BSEventNotifyControl::kContinue;
        int phase=e->eventName=="AnimationStarting"?0:e->eventName=="StageStart"?1:e->eventName=="AnimationEnd"?2:-1;
        if(phase<0)return RE::BSEventNotifyControl::kContinue;
        auto* thread=e->sender->As<RE::TESQuest>();
        if(!thread || !thread->GetFile(0) || _stricmp(thread->GetFile(0)->fileName,"SexLab.esm")!=0)return RE::BSEventNotifyControl::kContinue;
        auto id=thread->GetFormID();
        SKSE::GetTaskInterface()->AddTask([id,phase,generation=loadGeneration.load()]{
            if(generation!=loadGeneration.load())return;
            if(phase!=1){auto old=id;claimed.compare_exchange_strong(old,0);old=id;gear.compare_exchange_strong(old,0);}
            if(phase==1 && claimed==id)return;
            if(!Enabled(nullptr))return;
            if(auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(id))Send(quest,phase);
        });
        return RE::BSEventNotifyControl::kContinue;
    }
} events;
#endif // PSQ_TARGET_OSTIM
const char* Label(){return psq::localization::Display("异性恋模式","Heterosexual mode","異性愛モード","異性戀模式", "이성 역할 자동 선택");}
const char* Help(){return psq::localization::Display("双人互动时，对方为男性则使用女性位，对方为女性则使用男性位并自动装备扶她。","In a two-person scene, take the female role with men or the male role with women. The latter equips the futa attachment.","二人のシーンで男性相手なら女性役、女性相手なら男性役になり、ふたなり装備を自動装着します。","雙人互動時，對方為男性則使用女性位，對方為女性則使用男性位並自動裝備扶她。", "두 사람이 상호 작용할 때, 한 사람은 남자를 위해 여성 자리를 사용하고 다른 한 사람은 여자를 위해 남자를 사용하고 자동으로 그녀를 지원하는 장비를 갖추고 있습니다.");}
}

