namespace souls37 {
using psq::localization::Display;
constexpr int open=77, less=78, more=79, all=80, accept=81, back=82, quantity=83;
constexpr int xpPerSoul=1000;
constexpr float fraction=.25f;
const char* title(){return Display("吸收龙魂","Absorb souls","ドラゴンソウル吸収","吸收龍魂", "용의 영혼 흡수");}
int available(){
    auto* player=RE::PlayerCharacter::GetSingleton();
    const auto* owner=player?player->AsActorValueOwner():nullptr;
    const float n=owner?owner->GetActorValue(RE::ActorValue::kDragonSouls):0.f;
    return std::isfinite(n)&&n>=1.f?int((std::min)(double(n),double(INT_MAX))):0;
}
void dialog(std::vector<panel46::Op>& ops,int n,int limit,const panel46::Report& r){
    ops={{"header",0,0,1280,86,-1,title(),""}};
    ops.push_back({"head",150,127,980,40,-1,title(),""});
    ops.push_back({"row",150,192,980,36,-1,Display("持有龙魂","Available souls","所持ソウル","持有龍魂", "보유한 용의 영혼"),std::to_string(limit)});
    if(limit>0){
        ops.push_back({"option",150,260,75,36,less,"−",""});
        ops.push_back({"range",241,255,596,46,quantity,Display("吸收数量","Quantity","吸収数","吸收數量", "흡수할 수량"),std::format("{}|{}|1|{}|1|0",n,limit>1?double(n-1)/(limit-1):0.,limit)});
        ops.push_back({"option",853,260,75,36,more,"+",""});
        ops.push_back({"option",945,260,185,36,all,Display("全部","All","すべて","全部", "전체"),""});
    }
    ops.push_back({"row",150,346,980,36,-1,Display("魅魔经验","Succubus experience","サキュバス経験値","魅魔經驗", "서큐버스 경험치"),std::format("+{}",int64_t(n)*xpPerSoul)});
    const float gain=(std::max)(0.f,(std::min)(r.capacity-r.energy,r.capacity*fraction*n));
    ops.push_back({"row",150,401,980,36,-1,Display("可恢复能量","Energy restored","回復エネルギー","可恢復能量", "회복할 에너지"),"+"+panel46::number(gain)});
    ops.push_back({"small",150,466,980,32,-1,Display("每个龙魂提供 1000 经验，恢复能量上限的 25%。","Each soul gives 1,000 XP and restores 25% of maximum energy.","1ソウルで経験値1000と最大エネルギーの25%を回復。","每個龍魂提供 1000 經驗，恢復能量上限的 25%。", "용의 영혼 하나당 경험치 1000을 얻고 최대 에너지의 25%를 회복합니다."),""});
    ops.push_back({"option",682,550,210,40,back,Display("返回","Back","戻る","返回", "뒤로"),""});
    if(n>0)ops.push_back({"option",918,550,212,40,accept,Display("确认吸收","Confirm","吸収する","確認吸收", "흡수 확인"),"","confirm"});
}
// The existing quest owns rank progression and satiety effects. Refresh both after the reward is credited.
class Refresh final : public RE::BSScript::IStackCallbackFunctor {
public:
    RE::FormID owner;int epoch;
    Refresh(RE::FormID id,int load):owner(id),epoch(load){}
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>&)override{}
    void operator()(RE::BSScript::Variable)override{
        SKSE::GetTaskInterface()->AddTask([id=owner,load=epoch]{
            runtime34::Job j;j.quest=RE::TESForm::LookupByID<RE::TESQuest>(id);if(!j.quest)return;
            j.q=GameplayQuest(j.quest);if(!j.q || j.integer("PSQLoadEpoch")!=load)return;
            transform47::Link cb;auto* vm=transform47::VM::GetSingleton();
            if(vm)vm->DispatchMethodCall(j.q,"Satiety",RE::MakeFunctionArguments(0.f),cb);
            std::scoped_lock guard(mutex);
            if(current && current->owner==id){current->report.unlocks.clear();Inspect(j.quest,current->report);current->purchaseChanged=true;}
        });
    }
};
void commit(const std::shared_ptr<Snapshot>& view,int n){
    {
        std::scoped_lock guard(mutex);
        if(n<=0 || current!=view || view->purchase || view->learning)return;
        view->purchase=-1;
    }
    SKSE::GetTaskInterface()->AddTask([view,n]{
        std::scoped_lock guard(mutex);
        if(current!=view)return;
        view->purchase=0;view->purchaseChanged=true;
        auto* player=RE::PlayerCharacter::GetSingleton();auto* vm=transform47::VM::GetSingleton();
        runtime34::Job j;j.quest=RE::TESForm::LookupByID<RE::TESQuest>(view->owner);j.q=j.quest?GameplayQuest(j.quest):nullptr;
        if(!player || !vm || !j.q || !runtime34::Succubus(j) || j.flag("UninstallPrepared") || j.flag("UninstallCleanupBusy") || available()<n){
            view->purchaseMessage=Display("当前无法吸收龙魂","Cannot absorb souls now","現在は吸収できません","目前無法吸收龍魂", "지금은 용의 영혼을 흡수 할 수 없습니다");return;
        }
        auto* xp=j.prop<RE::TESGlobal>("SuccubusEXP");auto* energy=j.prop<RE::TESGlobal>("SuccubusEnergy");
        const float cap=j.field("MaxEnergy").GetFloat();
        if(!xp || !energy || !std::isfinite(xp->value) || !std::isfinite(energy->value) || !std::isfinite(cap) || !(cap>0)){view->purchaseMessage=Display("能量尚未就绪","Energy unavailable","エネルギー未初期化","能量尚未就緒", "에너지는 아직 준비되지 않았다.");return;}
        const float oldXP=xp->value,oldEnergy=energy->value;
        player->AsActorValueOwner()->ModActorValue(RE::ACTOR_VALUE_MODIFIER::kPermanent,RE::ActorValue::kDragonSouls,-float(n));
        xp->value+=float(n)*(xpPerSoul/100.f);
        energy->value=(std::min)(cap,energy->value+cap*fraction*n);
        auto submit=[&]{
            transform47::Link cb;cb.reset(new Refresh(view->owner,j.integer("PSQLoadEpoch")));
            return vm->DispatchMethodCall(j.q,"SuccubusLevelUp",RE::MakeFunctionArguments(0.f),cb);
        };
        if(!submit() && !submit()){
            xp->value=oldXP;energy->value=oldEnergy;
            player->AsActorValueOwner()->ModActorValue(RE::ACTOR_VALUE_MODIFIER::kPermanent,RE::ActorValue::kDragonSouls,float(n));
            view->purchaseMessage=Display("结算失败，龙魂已退回","Could not apply rewards. Souls returned.","精算できなかったため、ソウルを返還しました。","結算失敗，龍魂已退回", "결론이 실패했고, 영혼은 돌아왔다.");
            return;
        }
        view->report.xp=xp->value*100.f;view->report.energy=energy->value;
        psqAudio::accent(0x80A);
        view->purchaseMessage=std::string(title())+" × "+std::to_string(n);
    });
}
}
