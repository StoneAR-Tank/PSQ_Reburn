namespace panelKeys {
using psq::localization::Display;
constexpr std::array<unsigned,4> spells{0xCBF1,0x1241,0xCBF0,0x0DDB};
constexpr char file[]="Data/SKSE/Plugins/PSQ/PanelHotkeys.txt";
std::atomic<int> capture{-1};
constexpr int count=static_cast<int>(spells.size());
using Keys=std::array<unsigned,count>;
Keys read(){
    Keys keys{};std::ifstream in(file);
    for(auto& k:keys)if(!(in>>k)||k>=256)k=0;
    return keys;
}
Keys bindings;
const char* title(){return Display("热键","Hotkeys","ホットキー","熱鍵", "단축키");}
const char* label(int i){
    if(i==0)return Display("夜视","Night vision","暗視","夜視", "야간 시야");
    if(i==1)return Display("变身／解除变身","Transform / revert","変身／解除","變身／解除變身", "변형 / 해제 변형");
    if(i==3)return Display("生成扶她（自身）","Futa form (self)","ふたなり化（自分）","生成扶她（自身）", "자신을 돕기 위해서(자신을 위해서)");
    return Display("消化精液","Digest semen","精液を消化","消化精液", "정액을 섭취하는");
}
std::string name(int i){
    if(capture==i)return Display("请按键…","Press a key…","キーを押す…","請按鍵…", "키를 눌러 주세요...");
    if(!bindings[i])return Display("未绑定","Unbound","未設定","未綁定", "묶여 있지 않음");
    auto s=SKSE::InputMap::GetKeyboardKeyName(bindings[i]);
    return s.empty()?std::format("Key {}",bindings[i]):s;
}
std::string assign(int i,unsigned code){
    if(code==1)return {};
    if(code==211)code=0;
    for(int j=0;j<count;++j)if(j!=i&&code&&bindings[j]==code)
        return Display("此键已用于另一项能力。","Already bound to another power.","別の能力に割り当て済みです。","此鍵已用於另一項能力。", "이 키는 다른 능력에 사용되었습니다.");
    auto next=bindings;next[i]=code;
    std::ofstream out(file);
    for(int j=0;j<count;++j)out<<next[j]<<(j+1==count?'\n':' ');
    out.close();
    if(!out)return Display("按键保存失败。","Could not save binding.","設定を保存できません。","按鍵儲存失敗。", "실패를 저장하는 키를 누릅니다.");
    bindings=next;return {};
}
void notify(const char* message){
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> reply;
    if(vm)vm->DispatchStaticCall("Debug","Notification",RE::MakeFunctionArguments(RE::BSFixedString(message)),reply);
}
void press(unsigned code){
    if(!code)return;
    auto found=std::find(bindings.begin(),bindings.end(),code);if(found==bindings.end())return;
    auto* ui=RE::UI::GetSingleton();auto* p=RE::PlayerCharacter::GetSingleton();
    if(!p||p->IsDead()||ui->GameIsPaused()||ui->IsModalMenuOpen()||ui->IsApplicationMenuOpen()||
       !ui->IsMenuOpen(RE::HUDMenu::MENU_NAME)||ui->IsMenuOpen(RE::DialogueMenu::MENU_NAME))return;
    auto* data=RE::TESDataHandler::GetSingleton();
    auto* spell=data?data->LookupForm<RE::SpellItem>(spells[found-bindings.begin()],"PSQ PlayerSuccubusQuest.esm"):nullptr;
    const auto action=found-bindings.begin();
    if(!spell || !p->HasSpell(spell)){
        if(action==2)notify(Display("当前未获得消化能力。","Digestion is unavailable for this character.","現在、消化能力を使用できません。","目前未獲得消化能力。", "현재는 소화 능력이 없습니다."));
        return;
    }
    if(action==0 || action==2){
        auto* quest=data->LookupForm<RE::TESQuest>(0xd62,"PSQ PlayerSuccubusQuest.esm");
        auto object=quest?GameplayQuest(quest):nullptr;
        if(action==2 && object){
            runtime34::Job job;job.quest=quest;job.q=object;
            if(runtime34::DigestionMode(job)==0){
                notify(Display("当前为仅自动消化。请在进食与消化中启用主动消化。","Automatic digestion only. Enable active digestion in Feeding and digestion.","自動消化のみです。食事と消化の設定で手動消化を有効にしてください。","目前為僅自動消化。請在進食與消化中啟用主動消化。", "현재는 자동 소화에만 적용됩니다.음식과 소화에서 활성 소화를 활성화하십시오."));
                return;
            }
        }
        auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
        RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> cb;
        const bool queued=object && vm && vm->DispatchMethodCall(object,"PSQActivateUtilityPower",RE::MakeFunctionArguments(int(action==2?1:2)),cb);
        SKSE::log::info("PSQ {} hotkey code={} submitted={}",action==2?"digestion":"night vision",code,queued);
        if(action==2 && !queued)notify(Display("消化请求未能启动。","Could not start digestion.","消化を開始できませんでした。","消化請求未能啟動。", "소화 요청이 시작되지 않았습니다."));
        return;
    }
    if(auto* caster=p->GetMagicCaster(RE::MagicSystem::CastingSource::kInstant))
        caster->CastSpellImmediate(spell,false,p,1.f,false,0.f,p);
}
}
