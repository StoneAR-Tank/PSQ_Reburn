// One read-only snapshot per cast. A monotonically increasing ticket prevents a
// catalog callback from a previous menu or save from updating the current one.
namespace growth45 {
constexpr char menuName[] = "PSQGrowthOverview";
constexpr std::array keys{"OneHanded","TwoHanded","Marksman","Block","Smithing","HeavyArmor",
    "LightArmor","Pickpocket","Lockpicking","Sneak","Alchemy","Speechcraft","Alteration",
    "Conjuration","Destruction","Illusion","Restoration","Enchanting"};
using String = RE::BSFixedString;
using Value = RE::GFxValue;
using PanelClock=std::chrono::steady_clock;
std::atomic<long long> castTime{};
long long ticks(){return std::chrono::duration_cast<std::chrono::microseconds>(PanelClock::now().time_since_epoch()).count();}
struct CastTiming final:RE::BSTEventSink<RE::TESSpellCastEvent>{
    RE::FormID spell{};
    RE::FormID transform{};
    std::unordered_map<unsigned,int> repeats;
    RE::BSEventNotifyControl ProcessEvent(const RE::TESSpellCastEvent* e,RE::BSTEventSource<RE::TESSpellCastEvent>*) override{
        if(e&&transform&&e->spell==transform&&e->object.get()==RE::PlayerCharacter::GetSingleton())timeline49::signal();
        if(e && spell && e->spell==spell && e->object.get()==RE::PlayerCharacter::GetSingleton())castTime.store(ticks());
        return RE::BSEventNotifyControl::kContinue;
    }
} castTiming;
struct Snapshot {
    long long cast{},ready{};
    int ticket{}; RE::FormID owner{};
    int purchase{}; bool purchaseChanged{}; std::string purchaseMessage;
    bool learning{}, learningChanged{};
    int learningResult{}, learningIndex=-1;
    panel46::Report report;
    std::vector<panel46::Trait> traits;
    std::vector<RE::SpellItem*> seen;
    bool requested{}, delivered{}, failed{};
    bool recordsReady=true, recordsAvailable=true;
};
std::mutex mutex;
std::shared_ptr<Snapshot> current;
struct StoredGrowth {
    std::array<float,4> attributes{};
    std::array<float,18> skills{};
    std::array<int,5> records{};
    float skillTotal{};
    int acquired{};
    void apply(panel46::Report& r) const {
        r.attributes=attributes;r.skills=skills;r.records=records;r.skillTotal=skillTotal;r.acquired=acquired;
    }
};
std::optional<StoredGrowth> lastGrowth;
RE::FormID lastGrowthOwner{};
// Keep the decoded SWF resources across openings. LoadMovie still builds and
// configures a fresh view, so no Flash state or save data survives closing.
RE::GPtr<RE::GFxMovieDef> panelMovieDefinition;
int sequence{};
std::vector<std::string> actions;
// v0.5: set once the movie reports wheel notches itself; button-event wheel is then ignored.
std::atomic<bool> movieWheel{false};
std::atomic<unsigned> keyModifiers{0};
std::atomic<bool> modalInput{false};
#include "TransformPanel47.inc"
#include "PanelHotkeys37.inc"
#include "TransformView47.inc"
void Reset() {
    keyModifiers=0;movieWheel=false;modalInput=false;
    transform47::Cancel();
    RE::GPtr<RE::GFxMovieDef> retiredDefinition;
    {
        std::scoped_lock guard(mutex);
        castTime.store(0);current.reset();lastGrowth.reset();lastGrowthOwner=0;panelKeys::capture=-1;
        actions.clear();
        retiredDefinition = std::move(panelMovieDefinition);
    }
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
#include "PanelSpellTree.inc"
#include "PanelMovie46.inc"
class Input final : public RE::BSTEventSink<RE::InputEvent*> {
    std::unordered_map<unsigned,int> repeats;
    RE::BSEventNotifyControl ProcessEvent(RE::InputEvent* const* events,RE::BSTEventSource<RE::InputEvent*>*) override {
        using Result=RE::BSEventNotifyControl;
        auto* ui=RE::UI::GetSingleton();
        if(!events || !ui || ui->IsMenuOpen(RE::Console::MENU_NAME))return Result::kContinue;
        const bool panel=ui->IsMenuOpen(menuName);
        if(panel){
            const auto self=ui->GetMenu(menuName);
            bool above=false;
            RE::BSSpinLockGuard lock(ui->processMessagesLock);
            for(const auto& layer:ui->menuStack){
                if(layer.get()==self.get()){above=true;continue;}
                if(above && layer && (layer->Modal() || layer->UsesMenuContext()))return Result::kContinue;
            }
        }
        auto* mapping=RE::UserEvents::GetSingleton();
        for(auto* e=*events;e;e=e->next){
            auto* button=e->AsButtonEvent();
            if(!button)continue;
            if(e->GetDevice()==RE::INPUT_DEVICE::kKeyboard){
                const auto sc=button->GetIDCode();
                if(sc==59)continue; // Leave F1 to other input sinks, including during key capture.
                unsigned bit=sc==42 ? 1u : sc==54 ? 2u : sc==29 ? 4u : sc==157 ? 8u : 0u;
                if(bit){
                    if(button->IsUp())keyModifiers.fetch_and(~bit);
                    else keyModifiers.fetch_or(bit);
                }
            }
            const unsigned repeatId=(unsigned(e->GetDevice())<<24)|button->GetIDCode();
            if(button->IsUp()){repeats.erase(repeatId);continue;}
            const bool held=!button->IsDown();
            if(held && (!panel||button->HeldDuration()<.35f))continue;
            std::string key;
            const auto code=button->GetIDCode();
            if(!panel){
                if(e->GetDevice()==RE::INPUT_DEVICE::kKeyboard)panelKeys::press(code);
                continue;
            }
            if(e->GetDevice()==RE::INPUT_DEVICE::kKeyboard && modalInput){
                const char ch=Settings::inputChar(code);
                if(ch || code==156 || code==28 || code==1 || code==15){
                    if(!held){
                        std::scoped_lock guard(mutex);
                        if(current)actions.emplace_back(ch ? std::string("edit")+ch : code==156 || code==28 ? "enterInput":"cancelInput");
                    }
                    continue;
                }
            }
            if(e->GetDevice()==RE::INPUT_DEVICE::kKeyboard && panelKeys::capture>=0){
                if(!held && code>0 && code<256){
                    std::scoped_lock guard(mutex);
                    if(current)actions.emplace_back("bind"+std::to_string(code));
                }
                continue;
            }
            if(e->GetDevice()==RE::INPUT_DEVICE::kKeyboard){
                if(code==44 && (keyModifiers.load()&12u)!=0 && !held)key="undo";
                else if(code==199 && !held)key="homeKey";
                else switch(code){case 1:case 15:key="back";break;case 16:key="prevTab";break;case 18:key="nextTab";break;case 28:key="ok";break;
                  case 200:key="up";break;case 208:key="down";break;
                  case 203:case 201:key="left";break;case 205:case 209:key="right";break;}
            }else if(e->GetDevice()==RE::INPUT_DEVICE::kMouse){
                if((code==1 || code==2) && !held)key=code==1?"rightReset":"middle";
                else if(!movieWheel && code==8)key="wheelUp";else if(!movieWheel && code==9)key="wheelDown";
            }else if(e->GetDevice()==RE::INPUT_DEVICE::kGamepad && mapping){
                auto action=button->QUserEvent();
                if(code==0x100)key="prevTab";else if(code==0x200)key="nextTab";else if(code==0x8000)key="help";
                else if(action==mapping->accept || code==0x1000)key="ok";
                else if(action==mapping->cancel || code==0x2000)key="back";
                else if(action==mapping->up || code==1)key="up";
                else if(action==mapping->down || code==2)key="down";
                else if(action==mapping->left || code==4)key="left";
                else if(action==mapping->right || code==8)key="right";
            }
            if(held){
                if(key!="up"&&key!="down"&&key!="left"&&key!="right")continue;
                int tick=1+int((button->HeldDuration()-.35f)/.08f);
                if(repeats[repeatId]>=tick)continue;
                repeats[repeatId]=tick;
            }
            if(!key.empty()){
                std::scoped_lock guard(mutex);
                // Preserve discrete input. Do not synthesize extra held-key repeats behind a backlog.
                if(current && (!held || actions.size()<16))actions.push_back(std::move(key));
            }
        }
        return Result::kContinue;
    }
};
Input inputSink;
void RegisterMenu(){
    if(auto* ui=RE::UI::GetSingleton(); ui && !ui->menuMap.contains(String(menuName))){
        panelKeys::bindings=panelKeys::read();
        ui->Register(menuName,[]()->RE::IMenu* {return new Menu();});
        if(auto* input=RE::BSInputDeviceManager::GetSingleton())input->AddEventSink(&inputSink);
    }
}
void Bind(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("BeginReport","PSQPanelSnapshot",BeginReport);
    vm->RegisterFunction("FinishReport","PSQPanelSnapshot",FinishReport);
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
