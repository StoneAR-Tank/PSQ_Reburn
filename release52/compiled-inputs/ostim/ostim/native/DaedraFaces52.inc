// RaceMenu's ApplyPresetData clears overrides, transforms and morphs even for
// applyType=0. The source of all three is a fresh, single-use player capture.
// https://github.com/expired6978/SKSE64Plugins/blob/master/skee64/PresetInterface.cpp
namespace dsr52 {
namespace fs=std::filesystem;
using Json=sd::Json;
bool managed(Tag*,RE::Actor* a){
    if(active(a))return true;
    if(!loaded||!a||a!=Player::GetSingleton()||!a->GetActorBase()||
        a->GetActorBase()->GetSex()!=RE::SEX::kFemale||!externalFormCompat::IsExternalTransformRace(a->GetRace()))return false;
    const auto q=GameplayQuest(psqQuest());
    auto isDS=[](auto* race){return race&&(race==ds<RE::TESRace>(0xd62)||race==ds<RE::TESRace>(0x807));};
    return authorized(q)&&(isDS(read<RE::TESRace>(q,"PlayerAppearanceRace"))||isDS(a->GetActorBase()->race));
}
const fs::path root52="Data/SKSE/Plugins/CharGen/Presets";
const fs::path folder52=root52/"PSQ-DSR52";
struct Session {
    std::string name,legacy;
    int from{},to{},owner{},epoch{};
    bool store{},preview{},suspended{},prepared{};
};
std::mutex faceLock;
Session session;
std::atomic_int preview{-1};
std::atomic_bool editing{},locked{};
std::atomic_uint64_t lifetime{1};
unsigned nonce(){
    static std::mt19937 engine{std::random_device{}()};
    unsigned id{};do{id=engine();}while(!id);return id;
}
fs::path facePath(int index){
    auto id=get().profile;
    return folder52/(std::to_string(id)+(index?"-Daedra.psqface":"-Human.psqface"));
}
fs::path capturePath(const Session& s){return root52/(s.name+".jslot");}
bool header(Json& j){
    auto* d=RE::TESDataHandler::GetSingleton();if(!d)return false;
    return sd::resolveHeads(j,[&](std::string_view name)->int {
        const auto* file=d->LookupModByName(name);
        if(!file||file->GetCompileIndex()==0xff)return -1;
        return file->GetCompileIndex()==0xfe?1:0;
    },[&](std::string_view name,unsigned id,bool texture)->unsigned {
        if(texture){
            const auto* tx=d->LookupForm<RE::BGSTextureSet>(id,name);
            return tx?tx->GetFormID():0;
        }
        const auto* part=d->LookupForm<RE::BGSHeadPart>(id,name);
        return part?part->GetFormID():0;
    });
}
Json readHead(const fs::path& p){
    std::error_code ec;
    if(fs::is_symlink(p,ec)||fs::file_size(p,ec)>sd::maximumPreset||ec)return nullptr;
    struct Cached { fs::path path; fs::file_time_type stamp; std::uintmax_t size; Json value; };
    static thread_local std::array<Cached,2> cache{};
    static thread_local unsigned cursor{};
    const auto stamp=fs::last_write_time(p,ec);if(ec)return nullptr;
    const auto size=fs::file_size(p,ec);if(ec||size>sd::maximumPreset)return nullptr;
    for(auto& hit:cache)if(hit.path==p&&hit.stamp==stamp&&hit.size==size)return hit.value;
    std::ifstream f(p,std::ios::binary);
    if(!f)return nullptr;
    auto j=Json::parse(f,nullptr,false);
    if(j.is_discarded()||!sd::supported(j))return nullptr;
    cache[cursor++%2]={p,stamp,size,j};
    return j;
}
bool put(const fs::path& p,const Json& j){
    if(j.is_null())return false;
    auto blob=j.dump();if(blob.size()>sd::maximumPreset)return false;
    std::error_code ec;
    if(fs::is_symlink(p,ec))return false;
    const fs::path temp=p.string()+"."+std::to_string(nonce())+".pending";
    if(fs::exists(temp,ec)||ec)return false;
    std::ofstream f(temp,std::ios::binary|std::ios::trunc);
    if(!f)return false;
    f.write(blob.data(),blob.size());f.close();
    if(f){fs::rename(temp,p,ec);if(!ec)return true;}
    fs::remove(temp,ec);return false;
}
Json imported(const Session& s,int index){
    auto dest=facePath(index);
    if(fs::exists(dest))return readHead(dest);
    if(!sd::validLegacy(s.legacy))return nullptr;
    auto fn=std::string("DS-DONOTDELETE-")+(index?"DaedraForm-":"HumanForm-")+s.legacy+".jslot";
    auto original=readHead(root52/"deadra-seducer"/fn);
    if(!header(original))return nullptr;
    auto face=sd::extract(original);
    if(!put(dest,face))return nullptr;
    return face;
}
void eraseCapture(const Session& s){
    if(s.name.empty())return;
    std::error_code ec;
    auto path=capturePath(s);
    if(path.parent_path()==folder52&&!fs::is_symlink(path,ec))fs::remove(path,ec);
}
void resumeInk(const Session& s){
    if(!s.suspended||editing)return;
    if(appearance22::inkCycle.menu(false)){
        appearance22::resetPlayerReceipt();
        // The normal transformation already schedules its final tattoo pass.
        if(!s.owner||!current(Player::GetSingleton(),s.owner,s.epoch))
            appearance22::ReconcileTransformTattoo(true);
    }
}
void reset(){
    std::scoped_lock g(faceLock);
    ++lifetime;pending=false;reconcileFace=false;
    eraseCapture(session);
    session={};locked=false;editing=false;preview=-1;
    set({});
}
void abort(int owner,int epoch){
    if(!loaded||!owner||!active(Player::GetSingleton()))return;
    Session discarded;
    {
        std::scoped_lock g(faceLock);
        if(session.owner==owner&&session.epoch==epoch){
            discarded=std::move(session);
            session={};locked=false;
        }
    }
    if(get().profile)reconcileFace=true;
    eraseCapture(discarded);
    resumeInk(discarded);
    pending=true;
}
void menu(bool open){
    if(!installed)return;
    editing=open;
    if(open)preview=-1;
}
int display(Tag*,RE::Actor* p){
    const int shown=preview.load();
    return shown<0?world(nullptr,p):shown;
}
void finishEditor(Tag*){preview=-1;}
bool recover(Tag*){return reconcileFace.exchange(false);}
// Only on a real PSQ update, after load recovery or landing. No added timer,
// forced second toggle, token reuse or callback across a save boundary.
void defer(Tag*){if(loaded)pending=true;}
bool ownFlight(Tag*){return psq::flight::installed.load().backend==psq::flight::FlightBackend::None;}
void pump(){
    auto* tasks=SKSE::GetTaskInterface();
    if(!tasks||!pending.exchange(false))return;
    tasks->AddTask([id=lifetime.load()]{
        if(id!=lifetime.load()||!loaded)return;
        auto* p=Player::GetSingleton();
        if(!playerRace(p)){if(managed(nullptr,p))pending=true;return;}
        if(locked||editing||!p->Is3DLoaded()||working(GameplayQuest(psqQuest()))||
           external33::Airborne(nullptr,psqQuest())!=0||p->IsOnMount()||externalFormCompat::SceneBlocked(p)){
            pending=true;return;
        }
        if(!active(p))return;
        auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
        auto obj=controller();
        RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> cb;
        if(vm&&obj)vm->DispatchMethodCall(obj,"PSQLoad052",RE::MakeFunctionArguments(),cb);
    });
}
bool gate(const Session& s){
    if(!current(Player::GetSingleton(),s.owner,s.epoch))return false;
    if(s.preview)return editing.load();
    return !editing;
}
Text begin(Tag*,RE::Actor* p,Text oldKey,int from,int to,bool store,bool editor,int owner,int epoch){
    if(!current(p,owner,epoch)||!dual(p)||from<0||from>1||to<0||to>1)return {};
    std::scoped_lock g(faceLock);
    if(!session.name.empty()||editor!=editing.load())return {};
    Session s;
    try{
        std::error_code ec;
        fs::create_directories(folder52,ec);
        if(ec||fs::is_symlink(folder52,ec)||ec)return {};
        if(!get().profile){
            auto v=get();
            do{
                v.profile=nonce();
            }while(fs::exists(folder52/(std::to_string(v.profile)+"-Human.psqface"))||
                   fs::exists(folder52/(std::to_string(v.profile)+"-Daedra.psqface")));
            set(v);
        }
        s=Session{"PSQ-DSR52\\live-"+std::to_string(nonce()),oldKey.c_str(),from,to,owner,epoch,store,editor,false};
        if(fs::exists(capturePath(s)))return {};
        if(!editor){
            s.suspended=appearance22::inkCycle.menu(true);
            if(!s.suspended)return {};
            inkPulse::reset();
            appearance22::resetPlayerReceipt();
            appearance22::inkNative::suspend();
        }
        Text token(s.name.c_str());
        session=std::move(s);locked=true;
        return token;
    }catch(const std::exception&){
        resumeInk(s);
        SKSE::log::warn("[PSQ-DSR] capture unavailable");
        return {};
    }
}
int compose(Tag*,Text token){
    std::scoped_lock g(faceLock);
    auto& s=session;
    if(s.name.empty()||s.name!=token.c_str()||!gate(s))return -1;
    try{
        const auto path=capturePath(s);
        auto live=readHead(path);
        if(!header(live))return -2;
        const auto own=sd::extract(live);
        // Only an explicit menu save may replace an existing edited profile.
        // On first use, import the matching legacy DSR preset without touching it.
        const bool resync=s.from==s.to&&!s.store&&!s.preview;
        if(!resync&&(s.store||(!fs::exists(facePath(s.from))&&imported(s,s.from).is_null()))){
            if(!put(facePath(s.from),own))return -3;
        }
        if(s.from==s.to&&!resync)return 0;
        auto target=imported(s,s.to);
        if(target.is_null()&&!fs::exists(facePath(s.to))){
            if(resync)return 0;
            // First edit starts from a copy. Future writes are independent.
            if(!put(facePath(s.to),own))return -4;
            return 0;
        }
        if(!header(target))return -5;
        if(target==own)return 0;
        const auto result=sd::compose(live,target);
        if(!gate(s)||result.is_null()||!put(path,result))return -6;
        s.prepared=true;
        return 1;
    } catch(const std::exception&){
        SKSE::log::warn("[PSQ-DSR] invalid face capture, kept current appearance");
        return -7;
    }
}
bool authorize(Tag*,Text token){
    // One hand-off, only for the same world, quest owner and UI boundary.
    std::scoped_lock g(faceLock);
    if(!session.prepared||session.name!=token.c_str()||!gate(session))return false;
    session.prepared=false;
    return true;
}
bool finish(Tag*,Text token,bool ok){
    Session s;
    {
        std::scoped_lock g(faceLock);
        if(session.name.empty()||session.name!=token.c_str())return false;
        s=std::move(session);session={};locked=false;
    }
    ok=ok&&gate(s);
    if(ok&&s.preview)preview=s.to;
    eraseCapture(s);
    resumeInk(s);
    SKSE::log::info("[PSQ-DSR] face {}->{} owner={} epoch={} editor={} saved={} ok={}",s.from,s.to,s.owner,s.epoch,s.preview,s.store,ok);
    return ok;
}
bool grounded(Tag*){
    auto* a=Player::GetSingleton();
    return a&&a->Is3DLoaded()&&!a->IsOnMount()&&!a->IsDead()&&!externalFormCompat::SceneBlocked(a)&&external33::Airborne(nullptr,psqQuest())==0;
}
bool mayStart(RE::Actor* p){
    if(!active(p))return true;
    // Called before the PSQ direction and snapshot are published, for both keys.
    if(!locked&&!editing&&grounded(nullptr))return true;
    SKSE::log::info("[PSQ-DSR] transform skipped while editing, airborne, mounted or in scene");
    return false;
}
bool sharedKey(Tag*,int key){
    auto q=loaded?GameplayQuest(psqQuest()):ScriptObject{};
    auto* v=q?AutoField(q,"HotkeyHenshin"):nullptr;
    return v&&v->IsInt()&&key==v->GetSInt();
}
bool permitMagic(Tag*,RE::Actor* p){
    return active(p)&&choice(sd::wings)==sd::race&&magicWing()&&!foreignWing(p);
}
Spell* request(Tag*,RE::Actor* a){
    auto* p=Player::GetSingleton();
    if(!p||a!=p||!current(p,0,0)||locked||editing||!grounded(nullptr))return nullptr;
    auto* power=read<Spell>(GameplayQuest(psqQuest()),"HenshinSpell");
    if(!power||power!=weilong::form<Spell>(0x1241))return nullptr;
    return power;
}
void Register(RE::BSScript::IVirtualMachine* vm){
    installed=onDisk();if(!installed)return;
    constexpr auto cls="PSQDSR052";
    vm->RegisterFunction("Managed",cls,managed);
    vm->RegisterFunction("Valid",cls,valid);
    vm->RegisterFunction("WorldForm",cls,world);
    vm->RegisterFunction("Source",cls,source);
    vm->RegisterFunction("Grant",cls,grant);
    vm->RegisterFunction("DisplayForm",cls,display);
    vm->RegisterFunction("FinishEditor",cls,finishEditor);
    vm->RegisterFunction("RecoverFace",cls,recover);
    vm->RegisterFunction("BeginFace",cls,begin);
    vm->RegisterFunction("ComposeFace",cls,compose);
    vm->RegisterFunction("AuthorizeFace",cls,authorize);
    vm->RegisterFunction("FinishFace",cls,finish);
    vm->RegisterFunction("Defer",cls,defer);
    vm->RegisterFunction("OwnFlight",cls,ownFlight);
    vm->RegisterFunction("Grounded",cls,grounded);
    vm->RegisterFunction("PermitMagic",cls,permitMagic);
    vm->RegisterFunction("SharedKey",cls,sharedKey);
    vm->RegisterFunction("Power",cls,request);
}
}
