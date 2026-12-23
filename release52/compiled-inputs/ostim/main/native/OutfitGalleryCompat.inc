// Verified Outfit Gallery 2.6.0.3. Only game-owned callsites are changed.
namespace galleryCompat {
using Addr=std::uintptr_t;
using VisitFn=void(*)(RE::InventoryChanges*,RE::InventoryChanges::IItemChangeVisitor&);
using MaskFn=std::uint32_t(*)(RE::InventoryChanges*);
using TasksFn=void(*)(void*);
struct Site {Addr pc{},previous{};};
std::map<Addr,Addr> before;
Addr gallery{},skseModule{};
VisitFn visitOG{},visitPrior{};
MaskFn maskOG{},maskPrior{};
TasksFn tasks{};
std::atomic_bool installed{},active{};
std::atomic_uint64_t epoch{};
std::atomic_uint64_t primedEpoch{};
IDs visible,hidden;
struct HeadReceipt {
    RE::FormID id{};
    unsigned attached{},culled{};
    bool guarded{},cinematic{};
    bool operator==(const HeadReceipt&)const=default;
};
static HeadReceipt lastHead;
static RE::FormID currentHead{};
void record(const IDs& originals,const IDs& protectedItems,const IDs& selected){
    visible=protectedItems;visible.insert(selected.begin(),selected.end());
    auto* head=weilong::selectedHead();
    currentHead=head?head->GetFormID():0;
    if(currentHead)visible.insert(currentHead);
    hidden=originals;
    for(auto id:visible)hidden.erase(id);
}
ScriptObject questObject;
bool prime(std::uint64_t session){
    auto* q=weilong::form<RE::TESQuest>(0xd62);
    questObject=q?GameplayQuest(q):nullptr;
    auto* p=RE::PlayerCharacter::GetSingleton();
    if(!questObject || !p)return false;
    IDs parts;
    for(auto k:{"PSQSuccubusCuirass","PSQSuccubusBoots","PSQSuccubusGauntlets","PSQSuccubusHorns","PSQSuccubusWings","PSQSuccubusTail"}){
        auto* f=AutoField(questObject,k);
        if(f && f->IsObject())if(auto* item=f->Unpack<RE::TESForm*>())parts.insert(item->GetFormID());
    }
    if(auto* crown=weilong::selectedHead())parts.insert(crown->GetFormID());
    auto protect=Convert(appearance22::ReadProtectedArmor42(nullptr,p));
    auto* list=execution21::property<RE::BGSListForm>(questObject,"OrgArmorList");
    auto originals=list?Convert(appearance22::ListContents(list)):IDs{};
    std::scoped_lock guard(lock);
    if(epoch!=session||!active)return false;
    record(originals,protect,parts);
    primedEpoch=session;
    return true;
}
void select(bool value){
    if(!installed)return;
    auto* queue=SKSE::GetTaskInterface();
    if(!queue){if(active.exchange(false))++epoch;return;}
    if(active.exchange(value)==value)return;
    const auto session=++epoch;
    queue->AddTask([value,session]{
        if(epoch!=session || active!=value)return;
        if(value&&!prime(session)){
            if(epoch!=session)return;
            active=false;
            SKSE::log::warn("[PSQ-OG] missing player or quest, keeping Gallery in control");
        }
        if(!active){
            std::scoped_lock guard(lock);
            primedEpoch=0;currentHead=0;lastHead={};visible.clear();hidden.clear();
            questObject=nullptr;
        }
        if(auto* p=RE::PlayerCharacter::GetSingleton();p && p->Is3DLoaded()){
            if(auto* process=p->GetActorRuntimeData().currentProcess){
                process->Set3DUpdateFlag(RE::RESET_3D_FLAGS::kModel);
                process->Set3DUpdateFlag(RE::RESET_3D_FLAGS::kHead);
                p->Update3DModel();
            }
        }
    });
}
bool player(RE::InventoryChanges* inv){
    if(!active.load(std::memory_order_relaxed))return false;
    return psq::gallery::bypass(true,inv && inv->owner && inv->owner==RE::PlayerCharacter::GetSingleton());
}
void visit(RE::InventoryChanges* i,RE::InventoryChanges::IItemChangeVisitor& v){(player(i)?visitPrior:visitOG)(i,v);}
std::uint32_t mask(RE::InventoryChanges* i){return (player(i)?maskPrior:maskOG)(i);}
void reconcile(){
    if(!active||primedEpoch.load()!=epoch.load())return;
    if(questObject){
        auto flag=[](const char* key){auto* f=AutoField(questObject,key);return f && f->IsBool() && f->GetBool();};
        if(!flag("IsHenshinchu") && !flag("IsHenshined")){
            auto* global=weilong::form<RE::TESGlobal>(0xd65);
            if(!global || global->value<1){select(false);return;}
        }
        for(auto key:{"UninstallPrepared","UninstallCleanupBusy"}) {
            auto* field=AutoField(questObject,key);
            if(field && field->IsBool() && field->GetBool()){select(false);return;}
        }
    }
    auto* p=RE::PlayerCharacter::GetSingleton();
    if(!p || !p->Is3DLoaded())return;
    const auto skin=p->GetSkin();
    bool counted501=false;
    std::scoped_lock guard(lock);
    HeadReceipt head{currentHead,0,0,currentHead&&visible.contains(currentHead),
        currentHead&&coronation::requestedByRose(currentHead)};
    for(bool first:{false,true}){
        const auto& b=p->GetBiped(first);
        if(!b)continue;
        for(unsigned s=0;s<32;++s){
            const auto& e=b->objects[s];
            auto* n=e.partClone.get();
            if(!e.item || !n)continue;
            auto id=e.item->GetFormID();
            if(!first&&head.id&&id==head.id)head.attached|=1u<<s;
            if(!n->GetAppCulled())continue;
            const bool incoming=coronation::requestedByRose(id);
            if(psq::gallery::reveal(true,e.item==skin || visible.contains(id) || incoming,
                hidden.contains(id) || ownership.Contains(n) || coronation::protectedByRose(n))){
                n->SetAppCulled(false);
                if(incoming&&!first && coronation::live){
                    // GetAppCulled above eliminates duplicate writes on shared roots.
                    // A new Gallery cull must be reversed before this frame renders.
                    if(!counted501)++coronation::live->suit.galleryFrames;
                    counted501=true;
                    ++coronation::live->suit.galleryRestored;
                }
            }
            if(!first&&head.id&&id==head.id&&n->GetAppCulled())head.culled|=1u<<s;
        }
    }
    if(lastHead!=head){
        SKSE::log::info("[PSQ-GEAR] head form={:08X} attached={:08X} culled={:08X} selected={} cinematic={}",
            head.id,head.attached,head.culled,head.guarded,head.cinematic);
        lastHead=head;
    }
}
void afterTasks(void* pool){
    tasks(pool);
    reconcile(); // drops the visibility lock before touching any effect leases
    if(active)coronation::afterGallery();
}
template<class T>T read(Addr at){T result;std::memcpy(&result,reinterpret_cast<const void*>(at),sizeof result);return result;}
bool readable(Addr a,std::size_t count,Addr* module=nullptr){
    REX::W32::MEMORY_BASIC_INFORMATION m{};
    if(!a || !REX::W32::VirtualQuery(reinterpret_cast<void*>(a),&m,sizeof m) || m.state!=0x1000 ||
        (m.protect & 0x101) || !m.protect || count>m.regionSize || a-reinterpret_cast<Addr>(m.baseAddress)>m.regionSize-count)return false;
    if(module)*module=reinterpret_cast<Addr>(m.allocationBase);
    return true;
}
Addr relative(Addr p){return p+5+read<std::int32_t>(p+1);}
Addr endpoint(Addr p,Addr module){
    for(unsigned n=0;n<5;++n){
        Addr owner{};
        if(!readable(p,6,&owner))return 0;
        if(owner==module)return p;
        if(read<unsigned char>(p)==0xe9){p=relative(p);continue;}
        if(read<std::uint16_t>(p)!=0x25ff)return 0;
        auto slot=p+6+read<std::int32_t>(p+2);
        if(!readable(slot,sizeof(Addr)))return 0;
        p=read<Addr>(slot);
    }
    return 0;
}
void capture(){
    std::error_code ec;
    if(!std::filesystem::is_regular_file("Data/SKSE/Plugins/PSQ/OutfitGalleryCompat.enabled",ec))return;
    gallery=reinterpret_cast<Addr>(REX::W32::GetModuleHandleA("OutfitGallery.dll"));
    if(!psq::gallery::enabled(true,gallery!=0) || REL::Module::IsVR())return;
    const auto nt=gallery+read<std::uint32_t>(gallery+0x3c);
    if(read<std::uint32_t>(nt+8)!=0x6b17bcd3 || read<std::uint32_t>(nt+0x50)!=0x318000)return;
    auto v=REL::Module::get().version();
    auto name=std::format("skse64_{}_{}_{}.dll",v.major(),v.minor(),v.patch());
    skseModule=reinterpret_cast<Addr>(REX::W32::GetModuleHandleA(name.c_str()));
    if(!skseModule)return;
    // Capture without writing. A candidate becomes an instruction site only after
    // Gallery itself redirects precisely this call to one of its two known wrappers.
    for(auto a:{REL::RelocationID(24220,24724).address(),REL::RelocationID(24221,24725).address(),REL::RelocationID(24231,24735).address()}){
        if(!readable(a,0x1000)){before.clear();return;}
        for(auto pc=a;pc+5<=a+0x1000;++pc)
            if(read<unsigned char>(pc)==0xe8)before.emplace(pc,relative(pc));
    }
}
void install(){
    if(before.empty() || installed)return;
    Site worn{},hair{};
    bool ambiguous=false;
    for(auto [pc,original]:before){
        if(read<unsigned char>(pc)!=0xe8)continue;
        auto now=relative(pc);
        if(original==now)continue;
        auto target=endpoint(now,gallery);
        Site* s=target==gallery+0x1b15f0?&worn:target==gallery+0x1a94f0?&hair:nullptr;
        if(!s)continue;
        if(s->pc || !readable(original,6) || endpoint(original,gallery)){ambiguous=true;break;}
        *s={pc,original};
    }
    before.clear();
    // SKSE's two ProcessTasks calls; both must still resolve to the very same
    // SKSE entry before adding the post-queue visibility pass.
    auto second=REL::RelocationID(35582,36588).address()+0x1c;
    auto start=REL::RelocationID(35565,36564).address();
    Addr first{},taskTarget{};
    if(readable(second,5) && read<unsigned char>(second)==0xe8)taskTarget=endpoint(relative(second),skseModule);
    if(taskTarget && readable(start,0x1000)){
        for(auto pc=start;pc+5<=start+0x1000;++pc)
            if(read<unsigned char>(pc)==0xe8 && endpoint(relative(pc),skseModule)==taskTarget){
                if(first){ambiguous=true;break;}first=pc;
            }
    }
    if(ambiguous || !worn.pc || !hair.pc || !first || !taskTarget){
        SKSE::log::warn("[PSQ-OG] unverified or ambiguous Gallery/SKSE call chain; adapter idle");return;
    }
    visitPrior=reinterpret_cast<VisitFn>(worn.previous);visitOG=reinterpret_cast<VisitFn>(relative(worn.pc));
    maskPrior=reinterpret_cast<MaskFn>(hair.previous);maskOG=reinterpret_cast<MaskFn>(relative(hair.pc));
    tasks=reinterpret_cast<TasksFn>(taskTarget);
    SKSE::AllocTrampoline(128);
    auto& tr=SKSE::GetTrampoline();
    tr.write_call<5>(worn.pc,visit);tr.write_call<5>(hair.pc,mask);
    tr.write_call<5>(first,afterTasks);tr.write_call<5>(second,afterTasks);
    installed=true;
    SKSE::log::info("[PSQ-OG] verified Gallery 2.6.0 chains installed worn={:x} mask={:x}",worn.pc,hair.pc);
}
void load(bool resume){
    if(!installed)return;
    ++epoch;active=false;questObject=nullptr;
    {std::scoped_lock guard(lock);primedEpoch=0;currentHead=0;lastHead={};visible.clear();hidden.clear();}
    if(!resume)return;
    auto* q=weilong::form<RE::TESQuest>(0xd62);
    questObject=q?GameplayQuest(q):nullptr;
    auto flag=[](const char* k){auto* f=questObject?AutoField(questObject,k):nullptr;return f && f->IsBool() && f->GetBool();};
    auto* dir=questObject?AutoField(questObject,"AppearanceTransformDirection"):nullptr;
    auto* g=weilong::form<RE::TESGlobal>(0xd65);
    select(psq::gallery::loaded(flag("IsHenshined"),flag("IsHenshinchu") && dir && dir->IsInt() && dir->GetSInt()==1,g && g->value>=1,flag("UninstallPrepared")||flag("UninstallCleanupBusy")));
}
}
