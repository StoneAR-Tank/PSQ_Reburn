std::vector<float> ReadPoolValues(RE::StaticFunctionTag*, RE::Actor* actor) {
 if(!IsReady(nullptr) || !actor)return {};
 std::vector<float> values(6);
 const RE::ActorValue names[]{RE::ActorValue::kHealth,RE::ActorValue::kMagicka,RE::ActorValue::kStamina};
 for(std::size_t i=0;i<3;++i) {
  values[i]=actor->AsActorValueOwner()->GetActorValue(names[i]);
  values[i+3]=actor->GetActorValueMax(names[i]);
  if(!std::isfinite(values[i]) || !std::isfinite(values[i+3]))return {};
 }
 return values;
}
std::int32_t CheckStatEffects(RE::StaticFunctionTag*, RE::Actor* actor, RE::SpellItem* ability, std::vector<float> magnitudes) {
 if(!IsReady(nullptr))return -1;
 if(!actor || !ability || !actor->HasSpell(ability) || ability->effects.size()<3)return 0;
 for(std::size_t i=0;i<3;++i) {
  const auto* effect=ability->effects[static_cast<std::uint32_t>(i)];
  if(!effect || !effect->baseEffect)return 0;
  const float magnitude=magnitudes.size()>=3?magnitudes[i]:effect->effectItem.magnitude;
  if(magnitude!=0.0f && !actor->AsMagicTarget()->HasMagicEffect(effect->baseEffect))return 0;
 }
 return 1;
}
std::int32_t CheckEquipmentContext(RE::StaticFunctionTag*, RE::Actor* actor, RE::TESRace* expected, RE::TESRace* planned, std::int32_t body) {
 if(!IsReady(nullptr) || !actor)return -1;
 const auto* race=actor->GetRace();
 if((expected && race!=expected) || race!=planned)return 0;
 const auto kind=IsUBEActor(nullptr,actor);
 if(kind<0)return -1;
 return body==kind?1:0;
}

