Task EntryChoice32(Job& j) {
    const auto begin=Clock31::now();
    int selection=j.integer("SuccubusOutfitSelection");
    const int family=IsUBEActor(nullptr,j.actor);
    auto fallback=[&]{return j.method(j.q,"ApplySuccubusOutfitSelectionCore",selection,j.owner,true);};
    if (j.flag("IsHenshined")) {
        auto ok=co_await fallback();
        co_return ok.IsBool() && ok.GetBool();
    }
    if (!selection) selection=4;
    if (selection<1 || selection>8 || j.flag("IsHenshinchu")) co_return 0;
    if (family<0) {
        auto ok=co_await fallback();
        co_return ok.IsBool() && ok.GetBool();
    }
    auto& sources=j.field("TransformPartSources");
    auto array=sources.IsArray()?sources.GetArray():nullptr;
    if (!array || array->size()!=5) {
        if (!outfitPlanner28::EnsureEntryPartSources28(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,true)) co_return 0;
        array=sources.GetArray();
        if (!array || array->size()!=5) co_return 0;
    }
    if(!(*array)[3].IsInt())co_return 0;
    const int horn=(*array)[3].GetSInt();
    const auto& hornKey=j.field("OptionalHornSelectedKey");
    if (!j.flag("OptionalHornCatalogReady") && ((hornKey.IsString() && !hornKey.GetString().empty()) || (horn>8 && horn!=100 && horn!=101)))
        co_await j.method(j.q,"EnsureOptionalHornCatalog");
    auto parts=outfitPlanner28::ResolveOutfitChoices28(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,true,selection);
    if (parts.size()!=6) {
        if (IsUBEActor(nullptr,j.actor)!=family) co_return 0;
        auto ok=co_await fallback();
        co_return ok.IsBool() && ok.GetBool();
    }
    if (CheckEquipmentContext(nullptr,j.actor,j.prop<RE::TESRace>("PlayerAppearanceRace"),j.race,family)!=1) co_return 0;
    if (j.integer("AWUWingID")>0) parts[5]=nullptr;
    else if (auto* independent=j.prop<RE::TESObjectARMO>("PSQSuccubusWings")) parts[5]=independent;
    bool changed=j.integer("SuccubusOutfitSelection")!=selection;
    for (std::size_t i=0;i<parts.size();++i)
        changed |= parts[i]!=j.prop<RE::TESObjectARMO>(outfitPlanner28::pieceFields[i]);
    if (changed) {
        if (!ClearAppliedBody37(j.q)) co_await j.method(j.q,"ClearAppliedTransformBody",j.owner,true);
        if (!outfitPlanner28::CommitEntryOutfitChoices28(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,true,selection,parts,family)) co_return 0;
    }
    if (!j.flag("PSQOutfitModelsNormalized") &&
        !runtime34::Bind<outfitPerks38::NormalizeSources>::Call(nullptr,j.quest,j.owner,true))
        co_await j.method(j.q,"ApplyPSQOutfitBodyModels",false,j.owner,true);
    if (changed) j.field("OutfitSwitchBusy").SetBool(false);
    if (j.diagnostics) SKSE::log::info("[PSQ-PERF] outfit.choice32 owner={} epoch={} family={} changed={} elapsedMs={:.3f}",
        j.owner,j.epoch,family,changed,Ms31(begin,Clock31::now()));
    co_return 1;
}

Task CaptureHair32(Job& j) {
    const int selection=j.integer("SuccubusHairSelection");
    if (j.prop<RE::BGSHeadPart>("OrgHair") || selection<=0 || j.flag("IsHenshined")) co_return 1;
    auto* target=catalog38::HairChoice(nullptr,j.quest,selection,j.owner,true);
    if (!target) co_return 1;
    int direct=-1;
    if(auto plan=CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,j.busy);
       plan && plan->roseMode>=0 && plan->roseRevision==j.integer("AppearanceCacheRevision"))
        direct=external33::RacePolicy(nullptr,j.actor,plan->roseMode,1);
    if(direct>0)co_return 1;
    if(direct<0){
        auto preserve=co_await j.global("psqracecompatibility","ShouldPreserveHeadAppearance",j.actor);
        if(!preserve.IsBool() || preserve.GetBool())co_return 1;
    }
    if (!external33::HeadAllowed(nullptr,target,j.race)) co_return 1;
    auto* original=ReadTransformHead(nullptr,j.actor->GetActorBase(),true);
    if (!original) {
        auto found=co_await j.method(j.q,"GetCurrentPlayerHair");
        original=found.Unpack<RE::BGSHeadPart*>();
    }
    if (original && original!=target && !j.flag("IsHenshined") && j.integer("SuccubusHairSelection")==selection && !j.prop<RE::BGSHeadPart>("OrgHair"))
        j.field("OrgHair").Pack(original);
    co_return 1;
}
