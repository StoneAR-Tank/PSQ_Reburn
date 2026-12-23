namespace gameplay54 {
using Tag=RE::StaticFunctionTag;
using Actor=RE::Actor;
using Form=RE::TESForm;
using String=RE::BSFixedString;
using Forms=std::vector<Form*>;
using Actors=std::vector<Actor*>;
const RE::BSScript::StackFrame* caller(const char* script){
    auto* f=transformCaller::activeFrame?transformCaller::activeFrame->previousFrame:nullptr;
    return f && f->owningFunction && f->owningFunction->GetObjectTypeName()==String(script)?f:nullptr;
}
// Update registration and external callbacks remain VM-owned so a saved timer can resume.
bool QueueRefresh(Tag*,RE::TESQuest* host,bool wasQueued){
    auto* f=caller("psqplayeraliasscript");
    if(!host || !f || !f->self.IsObject())return wasQueued;
    auto obj=f->self.GetObject();if(!obj)return wasQueued;
    auto* queued=obj->GetVariable("BodyMorphRefreshQueued");auto* retries=obj->GetVariable("BodyMorphRefreshRetries");
    if(!queued||!queued->IsBool()||!retries||!retries->IsInt())return wasQueued;
    if(queued->GetBool())return true;
    queued->SetBool(true);retries->SetSInt(0);return false;
}
bool Busy(Tag*,RE::TESQuest* host){
    auto q=host?GameplayQuest(host):nullptr;if(!q)return false;
    auto read=[&](const char* name){auto* v=AutoField(q,name);return v && v->IsBool() && v->GetBool();};
    return read("AppearanceEditBusy")||read("IsHenshinchu");
}
int RefreshNext(Tag*,bool complete,int retries,bool force){
    if(complete)return 0;
    if(retries<5)return 1;
    return force?0:2;
}
std::vector<String> SkillNames(Tag*,std::vector<String> ids){
    constexpr std::array keys{"OneHanded","TwoHanded","Marksman","Block","Smithing","HeavyArmor","LightArmor","Pickpocket","Lockpicking","Sneak","Alchemy","Speechcraft","Alteration","Conjuration","Destruction","Illusion","Restoration","Enchanting"};
    for(auto& s:ids)for(unsigned i=0;i<keys.size();++i)if(s==String(keys[i])){s=String(panel46::skillNames[i]);break;}
    return ids;
}
// Exterior grids in one world share a scene. Each interior is a distinct scene.
bool SameSenseScene(Tag*, RE::TESObjectCELL* previous, RE::TESObjectCELL* current) {
    if (!current) return false;
    if (!previous || previous==current) return true;
    if (previous->IsInteriorCell() || current->IsInteriorCell()) return false;
    auto* world=previous->GetRuntimeData().worldSpace;
    return world && world==current->GetRuntimeData().worldSpace;
}
RE::TESObjectCELL* CurrentSenseCell(Tag*,RE::TESObjectCELL* previous,Actor* player){
    auto* cell=player?player->GetParentCell():nullptr;
    return SameSenseScene(nullptr,previous,cell)?cell:nullptr;
}
int HumanEnergyTier(Tag*,Actor* target,std::vector<float> config,Actors thralls,int rank,float now,float last,float stored) {
    if (!target) return 0;
    auto* values=target->AsActorValueOwner();
    if (!values) return 0;
    return psq::sense::EnergyTier(values->GetBaseActorValue(RE::ActorValue::kHealth),config,
        rank==4,std::find(thralls.begin(),thralls.end(),target)!=thralls.end(),now,last,stored);
}
constexpr float senseRadius = 2200.f;
bool SenseActorEligible(Actor* actor, Actor* player, RE::TESObjectCELL* playerCell, RE::BGSKeyword* human) {
    if (!actor || actor == player || !playerCell || !human) return false;
    auto* cell = actor->GetParentCell();
    return cell && SameSenseScene(nullptr, cell, playerCell) && actor->Is3DLoaded() &&
        !actor->IsDisabled() && !actor->IsDead() && !actor->IsChild() && actor->HasKeywordHelper(human);
}
bool Eligible(Tag*, Actor* actor, Actor* player, RE::BGSKeyword* human) {
    return player && actor && actor != player &&
        actor->GetDistance(player) <= senseRadius &&
        SenseActorEligible(actor, player, player->GetParentCell(), human);
}
Actors ScanNew(Tag*, Actor* player, RE::BGSKeyword* human, Actors tracked) {
    const auto start = std::chrono::steady_clock::now();
    Actors out;
    auto* world = RE::TES::GetSingleton();
    auto* cell = player ? player->GetParentCell() : nullptr;
    if (!world || !cell || !human || !player->Is3DLoaded()) return out;
    std::unordered_set<Actor*> known;
    for (auto* actor : tracked) if (actor) known.insert(actor);
    std::unordered_set<Actor*> visited;
    unsigned refs = 0, actors = 0, duplicates = 0, alreadyTracked = 0, tested = 0;
    world->ForEachReferenceInRange(player, senseRadius, [&](RE::TESObjectREFR* ref) {
        using Result = RE::BSContainer::ForEachResult;
        // The outer iterator can visit another exterior cell after a local stop.
        if (out.size() >= 64) return Result::kStop;
        ++refs;
        auto* actor = ref ? ref->As<Actor>() : nullptr;
        if (!actor || actor == player) return Result::kContinue;
        ++actors;
        if (!visited.insert(actor).second) ++duplicates;
        else if (known.contains(actor)) ++alreadyTracked;
        else {
            ++tested;
            // ForEachReferenceInRange has already tested the distance for this scan.
            if (SenseActorEligible(actor, player, cell, human)) out.push_back(actor);
        }
        return out.size() >= 64 ? Result::kStop : Result::kContinue;
    });
    const auto ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now()-start).count();
    SKSE::log::info("[PSQ-PERF] energy.scan cell={:08X} refs={} actors={} trackedSkipped={} duplicates={} tested={} candidates={} elapsedMs={:.3f}",
        cell->GetFormID(), refs, actors, alreadyTracked, duplicates, tested, out.size(), ms);
    return out;
}
Actors Scan(Tag* tag, Actor* player, RE::BGSKeyword* human) {
    return ScanNew(tag, player, human, {});
}
bool InsertCandidate(Tag*,Actor* a){
    auto* f=caller("psqenergysensecontrollerscript");if(!f||!f->self.IsObject())return false;
    auto o=f->self.GetObject(); if(!o)return false;
    auto array=[&](const char* key){auto* v=o->GetVariable(key);return v&&v->IsArray()?v->GetArray():RE::BSTSmartPointer<RE::BSScript::Array>{};};
    auto t=array("Targets"),tiers=array("Tiers"),checked=array("LastChecked"),played=array("LastPlayed");
    auto* count=o->GetVariable("TargetCount");auto* player=o->GetVariable("Player");auto* kw=o->GetVariable("HumanKeyword");
    if(!t||!tiers||!checked||!played||!count||!count->IsInt()||!player||!kw||!player->IsObject()||!kw->IsObject())return false;
    if(!a)return true;
    unsigned free=t->size();
    for(unsigned i=0;i<t->size();++i){auto* old=(*t)[i].Unpack<Actor*>();if(old==a)return true;if(!old && free==t->size())free=i;}
    if(free==t->size())return true;
    if(!Eligible(nullptr,a,player->Unpack<Actor*>(),kw->Unpack<RE::BGSKeyword*>()))return true;
    if(free>=tiers->size()||free>=checked->size()||free>=played->size())return false;
    RE::BSScript::Variable packed((*t)[free].GetType());packed.Pack(a);
    if(!packed.IsObject()||packed.Unpack<Actor*>()!=a)return false;
    (*t)[free]=std::move(packed);(*tiers)[free].SetSInt(0);(*checked)[free].SetFloat(-100.f);(*played)[free].SetFloat(-100.f);
    count->SetSInt(count->GetSInt()+1);return true;
}
int Append(Tag*,Forms source,Actors,int count){
    auto* f=caller("psqenergysenseruntime");if(!f||count<0)return -1;
    // Write the original Papyrus array, not the copy produced by argument unpacking.
    auto& v=f->GetStackFrameVariable(1,f->GetPageForFrame());
    if(!v.IsArray()||!v.GetArray())return count;
    auto dest=v.GetArray();std::unordered_set<Actor*> known;
    for(auto& e:*dest)if(auto* a=e.Unpack<Actor*>())known.insert(a);
    for(size_t i=0;i<source.size() && i<40 && unsigned(count)<dest->size();++i){
        auto* a=source[i]?source[i]->As<Actor>():nullptr;if(!a||!known.insert(a).second)continue;
        RE::BSScript::Variable packed((*dest)[count].GetType());packed.Pack(a);
        if(packed.IsObject() && packed.Unpack<Actor*>()==a)(*dest)[count++]=std::move(packed);
    }return count;
}
int ReleaseSlot(Tag*,int slot){
    auto* frame=caller("psqenergysensecontrollerscript");
    if(!frame || !frame->self.IsObject() || slot<0)return -1;
    auto effect=frame->self.GetObject();if(!effect)return -1;
    auto* tierField=effect->GetVariable("Tiers");auto* timeField=effect->GetVariable("LastPlayed");
    if(!tierField || !timeField || !tierField->IsArray() || !timeField->IsArray())return -1;
    auto tiers=tierField->GetArray(),times=timeField->GetArray();
    if(!tiers || !times || unsigned(slot)>=tiers->size() || unsigned(slot)>=times->size())return -1;
    int tier=(*tiers)[slot].GetSInt();
    (*tiers)[slot].SetSInt(0);(*times)[slot].SetFloat(-100.f);
    return (std::max)(0,tier);
}
bool Chargeable(Tag*,Form*,RE::TESQuest*) { return false; }
float Cost(Tag*,Form*,RE::TESQuest*,int) { return 0.f; }
int UtilityPower(Tag*,Form* spell) { return utilityPowers::Identify(spell); }
void SyncUtilities(Tag*,RE::TESQuest* host) {
    runtime34::Job j;j.quest=host;j.q=host?GameplayQuest(host):nullptr;
    auto* actor=RE::PlayerCharacter::GetSingleton();
    if (!j.q || !actor) return;
    auto* identity=j.prop<RE::TESGlobal>("PlayerIsSuccubus");
    if (!identity) return;
    utilityPowers::Set(actor,identity->value==1 && !j.flag("UninstallPrepared") && !j.flag("UninstallCleanupBusy"));
    auto* retired=j.prop<RE::SpellItem>("RestoreMagickaSpell");
    if (retired && actor->HasSpell(retired)) actor->RemoveSpell(retired);
}
bool Friendly(Tag*,Actor* target,Actor* caster,RE::TESFaction* followers,RE::TESFaction* thralls){
    return target && caster && (target==caster || !target->IsHostileToActor(caster) ||
        (caster==RE::PlayerCharacter::GetSingleton() && (target->IsPlayerTeammate() ||
        (followers&&target->IsInFaction(followers)) || (thralls&&target->IsInFaction(thralls)))));
}
bool HealChain(Tag* tag,Actor* target,Actor* caster,RE::TESFaction* followers,RE::TESFaction* thralls){
    if(!target||!caster||target->IsDead())return true;
    if(!Friendly(tag,target,caster,followers,thralls))return false;
    target->AsActorValueOwner()->RestoreActorValue(RE::ActorValue::kHealth,96.f);
    return true;
}
int StockPlan(Tag*,bool initialized,float now,float last){return !initialized || now-last>=1.f?1:now<last?-1:0;}
bool Stock(Tag*,RE::TESObjectREFR* chest,Form* gold,RE::TESGlobal* rank){
    auto* coin=gold?gold->As<RE::TESBoundObject>():nullptr;if(!chest||!coin||!rank||!std::isfinite(rank->value))return false;
    auto coins=chest->GetInventoryCounts([&](RE::TESBoundObject& obj){return &obj==coin;});
    int delta=static_cast<int>(std::clamp(rank->value,1.f,10.f))*10000-coins[coin];
    if(delta>0)chest->AddObjectToContainer(coin,nullptr,delta,nullptr);
    else if(delta<0)chest->RemoveItem(coin,-delta,RE::ITEM_REMOVE_REASON::kRemove,nullptr,nullptr);
    return true;
}
float StockHours(Tag*,float now,float last){return (std::max)(0.01f,(last+1.f-now)*24.f);}
Forms FinishAward(Tag*,Actor* player,Forms award,RE::TESGlobal* xp,float credit){
    if(!xp||credit<=0||!player||award.size()!=4||award[0]!=player||!award[1]||!award[2])return {player};
    // The VM uses GlobalVariable.Mod to preserve the engine save change.
    return {player,award[1],award[2],award[3],player};
}
// A VM frame persists the cursor while StorageUtil writes each durable entry.
// 1/2 record granted spells, 3 claims the unique trait, 4/5 credit its count and XP.
std::vector<int> AwardWrites(Tag*,Actor* player,Forms award,RE::TESGlobal* experience){
    if(!experience || player!=RE::PlayerCharacter::GetSingleton() || !player || award.size()!=4 ||
       award[0]!=player || !award[1] || !award[2])return {};
    if(award[3])return {1,2,3,4,5};
    return {1,3,4,5};
}
int GrowthWrites(Tag*,std::vector<String> keys){
    if(keys.size()!=2)return -1;
    return keys[0].empty()?0:2;
}

