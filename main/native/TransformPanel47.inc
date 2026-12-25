namespace transform47 {
using Tag=RE::StaticFunctionTag;
using VM=RE::BSScript::Internal::VirtualMachine;
using Link=RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor>;
struct Route {const char *key,*open,*commit,*info;};
constexpr Route routes[]={
#include "PanelRoutes47.inc"
,
#include "PanelRoutes48.inc"
,
#include "PanelRoutes57.inc"
};
const Route* route(const std::string& key) {
    for(const auto& r:routes)if(key==r.key)return &r;return nullptr;
}
std::string translate(std::string s){
    if(s.empty()||s[0]!='$')return s;
    static const std::unordered_map<std::string,std::string> strings={
#include "PanelStrings47.inc"
    };
    if(auto it=strings.find(s);it!=strings.end())return it->second;
    if(s=="$None"||s=="$OFF")return "关闭";
    if(s=="$ON")return "开启";
    return s;
}
struct Row {std::string key,kind,label,value;int flags;int slot=-1;RE::FormID owner=0;std::string member;int settingsCategory=-1;std::optional<double> sliderValue;std::optional<bool> toggleState;};
struct Dialog {std::vector<std::string> options;std::vector<int> sources; RE::FormID outfitRace{}; double start{},def{},step=1,low{},high=100;};
enum class Task {draw,open,commit,info};
#include "PanelRoster50.inc"
struct Result {
    std::optional<bool> toggleValue;
    bool summaryOnly=false;
    std::chrono::steady_clock::time_point drawRequested=std::chrono::steady_clock::now();
    int ticket{};Task task{};std::string key,message;std::vector<Row> rows;Dialog dialog;bool done{},error{},confirmed{}; int slot=-1; RE::FormID owner=0; std::string member;
};
std::shared_ptr<Result> active;
std::mutex guard;
int serial=int(std::chrono::steady_clock::now().time_since_epoch().count()&0x3fffffff);
void Cancel(int id=0){std::scoped_lock l(guard);if(!id||(active&&active->ticket==id))active.reset();}
bool IsDrawing(int id) {
    std::scoped_lock lock(guard);
    return active && active->ticket==id && active->task==Task::draw;
}
template<class F> void edit(int id,F fn) {
    std::scoped_lock l(guard);if(active&&active->ticket==id&&!active->done)fn(*active);
}
bool Valid(Tag*,int id){std::scoped_lock l(guard);return active&&active->ticket==id&&!active->done;}
String Key(Tag*,int id){String s;edit(id,[&](auto& r){s=r.key.c_str();});return s;}
void Member(Tag*,int id,int slot,RE::Actor* actor){
    edit(id,[&](auto& r){if(r.task!=Task::draw)return;
        r.slot=slot;r.owner=actor?actor->GetFormID():0;
        r.member.clear();
    });
}
int ExpectedSlot(Tag*,int id){int slot=-1;edit(id,[&](auto& r){slot=r.slot;});return slot;}
bool Matches(Tag*,int id,RE::Actor* actor){
    bool valid=false;edit(id,[&](auto& r){valid=actor&&r.owner&&r.owner==actor->GetFormID();
        if(!valid){r.error=true;r.message=roster50::changed();}});return valid;
}
bool Message(Tag*,int id,String msg){
    bool accept=false;edit(id,[&](auto& r){
        accept=r.confirmed&&r.task==Task::commit&&r.owner&&r.key.starts_with("ThrallRelease")&&msg=="$PSQ_ThrallReleaseConfirm";
        if(!accept)r.message=translate(msg.c_str());
    });return accept;
}
void Info(Tag*,int id,String msg){Message(nullptr,id,msg);}
void row(int id,String key,String label,std::string value,int flags,std::string kind,
         std::optional<double> sliderValue={},std::optional<bool> toggleState={}){
    edit(id,[&](auto& r){if(r.task!=Task::draw)return;
        std::string name=translate(label.c_str());value=translate(value);
        if(key=="SetHairColor")name="采用当前发色";else if(key=="SetSkinColor")name="采用当前肤色";
        if(name.empty()){name=value;value.clear();}
        if(r.slot>=0 && key=="Header" && r.member.empty())r.member=name;
        r.rows.push_back({key.c_str(),kind,name,value,flags,r.slot,r.owner,r.member});
        r.rows.back().sliderValue=sliderValue;
        if(r.rows.back().kind=="toggle"){
            // Older Papyrus row messages carry a legacy value token rather than a Boolean.
            const auto& v=r.rows.back().value;
            r.rows.back().toggleState=toggleState.value_or(v=="开启" || v=="On" || v=="開啟" || v=="オン");
        }
    });
}
void TextRow(Tag*,int id,String key,String label,String value,int flags,String kind){
    // Papyrus identifiers and interned strings can arrive with engine-selected casing.
    std::string type=kind.c_str();
    for(auto& ch:type)if(ch>='A' && ch<='Z')ch=char(ch-'A'+'a');
    row(id,key,label,value.c_str(),flags,std::move(type));
}
void ToggleRow(Tag*,int id,String key,String label,bool value,int flags){
    row(id,key,label,value?"$PSQPanel_On":"$PSQPanel_Off",flags,"toggle",{},value);
}
void ColorRow(Tag*,int id,String key,String label,int value,int flags){char hex[12];snprintf(hex,sizeof(hex),"#%06X",value&0xFFFFFF);row(id,key,label,hex,flags,"color");}
void SliderRow(Tag*,int id,String key,String label,float value,String format,int flags){
    row(id,key,label,panel46::sliderValueText(key.c_str(),value,std::string_view(format.c_str()).find('%')!=std::string_view::npos),flags,"slider",value);
}
void Choices(Tag*,int id,std::vector<String> choices){edit(id,[&](auto& r){r.dialog.options.clear();for(auto& x:choices)r.dialog.options.push_back(translate(x.c_str()));});}
void number(int id,String field,double v){edit(id,[&](auto& r){
    if(field=="step")r.dialog.step=v;else if(field=="start")r.dialog.start=v;else r.dialog.def=v;
});}
void DialogInt(Tag*,int id,String field,int value){number(id,field,value);}
void DialogFloat(Tag*,int id,String field,float value){number(id,field,value);}
void Range(Tag*,int id,float a,float b){edit(id,[&](auto& r){r.dialog.low=a;r.dialog.high=b;});}
#include "PanelSnapshot50.inc"
#include "WeiLongPanel.inc"
#include "TransformDraw51.inc"
class Reply final : public RE::BSScript::IStackCallbackFunctor {
    int id;RE::BSTSmartPointer<RE::BSScript::Object> object;
public:
    bool checkResult; explicit Reply(int n,bool check=false):id(n),checkResult(check){}
    void operator()(RE::BSScript::Variable value) override {edit(id,[&](auto& r){
        if(checkResult && (!value.IsBool() || !value.GetBool())){r.error=true;r.message=translate("$PSQ_OutfitUnavailable");}
        r.done=true;
    });}
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>& obj) override {object=obj;}
};

