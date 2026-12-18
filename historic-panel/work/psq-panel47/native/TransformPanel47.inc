namespace transform47 {
using Tag=RE::StaticFunctionTag;
using VM=RE::BSScript::Internal::VirtualMachine;
using Link=RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor>;
struct Route {const char *key,*open,*commit,*info;};
constexpr Route routes[]={
#include "PanelRoutes47.inc"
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
struct Row {std::string key,kind,label,value;int flags;};
struct Dialog {std::vector<std::string> options; double start{},def{},step=1,low{},high=100;};
enum class Task {draw,open,commit,info};
struct Result {
    int ticket{};Task task{};std::string key,message;std::vector<Row> rows;Dialog dialog;bool done{},error{};
};
std::shared_ptr<Result> active;
std::mutex guard;
int serial=int(std::chrono::steady_clock::now().time_since_epoch().count()&0x3fffffff);
void Cancel(int id=0){std::scoped_lock l(guard);if(!id||(active&&active->ticket==id))active.reset();}
template<class F> void edit(int id,F fn) {
    std::scoped_lock l(guard);if(active&&active->ticket==id&&!active->done)fn(*active);
}
bool Valid(Tag*,int id){std::scoped_lock l(guard);return active&&active->ticket==id&&!active->done;}
String Key(Tag*,int id){String s;edit(id,[&](auto& r){s=r.key.c_str();});return s;}
bool Message(Tag*,int id,String msg){edit(id,[&](auto& r){r.message=translate(msg.c_str());});return false;}
void Info(Tag*,int id,String msg){Message(nullptr,id,msg);}
void row(int id,String key,String label,std::string value,int flags,std::string kind){
    edit(id,[&](auto& r){if(r.task!=Task::draw)return;
        std::string name=translate(label.c_str());value=translate(value);
        if(key=="SetHairColor")name="采用当前发色";else if(key=="SetSkinColor")name="采用当前肤色";
        if(name.empty()){name=value;value.clear();}
        r.rows.push_back({key.c_str(),kind,name,value,flags});
    });
}
void TextRow(Tag*,int id,String key,String label,String value,int flags,String kind){row(id,key,label,value.c_str(),flags,kind.c_str());}
void ToggleRow(Tag*,int id,String key,String label,bool value,int flags){row(id,key,label,value?"开启":"关闭",flags,"toggle");}
void ColorRow(Tag*,int id,String key,String label,int value,int flags){char hex[12];snprintf(hex,sizeof(hex),"#%06X",value&0xFFFFFF);row(id,key,label,hex,flags,"color");}
void SliderRow(Tag*,int id,String key,String label,float value,String format,int flags){
    row(id,key,label,panel46::number(value)+(std::string_view(format.c_str()).find('%')!=std::string_view::npos?"%":""),flags,"slider");
}
void Choices(Tag*,int id,std::vector<String> choices){edit(id,[&](auto& r){r.dialog.options.clear();for(auto& x:choices)r.dialog.options.push_back(translate(x.c_str()));});}
void number(int id,String field,double v){edit(id,[&](auto& r){
    if(field=="step")r.dialog.step=v;else if(field=="start")r.dialog.start=v;else r.dialog.def=v;
});}
void DialogInt(Tag*,int id,String field,int value){number(id,field,value);}
void DialogFloat(Tag*,int id,String field,float value){number(id,field,value);}
void Range(Tag*,int id,float a,float b){edit(id,[&](auto& r){r.dialog.low=a;r.dialog.high=b;});}
class Reply final : public RE::BSScript::IStackCallbackFunctor {
    int id;RE::BSTSmartPointer<RE::BSScript::Object> object;
public:
    explicit Reply(int n):id(n){}
    void operator()(RE::BSScript::Variable) override {edit(id,[](auto& r){r.done=true;});}
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>& obj) override {object=obj;}
};
int send(Task task,const Row& row,double val=0){
    const auto* dispatch=route(row.key);
    const char* name=task==Task::draw?"Panel47_onpagereset":!dispatch?"":task==Task::open?dispatch->open:task==Task::commit?dispatch->commit:dispatch->info;
    auto request=std::make_shared<Result>();
    {std::scoped_lock l(guard);
     serial=serial==INT_MAX?1:serial+1;request->ticket=serial;request->key=row.key;request->task=task;active=request;}
    int id=request->ticket;
    SKSE::GetTaskInterface()->AddTask([=]{
        if(!Valid(nullptr,id))return;
        auto* d=RE::TESDataHandler::GetSingleton();auto* vm=VM::GetSingleton();
        auto* q=d?d->LookupForm<RE::TESQuest>(0xD63,"PSQ PlayerSuccubusQuest.esm"):nullptr;
        bool ok=false;
        if(q&&vm&&*name){
            auto* policy=vm->GetObjectHandlePolicy();auto handle=policy->GetHandleForObject(q->GetFormType(),q);
            Link cb;cb.reset(new Reply(id));
            auto invoke=[&](auto... args){return vm->DispatchMethodCall(handle,"PlayerSuccubusMenu",name,RE::MakeFunctionArguments(int(id),std::move(args)...),cb);};
            bool indexed=(row.key=="BodySelection"||row.key=="TransformBuffMode")&&task!=Task::draw;
            if(indexed){int opt=row.key=="BodySelection"?701:702;ok=task==Task::commit?invoke(opt,int(val)):invoke(opt);}
            else if(task==Task::commit&&row.kind=="slider")ok=invoke(float(val));
            else if(task==Task::commit&&(row.kind=="menu"||row.kind=="color"))ok=invoke(int(val));
            else ok=invoke();
        }
        if(!ok)edit(id,[](auto& r){r.error=r.done=true;r.message="无法读取变身设置，请重新打开面板。";});
    });
    return id;
}
std::shared_ptr<Result> take(int id){
    std::scoped_lock l(guard);if(!active||active->ticket!=id||!active->done)return {};
    return std::exchange(active,{});
}
void Bind(RE::BSScript::IVirtualMachine* vm){
#define PSQ_PANEL_ENTRY(x) vm->RegisterFunction(#x,"PSQPanel47",x,true)
    PSQ_PANEL_ENTRY(Valid);PSQ_PANEL_ENTRY(Key);PSQ_PANEL_ENTRY(Message);PSQ_PANEL_ENTRY(Info);
    PSQ_PANEL_ENTRY(TextRow);PSQ_PANEL_ENTRY(ToggleRow);PSQ_PANEL_ENTRY(SliderRow);PSQ_PANEL_ENTRY(ColorRow);
    PSQ_PANEL_ENTRY(Choices);PSQ_PANEL_ENTRY(DialogInt);PSQ_PANEL_ENTRY(DialogFloat);PSQ_PANEL_ENTRY(Range);
#undef PSQ_PANEL_ENTRY
}
}
