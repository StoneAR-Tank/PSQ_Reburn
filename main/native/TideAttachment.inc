// Inside appearance22. Optimize only an unambiguous player transition with
// no pre-existing PSQ attachment. 0 delegates before the first write, 1/2
// mean completed success/refusal and -1 hands off to operation recovery.
// Neither a delayed mesh nor a provider failure can replay inventory writes.
namespace tide52 {
static void stage501(Job&,bool exit=false);
// Single, game-thread-only witness. This can never authorize an equip or
// clear. If equipment changes, let the regular clothing path decide again.
struct Concealed {int owner{},epoch{};unsigned item{};};
static Concealed concealed;

using Armor=RE::TESObjectARMO;
using Data=RE::TESDataHandler;
constexpr auto bit52=4194304u;
constexpr auto plugin="SOS - TRX - Futanari Addon.esp";
static Armor* worn(Job& j,unsigned bit){
    return j.actor->GetWornArmor(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(bit));
}
static bool retired(const Job& j,const Armor* item){
    if(!item)return false;
    for(auto key:{"FemaleSchlongA","FemaleSchlongB","FemaleSchlongC","FemaleSchlongD","FemaleSchlongE"})
        if(j.prop<Armor>(key)==item)return true;
    return false;
}
static bool special(const Job& j,Data& data,Armor* torso){
    if(!torso)return false;
    const auto local=torso->GetFormID()&4095u;
    if((local!=2074&&local!=2103)||data.LookupForm<Armor>(local,"HDT SMP Object - Simple.esp")!=torso)return false;
    if(j.flag("GTSoftbodyCacheReady"))return j.flag("GTSoftbodyCacheAvailable");
    return data.LookupForm<Armor>(2053,"HDT SMP Object - Simple.esp")&&data.LookupForm<Armor>(2080,"HDT SMP Object - Simple.esp");
}
static Armor* model(Job& j,Data& data){
    const int ube=IsUBEActor(nullptr,j.actor);
    if(ube!=0)return ube==1?ubeFuta::Resolve(nullptr,j.actor):nullptr;
    if(!outfitPlanner28::Loaded(data,plugin)||
       (!external33::HasResource("Data/meshes/[TRX] Futa addon/Regular/trx_schlong_1.nif")&&
        !external33::HasResource("Data/meshes/[TRX] Futa addon/trx_schlong_1.nif")))return nullptr;
    auto* wanted=j.prop<Armor>("PlayerSuccubusSchlong");
    Armor* first=nullptr;
    for(unsigned i=0;i<3;++i){
        auto* a=data.LookupForm<Armor>(224269-2*i,plugin);
        if(!a)a=data.LookupForm<Armor>(2114-2*i,plugin);
        if(i==0)first=a;
        if(a&&a==wanted)return a;
    }
    return first;
}
static bool covered(Job& j,Data& data,Armor* selected){
    auto* top=worn(j,4);
    auto* bottom=worn(j,524288);
    auto* current=worn(j,bit52);
    return (top&&top!=selected&&!special(j,data,top))||(bottom&&bottom!=selected)||
           (current&&current!=selected&&!retired(j,current));
}
struct Snapshot {
    Armor* item{};Armor* original{};
    int has{},added{},clothed{},size{},skin{},gender{},keep{};
    TideBatch read;
    void request(Job& j){
        for(auto k:{"PSQ_TRXFutaItem","PSQ_TRXFutaOriginal52"})
            read.add(j.global("StorageUtil","GetFormValue",j.form(),String(k),static_cast<RE::TESForm*>(nullptr)));
        for(auto k:{"PSQ_HasPenis","PSQ_TRXFutaAdded","PSQ_TRXFutaClothed","PSQ_TRXFutaSizeOwned","PSQ_BCNGFutaOwned","PSQ_TRXFutaGenderOwned","PSQ_StillEquipPenis"})
            read.add(j.global("StorageUtil","GetIntValue",j.form(),String(k),0));
    }
    bool decode(){
        if(!read.ok())return false;
        for(unsigned i=0;i<2;++i){
            const auto& v=read[i];
            if(v.IsNoneObject())continue;
            if(!v.IsObject())return false;
            if(!v.GetObject())continue;
            auto* a=v.Unpack<Armor*>();
            if(!a)return false;
            (i?original:item)=a;
        }
        unsigned n=2;
        for(int* out:{&has,&added,&clothed,&size,&skin,&gender,&keep}){
            const auto& v=read[n++];
            if(!v.IsInt()||(v.GetSInt()!=0&&v.GetSInt()!=1))return false;
            *out=v.GetSInt();
        }
        return true;
    }
};
static bool eligible(Job& j){
    return j.current()&&j.actor&&j.actor==RE::PlayerCharacter::GetSingleton()&&j.actor==j.prop<RE::Actor>("PlayerRef")&&
        j.actor->GetActorBase()&&j.actor->GetActorBase()->GetSex()==RE::SEX::kFemale&&
        !j.flag("UninstallPrepared")&&!j.flag("UninstallCleanupBusy")&&!j.flag("AppearanceRecoveryRequested")&&
        !j.flag("AppearanceRecoveryPending")&&!j.flag("AppearanceRecoveryInProgress");
}
static auto set(Job& j,const char* k,int value){
    return j.global("StorageUtil","SetIntValue",j.form(),String(k),value);
}
static auto setItem(Job& j,const char* k,Armor* item){
    return j.global("StorageUtil","SetFormValue",j.form(),String(k),static_cast<RE::TESForm*>(item));
}
static auto unset(Job& j,const char* k){
    return j.global("StorageUtil","UnsetIntValue",j.form(),String(k));
}
static bool stored(const Value& v,int value){return v.IsInt()&&v.GetSInt()==value;}
static Task enter(Job& j){
    if(!eligible(j)||!j.flag("HenshinPenis"))co_return 0;
    auto started=SlotClock49::now();
    Snapshot s;s.request(j);
    co_await s.read.issue(j);
    if(!eligible(j))co_return -1;
    if(!s.decode()||s.has||s.keep||s.item||s.added||s.size||s.skin||s.gender||s.clothed||
       !j.flag("HenshinPenis")||!j.flag("IsHenshined"))co_return 0;
    auto* data=Data::GetSingleton();
    auto* manager=RE::ActorEquipManager::GetSingleton();
    if(!data||!manager)co_return 0;
    auto* item=model(j,*data);
    auto* slot=worn(j,bit52);
    if(!item||slot==item||item->GetSlotMask().underlying()!=bit52||retired(j,item))co_return 0;
    auto* original=slot;
    if(retired(j,original)||original==data->LookupForm<Armor>(45056,"PSQ PlayerSuccubusQuest.esm"))original=nullptr;
    if(s.original&&s.original!=original)co_return 0;
    const auto state=ReadArmorState(nullptr,j.actor,item);
    if(state.size()!=2||state[0]<0||state[1])co_return 0;
    const bool borrowed=state[0]==0;
    const bool hidden=covered(j,*data,item);
    const auto begin=SlotClock49::now();
    if(!j.current())co_return -1;
    if(borrowed){
        j.actor->AddObjectToContainer(item,nullptr,1,nullptr);
        const auto receipt=ReadArmorState(nullptr,j.actor,item);
        if(receipt.size()!=2||receipt[0]!=1)co_return -1;
    }
    if(!hidden){
        // A non-queued equip (as in restore52). The state is read back
        // before publishing any ownership, not inferred from a timer.
        manager->EquipObject(j.actor,item,nullptr,1,nullptr,false,false,false,true);
        if(worn(j,bit52)!=item){
            const auto now=ReadArmorState(nullptr,j.actor,item);
            if(borrowed&&now.size()==2&&now[0]==1&&!now[1])
                j.actor->RemoveItem(item,1,RE::ITEM_REMOVE_REASON::kRemove,nullptr,nullptr);
            if(original&&!worn(j,bit52)){
                const auto saved=ReadArmorState(nullptr,j.actor,original);
                if(saved.size()==2&&saved[0]>0&&!saved[1])
                    manager->EquipObject(j.actor,original,nullptr,1,nullptr,false,false,false,true);
            }
            SKSE::log::warn("[PSQ-ROSE] TRX equipment declined owner={} item={:08X}",j.owner,item->GetFormID());
            co_await j.global("Debug","Notification",String(psq::paneltext::Resolve("TRX 装备未能穿戴，已撤回临时物品并尝试恢复原装备。").c_str()));
            co_return 2;
        }
    }
    const auto committed=SlotClock49::now();
    TideBatch post;
    post.add(setItem(j,"PSQ_TRXFutaItem",item));
    post.add(set(j,"PSQ_TRXFutaAdded",borrowed));
    post.add(set(j,"PSQ_TRXFutaClothed",hidden));
    post.add(set(j,"PSQ_HasPenis",1));
    post.add(set(j,"PSQ_TRXFutaTransformed",1));
    post.add(setItem(j,"PSQ_TRXFutaOriginal52",original));
    co_await post.issue(j);
    if(!j.current())co_return -1;
    if(!post.ok()||!post[0].IsObject()||post[0].Unpack<Armor*>()!=item||
       !stored(post[1],borrowed)||!stored(post[2],hidden)||!stored(post[3],1)||!stored(post[4],1)||
       (original&&(!post[5].IsObject()||post[5].Unpack<Armor*>()!=original))){
        // A rejected receipt occurs *after* the inventory transaction. Revoke
        // only the exact claim we just created, never a second/foreign copy.
        auto check=ReadArmorState(nullptr,j.actor,item);
        const int expected=state[0]+int(borrowed);
        if(!eligible(j)||check.size()!=2||check[0]!=expected)co_return -1;
        if(!hidden&&worn(j,bit52)==item){
            manager->UnequipObject(j.actor,item,nullptr,1,nullptr,false,false,false,true);
            if(!j.current())co_return -1;
            check=ReadArmorState(nullptr,j.actor,item);
        }
        if(check.size()!=2||check[0]!=expected||check[1]||worn(j,bit52)==item)co_return -1;
        if(borrowed){
            j.actor->RemoveItem(item,1,RE::ITEM_REMOVE_REASON::kRemove,nullptr,nullptr);
            check=ReadArmorState(nullptr,j.actor,item);
            if(!j.current()||check.size()!=2||check[0]!=0)co_return -1;
        }
        if(!hidden&&original&&!worn(j,bit52)){
            const auto saved=ReadArmorState(nullptr,j.actor,original);
            if(saved.size()==2&&saved[0]>0&&!saved[1])
                manager->EquipObject(j.actor,original,nullptr,1,nullptr,false,false,false,true);
        }
        if(!j.current())co_return -1;
        TideBatch undo;
        for(auto* key:{"PSQ_TRXFutaAdded","PSQ_TRXFutaClothed","PSQ_HasPenis","PSQ_TRXFutaTransformed"})
            undo.add(unset(j,key));
        undo.add(j.global("StorageUtil","UnsetFormValue",j.form(),String("PSQ_TRXFutaItem")));
        if(!s.original&&(!original||worn(j,bit52)==original))
            undo.add(j.global("StorageUtil","UnsetFormValue",j.form(),String("PSQ_TRXFutaOriginal52")));
        co_await undo.issue(j);
        SKSE::log::warn("[PSQ-ROSE] native52 receipt failure owner={} loan={} rollbackDispatched={}",
                        j.owner,borrowed,undo.ok());
        co_return -1;
    }
    const auto published=SlotClock49::now();
    concealed={j.owner,j.epoch,hidden?item->GetFormID():0u};
    stage501(j);
    SKSE::log::info("[PSQ-ROSE] native52 enter owner={} epoch={} item={:08X} covered={} added={} readsMs={:.2f} inventoryMs={:.2f} publishMs={:.2f} providerMs={:.2f} totalMs={:.2f}",
        j.owner,j.epoch,item->GetFormID(),hidden,borrowed,SlotMs49(started,begin),SlotMs49(begin,committed),SlotMs49(committed,published),
        SlotMs49(published,SlotClock49::now()),SlotMs49(started,SlotClock49::now()));
    co_return 1;
}
static Task clearScale(Job& j){
    if(!external33::HasNiOverride(nullptr))co_return 1;
    const std::array names{"NPC Genitals01 [Gen01]","NPC GenitalsScrotum [GenScrot]"};
    TideBatch remove,refresh;
    for(auto* name:names)for(bool first:{false,true})
        remove.add(j.global("NiOverride","RemoveNodeTransformScale",j.ref(),first,true,String(name),String("PSQ_TRXFuta")));
    co_await remove.issue(j);
    if(!j.current()||!remove.ok())co_return -1;
    unsigned n=0;
    for(auto* name:names)for(bool first:{false,true}){
        const auto& result=remove[n++];
        if(!result.IsBool())co_return -1;
        auto* root=j.actor->Get3D(first);
        if(result.GetBool()&&root&&root->GetObjectByName(String(name)))
            refresh.add(j.global("NiOverride","UpdateNodeTransform",j.ref(),first,true,String(name)));
    }
    if(!refresh.empty())co_await refresh.issue(j);
    if(!j.current()||!refresh.ok())co_return -1;
    co_await unset(j,"PSQ_TRXFutaSizeOwned");
    co_return 1;
}
static Task leave(Job& j){
    if(!eligible(j)||!NormalSlotExit43(j))co_return 0;
    auto started=SlotClock49::now();
    Snapshot s;s.request(j);
    co_await s.read.issue(j);
    if(!eligible(j)||!NormalSlotExit43(j))co_return -1;
    auto* data=Data::GetSingleton();
    auto* manager=RE::ActorEquipManager::GetSingleton();
    if(!data||!manager||!s.decode()||s.keep||!s.has||!s.item||s.item!=model(j,*data)||
       s.item->GetSlotMask().underlying()!=bit52||s.item==s.original||retired(j,s.item))co_return 0;
    auto pre=ReadArmorState(nullptr,j.actor,s.item);
    if(pre.size()!=2||pre[0]<1||(s.added&&pre[0]!=1))co_return 0;
    const auto begin=SlotClock49::now();
    if(s.size&&(co_await clearScale(j))<0)co_return -1;
    if(s.skin)co_await j.method(j.q,"RestoreBCNGFutaSkin",j.actor);
    if(!eligible(j)||!NormalSlotExit43(j))co_return -1;
    const auto before=SlotClock49::now();
    auto* current=worn(j,bit52);
    auto state=ReadArmorState(nullptr,j.actor,s.item);
    if(state.size()!=2||state[0]<1||(s.added&&state[0]!=1))co_return -1;
    if(current==s.item||state[1]){
        manager->UnequipObject(j.actor,s.item,nullptr,1,nullptr,false,false,false,true);
        if(!j.current())co_return -1;
        const auto actual=ReadArmorState(nullptr,j.actor,s.item);
        if(actual.size()!=2||actual[0]!=state[0]||actual[1]||worn(j,bit52)==s.item){
            SKSE::log::warn("[PSQ-ROSE] native52 keeping receipt on refused unequip owner={} item={:08X}",
                j.owner,s.item->GetFormID());
            co_return -1;
        }
    }
    if(s.added){
        // A recorded claim and a sole copy are both necessary. Never consume
        // an ambiguous human copy if an external mod changed inventory.
        j.actor->RemoveItem(s.item,1,RE::ITEM_REMOVE_REASON::kRemove,nullptr,nullptr);
        auto after=ReadArmorState(nullptr,j.actor,s.item);
        if(after.size()!=2||after[0]!=0)co_return -1;
    }
    bool restoreRefused=false;
    if((!current||current==s.item)&&s.original&&!retired(j,s.original)&&!worn(j,bit52)){
        const auto orig=ReadArmorState(nullptr,j.actor,s.original);
        if(orig.size()==2&&orig[0]>0&&!orig[1]){
            manager->EquipObject(j.actor,s.original,nullptr,1,nullptr,false,false,false,true);
            if(!j.current())co_return -1;
            restoreRefused=worn(j,bit52)!=s.original;
        }
    }
    const auto detached=SlotClock49::now();
    TideBatch clear;
    clear.add(set(j,"PSQ_HasPenis",0));
    clear.add(unset(j,"PSQ_TRXFutaAdded"));
    clear.add(unset(j,"PSQ_TRXFutaClothed"));
    clear.add(unset(j,"PSQ_TRXFutaTransformed"));
    clear.add(j.global("StorageUtil","UnsetFormValue",j.form(),String("PSQ_TRXFutaItem")));
    if(!restoreRefused)clear.add(j.global("StorageUtil","UnsetFormValue",j.form(),String("PSQ_TRXFutaOriginal52")));
    // Combine independent removals. A positive gender claim must remain
    // recorded until its provider has been asked to release the override.
    if(!s.gender)clear.add(unset(j,"PSQ_TRXFutaGenderOwned"));
    co_await clear.issue(j);
    if(!clear.ok()||!stored(clear[0],0)||!j.current())co_return -1;
    auto* power=j.prop<RE::SpellItem>("PowerOfFutanari");
    if(power&&j.actor->HasSpell(power))j.actor->RemoveSpell(power);
    if(s.gender)stage501(j,true);
    if(restoreRefused){
        SKSE::log::warn("[PSQ-ROSE] native52 original restore declined owner={} preserving original claim",j.owner);
        co_return -1;
    }
    SKSE::log::info("[PSQ-ROSE] native52 exit owner={} epoch={} item={:08X} removed={} readMs={:.2f} providerMs={:.2f} inventoryMs={:.2f} clearMs={:.2f} totalMs={:.2f}",
        j.owner,j.epoch,s.item->GetFormID(),s.added,SlotMs49(started,begin),SlotMs49(begin,before),SlotMs49(before,detached),SlotMs49(detached,SlotClock49::now()),
        SlotMs49(started,SlotClock49::now()));
    co_return 1;
}
}

