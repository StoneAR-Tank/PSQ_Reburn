namespace pools23 {
using SampleValues = std::array<float,6>; // Current H/M/S, then effective maximum H/M/S.
constexpr float tolerance=0.01f;

struct Reading {
    float current, maximum, damage;
};

bool Valid(const Reading& r) {
    return std::isfinite(r.current) && std::isfinite(r.maximum) && std::isfinite(r.damage);
}

float Capacity(const Reading& r) {
    // A mod can expose a current value above the ordinary permanent+temporary
    // maximum. Only positive, unclamped current values can reveal the
    // additional cap through the engine's reversible damage modifier.
    const float undamaged = r.current>0.f ? r.current-(std::min)(0.f,r.damage) : 0.f;
    return (std::max)({0.f,r.maximum,undamaged});
}

float RestoreAmount(const Reading& r) {
    // The engine may clamp a depleted pool's visible value to zero while its
    // damage modifier is still more negative than the displayed maximum.
    // Remove that actual deficit. Never turn a positive modifier into damage.
    return (std::max)({0.f,Capacity(r)-r.current,-r.damage});
}

bool Alive(RE::Actor* actor) {
    return actor && actor==RE::PlayerCharacter::GetSingleton() && !actor->IsDead() &&
        actor->AsActorValueOwner()->GetActorValue(RE::ActorValue::kHealth)>0.f;
}

Reading Read(RE::Actor* actor,RE::ActorValue pool) {
    return {actor->AsActorValueOwner()->GetActorValue(pool),actor->GetActorValueMax(pool),
        actor->GetActorValueModifier(RE::ACTOR_VALUE_MODIFIER::kDamage,pool)};
}

bool Sample(RE::Actor* actor,SampleValues& out) {
    if (!Alive(actor)) return false;
    SampleValues values;
    for (size_t i=0;i<transformPools.size();++i) {
        auto r=Read(actor,transformPools[i]);
        if (!Valid(r) || !std::isfinite(Capacity(r)) || !std::isfinite(RestoreAmount(r))) return false;
        values[i]=r.current;
        values[i+3]=Capacity(r);
    }
    out=values;
    return true;
}

bool Full(const SampleValues& s) {
    if (!std::all_of(s.begin(),s.end(),[](float x){ return std::isfinite(x); })) return false;
    return s[0]>0.f && s[0]>=s[3]-tolerance && s[1]>=s[4]-tolerance && s[2]>=s[5]-tolerance;
}

bool Same(const SampleValues& lhs,const SampleValues& rhs) {
    for (size_t i=0;i<lhs.size();++i) if (!(std::abs(lhs[i]-rhs[i])<=tolerance)) return false;
    return true;
}

bool Restore(RE::Actor* actor,RE::ActorValue pool) {
    if (!Alive(actor)) return false;
    const auto r=Read(actor,pool);
    if (!Valid(r)) return false;
    const auto deficit=RestoreAmount(r);
    if (!std::isfinite(deficit)) return false;
    if (deficit>tolerance) actor->AsActorValueOwner()->RestoreActorValue(pool,deficit);
    return true;
}

bool ProtectHealth(RE::Actor* actor) {
    if (!Restore(actor,RE::ActorValue::kHealth) || !Alive(actor)) return false;
    const auto health=Read(actor,RE::ActorValue::kHealth);
    return Valid(health) && health.current>=Capacity(health)-tolerance;
}

// The enclosing entry transaction checks ownership and the stat-pool lock.
// No waits, timer, actor-value base edits or cached readings across frames.
bool Fill(RE::Actor* actor,SampleValues& after) {
    if (!Sample(actor,after)) return false;
    for (auto pool:transformPools) if (!Restore(actor,pool)) return false;
    return Sample(actor,after) && Full(after);
}
}