// Barrier callbacks retain values and form IDs, never UI nodes or the caller's job.
struct Snapshot18 final : RE::BSScript::IStackCallbackFunctor{
    using Batch=appearance22::TideBatch;
    int id;
    std::string key;
    std::array<RE::FormID,4> actors{};
    RE::BSTSmartPointer<RE::BSScript::Object> bound;
    std::weak_ptr<Batch::Results> results;
    Snapshot18(int i,std::string k):id(i),key(std::move(k)){}
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>& obj)override{bound=obj;}
    static String label(int index){
        if(index<=0)return String("$PSQ_EyeNoChange");
        std::ifstream input("Data/SKSE/Plugins/StorageUtilData/PSQ/EyeMaterials.json",std::ios::binary);
        const auto root=nlohmann::json::parse(input);
        auto& list=root.at("stringList");
        for(auto k:{"displaynames","names"})if(list.contains(k)&&list.at(k).size()>=unsigned(index))
            return String(list.at(k).at(index-1).get<std::string>());
        throw std::runtime_error("external eye");
    }
    void operator()(RE::BSScript::Variable)override{
        auto r=results.lock();
        SKSE::GetTaskInterface()->AddTask([r,id=id,key=key,actors=actors]{
            if(!Valid(nullptr,id))return;
            auto* q=weilong::form<RE::TESQuest>(0xd62);
            snapshot50::Job j;
            bool done=false;
            if(r&&!r->failed&&snapshot50::job(j,q,id))try{
                auto& v=r->values;
                if(key=="RosterMembers"){
                    std::vector<RE::Actor*> members(4);
                    std::vector<String> tattoos(4),eyes(4);
                    std::vector<float> joined(4);
                    auto* holder=weilong::form<RE::TESQuest>(41485);
                    if(!holder)throw std::runtime_error("holder");
                    unsigned pos=0;
                    constexpr std::array names{"$PSQ_ThrallTattooChoose","淫纹01_肉壶","淫纹02_恶魔","淫纹03_便器","淫纹04_欲望","淫纹05_公主","淫纹06_榨取","淫纹07_雌豚","淫纹08_恶堕"};
                    for(int i=0;i<4;++i){
                        auto* a=members[i]=ThrallAt(holder,i);
                        if((a?a->GetFormID():0)!=actors[i])throw std::runtime_error("alias");
                        if(!a)continue;
                        if(!v[pos].IsInt()||!v[pos+1].IsInt()||!v[pos+2].IsFloat())throw std::runtime_error("receipt");
                        int n=v[pos++].GetSInt();
                        tattoos[i]=n>=9&&n<=18?String(std::format("$PSQ_RankTattoo{}",n-8)):String(names[n>0&&n<9?n:0]);
                        eyes[i]=label(v[pos++].GetSInt());joined[i]=v[pos++].GetFloat();
                    }
                    bool po3=external33::PluginVersion(nullptr,"powerofthree's Papyrus Extender")>=0||external33::PluginVersion(nullptr,"po3_PapyrusExtender")>=0;
                    done=snapshot50::Thralls(nullptr,id,q,members,tattoos,eyes,joined,{0,0,int(external33::HasNiOverride(nullptr)),int(po3)});
                }else if(key=="Look"){
                    if(v[0].IsString()&&v[0].GetString().empty()&&v[1].IsBool()){
                        String eye;if(j.flag("HenshinEyes"))eye=label(j.integer("SuccubusEyeMaterialSelection"));
                        done=transform51::Transform(nullptr,id,q,String("保留当前皮肤"),v[1].GetBool(),false,{},eye);
                    }
                }else if(v[0].IsInt()){
                    String name;
                    if(j.flag("HenshinWings")&&j.integer("AWUWingID")>0){
                        if(!v[1].IsString()||!v[2].IsInt()||v[2].GetSInt()!=j.integer("AWUWingID"))throw std::runtime_error("wing");
                        name=String(v[1].GetString());
                    }
                    done=transform51::Transform(nullptr,id,q,{},false,v[0].GetSInt()==1,name,{});
                }
            }catch(const std::exception&){}
            if(done){edit(id,[](Result& out){out.done=true;});return;}
            auto* vm=VM::GetSingleton();auto* menu=weilong::form<RE::TESQuest>(0xd63);
            auto* policy=vm?vm->GetObjectHandlePolicy():nullptr;
            if(policy&&menu){
                Link cb{new Reply(id)};
                if(vm->DispatchMethodCall(policy->GetHandleForObject(menu->GetFormType(),menu),"PlayerSuccubusMenu",
                    key=="RosterMembers"?"Panel50_Thralls":"Panel51_Transform",RE::MakeFunctionArguments(int(id)),cb))return;
            }
            edit(id,[](Result& out){out.error=out.done=true;});
        });
    }
    static bool start(int id,const std::string& key){
        snapshot50::Job j;
        if(!snapshot50::job(j,weilong::form<RE::TESQuest>(0xd62),id))return false;
        Batch b;
        auto* s=new Snapshot18(id,key);Link cb{s};s->results=b.receipts;
        auto* owner=static_cast<RE::TESForm*>(j.quest);
        if(key=="RosterMembers"){
            auto* holder=weilong::form<RE::TESQuest>(41485);if(!holder)return false;
            for(int i=0;i<4;++i)if(auto* a=ThrallAt(holder,i)){
                s->actors[i]=a->GetFormID();auto* f=static_cast<RE::TESForm*>(a);
                for(auto k:{"PSQ_ThrallTattooSelection","PSQ_ThrallEyeSelection"})b.add(j.global("StorageUtil","GetIntValue",f,String(k),0));
                b.add(j.global("StorageUtil","GetFloatValue",f,String("PSQ_ThrallJoinedDay"),0.f));
            }
        }else if(key=="Look"){
            b.add(j.global("StorageUtil","GetStringValue",owner,String("PSQ_BCNGTransformSkin"),String("")));
            b.add(j.method(j.q,"HasBCNGSkinAPI"));
        }else{
            b.add(j.global("StorageUtil","GetIntValue",owner,String("PSQ_HideOriginalAccessories"),1));
            int wing=j.integer("AWUWingID");
            if(j.flag("HenshinWings")&&wing>0){
                b.receipts->values[2].SetSInt(wing);
                b.add(j.method(j.q,"GetAWUWingName",wing));
            }
        }
        return !b.empty()&&b.issue(j).submit(cb);
    }
};

