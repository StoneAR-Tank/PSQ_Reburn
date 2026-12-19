#ifdef AddForm
#undef AddForm
#endif
namespace appearance22 {
struct StripInputs52 {
    std::uint64_t menu{};
    RE::FormID protect{},worn{};
    bool enabled{};
};
struct SnapshotInputs50 {
    StripInputs52 strip;
    Forms worn;
    int mode{};
    bool hide{},save52{}; RE::TESObjectARMO* managed52{};
};
Task ReadSnapshotInputs50(Job&,SnapshotInputs50&);
Task ReadExactSlots50(Job&,Forms&,Forms&,bool);
Task BuildSnapshotPlan31(Job&,const Forms&,const Forms&,const SnapshotInputs50&);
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
    if(!list || !j.current() || j.prop<RE::Actor>("PlayerRef")!=j.actor)co_return -1;
    const bool skipTail = EmptyTailWork30(j, list);
    const auto inspected=Clock::now();
    RE::TESObjectARMO* retired = nullptr;
    Forms protection;
    int nativeProtection=0;
    if (!skipTail) {
        nativeProtection=co_await Protection30(j,protection);
        const auto result=co_await CleanOriginalTail50(j,list,protection,retired);
        if(result<0 || !j.current())co_return -1;
        if(!result)co_return co_await SnapshotRefused(j);
    }
    const auto afterTail=Clock::now();
    if(j.flag("TransformInventoryLedgerReady")){
        auto saved=ListContents(list);
        if(saved.empty())saved.push_back(nullptr);
        co_await j.method(j.q,"CleanupTransformLedgerForLoad",j.owner,j.busy,j.epoch,saved);
        if(!j.current())co_return -1;
        if(j.flag("TransformInventoryLedgerReady"))co_return co_await SnapshotRefused(j);
        protection.clear(); // A stale ledger can change the currently worn items.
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
    if(protection.empty() || retired)nativeProtection=co_await Protection30(j, protection);
    auto previous=ListContents(list);
    RetryDeferredClaims(j.actor,j.quest,j.q,protection,previous);
    auto pending=[&]{return j.field("TransformEquipmentRecoveryItems").Unpack<Forms>();};
    if(!previous.empty() || !pending().empty()){
        int kept=CommitOriginalLedger(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,j.busy,previous,static_cast<int>(previous.size()),
                                      protection,j.field("OriginalCopyForms").Unpack<Forms>(),j.field("OriginalCopyKeys").Unpack<std::vector<String>>());
        if(!kept){
            auto recovered=co_await j.method(j.q,"CommitPendingOriginalEquipment",previous,static_cast<int>(previous.size()),protection,j.owner,j.busy);
            kept=recovered.IsBool() && recovered.GetBool()?1:-1;
        }
        if(kept<0)co_return co_await SnapshotRefused(j);
    }
    const auto afterRecovery=Clock::now();
    SnapshotInputs50 inputs;
    if((co_await ReadSnapshotInputs50(j,inputs))!=1 || !j.current())co_return -1;
    auto& worn=inputs.worn;
    const auto beforeNative=Clock::now();
    auto slots=ReadTransformSnapshot(nullptr,j.actor,worn,protection,retired);
    bool fallback=slots.size()<7;
    if(fallback)slots.assign(7,j.actor);
    const int fullScanSlots=fallback && worn.empty()?32:0;
    if((co_await ReadExactSlots50(j,slots,worn,fullScanSlots!=0))!=1)co_return -1;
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
        else {
            auto classified=co_await j.method(j.q,"IsPSQTransformTail",tail);
            if(!classified.IsBool())co_return -1;
            temporary=classified.GetBool();
        }
    }
    const bool save52=inputs.save52;
    Forms originals(slots.begin()+7,slots.end());
    if(temporary)std::erase(originals,tail);
    // The attachment provider restores its own item (including covered state).
    // Keep OrgSlot52 intact for its separate rollback path.
    if(inputs.managed52 && slots[6]==inputs.managed52 && RecognizedTRX06(inputs.managed52))
        std::erase(originals,inputs.managed52);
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
    if(!j.current())co_return -1;
    if(!previous.empty()){
        co_await j.engine(list,"FormList","Revert");
        if(!j.current() || !ListContents(list).empty())co_return -1;
    }
    for(auto* f:originals)list->AddForm(f);
    for(size_t i=0;i<7;++i){
        if(values[i])dest[i]->Pack(values[i]);
        else *dest[i]=Value(dest[i]->GetType());
    }
    j.field("OriginalCopyForms")=std::move(formReceipt);j.field("OriginalCopyKeys")=std::move(keyReceipt);
    j.field("HasOriginalCopyKeys").SetBool(std::any_of(keys.begin(),keys.end(),[](auto& key){return !key.empty();}));
    const auto beforePlan=Clock::now();
    auto planOriginals=ListContents(list);
    const bool planned=(co_await BuildSnapshotPlan31(j,planOriginals,protection,inputs))==1;
    const auto done=Clock::now();
    auto ms=[](auto from,auto to){return std::chrono::duration<double,std::milli>(to-from).count();};
    // One receipt per transformation, including the fast ones (unbiased percentiles).
    SKSE::log::info("[PSQ-PERF] entry.snapshot50 owner={} epoch={} tailRoute={} retired={:08X} inspectMs={:.3f} tailMs={:.3f} ledgerMs={:.3f} recoveryMs={:.3f} readBatchMs={:.3f} slotsMs={:.3f} recordMs={:.3f} publishMs={:.3f} totalMs={:.3f} planned={}",
           j.owner,j.epoch,skipTail?"empty":"native",retired?retired->GetFormID():0u,ms(started,inspected),ms(inspected,afterTail),
           ms(afterTail,afterLedger),ms(afterLedger,afterRecovery),ms(afterRecovery,beforeNative),ms(beforeNative,afterNative),
           ms(afterNative,beforePlan),ms(beforePlan,done),ms(started,done),planned);
    if(j.diagnostics){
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
