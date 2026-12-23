constexpr std::array<int,12> costPercents{20,40,60,70,80,90,100,10,30,35,45,50};
constexpr std::array<uint32_t,12> costForms{41477,41478,41479,41482,41480,41483,41481,41601,41602,41603,41604,41605};
int Percent(Tag*,int index) {
    if (index<=0) return static_cast<int>(static_cast<uint32_t>(index)*20u);
    return index<=12?costPercents[index-1]:0;
}
Spell* CostSpell(Tag*,int tier) {
    auto* data=RE::TESDataHandler::GetSingleton();
    auto it=std::find(costPercents.begin(),costPercents.end(),tier);
    return data && it!=costPercents.end()?data->LookupForm<Spell>(costForms[it-costPercents.begin()],"PSQ PlayerSuccubusQuest.esm"):nullptr;
}
bool SyncCost(Job& j,bool reset) {
    auto* player=j.prop<RE::Actor>("PlayerRef");
    if (!player) return true;
    auto& busy=j.field("RankMagicCostBusy");
    if (!reset && busy.GetBool()) return true;
    auto& applied=j.field("AppliedRankMagicCostTier");
    int tier=reset?0:RankMagic(j);
    auto* next=tier>0?CostSpell(nullptr,tier):nullptr;
    if (!reset && ((tier>0 && !next) || (applied.GetSInt()==tier && (!next || player->HasSpell(next))))) return true;
    if (!reset) busy.SetBool(true);
    for (int n:costPercents) {
        auto* spell=CostSpell(nullptr,n);
        if (spell && spell!=next && player->HasSpell(spell)) player->RemoveSpell(spell);
    }
    if (reset) applied.SetSInt(-1);
    else {
        if (!next || player->HasSpell(next) || player->AddSpell(next)) applied.SetSInt(tier);
        busy.SetBool(false);
    }
    return true;
}
// 0 unsupported, 1 consumed, 2 continue with the existing optional spell integrations.
int ManagedBook(Job& j) {
    auto* player=j.prop<RE::Actor>("PlayerRef");
    auto& busy=j.field("ManagedAbilitiesBusy");
    if (busy.GetBool() || !Succubus(j) || !player) return 1;
    auto& manual=j.field("ManualManagedAbilities");
    if (!j.flag("ManagedAbilitiesInitialized") || !manual.IsArray() || !manual.GetArray() || manual.GetArray()->size()!=15)
        if (!CaptureAbilities(j)) return 0;
    auto values=manual.Unpack<std::vector<bool>>();
    int mode=AbilityMode(j),rank=Rank(j);
    busy.SetBool(true);
    struct ClearBusy { RE::BSScript::Variable& field; ~ClearBusy(){field.SetBool(false);} } clear{busy};
    return SyncAbilityBook(nullptr,j.quest,player,rank,mode,values)?2:0;
}
RE::TESObjectARMO* SelectedSkin(Job& j) {
    int i=j.integer("SuccubusBodySelection");
    uint32_t id=40933+4*(i>=1 && i<=4?i-1:0);
    auto* data=RE::TESDataHandler::GetSingleton();
    return data?data->LookupForm<RE::TESObjectARMO>(id,"PSQ PlayerSuccubusQuest.esm"):nullptr;
}
Spell* AnimatedWing(Tag*,int id) {
    auto* data=RE::TESDataHandler::GetSingleton();
    return data && id>0 ? data->LookupForm<Spell>(id,"Animated Wings Ultimate.esp"):nullptr;
}