static const char* BodyReadMessage(unsigned reason){
 switch(reason){
#if defined(PSQ_PROVIDER_OBSKIN)
case 0: case 1: case 2: return psq::localization::Display("请启用 OBody NG 5.3.2、OSkin NG 1.3.0 或更新版本，并检查 PSQ 外观分支。","Enable OBody NG 5.3.2+ and OSkin NG 1.3.0+. Check the PSQ appearance provider.","OBody NG 5.3.2+ / OSkin NG 1.3.0+ を確認してください。","請確認 OBody NG 5.3.2+ 與 OSkin NG 1.3.0+ 已啟用。","OBody NG 5.3.2+ / OSkin NG 1.3.0+ 확인");
case 3: case 4: return psq::localization::Display("未读取到可用身形，请检查 OBody 的角色预设列表。","No presets available. Check the OBody preset list.","OBody プリセットを確認してください。","請確認 OBody 的預設清單。","OBody 프리셋 확인");
#else // PSQ_PROVIDER_OBSKIN
case 0: return psq::localization::Display("Body Change NG 未加载。请确认已在 MO2 启用。","Body Change NG is not loaded. Enable it in MO2.","Body Change NG が読み込まれていません。MO2 で有効にしてください。","Body Change NG 未載入。請確認已在 MO2 啟用。", "Body Change NG가 로드되지 않았습니다. MO2에서 활성화하세요.");
case 1: return psq::localization::Display("无法连接 Body Change。请确认 PSQ 安装时选择了 Body Change 兼容选项，并检查 DLL 的覆盖顺序。","Cannot connect to Body Change. Select the PSQ compatibility option and check which mod supplies its DLL.","Body Change に接続できません。PSQ の互換オプションと DLL の優先順位を確認してください。","無法連接 Body Change。請確認已選 PSQ 相容選項，並檢查 DLL 的覆蓋順序。", "Body Change에 연결할 수 없습니다. PSQ 호환 옵션과 DLL 우선순위를 확인하세요.");
case 2: return psq::localization::Display("Body Change 尚未就绪。请在 F7 打开身形页，再重新打开此列表。","Body Change is not ready. Open the body tab in F7, then reopen this list.","Body Change の準備ができていません。F7 の体型タブを開いてから一覧を開き直してください。","Body Change 尚未就緒。請在 F7 開啟身形頁，再重新開啟此清單。", "Body Change가 아직 준비되지 않았습니다. F7에서 체형 탭을 연 뒤 목록을 다시 여세요.");
case 3: return psq::localization::Display("无法读取当前角色的身形预设。请检查 Body Change 兼容选项后重新打开列表。","Could not read this character’s presets. Check the Body Change compatibility option and reopen the list.","現在のキャラクターのプリセットを読み込めません。互換オプションを確認してください。","無法讀取目前角色的身形預設。請檢查 Body Change 相容選項後重新開啟清單。", "현재 캐릭터의 프리셋을 읽을 수 없습니다. 호환 옵션을 확인하고 다시 여세요.");
case 4: return psq::localization::Display("Body Change 为当前角色返回了空列表。请在 F7 身形页确认此角色有可用预设。","Body Change returned no presets for this character. Check the body tab in F7.","現在のキャラクターのプリセットは 0 件です。F7 の体型タブを確認してください。","Body Change 為目前角色傳回空清單。請在 F7 身形頁確認可用預設。", "현재 캐릭터의 프리셋이 없습니다. F7 체형 탭을 확인하세요.");
#endif // PSQ_PROVIDER_OBSKIN
} return "";
}

