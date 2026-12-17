from pathlib import Path
import subprocess
D=Path('releaseB04/b06');s=Path('main/native/GameplayFlow.inc').read_text()
src=r'''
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
'''+s[s.index('static bool RecognizedTRX06'):s.index('std::string TattooCatalogPath')]+r'''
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
'''
(D/'ledger.cpp').write_text(src)
(D/'ledger.cmd').write_text((D.parent/'b05/nodes.cmd').read_text().replace('nodes','ledger'))
subprocess.run(['cmd','/d','/c','ledger.cmd'],cwd=D,check=True)
