#include "Identity.h"
#include <SKSE/SKSE.h>
#include <RE/B/BSTArray.h>
#include <REX/W32/KERNEL32.h>
namespace RE { class hkbBehaviorGraph; class hkbCharacter; class hkbSymbolIdMap; }
#include "GraphGate.h"
#include "VerifiedChain.h"

namespace {
using namespace psq::graphs;
// Last two arguments are opaque hkbSymbolLinker pointers, never dereferenced.
// Six arguments and pointer return confirmed against both local PDBs.
using Graphs=RE::BSScrapArray<RE::hkbBehaviorGraph*>;
using Link=RE::hkbSymbolIdMap* (*)(RE::hkbBehaviorGraph*,const Graphs&,const char*,RE::hkbCharacter*,void*,void*);
Link previous{};
Gate gate;
bool installed=false,attempted=false;
RE::hkbSymbolIdMap* linkGraph(RE::hkbBehaviorGraph* graph,const Graphs& graphs,const char* path,
                              RE::hkbCharacter* character,void* events,void* variables) {
    return gate.dispatch(path,[&](){return previous(graph,graphs,path,character,events,variables);},
        [](Sample s){
            SKSE::log::info("[PSQ-GRAPH] character call={} contended={} count={} waitUs={} linkUs={}",
                s.call,s.waited,s.contentions,s.waitUs,s.linkUs);
        });
}
static_assert(std::is_same_v<decltype(&linkGraph),Link>);
bool region(Addr p,size_t size,Addr owner,bool exec) noexcept {
    REX::W32::MEMORY_BASIC_INFORMATION m{};
    if(!p || !REX::W32::VirtualQuery(reinterpret_cast<const void*>(p),&m,sizeof m) ||
       m.state!=0x1000 || (m.protect&0x101) || size>m.regionSize ||
       p-reinterpret_cast<Addr>(m.baseAddress)>m.regionSize-size ||
       (owner && reinterpret_cast<Addr>(m.allocationBase)!=owner))return false;
    const auto mode=m.protect&0xFF;
    return (mode==0x20||mode==0x40||mode==0x80||(!exec && (mode==2||mode==4||mode==8)));
}
Chain inspect() noexcept {
    auto module=[](const char* name){return reinterpret_cast<Addr>(REX::W32::GetModuleHandleA(name));};
    return validated(module(nullptr),module("OpenAnimationReplacer.dll"),module("BehaviorDataInjector.dll"),region);
}
void install() {
    if(attempted)return;
    attempted=true;
    auto module=[](const char* s){return reinterpret_cast<Addr>(REX::W32::GetModuleHandleA(s));};
    const auto o=module("OpenAnimationReplacer.dll"),b=module("BehaviorDataInjector.dll");
    if(!acceptedPair(o,b,matchesModule)){
        SKSE::log::info("[PSQ-GRAPH] inactive: missing or unverified OAR/BDI pair");
        return;
    }
    auto current=[&](){return o==module("OpenAnimationReplacer.dll") && b==module("BehaviorDataInjector.dll");};
    const auto chain=current()?inspect():Chain{};
    if(!chain.site) {
        SKSE::log::warn("[PSQ-GRAPH] inactive: build or call chain differs from verified SE OAR/BDI pair");
        return;
    }
    const auto* pool=SKSE::GetTrampolineInterface();
    void* mem=pool ? pool->AllocateFromBranchPool(14) : nullptr;
    auto delta=static_cast<std::int64_t>(reinterpret_cast<Addr>(mem))-static_cast<std::int64_t>(chain.site+5);
    if(!mem || delta<INT32_MIN || delta>INT32_MAX) {
        SKSE::log::warn("[PSQ-GRAPH] inactive: SKSE branch pool unavailable");return;
    }
    auto& t=SKSE::GetTrampoline();
    t.set_trampoline(mem,14);
    if(!current() || inspect()!=chain) {
        SKSE::log::warn("[PSQ-GRAPH] inactive: chain changed during setup");return;
    }
    previous=reinterpret_cast<Link>(chain.previous);
    t.write_call<5>(chain.site,linkGraph);
    installed=true;
    SKSE::log::info("[PSQ-GRAPH] active B04-H1-auto SE1.5.97 chain={} project=Actors/Character symbol linking only",
                    chain.bdiFirst?"BDI/OAR":"OAR/BDI");
}
void message(SKSE::MessagingInterface::Message* msg) {
    if(!msg)return;
    using Bus=SKSE::MessagingInterface;
    if(msg->type==Bus::kPostPostLoad && !installed)install();
    if(installed && (msg->type==Bus::kPostLoadGame || msg->type==Bus::kNewGame))
        SKSE::log::info("[PSQ-GRAPH] load boundary calls={} contentions={}",gate.calls.load(),gate.waits.load());
}
}
SKSEPluginLoad(const SKSE::LoadInterface* api) {
    if(!api)return false;
    const auto v=api->RuntimeVersion();
    if(!psq::graphs::eligible(api->IsEditor(),v.major(),v.minor(),v.patch(),v.build()))return true; // Unsupported: inert, no SKSE error prompt.
    SKSE::Init(api);
    auto* bus=SKSE::GetMessagingInterface();
    if(!bus || !bus->RegisterListener(message))
        SKSE::log::warn("[PSQ-GRAPH] inactive: no messaging listener");
    return true;
}
SKSEPluginInfo(.Version=REL::Version{0,5,4,2},.Name="PSQ Graph Guard",.Author="PSQ Reburn",
    .SupportEmail="",.StructCompatibility=SKSE::StructCompatibility::Independent,
    .RuntimeCompatibility=SKSE::PluginDeclaration::RuntimeCompatibility{SKSE::VersionIndependence::SignatureScanning})
