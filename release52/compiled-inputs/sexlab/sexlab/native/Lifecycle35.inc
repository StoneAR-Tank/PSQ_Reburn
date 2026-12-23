namespace lifecycle35 {
using Job=appearance22::Job;
using Ints=RE::reference_array<int>;
using Floats=RE::reference_array<float>;
using Bools=RE::reference_array<int>;
int IntOp(int left,int right,char op) {
    auto a=static_cast<uint32_t>(left),b=static_cast<uint32_t>(right);
    switch (op) {
    case '+': return static_cast<int>(a+b);
    case '-': return static_cast<int>(a-b);
    case '*': return static_cast<int>(a*b);
    case '/': return right && !(left==INT_MIN && right==-1)? left/right:0;
    case '%': return right && !(left==INT_MIN && right==-1)? left%right:0;
    default: return 0;
    }
}
bool Remove(Job& j,RE::SpellItem* spell) {
    auto* actor=j.prop<RE::Actor>("PlayerRef");
    return actor && spell && actor->RemoveSpell(spell);
}
void Remove(Job& j,RE::BGSPerk* perk) {
    auto* actor=j.prop<RE::Actor>("PlayerRef");
    if (actor && perk) actor->RemovePerk(perk);
}
// Validate the actor as well as its slot. Scene changes may reuse an index.
bool ClaimOrgasm(Job& j,RE::Actor* source,int epoch,int thread,int slot,int count,float now,float& elapsed) {
    if (!source || slot<0 || count<=0 || !std::isfinite(now) || epoch!=j.integer("PSQSexSceneEpoch")
        || thread!=j.integer("PPlusThreadID") || j.flag("PPlusSceneClosed")) return false;
    auto actors=outfitPlanner28::ArrayField(j.q,"PPlusSceneActors");
    auto counts=outfitPlanner28::ArrayField(j.q,"PPlusOrgasmCounts");
    auto times=outfitPlanner28::ArrayField(j.q,"PPlusDrainTimes");
    if (!actors || !counts || !times || actors->size()!=times->size() || actors->size()!=counts->size()
        || static_cast<unsigned>(slot)>=actors->size()) return false;
    auto& actor=(*actors)[slot];
    auto& seen=(*counts)[slot];
    auto& clock=(*times)[slot];
    if (!actor.IsObject() || !actor.GetObject() || actor.Unpack<RE::Actor*>()!=source
        || !seen.IsInt() || !clock.IsFloat() || count<=seen.GetSInt()) return false;
    const float last=clock.GetFloat();
    if (!std::isfinite(last)) return false;
    elapsed=(std::max)(0.f,now-last);
    seen.SetSInt(count);
    clock.SetFloat((std::max)(last,now));
    return true;
}
#include "Flows35.inc"
template<auto Flow>
int Step(RE::StaticFunctionTag*,RE::TESQuest* quest,int cursor,Ints integers,Floats reals,Bools flags,RE::Actor* subject) {
    Job j;
    j.quest=quest;
    j.q=GameplayQuest(quest);
    if (!j.q) return 0;
    try {return Flow(j,cursor,integers,reals,flags,subject);}
    catch (const std::exception& e) {
        SKSE::log::error("PSQ API 35 lifecycle stopped at {}: {}",cursor,e.what());
        return 0;
    }
}
void Register(RE::BSScript::IVirtualMachine* vm) {
#include "Register35.inc"
}
}