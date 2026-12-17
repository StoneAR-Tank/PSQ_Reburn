float NextXP(Tag*,RE::TESGlobal* rank) {
    constexpr float threshold[]={1000,5000,10000,25000,50000,100000,200000,400000,800000};
    if (!rank || !(rank->value>=1.f && rank->value<=9.f)) return 0.f;
    int level=static_cast<int>(rank->value);
    return rank->value==level ? threshold[level-1] : 0.f;
}
String SchoolName(Tag*,String school) {
    if (school=="Destruction") return psq::localization::Display("毁灭系", "Destruction", "破壊", "毀滅系", "파괴마법");
    if (school=="Illusion") return psq::localization::Display("幻术系", "Illusion", "幻惑", "幻術系", "환영마법");
    if (school=="Alteration") return psq::localization::Display("变化系", "Alteration", "変性", "變化系", "변화마법");
    if (school=="Restoration") return psq::localization::Display("恢复系", "Restoration", "回復", "恢復系", "회복마법");
    return school;
}
enum class LearnResult {unavailable, known, rank, skill, energy, eligible};
int LearnCheck(Job& j,Spell* spell,int rank,float energy,float skill,String school) {
    auto* player=j.prop<RE::Actor>("PlayerRef");
    if (!player || !spell) return static_cast<int>(LearnResult::unavailable);
    if (player->HasSpell(spell)) return static_cast<int>(LearnResult::known);
    if (Rank(j)<rank) return static_cast<int>(LearnResult::rank);
    auto av=school.empty()?RE::ActorValue::kNone:RE::ActorValueList::LookupActorValueByName(school.c_str());
    auto base=static_cast<unsigned>(av)<static_cast<unsigned>(RE::ActorValue::kTotal)?player->AsActorValueOwner()->GetBaseActorValue(av):0.f;
    if (!(base>=skill)) return static_cast<int>(LearnResult::skill);
    if (!(Global(j,"SuccubusEnergy")>=energy)) return static_cast<int>(LearnResult::energy);
    return static_cast<int>(LearnResult::eligible);
}
#include "MenuCatalog34.inc"