void BodyReadFailed(int id,unsigned reason){
    edit(id,[&](Result& r){r.done=true;r.dialog.options.clear();r.message=BodyReadMessage(reason);});
}
class BodyListRead final : public RE::BSScript::IStackCallbackFunctor {
public:
    int ticket; bool reading;
    RE::BSTSmartPointer<RE::BSScript::Object> object;
    BodyListRead(int id,bool ids):ticket(id),reading(ids){}
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>& obj) override {object=obj;}
    void operator()(RE::BSScript::Variable value) override {
        auto* tasks=SKSE::GetTaskInterface();
        if(!tasks){BodyReadFailed(ticket,3);return;}
        tasks->AddTask([id=ticket,ids=reading,value]() mutable {
            if(!Valid(nullptr,id))return;
            auto* vm=VM::GetSingleton();
            auto* player=RE::PlayerCharacter::GetSingleton();
            if(!vm || !player){BodyReadFailed(id,3);return;}
            Link cb;
            if(!ids){
                if(!value.IsBool()){BodyReadFailed(id,1);return;}
                if(!value.GetBool()){BodyReadFailed(id,2);return;}
                cb.reset(new BodyListRead(id,true));
#if defined(PSQ_PROVIDER_OBSKIN)
                if(!vm->DispatchStaticCall("PSQOSkinRelay","GetPresetIds",RE::MakeFunctionArguments(static_cast<RE::Actor*>(player)),cb))BodyReadFailed(id,3);
#else // PSQ_PROVIDER_OBSKIN
                if(!vm->DispatchStaticCall("BCNGPSQBridge","GetPresetIds",RE::MakeFunctionArguments(static_cast<RE::Actor*>(player)),cb))BodyReadFailed(id,3);
#endif // PSQ_PROVIDER_OBSKIN
                return;
            }
            if(!value.IsArray() || !value.GetArray()){BodyReadFailed(id,3);return;}
            if(!value.GetArray()->size()){BodyReadFailed(id,4);return;}
            auto script=GameplayQuest(weilong::form<RE::TESQuest>(0xd62));
            auto* menu=weilong::form<RE::TESQuest>(0xd63);
            auto* catalog=script?script->GetVariable("BCNGBodyPresetIds"):nullptr;
            auto* ready=script?script->GetVariable("TransformBodyCatalogReady"):nullptr;
            auto* policy=vm->GetObjectHandlePolicy();
            if(!menu || !catalog || !ready || !policy){BodyReadFailed(id,3);return;}
            *catalog=value;ready->SetBool(true);
            auto handle=policy->GetHandleForObject(menu->GetFormType(),menu);
            cb.reset(new Reply(id));
            if(!vm->DispatchMethodCall(handle,"PlayerSuccubusMenu","Panel47_onoptionmenuopen",RE::MakeFunctionArguments(int(id),701),cb))BodyReadFailed(id,3);
        });
    }
};

#include "PanelOutfitReceipt.inc"
#include "ScarletGearRows.inc"
#include "ScarletInk.inc"

