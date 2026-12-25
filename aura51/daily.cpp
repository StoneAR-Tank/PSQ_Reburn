#include <cassert>
#include <cstdio>
#include <mutex>
#include <map>
#include <atomic>
#include <string>
#include <chrono>
#include "../main/native/Aura51.h"
namespace RE{
using BSFixedString=std::string;
struct PlayerCharacter{static auto* GetSingleton(){static PlayerCharacter p;return &p;}};
template<class T> struct NiPointer{T* ptr{};T* get(){return ptr;}void reset(T* p=nullptr){ptr=p;}};
}
namespace appearance22{
struct{std::atomic_uint epoch;}inkCycle;
namespace inkNative{
std::mutex mutex;
struct Item{struct{float amount;std::string path;}expected[5];float energy;std::string node;};
std::map<std::string,Item> leases;
}
}
namespace psq::tattoo{bool sameTexture(const char* a,const char*b){return std::string(a)==b;}}
namespace psq::feedback{bool owns(float x,float y){return std::abs(x-y)<.00001f;}}
namespace inkPulse{
// Exercise the scheduler boundary without renderer dependencies. The V5
// animation has independent state and must be stopped on odd epochs too.
namespace flow{
 unsigned ticks{},clears{};
 bool tick(RE::PlayerCharacter* actor){assert(actor);++ticks;return false;}
 void clear(){++clears;}
}
using Clock=std::chrono::steady_clock;
template<auto fn,int time>struct Wake{void schedule(int){}};
struct Light{
 struct{std::string name;}tex;
 bool material=true;
 float emissiveMult=2;
 auto* GetBaseTexture(){return &tex;}
}live;
struct Lease{RE::NiPointer<Light> property;}*current;
auto* find(RE::PlayerCharacter*,std::string,std::string tex){return live.tex.name==tex?&live:nullptr;}
}
#include "../main/native/Daily51.inc"
int main(){
 using namespace inkPulse;
 auto& r=appearance22::inkNative::leases["Body"];
 r.energy=1;r.expected[0].path="a";r.expected[4].amount=2;live.tex.name="a";
 dailyFrame(1);assert(live.emissiveMult>0&&live.emissiveMult<.32f);
 live.emissiveMult=.44f;dailyFrame(1);assert(live.emissiveMult==.44f);
 clearDaily();assert(live.emissiveMult==.44f);
 live.emissiveMult=2;dailyFrame(1);appearance22::inkCycle.epoch=1;dailyFrame(1);assert(live.emissiveMult==2);
 appearance22::inkCycle.epoch=2;r.expected[4].amount=0;dailyFrame(1);assert(live.emissiveMult==2);
 r.expected[4].amount=2;dailyFrame(1);assert(live.emissiveMult<.32f);
 appearance22::inkNative::leases.clear();dailyFrame(1);assert(live.emissiveMult==2);
 live.tex.name="foreign";dailyFrame(1);assert(live.emissiveMult==2);
 assert(flow::ticks==7&&flow::clears==2);
 puts("PASS Daily51 simulated shader, RaceMenu restoration, off, foreign edits, release");
}
