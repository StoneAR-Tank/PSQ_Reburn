// One read-only snapshot per cast. A monotonically increasing ticket prevents a
// catalog callback from a previous menu or save from updating the current one.
namespace growth45 {
constexpr char menuName[] = "PSQGrowthOverview";
constexpr std::array keys{"OneHanded","TwoHanded","Marksman","Block","Smithing","HeavyArmor",
    "LightArmor","Pickpocket","Lockpicking","Sneak","Alchemy","Speechcraft","Alteration",
    "Conjuration","Destruction","Illusion","Restoration","Enchanting"};
using String = RE::BSFixedString;
using Value = RE::GFxValue;
struct Snapshot {
    int ticket{}; RE::FormID owner{};
    int purchase{}; bool purchaseChanged{}; std::string purchaseMessage;
    panel46::Report report;
    std::vector<panel46::Trait> traits;
    std::vector<RE::SpellItem*> seen;
    bool requested{}, delivered{}, failed{};
};
std::mutex mutex;
std::shared_ptr<Snapshot> current;
int sequence{};
std::vector<std::string> actions;
#include "TransformPanel47.inc"
#include "TransformView47.inc"
void Reset() {
    transform47::Cancel();
    std::scoped_lock guard(mutex);
    current.reset();
    actions.clear();
}
std::vector<String> SkillKeys(RE::StaticFunctionTag*) { return {keys.begin(),keys.end()}; }
void Close() {
    if (auto* queue=RE::UIMessageQueue::GetSingleton())
        queue->AddMessage(menuName,RE::UI_MESSAGE_TYPE::kHide,nullptr);
}
#include "PanelRead46.inc"
void FinishTraits(RE::StaticFunctionTag*,int ticket,std::vector<String> names,std::vector<String> races,std::vector<int> statuses,int filled) {
    std::scoped_lock guard(mutex);
    if(!current || current->ticket!=ticket || !current->requested || current->delivered)return;
    current->failed=filled<0 || static_cast<size_t>(filled)>(std::min)({names.size(),races.size(),statuses.size()});
    if(!current->failed)for(int i=0;i<filled;++i)
        current->traits.push_back({names[i].c_str(),races[i].c_str(),statuses[i]});
    current->delivered=true;
}
bool RequestTraits(RE::FormID owner,int ticket) {
    auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(owner);
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> cb;
    return quest && vm && vm->DispatchStaticCall("PSQPanelRead","ReadTraits",RE::MakeFunctionArguments(std::move(quest),std::move(ticket)),cb);
}
#include "PanelPurchase59.inc"
#include "PanelMovie46.inc"
class Input final : public RE::BSTEventSink<RE::InputEvent*> {
    RE::BSEventNotifyControl ProcessEvent(RE::InputEvent* const* events,RE::BSTEventSource<RE::InputEvent*>*) override {
        using Result=RE::BSEventNotifyControl;
        auto* ui=RE::UI::GetSingleton();
        if(!events || !ui || !ui->IsMenuOpen(menuName) || ui->IsMenuOpen(RE::Console::MENU_NAME))return Result::kContinue;
        auto* mapping=RE::UserEvents::GetSingleton();
        for(auto* e=*events;e;e=e->next){
            auto* button=e->AsButtonEvent();
            if(!button || !button->IsDown())continue;
            std::string key;
            const auto code=button->GetIDCode();
            if(e->GetDevice()==RE::INPUT_DEVICE::kKeyboard){
                switch(code){case 59:key="help";break;case 1:case 15:key="back";break;case 18:case 28:key="ok";break;
                  case 200:key="up";break;case 208:key="down";break;
                  case 203:case 201:key="left";break;case 205:case 209:key="right";break;}
            }else if(e->GetDevice()==RE::INPUT_DEVICE::kMouse){
                if(code==8)key="left";else if(code==9)key="right";
            }else if(e->GetDevice()==RE::INPUT_DEVICE::kGamepad && mapping){
                auto action=button->QUserEvent();
                if(code==0x8000)key="help";
                else if(action==mapping->accept || code==0x1000)key="ok";
                else if(action==mapping->cancel || code==0x2000)key="back";
                else if(action==mapping->up || code==1)key="up";
                else if(action==mapping->down || code==2)key="down";
                else if(action==mapping->left || code==4)key="left";
                else if(action==mapping->right || code==8)key="right";
            }
            if(!key.empty()){std::scoped_lock guard(mutex);if(current && actions.size()<16)actions.push_back(std::move(key));}
        }
        return Result::kContinue;
    }
};
Input inputSink;
void RegisterMenu(){
    if(auto* ui=RE::UI::GetSingleton(); ui && !ui->menuMap.contains(String(menuName))){
        ui->Register(menuName,[]()->RE::IMenu* {return new Menu();});
        if(auto* input=RE::BSInputDeviceManager::GetSingleton())input->AddEventSink(&inputSink);
    }
}
void Bind(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("Open","PSQPanel46",Open);
    vm->RegisterFunction("FloatKeys","PSQPanel46",FloatKeys);
    vm->RegisterFunction("IntKeys","PSQPanel46",IntKeys);
    vm->RegisterFunction("ActiveCatalog","PSQPanel46",ActiveCatalog);
    vm->RegisterFunction("Catalog","PSQPanel46",Catalog);
    vm->RegisterFunction("EndCatalog","PSQPanel46",EndCatalog);
    transform47::Bind(vm);
    vm->RegisterFunction("SkillKeys","PSQGrowthView",SkillKeys);
    vm->RegisterFunction("Show","PSQGrowthView",Show);
    vm->RegisterFunction("FinishTraits","PSQGrowthView",FinishTraits);
}
}