int send(Task task,const Row& row,double val=0,int tab=1,bool confirmed=false){
    const auto* dispatch=task==Task::draw?nullptr:route(row.key);
    const char* legacyDraw=tab==2?"Panel48_onpagereset":tab==3?"Panel48_drawsuccubusthrallpage":"Panel47_onpagereset";
    const char* name=task==Task::draw?(tab==5?"Panel57_Shape":tab==4?"Panel57_Other":tab==2?"Panel50_Drain":tab==3?"Panel50_Thralls":"Panel51_Transform"):!dispatch?"":task==Task::open?dispatch->open:task==Task::commit?dispatch->commit:dispatch->info;
    auto request=std::make_shared<Result>();
    {std::scoped_lock l(guard);
     serial=serial==INT_MAX?1:serial+1;request->ticket=serial;request->key=row.key;request->task=task;request->confirmed=confirmed;if(task!=Task::draw){request->slot=row.slot;request->owner=row.owner;}active=request;}
    int id=request->ticket;
    auto* tasks=SKSE::GetTaskInterface();
    if(!tasks || !std::isfinite(val)){
        edit(id,[](Result& r){r.done=r.error=true;});
        return id;
    }
    tasks->AddTask([=]{
        if(!Valid(nullptr,id))return;
        auto* d=RE::TESDataHandler::GetSingleton();auto* vm=VM::GetSingleton();
        auto* q=d?d->LookupForm<RE::TESQuest>(0xD63,"PSQ PlayerSuccubusQuest.esm"):nullptr;
        if(task==Task::commit && (row.key=="Scale50:0" || row.key=="Scale50:1")){
            // Keep the legacy, independently selected equipment for each form. A
            // deliberate size edit writes both scale stores; merely opening never does.
            auto* quest=weilong::form<RE::TESQuest>(0xd62);
            auto script=quest?GameplayQuest(quest):nullptr;
            bool lower=row.key.back()=='1';
            auto* size=script?AutoField(script,lower?"SuccubusScrotum":"SuccubusGenitals"):nullptr;
            auto* gate=script?AutoField(script,lower?"EnableScrotumChangeSuccubus":"EnableGenitalsChangeSuccubus"):nullptr;
            if(vm && script && size && gate && size->IsFloat() && gate->IsBool() && std::isfinite(val)){
                const float oldValue=size->GetFloat();const bool oldEnabled=gate->GetBool();
                bool enabled=val>=0;
                float setting=enabled?MenuFutaSize(nullptr,quest,1,lower,float(val)):1.f;
                if(!enabled)gate->SetBool(false);
                Link cb;cb.reset(new Reply(id));
                // The original human-form setter also submits the one refresh ticket.
                if(setting>0 && vm->DispatchMethodCall(script,"SetTRXFutaSize",
                    RE::MakeFunctionArguments(false,bool(lower),float(setting)),cb))return;
                size->SetFloat(oldValue);gate->SetBool(oldEnabled);
            }
            edit(id,[](Result& r){r.error=r.done=true;r.message="尺寸未能应用，已恢复原值。";});return;
        }
        if((task==Task::draw && row.key=="Tattoo") || row.key.starts_with("Ink:")){
            ink50::handle(id,task,row,val);return;
        }
        if(row.key.starts_with("SG:")){
            Dialog options;
            bool ok=task==Task::info || (task==Task::open && gear50::dialog(row,options));
            edit(id,[&](Result& r){
                if(task==Task::info)r.message="耳饰互斥。预设保留恶魔角与眼罩。清空头饰会一并移除眼罩。";
                else if(ok)r.dialog=std::move(options);
                else r.message="装备或身形已变化，请重新选择。";
                r.error=!ok;r.done=true;
            });return;
        }
        if(task==Task::open && row.key=="BodySelection"){
            if(!external33::ExternalBodyInstalled(nullptr)){BodyReadFailed(id,0);return;}
            if(!external33::BodyCandidate(nullptr) || !vm){BodyReadFailed(id,1);return;}
            Link cb;cb.reset(new BodyListRead(id,false));
#if defined(PSQ_PROVIDER_OBSKIN)
            if(!vm->DispatchStaticCall("PSQOSkinRelay","IsReady",RE::MakeFunctionArguments(),cb))BodyReadFailed(id,1);
#else // PSQ_PROVIDER_OBSKIN
            if(!vm->DispatchStaticCall("BCNGPSQBridge","IsReady",RE::MakeFunctionArguments(),cb))BodyReadFailed(id,1);
#endif // PSQ_PROVIDER_OBSKIN
            return;
        }
        if(task==Task::commit && (row.key=="InkRefresh" || row.key=="InkRepair" || row.key=="TattooTransformOnly" || row.key=="DragonbornSuccubusTattoo" ||
           row.key=="HenshinTattoo" || row.key=="EnableBodyPaintTintChangeSatiation" ||
           row.key=="EnableBodyPaintAlphaChangeSatiation" || row.key=="EnableBodyPaintGlowTintChangeSatiation" ||
           row.key=="EnableBodyPaintGlowAlphaChangeSatiation")){
            auto* quest=weilong::form<RE::TESQuest>(0xd62);
            appearance22::Job state;
            state.quest=quest;
            if(quest)state.q=GameplayQuest(quest);
            bool ok=state.q && external33::HasNiOverride(nullptr)
                && !state.flag("UninstallPrepared") && !state.flag("UninstallCleanupBusy");
            bool enabled=false;
            if(ok && row.key=="TattooTransformOnly"){
                enabled=!tattooVisibility42::transformOnly.load();
                tattooVisibility42::transformOnly=enabled;
            }else if(ok && row.key!="InkRefresh" && row.key!="InkRepair"){
                auto* field=AutoField(state.q,row.key=="DragonbornSuccubusTattoo"?"EnableDragonbornSuccubusTattoo":row.key.c_str());
                ok=field && field->IsBool();
                if(ok){enabled=!field->GetBool();field->SetBool(enabled);}
            }
            if(ok){
                if(row.key=="InkRepair")appearance22::inkCycle.repair();
                else appearance22::Invalidate(state);
                appearance22::QueueSatietyPaint(nullptr,quest);
            }
            edit(id,[&](Result& r){r.done=true;r.error=!ok;if(ok && row.key!="InkRefresh" && row.key!="InkRepair")r.toggleValue=enabled;});
            return;
        }
        if(task==Task::info && row.key=="TattooTransformOnly"){
            edit(id,[&](Result& r){r.done=true;r.message=translate("$PSQ_TattooTransformOnlyInfo");});
            return;
        }
        if(tab==2 && task==Task::commit && (row.key=="AlchemyClaim" || row.key=="AlchemyCraft" ||
           row.key=="AutoExtractSemenPotion" || row.key=="ExtractSemenPotion")){
            auto state=potion42::Read();
            bool ok=state.enabled;
            std::string receipt;
            if(ok && row.key=="AlchemyClaim"){
                const int n=potion42::dispense(state,false);
                ok=n>0;
                if(ok)receipt=psq::paneltext::Format("已领取精液药剂 ×{}",n);
            }else if(ok && row.key=="AlchemyCraft"){
                const int n=std::isfinite(val) && val>=1 && val<=INT_MAX?potion42::Craft(state,row.slot,int(val)):0;
                ok=n>0;
                if(ok)receipt=psq::paneltext::Format("已合成 ×{}",n);
            }else if(ok){
                auto* option=AutoField(state.script,row.key.c_str());
                ok=option && option->IsBool() && (row.key=="AutoExtractSemenPotion" || !state.autoMode);
                if(ok){
                    const bool enabled=!option->GetBool();
                    option->SetBool(enabled);
                    if(enabled && row.key=="AutoExtractSemenPotion")potion42::QueueAuto();
                }
            }
            edit(id,[&](Result& r){r.done=true;r.error=!ok;r.message=ok?receipt:"当前无法执行，请检查设置或背包材料。";});
            return;
        }
        const auto partKey=[&](std::string_view prefix){
            return row.key.size()==prefix.size()+1 && row.key.starts_with(prefix) && row.key.back()>='0' && row.key.back()<='4';
        };
        if(task==Task::commit && (row.key=="SuccubusHeight" || row.key=="SuccubusButt")){
            auto* quest=weilong::form<RE::TESQuest>(0xd62);
            const auto change=row.key=="SuccubusHeight"?LiveAppearanceEdit::height:LiveAppearanceEdit::hips;
            if(StartLiveAppearance(quest,id,change,-1,0,float(val)))return;
            // The existing commit handler saves the value when in ordinary form.
        }
        if((row.key=="PSQPartnerRoles042" && (task==Task::commit || task==Task::info)) || (row.key=="AllowKill" && task==Task::commit)){
            const auto script=GameplayQuest(weilong::form<RE::TESQuest>(0xd62));
            const bool role=row.key=="PSQPartnerRoles042";
            auto* option=role?sceneRoles42::Option(script):script?AutoField(script,"AllowKill"):nullptr;
            bool ok=option && option->IsBool();
            if(ok && task==Task::commit){
                const bool enabled=!option->GetBool();option->SetBool(enabled);
#if defined(PSQ_TARGET_OSTIM)
                if(role){sceneRoles42::claimed=0;sceneRoles42::gear=0;}
#else // PSQ_TARGET_OSTIM
                if(role){sceneRoles42::claimed=0;sceneRoles42::gear=0;if(!enabled)sceneRoles42::Send(nullptr,3);}
#endif // PSQ_TARGET_OSTIM
            }
            edit(id,[&](Result& r){r.done=true;r.error=!ok;if(ok && task==Task::commit)r.toggleValue=option->GetBool();if(task==Task::info)r.message=sceneRoles42::Help();});
            return;
        }
        if(row.key=="ProtectLovedFromDrainKill" && (task==Task::commit || task==Task::info)){
            bool enabled=psq::drain::protectLoved.load(std::memory_order_relaxed);
            if(task==Task::commit){
                enabled=!enabled;
                psq::drain::protectLoved.store(enabled,std::memory_order_relaxed);
            }
            edit(id,[&](Result& r){
                r.done=true;
                if(task==Task::commit)r.toggleValue=enabled;
                if(task==Task::info)r.message=psq::drain::protectLovedHelp(psq::localization::LanguageIndex());
            });
            return;
        }
        if(task!=Task::draw && row.key=="DrainValueMultipliers"){
            const auto script=GameplayQuest(weilong::form<RE::TESQuest>(0xd62));
            auto* field=script?AutoField(script,"DrainValueMultipliers"):nullptr;
            bool ok=field && field->IsFloat();
            if(task==Task::commit){
                if(ok){
                    const float clean=psq::drain::syncCachedMultiplier(static_cast<float>(val));
                    field->SetFloat(clean);
                }
                edit(id,[&](Result& r){r.done=true;r.error=!ok;});
                return;
            }
            edit(id,[&](Result& r){
                if(task==Task::open){
                    r.dialog.start=ok?psq::drain::syncCachedMultiplier(field->GetFloat()):psq::drain::defaultMultiplier;
                    r.dialog.def=psq::drain::defaultMultiplier;
                    r.dialog.low=psq::drain::minMultiplier;
                    r.dialog.high=psq::drain::maxMultiplier;
                    r.dialog.step=psq::drain::stepMultiplier;
                }else if(task==Task::info){
                    r.message=psq::drain::multiplierHelp(psq::localization::LanguageIndex());
                }
                r.done=true;
            });
            return;
        }
        if(task!=Task::draw && row.key=="TransformChestScale04"){
            if(task==Task::commit){
                const bool saved=appearance22::transformBreastScale::Store(val);
                auto* quest=weilong::form<RE::TESQuest>(0xd62);
                auto script=saved&&quest?GameplayQuest(quest):nullptr;
                auto* transformed=script?AutoField(script,"IsHenshined"):nullptr;
                const bool active=transformed && transformed->IsBool() && transformed->GetBool();
                if(active && StartLiveAppearance(quest,id,LiveAppearanceEdit::breast))return;
                edit(id,[&](Result& r){
                    r.error=!saved;
                    r.message=!saved?"无法保存胸部比例。":active?BreastScaleReceipt(false):"胸部比例已保存，将在变身时应用。";
                    r.done=true;
                });
                return;
            }
            edit(id,[&](Result& r){
                if(task==Task::open){
                    const auto& slider=*panel46::bodyProportionSlider("TransformChestScale04");
                    r.dialog.start=appearance22::transformBreastScale::percent.load();
                    r.dialog.def=100;r.dialog.low=slider.low;r.dialog.high=slider.high;r.dialog.step=slider.step;
                }else if(task==Task::info)r.message="变身中应用会立即刷新胸部比例，解除变身时恢复。";
                r.done=true;
            });
            return;
        }
        if(task==Task::info && row.key=="RequiredToFluid"){
            edit(id,[](Result& r){r.message=translate("$PSQ_RequiredToFluidInfo");r.done=true;});
            return;
        }
        if(task==Task::commit&&row.key=="WingSource18"){
            auto* actor=RE::PlayerCharacter::GetSingleton();
            auto* quest=weilong::form<RE::TESQuest>(0xd62);
            if(actor&&quest&&actor->GetRace()&&actor->GetRace()->GetFormID()==row.owner){
                int saved=menu40::SaveHumanSelection(actor,quest,5,int(val));
                if(saved<0&&StartLiveAppearance(quest,id,LiveAppearanceEdit::outfit,5,int(val)))return;
                if(saved>=0){appearance22::Value v;v.SetBool(saved==1);Reply(id,true)(std::move(v));return;}
            }
            edit(id,[](Result& r){r.error=r.done=true;});return;
        }
        if(task==Task::open&&row.key=="SwitchWings"&&d){
            auto* actor=RE::PlayerCharacter::GetSingleton();
            snapshot50::Job j;j.actor=actor;j.quest=weilong::form<RE::TESQuest>(0xd62);
            if(j.quest)j.q=GameplayQuest(j.quest);
            if(actor&&j.q&&actor->GetRace())try{
                int family=IsUBEActor(nullptr,actor);
                bool complete=family>=0;
                Dialog list;list.outfitRace=actor->GetRace()->GetFormID();
                const bool enabled=j.flag("HenshinWings");
                const int awu=j.integer("AWUWingID");
                auto* worn=j.prop<RE::TESObjectARMO>("PSQSuccubusWings");
                auto add=[&](int code,std::string name,bool active){
                    if(active&&enabled)list.start=list.options.size();
                    list.sources.push_back(code);list.options.push_back(std::move(name));
                };
                add(0,translate("$PSQ_WingsSwitchOff"),false);
                for(int i=1;complete&&i<=19;++i){
                    auto* item=menu40::wing18(j,*d,family,i);if(!item)continue;
                    if(i<=8){
                        const int state=outfitPerks38::ChoiceAvailable(j,5,i);
                        if(state==outfitPerks38::Unavailable)continue;
                        if(state!=outfitPerks38::Available){complete=false;break;}
                    }
                    const char* label=item->GetName();
                    add(i,i<=8?translate(std::format("$PSQ_OutfitWing{}",i).c_str()):std::string(label?label:""),worn==item);
                }
                if(complete&&outfitPlanner28::Loaded(*d,"Animated Wings Ultimate.esp")){
                    std::ifstream input("Data/SKSE/Plugins/StorageUtilData/PSQ/AWUWings.json",std::ios::binary);
                    const auto json=nlohmann::json::parse(input);
                    auto& ids=json.at("intList").at("ids");auto& names=json.at("stringList").at("names");
                    for(size_t i=0;i<ids.size();++i){
                        int raw=ids.at(i).get<int>();
                        if(raw>0&&runtime34::AnimatedWing(nullptr,raw))
                            add(-raw,"AWU · "+names.at(i).get<std::string>(),awu==raw);
                    }
                }
                if(complete){
                    edit(id,[&](Result& r){
                        SKSE::log::info("[PSQ-PERF] panel.wings options={} requestMs={:.2f}",list.options.size(),
                            std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-r.drawRequested).count());
                        r.dialog=std::move(list);r.done=true;
                    });return;
                }
            }catch(const std::exception&){/* use the entire VM route, including its index list */}
        }
        if(task==Task::open && partKey("TransformPart")){
            auto* quest=weilong::form<RE::TESQuest>(0xd62);
            snapshot50::Job j;j.quest=quest;j.q=quest?GameplayQuest(quest):nullptr;
            auto* actor=RE::PlayerCharacter::GetSingleton();
            if(j.q && actor && actor->GetRace())try{
                int part=row.key.back()-'0',family=IsUBEActor(nullptr,actor);
                bool complete=family>=0 && (part!=3 || family==1 || j.flag("OptionalHornCatalogReady"));
                Dialog dialog;dialog.options.push_back(translate("$PSQ_PartSwitchOff"));dialog.sources.push_back(0);
                dialog.outfitRace=actor->GetRace()->GetFormID();
                int selected=runtime34::PartSelected(j,part)?runtime34::PartSource(j,part):0;
                auto add=[&](int choice){
                    int allowed=menu40::Admission(j,part,choice);
                    if(allowed<0){complete=false;return;}
                    if(!allowed)return;
                    if(choice==selected)dialog.start=dialog.options.size();
                    dialog.sources.push_back(choice);dialog.options.push_back(translate(catalog38::PartName(nullptr,quest,part,choice).c_str()));
                };
                int count=8+(part==3 && family==0?catalog38::HornCount(nullptr,quest):0);
                for(int i=1;complete && i<=count;++i)add(i);
                if(complete && part!=3)add(100);
                if(complete){edit(id,[&](Result& r){
                    SKSE::log::info("[PSQ-PERF] panel.outfitList part={} options={} requestMs={:.1f}",part,dialog.sources.size(),
                        std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-r.drawRequested).count());
                    r.dialog=std::move(dialog);r.done=true;
                });return;}
            }catch(const std::exception&){} // Legacy catalog initialization uses the existing handler.
        }
        if(task==Task::commit && partKey("OutfitSource")){
            auto* actor=RE::PlayerCharacter::GetSingleton();
            auto* quest=weilong::form<RE::TESQuest>(0xd62);
            bool issued=false;
            if(quest && vm && actor && actor->GetRace() && (!row.owner || row.owner==actor->GetRace()->GetFormID())){
                const int part=row.key.back()-'0';
                const int choice=int(val);
                {
                    const auto started=appearance22::Clock24::now();
                    const int saved=menu40::SaveHumanSelection(actor,quest,part,choice);
                    if(saved>=0){
                        appearance22::Value result;
                        result.SetBool(saved==1);
                        Reply(id,true)(std::move(result));
                        SKSE::log::info("[PSQ-PERF] menu.outfit40 human-save part={} choice={} result={} ms={:.2f}",
                            part,choice,saved,appearance22::Millis24(started));
                        return;
                    }
                    if(StartLiveOutfit(quest,part,choice,id))return;
                }
                auto* policy=vm->GetObjectHandlePolicy();Link cb;cb.reset(new Reply(id,true));
                issued=policy && vm->DispatchMethodCall(policy->GetHandleForObject(quest->GetFormType(),quest),"PlayerSuccubusQuestScript",
                    "ChangeOutfitPartFromMenu40",RE::MakeFunctionArguments(int(part),int(choice)),cb);
            }
            if(!issued)edit(id,[](Result& r){r.error=r.done=true;r.message=translate("$PSQ_OutfitUnavailable");});
            return;
        }
        bool ok=false;
        if(task==Task::draw&&(row.key=="RosterMembers"||row.key=="Look"||row.key=="Gear"||row.key=="WingRow")){
            try{if(Snapshot18::start(id,row.key))return;}catch(const std::exception&){}
        }
        if(task==Task::draw && (tab==2 || (tab==3 && row.key=="RosterOverview"))){
            auto* owner=weilong::form<RE::TESQuest>(0xd62);
            bool ready=tab==2?snapshot50::Drain(nullptr,id,owner):snapshot50::RosterOverview(id,owner);
            if(ready){edit(id,[&](Result& r){r.summaryOnly=tab==3;r.done=true;});return;}
        }
        if(tab==3 && row.slot>=0 && task!=Task::draw){
            auto* target=ThrallAt(weilong::form<RE::TESQuest>(41485),row.slot);
            if(!target || !row.owner || row.owner!=target->GetFormID()){
                edit(id,[](Result& r){r.done=r.error=true;r.message=roster50::changed();});return;
            }
        }
        if(task==Task::draw && tab==3 && row.key.starts_with("ThrallSkillDetails")){
            auto* target=ThrallAt(weilong::form<RE::TESQuest>(41485),row.slot);
            if(!target || row.owner!=target->GetFormID()){
                edit(id,[](Result& r){r.done=r.error=true;r.message=roster50::changed();});return;
            }
            std::vector<String> skills(keys.begin(),keys.end());
            std::vector<String> names(panel46::skillNames.begin(),panel46::skillNames.end());
            if(snapshot50::Detail(nullptr,id,row.slot,target,std::move(skills),std::move(names))){
                edit(id,[](Result& r){r.done=true;});return;
            }
        }
        if(task==Task::draw && (row.key=="Buff" || row.key=="Triggers")){
            auto* owner=d?d->LookupForm<RE::TESQuest>(0xd62,weilong::core):nullptr;
            if(transform51::Transform(nullptr,id,owner,{},false,false,{},{})){edit(id,[](Result& r){r.done=true;});return;}
        }
        if(q&&vm&&*name){
            auto* policy=vm->GetObjectHandlePolicy();
            if(!policy){edit(id,[](Result& r){r.done=r.error=true;});return;}
            auto handle=policy->GetHandleForObject(q->GetFormType(),q);
            Link cb;cb.reset(new Reply(id));
            auto invoke=[&](auto... args){return vm->DispatchMethodCall(handle,"PlayerSuccubusMenu",name,RE::MakeFunctionArguments(int(id),std::move(args)...),cb);};
            bool indexed=(row.key=="BodySelection"||row.key=="TransformBuffMode"||row.key=="DigestionMode")&&task!=Task::draw;
            if(indexed){int opt=row.key=="BodySelection"?701:row.key=="DigestionMode"?703:702;ok=task==Task::commit?invoke(opt,int(val)):invoke(opt);}
            else if(task==Task::commit&&row.kind=="slider")ok=invoke(float(val));
            else if(task==Task::commit&&(row.kind=="menu"||row.kind=="color"))ok=invoke(int(val));
            else ok=invoke();
            if(!ok && tab<=3 && task==Task::draw)ok=vm->DispatchMethodCall(handle,"PlayerSuccubusMenu",legacyDraw,RE::MakeFunctionArguments(int(id)),cb);
        }
        if(!ok)edit(id,[](auto& r){r.error=r.done=true;r.message="无法读取当前设置，请重新打开面板。";});
    });
    return id;
}
bool HasTicket(int id){
    std::scoped_lock lock(guard);
    return active && active->ticket==id;
}
std::shared_ptr<Result> take(int id){
    std::scoped_lock l(guard);if(!active||active->ticket!=id||!active->done)return {};
    return std::exchange(active,{});
}
bool EyeList62(Tag*,int id,RE::TESQuest* quest,std::vector<String> names,std::vector<String> labels){
    if(names.empty() || names.size()>127 || !quest)return false;
    snapshot50::Job j;j.quest=quest;j.q=GameplayQuest(quest);if(!j.q)return false;
    Dialog dialog;dialog.options.reserve(names.size()+1);
    dialog.options.push_back(translate("$PSQ_EyeNoChange"));
    for(size_t i=0;i<names.size();++i){
        auto& label=i<labels.size() && !labels[i].empty()?labels[i]:names[i];
        dialog.options.push_back(translate(label.c_str()));
    }
    int selected=j.integer("SuccubusEyeMaterialSelection");
    dialog.start=j.flag("HenshinEyes")?(selected>0 && size_t(selected)<=names.size()?selected:1):0;
    edit(id,[&](auto& r){if(r.task==Task::open)r.dialog=std::move(dialog);});
    return true;
}
void Bind(RE::BSScript::IVirtualMachine* vm){
    vm->RegisterFunction("EyeList","PSQPanel62",EyeList62);
    snapshot50::Bind(vm);
    vm->RegisterFunction("Transform","PSQPanel51",transform51::Transform);
#define PSQ_PANEL_ENTRY(x) vm->RegisterFunction(#x,"PSQPanel47",x,true)
    PSQ_PANEL_ENTRY(Member);PSQ_PANEL_ENTRY(ExpectedSlot);PSQ_PANEL_ENTRY(Matches);PSQ_PANEL_ENTRY(Valid);PSQ_PANEL_ENTRY(Key);PSQ_PANEL_ENTRY(Message);PSQ_PANEL_ENTRY(Info);
    PSQ_PANEL_ENTRY(TextRow);PSQ_PANEL_ENTRY(ToggleRow);PSQ_PANEL_ENTRY(SliderRow);PSQ_PANEL_ENTRY(ColorRow);
    PSQ_PANEL_ENTRY(Choices);PSQ_PANEL_ENTRY(DialogInt);PSQ_PANEL_ENTRY(DialogFloat);PSQ_PANEL_ENTRY(Range);
#undef PSQ_PANEL_ENTRY
}
}
