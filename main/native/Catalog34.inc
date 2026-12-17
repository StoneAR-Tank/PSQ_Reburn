bool PartSelected(Job& j,int part) {
    // The independent wings selector has its own switch; historically this query covers 0..4.
    return part>=0 && part<5 && j.flag(outfitPlanner28::toggleFields[part]);
}
bool EnsureSources(Job& j) {
    auto sources=outfitPlanner28::ArrayField(j.q,"TransformPartSources");
    if (sources && sources->size()==5) return true;
    return outfitPlanner28::EnsureEntryPartSources28(nullptr,j.prop<RE::Actor>("PlayerRef"),j.quest,
        j.prop<RE::TESRace>("PlayerAppearanceRace"),j.integer("AppearanceOperationId"),
        j.integer("PSQLoadEpoch"),j.flag("AppearanceEditBusy"));
}
int PartSource(Job& j,int part) {
    if (!EnsureSources(j)) return INT_MIN;
    if (part<0 || part>4) return 4;
    auto sources=outfitPlanner28::ArrayField(j.q,"TransformPartSources");
    if (!sources || sources->size()!=5 || !(*sources)[part].IsInt()) return INT_MIN;
    int source=(*sources)[part].GetSInt();
    return part!=3 || outfitPlanner28::ResolveHornSource(j.q,source)?source:INT_MIN;
}
// -2 stale, -1 not fetched, otherwise the count (an empty catalog is a successful response).
int CatalogState(Job& j,int owner,bool busy,int epoch) {
    if (!GearCurrent(j,owner,busy,epoch)) return -2;
    if (!j.flag("TransformBodyCatalogReady")) return -1;
    auto ids=outfitPlanner28::ArrayField(j.q,"BCNGBodyPresetIds");
    return ids?static_cast<int>(ids->size()):0;
}
bool CommitCatalog(Job& j,int owner,bool busy,int epoch,std::vector<String> ids) {
    int state=CatalogState(j,owner,busy,epoch);
    if (state!=-1) return state>=0;
    auto& target=j.field("BCNGBodyPresetIds");
    auto& sliders=j.field("TransformBodySliders");
    auto& low=j.field("TransformBodyBaseLow");
    auto& high=j.field("TransformBodyBaseHigh");
    auto& emptyStrings=j.field("EmptyStringArray");
    auto& emptyFloats=j.field("EmptyFloatArray");
    auto& ready=j.field("TransformBodyCatalogReady");
    RE::BSScript::Variable packed;
    packed.Pack(ids);
    if (!packed.IsArray() || !packed.GetArray() || packed.GetArray()->size()!=ids.size()) return false;
    target=std::move(packed);
    sliders=emptyStrings; low=emptyFloats; high=emptyFloats;
    ready.SetBool(true);
    return true;
}
String PresetID(Job& j,int selection,int owner,bool busy,int epoch) {
    if (selection<1 || selection>CatalogState(j,owner,busy,epoch)) return {};
    auto ids=outfitPlanner28::ArrayField(j.q,"BCNGBodyPresetIds");
    return (*ids)[selection-1].GetString();
}