Actors Roster(Tag*){
    auto* data=RE::TESDataHandler::GetSingleton();
    auto* holder=data?data->LookupForm<RE::TESQuest>(41485,"PSQ PlayerSuccubusQuest.esm"):nullptr;
    Actors out(4,nullptr);
    if(holder)for(int i=0;i<4;++i)out[i]=GetRosterActor(nullptr,holder,i);
    return out;
}
struct Labels{int id=-1;std::filesystem::file_time_type stamp{};String label;};
Labels wing,eye;
std::optional<std::filesystem::file_time_type> stamp(bool wings){
    std::error_code ec;auto t=std::filesystem::last_write_time(wings?"Data/SKSE/Plugins/StorageUtilData/PSQ/AWUWings.json":"Data/SKSE/Plugins/StorageUtilData/PSQ/EyeMaterials.json",ec);
    if(ec)return {};return t;
}
String Label(Tag*,bool wings,int id){
    auto t=stamp(wings);auto& value=wings?wing:eye;
    return t && value.id==id && value.stamp==*t?value.label:String{};
}
String Remember(Tag*,bool wings,int id,String name){
    if(auto t=stamp(wings);t&&!name.empty())(wings?wing:eye)={id,*t,name};
    return name;
}
void Reset(){wing={};eye={};}
void Register(RE::BSScript::IVirtualMachine* vm){
#define REG54(fn) vm->RegisterFunction(#fn,"PSQGameplay54",fn)
#define FRAME54(fn) vm->BindNativeMethod(new transformCaller::Native<0,decltype(fn)>(#fn,"PSQGameplay54",fn))
    vm->RegisterFunction("Node","PSQGameplay54",morph54::Node);
    vm->RegisterFunction("Arm","PSQGameplay54",morph54::Arm);
    vm->RegisterFunction("Normal","PSQGameplay54",morph54::Normal);
    vm->RegisterFunction("Done","PSQGameplay54",morph54::Done);
    vm->RegisterFunction("Registered","PSQGameplay54",morph54::Registered);
    vm->RegisterFunction("NeedsSubscription","PSQGameplay54",morph54::NeedsSubscription);
    vm->RegisterFunction("LocalRefresh","PSQGameplay54",morph54::LocalRefresh);
    REG54(RefreshNext);REG54(AwardWrites);REG54(GrowthWrites);
    FRAME54(QueueRefresh);FRAME54(InsertCandidate);FRAME54(Append);FRAME54(ReleaseSlot);
    vm->RegisterFunction("Current","PSQSenseScene039",CurrentSenseCell);
    vm->RegisterFunction("ScanNew","PSQSenseScene039",ScanNew);
    vm->RegisterFunction("HumanEnergyTier","PSQSenseScene039",HumanEnergyTier);
    REG54(Roster);REG54(Label);REG54(Remember);REG54(Busy);REG54(Scan);REG54(Eligible);REG54(SkillNames);REG54(UtilityPower);REG54(SyncUtilities);REG54(Chargeable);REG54(Cost);
    REG54(Friendly);REG54(HealChain);REG54(Stock);REG54(StockPlan);REG54(StockHours);REG54(FinishAward);
    vm->RegisterFunction("Submitted","PSQGameplay54",morph54::submitted);
    vm->RegisterFunction("SubmissionAction","PSQGameplay54",morph54::SubmissionAction);
    vm->RegisterFunction("Polled","PSQGameplay54",morph54::polled);
#undef REG54
#undef FRAME54
}
}
