// On entry the saved equipment list is already complete, and the current outfit
// has been published. The hide toggle can still change during an MCM callback.
Task ReadHide32(Job& j,RE::TESForm*& protected52) {
    TideBatch inputs;
    inputs.add(j.global("StorageUtil","GetIntValue",static_cast<RE::TESForm*>(j.quest),String("PSQ_HideOriginalAccessories"),1));
    inputs.add(j.global("StorageUtil","GetFormValue",j.form(),String("PSQ_TRXFutaItem"),static_cast<RE::TESForm*>(nullptr)));
    auto read=inputs.issue(j);read.provider=String("strip.inputs");
    co_await read;
    if(!j.current()||!inputs.ok()||!inputs[0].IsInt())co_return -1;
    protected52=inputs[1].Unpack<RE::TESForm*>();
    co_return int(inputs[0].GetSInt()==1);
}

bool CanHide32(Job& j) {
    return j.flag("IsHenshined") && !j.flag("AppearanceRecoveryPending") && !j.flag("UninstallPrepared") &&
        !j.flag("UninstallCleanupBusy") && j.integer("AppearanceTransformDirection")!=2;
}

Task Strip32(Job& j) {
    const auto begin=Clock31::now();
    if(!j.current())co_return -1;
    RE::TESForm* stored=nullptr;
    auto plan=CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,true);
    int hide=-1;
    if(plan&&j.current()&&coronation::matches(coronation::id(j))&&
       !coronation::live->reversing&&coronation::live->suit.stripIssued&&
       !j.flag("AppearanceRecoveryPending")&&!j.flag("AppearanceRecoveryInProgress")){
        const auto& inputs=plan->inputs;
        auto* worn=j.actor->GetWornArmor(RE::BIPED_MODEL::BipedObjectSlot::kModPelvisSecondary);
        auto* ui=RE::UI::GetSingleton();
        if(ui&&!ui->GameIsPaused()&&psq::coronation::sameStripInputs(inputs.menu,storage21::menuRevision.load(),
           plan->roseRevision,j.integer("AppearanceCacheRevision"),inputs.worn,worn?worn->GetFormID():0u,
           inputs.enabled,j.flag("HenshinPenis"))){
            if(inputs.protect)stored=RE::TESForm::LookupByID(inputs.protect);
            if(!inputs.protect||stored)hide=int(plan->hide);
        }
    }
    const bool reused=hide>=0;
    if(!reused){
        plan.reset();
        hide=co_await ReadHide32(j,stored);
        if(!j.current())co_return -1;
        plan=CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,true);
    }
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
        // Native protection and StripBatch never yield. A fallback provider
        // does yield, so collect both values again after that callback.
        if((co_await Protection30(j,protect))!=1)hide=co_await ReadHide32(j,stored);
        if(!j.current())co_return -1;
        protect.push_back(stored);
        if (hide==1 && CanHide32(j)) {
            Forms selected;
            for (auto* name : {"PSQSuccubusCuirass","PSQSuccubusBoots","PSQSuccubusGauntlets","PSQSuccubusHorns","PSQSuccubusWings","PSQSuccubusTail"})
                selected.push_back(j.prop<RE::TESObjectARMO>(name));
            if(auto* crown=weilong::selectedHead())selected.push_back(crown);
            auto* list=j.prop<RE::BGSListForm>("OrgArmorList");
            SetHidden(nullptr,j.actor,list?ListContents(list):Forms{},std::move(protect),std::move(selected));
        }
    }
    if (j.diagnostics) SKSE::log::info("[PSQ-PERF] entry.strip32 owner={} epoch={} candidates={} legacy={} elapsedMs={:.3f} reusedInputs={}",
        j.owner,j.epoch,plan?plan->strip.size():0,result==0,Ms31(begin,Clock31::now()),reused);
    co_return 1;
}
