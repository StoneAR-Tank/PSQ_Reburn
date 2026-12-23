// This field belongs to the player's saved PSQ quest. A pre-upgrade save has no claim.
auto SightQuest59(){
 auto* d=RE::TESDataHandler::GetSingleton();
 auto* q=d?d->LookupForm<RE::TESQuest>(0xD63,"PSQ PlayerSuccubusQuest.esm"):nullptr;
 return q?GameplayQuest(q):nullptr;
}
bool SightIsSet59(RE::StaticFunctionTag*,RE::Actor* actor){return actor && actor->GetActorRuntimeData().boolFlags.all(RE::Actor::BOOL_FLAGS::kAttackOnSight);}
bool PermitSight59(RE::StaticFunctionTag*,RE::Actor* actor,bool apply){
 if(!actor)return false;
 if(actor!=RE::PlayerCharacter::GetSingleton())return false;
 auto q=SightQuest59();auto* owned=q?q->GetVariable("PSQSightOwned59"):nullptr;
 if(!owned || !owned->IsBool())return false;
 bool live=actor->GetActorRuntimeData().boolFlags.all(RE::Actor::BOOL_FLAGS::kAttackOnSight);
 if(apply)return !live;
 if(!live)owned->SetBool(false);
 return live && owned->GetBool();
}
void FinishSight59(RE::StaticFunctionTag*,RE::Actor* actor,bool apply){
 if(!actor || actor!=RE::PlayerCharacter::GetSingleton())return;
 auto q=SightQuest59();auto* owned=q?q->GetVariable("PSQSightOwned59"):nullptr;
 bool live=actor->GetActorRuntimeData().boolFlags.all(RE::Actor::BOOL_FLAGS::kAttackOnSight);
 if(owned && owned->IsBool() && live==apply)owned->SetBool(apply);
}
// Keep real faction changes and sight ownership in the original engine/VM.
// For the player, PSQSettings59.SetSight only enters its setter after
// PermitSight. Reuse that exact check, including the stale ownership cleanup.
static bool NeedsFoe59(RE::Actor* a, RE::TESFaction* f,bool add){
 return f && (add||!a||a!=RE::PlayerCharacter::GetSingleton()||a->IsInFaction(f));
}
static bool NeedsSight59(RE::Actor* a,bool add){
 return add||!a||a!=RE::PlayerCharacter::GetSingleton()||PermitSight59(nullptr,a,false);
}
