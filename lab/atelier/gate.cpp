#include <cassert>
#include <cstdio>
#include <string_view>
#include "atelier/ShellEvidence53.h"
#include "atelier/FaceBoundary.h"
static bool installed=true,ready=true,ok=true,locked=false,legacy=false,active=false,swim=false,air=false,pose=false,flight=false,combat=false,paused=false,editing=false;
static int trace=0;
struct Player{
 static Player* GetSingleton(){static Player p;return &p;}
 bool GetCharController(){return true;}bool IsInMidair(){return air;}
 Player* AsActorState(){return this;}
 bool IsFlying(){return false;}bool IsSwimming(){return swim;}
 bool GetParentCell(){return true;}bool Is3DLoaded(){return true;} bool Get3D(bool){return true;}
 bool IsInCombat(){return combat;}
};
namespace RE{struct UI{static UI* GetSingleton(){static UI u;return &u;}
 bool GameIsPaused(){return paused;}bool IsMenuOpen(int){return editing;}};struct RaceSexMenu{static constexpr int MENU_NAME=1;};}
struct Job{int owner=1,epoch=3;bool race=true,quest=true;Player* actor=Player::GetSingleton();};
bool manual(Job&){return !locked;}bool cameraOK(){return ok;}bool restricted(Player*){return combat;}
namespace dsr52{bool playerRace(Player*){return false;}bool flying(){return false;}}
namespace psq::flight{bool flag(Player*,std::string_view s){if(s=="Wingflight_UsePose")return pose;return s=="Wingflight_IsFlying"&&::flight;}}
namespace externalFormCompat{bool SceneBlocked(Player*){return legacy;}}
namespace SKSE::log{void info(auto...){}}
int version=3;
namespace OStim{struct ThreadInterface{static constexpr int NAME=0;int getVersion(){return version;}Player* getActor(Player*p){return active?p:nullptr;}ThreadInterface* queryInterface(int){return this;}};
ThreadInterface* getInferfaceMap(){static ThreadInterface t;return &t;}}
#if defined(PSQ_TARGET_OSTIM)
constexpr bool withOStim=true;
#else
constexpr bool withOStim=false;
#endif
#include "atelier/RitualGate.inc"
int main(){
 Job j{};
 for(bool* value:{&installed,&ready,&j.quest,&j.race}){
  *value=false;assert(!worthPreparing(j));*value=true;
 }
 j.actor=nullptr;assert(!worthPreparing(j));j.actor=Player::GetSingleton();
 assert(worthPreparing(j));
 pose=true;assert(worthPreparing(j));
 for(bool* condition:{&flight,&swim,&air,&combat,&editing,&paused,&locked}){
  *condition=true;assert(!worthPreparing(j));*condition=false;
 }
 ok=false;assert(!worthPreparing(j));ok=true;
 legacy=true;
 assert(worthPreparing(j)==withOStim);
 version=2;assert(!worthPreparing(j));
 version=3;legacy=false;active=true;assert(worthPreparing(j)!=withOStim);
 for(unsigned b=0;b<128;++b){
  psq::atelier::ShellEvidence53 proof{bool(b&1),bool(b&2),bool(b&4),bool(b&8),bool(b&16),bool(b&32),bool(b&64)};
  assert(proof.hide()==(b==63));
 }
 psq::atelier::FaceWindow window{10,4,0};
 assert(window.accepts(10,4)&&!window.accepts(11,4)&&!window.accepts(10,5)&&!window.accepts(10,6));
 assert(window.next(24000)==0&&!window.accepts(10,4));
 puts("128 shell cases, stale flight pose, live scenes, blocked states, timeouts and generation changes PASS");
}
