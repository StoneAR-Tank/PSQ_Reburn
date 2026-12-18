// On entry the saved equipment list is already complete, and the current outfit
// has been published. The hide toggle can still change during an MCM callback.
Task HideSetting32(Job& j) {
    auto value=co_await j.global("StorageUtil","GetIntValue",static_cast<RE::TESForm*>(j.quest),String("PSQ_HideOriginalAccessories"),1);
    co_return value.IsInt() ? int(value.GetSInt()==1) : -1;
}

bool CanHide32(Job& j) {
    return j.flag("IsHenshined") && !j.flag("AppearanceRecoveryPending") && !j.flag("UninstallPrepared") &&
        !j.flag("UninstallCleanupBusy") && j.integer("AppearanceTransformDirection")!=2;
}

Task Strip32(Job& j) {
    const auto begin=Clock31::now();
    int hide=co_await HideSetting32(j);
    auto plan=CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,true);
    int result=0;
    if (hide>=0 && plan && plan->hide==bool(hide)) {
        if(hide && CanHide32(j))vis50::HideRecorded(j.actor,j.q,"entry");
        result=execution21::StripBatch(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,true,plan->hide,plan->strip);
    }
    if (result<0) co_return -1;
    if (result==0) {
        co_await j.method(j.q,"StripTransformAccessories",j.owner,true);
    } else if (!hide || j.flag("UninstallPrepared") || j.flag("UninstallCleanupBusy")) {
        Restore(nullptr);
    } else if (CanHide32(j)) {
        Forms protect;
        co_await Protection30(j,protect);
        auto stored=co_await j.global("StorageUtil","GetFormValue",j.form(),String("PSQ_TRXFutaItem"),static_cast<RE::TESForm*>(nullptr));
        protect.push_back(stored.Unpack<RE::TESForm*>());
        // Recheck after the last provider yield before posting a visibility request.
        if ((co_await HideSetting32(j))==1 && CanHide32(j)) {
            Forms selected;
            for (auto* name : {"PSQSuccubusCuirass","PSQSuccubusBoots","PSQSuccubusGauntlets","PSQSuccubusHorns","PSQSuccubusWings","PSQSuccubusTail"})
                selected.push_back(j.prop<RE::TESObjectARMO>(name));
            auto* list=j.prop<RE::BGSListForm>("OrgArmorList");
            SetHidden(nullptr,j.actor,list?ListContents(list):Forms{},std::move(protect),std::move(selected));
        }
    }
    if (j.diagnostics) SKSE::log::info("[PSQ-PERF] entry.strip32 owner={} epoch={} candidates={} legacy={} elapsedMs={:.3f}",
        j.owner,j.epoch,plan?plan->strip.size():0,result==0,Ms31(begin,Clock31::now()));
    co_return 1;
}