namespace tide52 {
static bool ready501(Job& j){
    return eligible(j) && j.flag("IsHenshined") && j.flag("HenshinPenis") &&
           !j.flag("AppearanceEditBusy") && !j.flag("IsHenshinchu");
}
static bool stillCovered(Job& j,Armor* expected=nullptr){
    if(!concealed.item||concealed.owner!=j.owner||concealed.epoch!=j.epoch||
       !ready501(j)||!j.actor->Is3DLoaded())return false;
    auto* data=Data::GetSingleton();
    auto* item=data?model(j,*data):nullptr;
    if(!data||!item||item->GetFormID()!=concealed.item||(expected&&expected!=item)||
       worn(j,bit52)==item||!covered(j,*data,item))return false;
    const auto state=ReadArmorState(nullptr,j.actor,item);
    return state.size()==2&&state[0]>0&&!state[1];
}
static bool exitReady18(Job& j){
    return eligible(j)&&!j.flag("IsHenshined")&&!j.flag("AppearanceEditBusy")&&!j.flag("IsHenshinchu");
}
static Task clearGender18(Job& j){
    if(!exitReady18(j))co_return -1;
    auto owned=co_await j.global("StorageUtil","GetIntValue",j.form(),String("PSQ_TRXFutaGenderOwned"),0);
    if(!exitReady18(j)||!owned.IsInt()||owned.GetSInt()!=1)co_return -1;
#if !defined(PSQ_TARGET_OSTIM)
    auto* data=Data::GetSingleton();
    auto provider=j.field("SexLab");
    if(data&&provider.IsObject()&&provider.GetObject()&&outfitPlanner28::Loaded(*data,"SexLab.esm"))
        co_await j.method(provider.GetObject(),"ClearForcedGender",j.actor);
#endif // PSQ_TARGET_OSTIM
    if(!exitReady18(j))co_return -1;
    co_await unset(j,"PSQ_TRXFutaGenderOwned");
    co_return 1;
}
static Task providers501(Job& j){
    auto* data=Data::GetSingleton();
    if(!data||!ready501(j))co_return -1;
    TideBatch queues;
    if(!stillCovered(j)){
        queues.add(j.method(j.q,"QueueBCNGFutaSkin",j.actor));
        queues.add(j.method(j.q,"QueueTRXFutaSize",j.actor));
        co_await queues.issue(j);
    }else{
        SKSE::log::info("[PSQ-PERF] covered52 owner={} epoch={} stage=unlock providerWrites=0",j.owner,j.epoch);
    }
    if(!ready501(j))co_return -1;
#if !defined(PSQ_TARGET_OSTIM)
    auto provider=j.field("SexLab");
    if(j.flag("AutoGenderSwitch")&&provider.IsObject()&&provider.GetObject()&&outfitPlanner28::Loaded(*data,"SexLab.esm")){
        const auto gender=co_await j.method(provider.GetObject(),"GetGender",j.actor);
        if(!ready501(j))co_return -1;
        if(gender.IsInt()&&gender.GetSInt()==1&&j.flag("AutoGenderSwitch")){
            co_await j.method(provider.GetObject(),"TreatAsMale",j.actor);
            if(!ready501(j))co_return -1;
            const auto owned=co_await set(j,"PSQ_TRXFutaGenderOwned",1);
            if(!stored(owned,1))co_return -1;
        }
    }
#endif // PSQ_TARGET_OSTIM

    co_return queues.ok()?1:-1;
}
}
