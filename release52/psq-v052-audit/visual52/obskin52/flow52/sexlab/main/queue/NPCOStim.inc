#include "NPCReceipts.h"
#include "sdk/skse/src/PluginInterface/InterfaceMap.h"
#include "sdk/skse/src/PluginInterface/Threading/ThreadInterface.h"

namespace npcOStim {
using Tag = RE::StaticFunctionTag;
psq::npc::Receipts receipts;
std::atomic_bool enabled{false};
void dispatch(int worker) {
    if (!worker) return;
    auto* tasks=SKSE::GetTaskInterface();
    if(!tasks){receipts.dispatchFailed(worker);return;}
    tasks->AddTask([worker,generation=receipts.generation()] {
        if(generation!=receipts.generation() || !enabled.load())return;
        RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> callback;
        auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
        if (!vm || !vm->DispatchStaticCall("PSQOStimNPCDrain","ProcessReceipts044",
                RE::MakeFunctionArguments(int(worker)),callback))
            receipts.dispatchFailed(worker);
    });
}
struct Listener final : OStim::ThreadActorEventListener {
    void listen(OStim::Thread* thread, OStim::ThreadActor* source) override {
        if (!enabled.load() || !thread || !source || thread->isPlayerThread()) return;
        auto generation = receipts.generation();
        if (!enabled.load()) return;
        auto* donor = static_cast<RE::Actor*>(source->getGameActor());
        const auto count = thread->getActorCount();
        if (!donor || !donor->GetFormID() || donor->IsDeleted() || count < 2 || count>125) return; // Papyrus int[128] minus 3 header items
        int slot = -1;
        std::vector<RE::Actor*> roster(count);
        for (unsigned i = 0; i < count; ++i) {
            auto* member = thread->getActor(i);
            roster[i] = member ? static_cast<RE::Actor*>(member->getGameActor()) : nullptr;
            if (roster[i] == donor) slot = static_cast<int>(i);
        }
        if (slot < 0) return;
        std::vector<bool> paired(count, count == 2);
        if (count > 2) {
            auto* node = thread->getCurrentNode();
            if (!node) return;
            const auto n=node->getActionCount();
            if(n>0xFFFFu)return; // corrupt count, do not walk an unbounded third-party list
            for (unsigned i = 0; i < n; ++i) {
                auto* action = node->getAction(i);
                if (!action) continue;
                int a = action->getActor(OStim::ACTOR), b = action->getActor(OStim::TARGET);
                int other = a == slot ? b : b == slot ? a : -1;
                if (other >= 0 && static_cast<unsigned>(other) < count) paired[other] = true;
            }
        }
        psq::npc::Receipt receipt{0,thread->getThreadID(),static_cast<int>(donor->GetFormID()),{}};
        for (unsigned i = 0; i < count; ++i)
            if (paired[i] && roster[i] && roster[i] != donor && !roster[i]->IsDeleted())
                psq::npc::addPartner(receipt,static_cast<int>(roster[i]->GetFormID()));
        if (!receipt.partners.empty()) dispatch(receipts.push(std::move(receipt),generation));
    }
} listener;
bool Enable(Tag*) {
    static std::mutex installation;
    std::scoped_lock lock(installation);
    static bool hooked = false;
    if (!hooked) {
        auto* map = OStim::getInferfaceMap();
        auto* api = map ? static_cast<OStim::ThreadInterface*>(map->queryInterface(OStim::ThreadInterface::NAME)) : nullptr;
        if (!api || api->getVersion()<1) return false;
        api->registerClimaxListener(&listener);
        hooked = true;
    }
    enabled.store(true);
    return true;
}
void Wake(Tag*) { dispatch(receipts.wake()); }
std::vector<int> Next(Tag*, int worker) {
    auto receipt = receipts.next(worker);
    if (!receipt.ticket) return {};
    std::vector<int> data{receipt.ticket,receipt.thread,receipt.donor};
    data.insert(data.end(),receipt.partners.begin(),receipt.partners.end());
    return data;
}
bool Current(Tag*, int worker, int ticket) {return receipts.current(worker,ticket);}
bool Finish(Tag*, int worker,int ticket,float amount) {return receipts.finish(worker,ticket,amount);}
void reset() {enabled.store(false); receipts.reset();}
void bind(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("Enable","PSQNPCReceipts",Enable);
    vm->RegisterFunction("Wake","PSQNPCReceipts",Wake,true);
    vm->RegisterFunction("Next","PSQNPCReceipts",Next);
    vm->RegisterFunction("Current","PSQNPCReceipts",Current,true);
    vm->RegisterFunction("Finish","PSQNPCReceipts",Finish,true);
}
}

