
#include <vector>
#include <algorithm>
#include <map>
#include <string>
#include <cassert>
#include <iostream>
#include <set>
namespace RE{
struct TESObjectARMO;
struct TESForm{unsigned id;unsigned GetFormID(){return id;} template<class T>T* As(){return static_cast<T*>(this);}};
struct TESObjectARMO:TESForm{unsigned bits=4194304;auto GetSlotMask(){return *this;}unsigned underlying(){return bits;}};
using BSFixedString=std::string;
struct TESDataHandler{
 TESObjectARMO* valid=nullptr;
 static TESDataHandler* GetSingleton(){static TESDataHandler d;return &d;}
 bool LookupModByName(const char*){return true;}
 template<class T>T* LookupForm(unsigned id,const char*){return id==224269?valid:nullptr;}
};
struct Actor{};
struct PlayerCharacter:Actor{static Actor* GetSingleton(){static Actor a;return &a;}};
struct TESRace{};struct TESQuest{};struct StaticFunctionTag{};
namespace BSScript {
struct TypeInfo{enum RawType{kNone};RawType GetRawType(){return kNone;}};
struct Variable{
 std::vector<TESForm*> rows;
 TESObjectARMO* a=nullptr;
 bool IsNoneObject(){return !a;}bool IsObject(){return true;}auto GetObject(){return a;}
 bool IsObjectArray(){return true;}bool IsNoneArray(){return false;}bool IsArray(){return true;}
 TypeInfo GetType(){return {};}auto GetArray(){return this;}
 template<class T>T Unpack(){if constexpr(std::is_pointer_v<T>)return a;else return rows;}
 void Pack(const std::vector<TESForm*>& x){rows=x;}
};}
}
struct Q{std::map<std::string,RE::BSScript::Variable> data;auto GetVariable(std::string s){return &data[s];}} q;
using ScriptObject=Q*;
auto AutoField(Q* p,const char* k){return p->GetVariable(k);}
bool IsReady(auto){return true;}
int GuardTransformWrite(auto...){return 1;}
Q* GameplayQuest(auto){return &q;}
std::set<unsigned> Convert(auto items){std::set<unsigned> ids;for(auto f:items)ids.insert(f->id);return ids;}
int OriginalCopyAction(auto...){return 0;}
struct ArmorConfirmation55{ArmorConfirmation55(auto...){} std::vector<int> read(auto){return {1,0};}};
namespace SKSE::log {void info(auto...){}}
static bool RecognizedTRX06(RE::TESObjectARMO* a) {
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!a || !data || a->GetSlotMask().underlying()!=4194304u)return false;
    constexpr auto plugin="SOS - TRX - Futanari Addon.esp";
    if(!data->LookupModByName(plugin))return false;
    for(unsigned id:{224269u,224267u,224265u,2114u,2112u,2110u})
        if(data->LookupForm<RE::TESObjectARMO>(id,plugin)==a)return true;
    return false;
}
static bool OrphanTRX06(const ScriptObject& script,RE::TESObjectARMO* armor) {
    if(!RecognizedTRX06(armor))return false;
    auto* original=AutoField(script,"OrgSlot52");
    if(!original || (!original->IsNoneObject() && (!original->IsObject()||original->GetObject())))return false;
    for(auto key:{"PlayerHumanSchlong","PlayerSuccubusSchlong"}){
        auto* v=AutoField(script,key);
        if(!v||!v->IsObject()||v->Unpack<RE::TESObjectARMO*>()!=armor)return false;
    }
    return true;
}
int CommitOriginalLedger(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest, RE::TESRace* race,
                         int owner, int epoch, bool busy, std::vector<RE::TESForm*> originals, int used,
                         std::vector<RE::TESForm*> protectedForms, std::vector<RE::TESForm*> saved,
                         std::vector<RE::BSFixedString> keys) {
    if (!IsReady(tag) || !player || player != RE::PlayerCharacter::GetSingleton() || used < 0 ||
        size_t(used) > originals.size() || saved.size() != keys.size()) return 0;
    if (GuardTransformWrite(player, quest, race, owner, epoch, busy) != 1) return -1;
    auto script = GameplayQuest(quest);
    auto* ledger = script ? script->GetVariable("TransformEquipmentRecoveryItems") : nullptr;
    if (!ledger || (!ledger->IsObjectArray() && !ledger->IsNoneArray() && ledger->GetType().GetRawType() != RE::BSScript::TypeInfo::RawType::kNone)) return 0;
    std::vector<RE::TESForm*> plan;
    if (ledger->IsArray() && ledger->GetArray()) plan = ledger->Unpack<std::vector<RE::TESForm*>>();
    plan.insert(plan.end(), originals.begin(), originals.begin() + used);
    auto seen = Convert(protectedForms);
    std::vector<RE::TESForm*> pending;
    ArmorConfirmation55 confirmation(player,race,plan);
    for (auto* form : plan) {
        if (!form || !seen.insert(form->GetFormID()).second) continue;
        auto* armor = form->As<RE::TESObjectARMO>();
        if (!armor) continue;
        auto pos = std::find(saved.begin(), saved.end(), form);
        auto key = pos == saved.end() ? RE::BSFixedString{} : keys[pos - saved.begin()];
        if (!key.empty()) {
            if (OriginalCopyAction(tag, player, armor, key, quest, race, owner, epoch, busy, false, true) != 2)
                pending.push_back(form);
        } else {
            auto state = confirmation.read(armor);
            if (state.size() != 2 || state[0] < 0) return 0;
            if (state[0] > 0 && state[1] != 1) {
                if(pos==saved.end() && !saved.empty() &&
                   std::find(originals.begin(),originals.begin()+used,form)==originals.begin()+used &&
                   OrphanTRX06(script,armor)){
                    SKSE::log::info("[PSQ-B06] stale TRX receipt only owner={} id={:08X}",owner,armor->GetFormID());
                    continue;
                }
                pending.push_back(form);
            }
        }
    }
    // Build and validate the replacement before touching the authoritative old-save field.
    RE::BSScript::Variable next;
    next.Pack(pending);
    if (!next.IsArray() || !next.GetArray() || next.Unpack<std::vector<RE::TESForm*>>() != pending) return 0;
    if (GuardTransformWrite(player, quest, race, owner, epoch, busy) != 1) return -1;
    *ledger = std::move(next);
    return 1 + static_cast<int>(pending.size());
}


