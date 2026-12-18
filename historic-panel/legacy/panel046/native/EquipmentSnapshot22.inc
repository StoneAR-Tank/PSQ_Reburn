#ifdef AddForm
#undef AddForm
#endif
namespace appearance22 {
Task BuildSnapshotPlan31(Job&,const Forms&,const Forms&);
Task SnapshotRefused(Job& j){
    co_await j.global("Debug","Notification",String("$PSQ_EquipmentRecoveryPending"));
    co_return 0;
}
Forms ListContents(RE::BGSListForm* list){
    Forms result;
    list->ForEachForm([&](RE::TESForm* f){result.push_back(f);return RE::BSContainer::ForEachResult::kContinue;});
    return result;
}
bool MergeCopies(Forms& forms,std::vector<String>& keys,const Forms& previous,
                 const std::vector<String>& oldKeys,const Forms& pending){
    if(forms.size()!=keys.size())return false;
    for(size_t i=0;i<previous.size();++i){
        auto* form=previous[i];
        if(!form || std::find(pending.begin(),pending.end(),form)==pending.end())continue;
        if(i>=oldKeys.size())return false;
        if(oldKeys[i].empty())continue;
        auto found=std::find(forms.begin(),forms.end(),form);
        if(found==forms.end()){forms.push_back(form);keys.push_back(oldKeys[i]);}
        else {
            auto& key=keys[found-forms.begin()];
            if(!key.empty() && key!=oldKeys[i])return false;
            key=oldKeys[i];
        }
    }
    return true;
}
Task Snapshot(Job& j){
    using Clock=std::chrono::steady_clock;
    const auto started=Clock::now();
    auto* list=j.prop<RE::BGSListForm>("OrgArmorList");
    if(!list)co_return -1;
    const bool skipTail = EmptyTailWork30(j, list);
    RE::TESObjectARMO* retired = nullptr;
    if (!skipTail) {
        auto tailResult=co_await j.method(j.q,"CleanOriginalTransformTail",j.owner,j.busy,j.epoch);
        retired=tailResult.Unpack<RE::TESObjectARMO*>();
    }
    if(retired){
        auto worn=co_await j.engine(j.actor,"Actor","IsEquipped",static_cast<RE::TESForm*>(retired));
        if(worn.GetBool())co_return co_await SnapshotRefused(j);
    }
    const auto afterTail=Clock::now();
    if(j.flag("TransformInventoryLedgerReady")){
        auto saved=ListContents(list);
        if(saved.empty())saved.push_back(nullptr);
        co_await j.method(j.q,"CleanupTransformLedgerForLoad",j.owner,j.busy,j.epoch,saved);
    }
    if(!j.flag("TransformInventoryLedgerReady")){
        Value items,baseline,added;
        items.Pack(Forms(128,nullptr));
        baseline.Pack(std::vector<int>(128,0));added.Pack(std::vector<int>(128,0));
        if(!items.IsArray() || !baseline.IsArray() || !added.IsArray() ||
           !items.GetArray() || !baseline.GetArray() || !added.GetArray())co_return -1;
        auto& destItems=j.field("TransformInventoryItems");
        auto& destBase=j.field("TransformInventoryBaseline");
        auto& destAdded=j.field("TransformInventoryAdded");
        destItems=std::move(items);destBase=std::move(baseline);destAdded=std::move(added);
        j.field("TransformInventoryLedgerReady").SetBool(true);
    }
    const auto afterLedger=Clock::now();
    Forms protection;
    const int nativeProtection = co_await Protection30(j, protection);
    auto previous=ListContents(list);
    RetryDeferredClaims(j.actor,j.quest,j.q,protection,previous);
    auto pending=[&]{return j.field("TransformEquipmentRecoveryItems").Unpack<Forms>();};
    if(!previous.empty() || !pending().empty()){
        int kept=CommitOriginalLedger(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,j.busy,previous,static_cast<int>(previous.size()),
                                      protection,j.field("OriginalCopyForms").Unpack<Forms>(),j.field("OriginalCopyKeys").Unpack<std::vector<String>>());
        if(!kept){
            auto recovered=co_await j.method(j.q,"CommitPendingOriginalEquipment",previous,static_cast<int>(previous.size()),protection,j.owner,j.busy);
            kept=recovered.GetBool()?1:-1;
        }
        if(kept<0)co_return co_await SnapshotRefused(j);
    }
    const auto afterRecovery=Clock::now();
    Forms worn;
    if((external33::PluginVersion(nullptr,"powerofthree's Papyrus Extender")>=0) || (external33::PluginVersion(nullptr,"po3_PapyrusExtender")>=0)){
        auto result=co_await j.global("po3_sksefunctions","AddAllEquippedItemsToArray",j.actor);
        worn=result.Unpack<Forms>();
    }
    const auto beforeNative=Clock::now();
    auto slots=ReadTransformSnapshot(nullptr,j.actor,worn,protection,retired);
    constexpr unsigned primary[]{7,2,3,14,15,10,22};
    bool fallback=slots.size()<7;
    if(fallback)slots.assign(7,j.actor);
    const int fullScanSlots=fallback && worn.empty()?32:0;
    if(fullScanSlots){
        for(unsigned i=0;i<32;++i){
            auto exact=co_await j.engine(j.actor,"Actor","GetWornForm",static_cast<int>(1U<<i));
            worn.push_back(exact.Unpack<RE::TESForm*>());
        }
        for(size_t i=0;i<7;++i) slots[i]=worn[primary[i]];
    } else {
        for(size_t i=0;i<7;++i)if(slots[i]==j.actor){
            auto exact=co_await j.engine(j.actor,"Actor","GetWornForm",static_cast<int>(1U<<primary[i]));
            slots[i]=exact.Unpack<RE::TESForm*>();
        }
    }
    const auto afterNative=Clock::now();
    if(fallback){
        auto seen=Convert(protection);
        if(retired)seen.insert(retired->GetFormID());
        for(auto* f:worn)if(f && f->IsArmor() && seen.insert(f->GetFormID()).second)slots.push_back(f);
    }
    auto* tail=slots[5]?slots[5]->As<RE::TESObjectARMO>():nullptr;
    bool temporary=false;
    if(tail){
        if(auto* data=RE::TESDataHandler::GetSingleton()) temporary=CatalogTail30(*data,tail);
        else temporary=(co_await j.method(j.q,"IsPSQTransformTail",tail)).GetBool();
    }
    bool save52=j.flag("HenshinPenis");
    if(!save52)save52=(co_await j.global("StorageUtil","GetIntValue",j.form(),String("PSQ_HasPenis"),0)).GetSInt()==1;
    Forms originals(slots.begin()+7,slots.end());
    if(temporary)std::erase(originals,tail);
    auto recorded=originals;
    auto keys=CaptureOriginalCopies(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,j.busy,recorded);
    if(keys.size()!=recorded.size())co_return -1;
    if(!MergeCopies(recorded,keys,j.field("OriginalCopyForms").Unpack<Forms>(),
                    j.field("OriginalCopyKeys").Unpack<std::vector<String>>(),pending()))co_return co_await SnapshotRefused(j);
    Value formReceipt,keyReceipt;
    formReceipt.Pack(recorded);keyReceipt.Pack(keys);
    if(!formReceipt.IsArray() || !keyReceipt.IsArray() ||
       formReceipt.Unpack<Forms>()!=recorded || keyReceipt.Unpack<std::vector<String>>()!=keys)co_return -1;
    constexpr const char* saved[]{"OrgBoots","OrgArmor","OrgGloves","OrgHorns","OrgWings","OrgTail","OrgSlot52"};
    constexpr const char* toggles[]{"HenshinBoots","HenshinCuirass","HenshinGloves","HenshinHorn","HenshinWings","HenshinTail"};
    std::array<Value*,7> dest;
    std::array<RE::TESObjectARMO*,7> values{};
    for(size_t i=0;i<7;++i){
        dest[i]=&j.field(saved[i]);
        bool keep=i==6?save52:j.flag(toggles[i]);
        if(keep && slots[i] && !(i==5 && temporary))values[i]=slots[i]->As<RE::TESObjectARMO>();
    }
    // Validate the exact-copy receipts before replacing the last known outfit.
    if(!previous.empty())co_await j.engine(list,"FormList","Revert");
    for(auto* f:originals)list->AddForm(f);
    for(size_t i=0;i<7;++i){
        if(values[i])dest[i]->Pack(values[i]);
        else *dest[i]=Value(dest[i]->GetType());
    }
    j.field("OriginalCopyForms")=std::move(formReceipt);j.field("OriginalCopyKeys")=std::move(keyReceipt);
    j.field("HasOriginalCopyKeys").SetBool(std::any_of(keys.begin(),keys.end(),[](auto& key){return !key.empty();}));
    const auto beforePlan=Clock::now();
    auto planOriginals=ListContents(list);
    const bool planned=(co_await BuildSnapshotPlan31(j,planOriginals,protection))==1;
    if(j.flag("EnableEquipmentDiagnostics")){
        SKSE::log::info("[PSQ-PERF] entry.reads30 owner={} epoch={} emptyTail={} nativeProtection={} fullScanSlots={}",j.owner,j.epoch,skipTail,nativeProtection,fullScanSlots);
        const auto finished=Clock::now();
        auto sec=[](auto from,auto to){return std::chrono::duration<float>(to-from).count();};
        transformCaller::Report(std::format("[PSQ-PERF] entry.snapshot; owner={}; route={}; fullScanSlots={}; originals={}; planned={}; seconds={:.3f}",j.owner,fallback?"native-slot-fallback":"native",fullScanSlots,originals.size(),planned,sec(started,finished)),0);
        transformCaller::Report(std::format("[PSQ-PERF] entry.snapshot_times; owner={}; tailAndGuards={:.3f}; ledger={:.3f}; priorRecovery={:.3f}; readAndRecord={:.3f}; fullPlan={:.3f}",j.owner,sec(started,afterTail),sec(afterTail,afterLedger),sec(afterLedger,afterRecovery),sec(afterRecovery,beforePlan),sec(beforePlan,finished)),0);
        transformCaller::Report(std::format("[PSQ-PERF] entry.snapshot_native; owner={}; prepare={:.3f}; query={:.3f}",j.owner,sec(afterRecovery,beforeNative),sec(beforeNative,afterNative)),0);
    }
    co_return planned?1:-1;
}
}
