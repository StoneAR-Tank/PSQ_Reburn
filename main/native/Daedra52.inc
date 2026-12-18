// One optional DSR adapter. No race edits, no runtime script injection, no
// scan by display name. Only use controllers whose PSQ bridge actually won.
namespace dsr52 {
namespace sd=psq::seducer;
using Tag=RE::StaticFunctionTag;
using Player=RE::PlayerCharacter;
using Armor=RE::TESObjectARMO;
using Quest=RE::TESQuest;
using Text=RE::BSFixedString;
using Spell=RE::SpellItem;
using Form=RE::TESForm;
using Var=RE::BSScript::Variable;
constexpr auto plugin="DaedraSeducerRace.esp";
constexpr auto marker="Data/SKSE/Plugins/PSQ/DaedraSeducersRedux141.enabled";
constexpr unsigned record=0x32525344; // DSR2
std::atomic_bool installed{},loaded{},stockReady{};
bool stockMeshes(){
    std::error_code ec;
    if(!std::filesystem::is_regular_file("Data/SKSE/Plugins/PSQ/DSR-BodyTRI.enabled",ec))return false;
    struct File{const char* name;std::uint32_t size,fnv;};
    static constexpr File files[]={
#include "DaedraStock52.inl"
    };
    for(const auto& file:files){
        auto bytes=dxOutfit52::Read(std::string("actors/character/daedra-seducer/character assets/")+file.name);
        std::uint32_t hash=0x811c9dc5u;
        for(auto c:bytes)hash=(hash^c)*0x01000193u;
        if(bytes.size()!=file.size||hash!=file.fnv){
            SKSE::log::warn("[PSQ-DSR] custom or missing mesh {}, keep base body",file.name);
            return false;
        }
    }
    return true;
}
std::mutex settingsLock;
sd::Settings settings;
sd::Settings get(){std::scoped_lock l(settingsLock);return settings;}
void set(sd::Settings v){std::scoped_lock l(settingsLock);settings=v;}
bool onDisk(){
    std::error_code ec;return std::filesystem::is_regular_file(marker,ec);
}
template<class T> T* ds(unsigned id){return weilong::form<T>(id,plugin);}
Quest* psqQuest(){return weilong::form<Quest>(0xd62);}
bool playerRace(RE::Actor* a) {
    if(!installed||!loaded||!a||a!=Player::GetSingleton()||!a->GetRace()||!a->GetActorBase())return false;
    return sd::applicable(true,true,true,true,a->GetActorBase()->GetSex()==RE::SEX::kFemale,
        a->GetRace()==ds<RE::TESRace>(0xd62)?0xd62:a->GetRace()==ds<RE::TESRace>(0x807)?0x807:0);
}
ScriptObject script(unsigned id,const char* cls){
    ScriptObject o;
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    auto* policy=vm?vm->GetObjectHandlePolicy():nullptr;
    auto* quest=ds<Quest>(id);
    if(quest&&policy)vm->FindBoundObject(policy->GetHandleForObject(quest->GetFormType(),quest),cls,o);
    return o;
}
bool has(const ScriptObject& o,const char* method){
    auto* info=o?o->GetTypeInfo():nullptr;
    if(!info)return false;
    auto* f=info->GetMemberFuncIter();
    if(f)for(unsigned i=0;i<info->GetNumMemberFuncs();++i)
        if(f[i].func && !_stricmp(f[i].func->GetName().c_str(),method))return true;
    return false;
}
ScriptObject controller(){return script(0xe49,"DaedraSeducersStateController");}
ScriptObject wingController(){return script(0x818,"DaedraSeducersWingStateController");}
template<class T> T* read(const ScriptObject& o,const char* name){
    auto* v=o?AutoField(o,name):nullptr;
    if(o&&!v)v=o->GetVariable(name);
    if(!v||!v->IsObject()||!v->GetObject())return nullptr;
    auto* f=v->Unpack<Form*>();
    return f?f->As<T>():nullptr;
}
bool val(const ScriptObject& o,const char* name){
    auto* v=o?AutoField(o,name):nullptr;
    if(o&&!v)v=o->GetVariable(name);
    return v&&v->IsBool()&&v->GetBool();
}
bool authorized(const ScriptObject& q){
    auto* rank=read<RE::TESGlobal>(q,"PlayerIsSuccubus");
    return q && rank && rank->value==1.f && !val(q,"UninstallPrepared") && !val(q,"UninstallCleanupBusy") &&
        has(controller(),"PSQApply052") && has(wingController(),"PSQWing052") &&
        has(script(0x808,"DaedraSeducersRaceMenu"),"PSQEditor052");
}
bool active(RE::Actor* a){return playerRace(a)&&authorized(GameplayQuest(psqQuest()));}
// Papyrus must suppress DSR's own toggles during a temporary external form.
// Rendering and equipment still require active(), i.e. a real DSR race.
bool managed(Tag*,RE::Actor* a);
bool wearing(const ScriptObject& q){return val(q,"IsHenshined");}
bool working(const ScriptObject& q){return !q||val(q,"TransformLoadInitializing")||val(q,"PSQReloadBusy")||val(q,"AppearanceEditBusy")||val(q,"IsHenshinchu")||
    val(q,"AppearanceRecoveryInProgress")||val(q,"AppearanceRecoveryPending");}
bool flying(){
    return loaded&&val(script(1,"DaedraSeducersSettings"),"dsFlyingEnabled");
}
std::atomic_bool pending{},reconcileFace{};
void pump();
void abort(int owner,int epoch);
bool current(RE::Actor* a,int owner,int epoch){
    if(!active(a))return false;
    auto* q=psqQuest();
    return owner?GuardTransformWrite(a,q,a->GetRace(),owner,epoch,true)==1:!working(GameplayQuest(q));
}
bool valid(Tag*,RE::Actor* a,int owner,int epoch){return current(a,owner,epoch);}
int world(Tag*,RE::Actor* a){
    if(!active(a))return -1;
    return int(wearing(GameplayQuest(psqQuest())));
}
int choice(int part){
    return get().choice(part,part==sd::wings&&val(GameplayQuest(psqQuest()),"HenshinWings"));
}
int source(Tag*,int part){return choice(part);}
bool dual(RE::Actor* a){return active(a)&&choice(sd::face)==sd::race;}
bool customSkin(RE::Actor* a){
    auto* skin=a?a->GetSkin():nullptr;
    return !skin || skin==ds<Armor>(0xd68);
}
bool safeBase(RE::Actor* a){
    if(!a || !a->GetSkin())return false;
    const auto* skin=a->GetSkin();
    if(skin!=ds<Armor>(0xd68))return UsesUBEModel(skin,true);
    // Both body routes use the same naked armor. Read winning ARMA records.
    std::array<sd::Mesh,3> models{};
    constexpr std::array ids{0xd63u,0xd65u,0xd67u};
    for(unsigned i=0;i<ids.size();++i){
        auto* addon=ds<RE::TESObjectARMA>(ids[i]);
        if(!addon || std::find(skin->armorAddons.begin(),skin->armorAddons.end(),addon)==skin->armorAddons.end())return false;
        auto* name=addon->bipedModels[RE::SEXES::kFemale].GetModel();
        if(!name)return false;
        models[i]=sd::mesh(name,i);
    }
    return sd::allowShape(models,stockReady,stockReady);
}
bool preserveBody(RE::Actor* a){return choice(sd::body)!=sd::psq || !safeBase(a);}
sd::Access sourceAccess(int i){
    auto* p=Player::GetSingleton();
    if(i<0 || i>=sd::count || !active(p))return sd::Access::hidden;
    auto q=GameplayQuest(psqQuest());
    return sd::accessFor(i,true,i!=sd::body||safeBase(p),!q||working(q)||wearing(q));
}
bool edit(int i,int step){
    if(sourceAccess(i)!=sd::Access::editable)return false;
    auto q=GameplayQuest(psqQuest());
    auto* v=q?AutoField(q,"HenshinWings"):nullptr;
    if(!v||!v->IsBool())return false;
    bool enabled=v->GetBool();
    std::scoped_lock l(settingsLock);
    if(!settings.edit(i,enabled,step))return false;
    // A deliberate wing-source edit updates the existing toggle, never
    // AWUWingID, the static selection, or an external wing control spell.
    if(i==sd::wings)v->SetBool(enabled);
    return true;
}
bool grant(Tag*,int bit,int write){
    std::scoped_lock l(settingsLock);
    if(bit<0||bit>=5)return false;
    if(write==1)settings.grants|=std::uint8_t(1u<<bit);
    if(write==0)settings.grants&=std::uint8_t(~(1u<<bit));
    return (settings.grants&(1u<<bit))!=0;
}
bool foreignWing(RE::Actor* p){
    if(!p)return true;
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!data)return true;
    auto* dsSpell=ds<Spell>(0xa77);
    if(dsSpell&&p->HasSpell(dsSpell)&&grant(nullptr,0,-1))return false;
    for(unsigned key:{2048u,2051u}){
        auto* k=data->LookupForm<RE::BGSKeyword>(key,"Animated Wings Ultimate.esp");
        if(k&&p->HasMagicEffectWithKeyword(k))return true;
    }
    return false;
}
bool magicWing(){
    auto o=wingController();
    auto* form=read<RE::EffectSetting>(o,"dsWingSelectedStyle");
    auto* key=ds<RE::BGSKeyword>(0x80e);
    return key&&form&&form->HasKeyword(key);
}
Armor* style(int i) {
    auto ctrl=controller();
    auto* item=i==sd::wings ? read<Armor>(wingController(),"dsWingSelectedStyle"):
        read<Armor>(ctrl,i==sd::horns?"dsHornsStyle":i==sd::tail?"dsTailStyle":"dsClawStyle");
    if(!item||item==ds<Armor>(0xf15)||item==ds<Armor>(0x90e)||item==ds<Armor>(0xe58)||
       item==ds<Armor>(0xcbf))return nullptr;
    if(i==sd::wings){
        auto* key=ds<RE::BGSKeyword>(0x812);
        if(!key||!item->HasKeyword(key))return nullptr;
    }
    return item;
}
int classify(Armor* item){
    if(!item)return -1;
    for(auto i:{sd::horns,sd::tail,sd::claws,sd::wings})if(item==style(i))return i;
    return -1;
}
// Track the actual worn forms across snapshot, direct entry and model reload.
// A pre-existing piece never becomes a PSQ loan simply because the user
// selected the same style. Preserve other accessories claiming those slots.
template<class Add> void preserveWorn(RE::Actor* actor,Add add){
    if(!active(actor))return;
    for(auto i:{sd::horns,sd::tail,sd::claws,sd::wings}){
        if(choice(i)!=sd::race)continue;
        auto* item=style(i);
        if(!item)continue;
        const auto mask=item->GetSlotMask().underlying();
        if(!sd::eligibleMask(i,mask,0,0))continue;
        for(unsigned bit=1;bit;bit<<=1)if(mask&bit)
            if(auto* worn=actor->GetWornArmor(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(bit)))
                add(worn);
    }
}
void adapt(RE::Actor* actor,std::vector<Armor*>& parts,std::vector<bool>& flags,
           std::vector<Form*>& protectedItems){
    if(!active(actor)||parts.size()<6||parts.size()!=flags.size())return;
    preserveWorn(actor,[&](Armor* worn){
        if(std::find(protectedItems.begin(),protectedItems.end(),worn)==protectedItems.end())protectedItems.push_back(worn);
    });
    // PSQ contract: boots, cuirass, hands, horns, wings, tail, optional
    // crown. Insert DSR claws last. Do not mutate the PSQ catalogue fields.
    constexpr std::array pairs{std::pair{3,sd::horns},std::pair{4,sd::wings},std::pair{5,sd::tail}};
    for(auto [slot,i]:pairs)if(choice(i)!=sd::psq){parts[slot]=nullptr;flags[slot]=false;}
    std::uint32_t used=0;
    for(size_t n=0;n<parts.size();++n)if(parts[n]&&flags[n])used|=parts[n]->GetSlotMask().underlying();
    auto insert=[&](int slot,int i){
        if(choice(i)!=sd::race||(i==sd::wings&&foreignWing(actor)))return;
        auto* item=style(i);if(!item)return;
        const std::uint32_t mask=item->GetSlotMask().underlying();
        unsigned other=0;
        for(unsigned bit=1;bit;bit<<=1)if(mask&bit){
            auto* original=actor->GetWornArmor(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(bit));
            if(original)other|=bit;
        }
        if(!sd::eligibleMask(i,mask,used,other)){
            SKSE::log::info("[PSQ-DSR] preserve slot part={} item={:08X} occupied={:08X} selected={:08X}",i,item->GetFormID(),other,used);
            return;
        }
        used|=mask;
        if(slot<0){parts.push_back(item);flags.push_back(true);}
        else{parts[slot]=item;flags[slot]=true;}
    };
    for(auto [slot,i]:pairs)insert(slot,i);
    insert(-1,sd::claws);
}
void reset();
void menu(bool open);
void install(){
    const bool present=installed&&ds<RE::TESRace>(0xd62)&&ds<RE::TESRace>(0x807)&&ds<Quest>(0xe49)&&
        ds<Quest>(0x818)&&ds<Quest>(0x808)&&psqQuest();
    stockReady=present&&stockMeshes();
    loaded=present;
    if(installed)SKSE::log::info("[PSQ-DSR] v0.52 marker=1 controllers={} stock3BA={} edition=1.4.1",present,stockReady.load());
}
}