int main(){
 using F=std::vector<RE::TESForm*>;
 RE::TESObjectARMO trx{0xA0036C0D},other{42},ordinary{55};
 auto& ledger=q.data["TransformEquipmentRecoveryItems"].rows;
 for(int mask=0;mask<256;++mask){
  RE::TESDataHandler::GetSingleton()->valid=mask&1?&other:&trx;
  trx.bits=mask&2?4:4194304;
  q.data["OrgSlot52"].a=mask&4?&other:nullptr;
  q.data["PlayerHumanSchlong"].a=mask&8?&other:&trx;
  q.data["PlayerSuccubusSchlong"].a=mask&16?&other:&trx;
  F saved=mask&32?F{&trx}:F{&other};
  if(mask&64)saved.clear();
  F originals=mask&128?F{&trx}:F{};
  ledger={&trx,&ordinary,&ordinary};
  int r=CommitOriginalLedger(nullptr,RE::PlayerCharacter::GetSingleton(),nullptr,nullptr,519,168,true,originals,int(originals.size()),{},saved,std::vector<std::string>(saved.size(),"exact"));
  assert(r==(mask?3:2)&&ledger.back()==&ordinary&&ledger.size()==r-1);
  if(mask)assert(ledger[0]==&trx);
 }
 std::cout<<"PASS 256 real ledger routes including unknown form, copy keys, slot 52 originals, unrelated pending and Save303 orphan\n";
}
