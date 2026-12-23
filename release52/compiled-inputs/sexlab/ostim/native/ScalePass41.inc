namespace appearance22 {
#include "TransformBreastScale.inc"
// Hints for repeated requests only. No scene object is retained or dereferenced
// through this table; a hit still checks the provider's current PSQ-key value.
struct ScaleHint49 {
    RE::FormID actor{},race{};
    int owner{},epoch{};
    RE::NiAVObject* root{};
    RE::NiAVObject* node{};
    float target{};
};
std::array<ScaleHint49,10> scaleHints49{};
constexpr std::array scaleNodes41{"NPC","NPC L Butt","NPC R Butt","NPC Genitals01 [Gen01]","NPC GenitalsScrotum [GenScrot]"};
#include "TransformLiveShape04.inc"
#include "TideScale.inc"
Task ScalePass41(Job& j){
    constexpr auto& names=scaleNodes41;
    constexpr std::array enabled{"EnableHeightChangeSuccubus","EnableButtChangeSuccubus","EnableButtChangeSuccubus","EnableGenitalsChangeSuccubus","EnableScrotumChangeSuccubus"};
    constexpr std::array sizes{"SuccubusHeight","SuccubusButt","SuccubusButt","SuccubusGenitals","SuccubusScrotum"};
    const bool recovery=j.flag("AppearanceRecoveryPending") || j.flag("AppearanceRecoveryInProgress");
    const bool tracked=j.race && !recovery && !j.flag("UninstallCleanupBusy") && !j.flag("UninstallPrepared") &&
        exit41::Tracked(j.quest->GetFormID(),j.race->GetFormID(),j.epoch);
    unsigned tried=0,skipped=0,unchanged=0,missingNode=0,trxHandled=0;
    using Clock=std::chrono::steady_clock;
    auto elapsed=[](auto start){return std::chrono::duration<double,std::milli>(Clock::now()-start).count();};
    double readMs=0,writeMs=0,refreshMs=0,trxMs=0;
    const bool provider=external33::HasNiOverride(nullptr);
    const bool ordinary=j.option && j.race && !recovery && !j.flag("UninstallCleanupBusy") && !j.flag("UninstallPrepared");
    if(provider&&j.observedRequest==1)coronation::scaleEdge50(j,false);
    if(provider&&j.observedRequest==1&&tracked){
        const int fast=co_await TideScale(j,tracked);
        if(fast>0)coronation::scaleEdge50(j,true);
        if(fast)co_return fast;
    }
    bool synced=false, trxChecked=false;
    if(provider)for(unsigned i=0;i<names.size();++i){
        if(ordinary && i==3 && (j.flag(enabled[3]) || j.flag(enabled[4])) && j.actor->Is3DLoaded()){
            // The original sync removes the PSQ key on BOTH genital nodes in
            // BOTH views before applying the TRX key. When the recorded armor
            // is actually worn, let that authoritative operation own this pair.
            auto start=Clock::now();
            auto stored=co_await j.global("StorageUtil","GetFormValue",j.form(),String("PSQ_TRXFutaItem"),static_cast<RE::TESForm*>(nullptr));
            auto* armor=stored.IsObject()?stored.Unpack<RE::TESObjectARMO*>():nullptr;
            trxChecked=true;
            if(armor && j.actor->GetWornArmor(armor->GetFormID())==armor){
                RE::NiPointer<RE::NiAVObject> third(j.actor->Get3D(false)),first(j.actor->Get3D(true));
                const auto result=co_await j.method(j.q,"SyncTRXFutaSize",j.actor);
                synced=result.IsBool() && result.GetBool() && third && j.actor->Get3D(false)==third.get() &&
                    j.actor->Get3D(true)==first.get() && j.actor->GetWornArmor(armor->GetFormID())==armor;
            }
            trxMs+=elapsed(start);
        }
        if(j.option && !j.flag(enabled[i]))continue;
        if(synced && i>=3){trxHandled|=3u<<(2*i);continue;}
        String node(names[i]), key("PSQ");
        if(j.option){
            for(unsigned view=0;view<2;++view){
                const auto index=2*i+view,bit=1u<<index;
                const auto desired=j.field(sizes[i]).GetFloat();
                const bool first=view==0;
                auto* root=j.actor->Get3D(first);
                auto* bone=root?root->GetObjectByName(node):nullptr;
                auto& hint=scaleHints49[index];
                if(ordinary && bone && hint.root==root && hint.node==bone && hint.owner==j.owner && hint.epoch==j.epoch &&
                   hint.actor==j.actor->GetFormID() && hint.race==j.race->GetFormID() && hint.target==desired){
                    auto start=Clock::now();
                    bool present=true;
                    if(desired==1.f){
                        auto has=co_await j.global("NiOverride","HasNodeTransformScale",j.ref(),first,true,node,key);
                        present=has.IsBool() && has.GetBool();
                    }
                    if(present){
                        auto current=co_await j.global("NiOverride","GetNodeTransformScale",j.ref(),first,true,node,key);
                        present=current.IsFloat() && current.GetFloat()==desired;
                    }
                    readMs+=elapsed(start);
                    if(present && root==j.actor->Get3D(first) && root->GetObjectByName(node)==bone &&
                       desired==j.field(sizes[i]).GetFloat()){unchanged|=bit;continue;}
                }
                if(ordinary && desired==1.f && tracked){
                    std::scoped_lock lock(exit41::lock);
                    if(!exit41::scales.needed(bit)){skipped|=bit;continue;}
                }
                const auto start=Clock::now();
                {std::scoped_lock g(exit41::lock);exit41::scales.add(bit);}
                co_await j.global("NiOverride","AddNodeTransformScale",j.ref(),view==0,true,node,key,j.field(sizes[i]).GetFloat());
                {std::scoped_lock g(exit41::lock);exit41::scales.add(bit);}
                writeMs+=elapsed(start);
                if(ordinary && root && j.actor->Get3D(first)==root && root->GetObjectByName(node)==bone)
                    hint={j.actor->GetFormID(),j.race->GetFormID(),j.owner,j.epoch,root,bone,desired};
            }
            for(unsigned view=0;view<2;++view){
                if((skipped|unchanged)&(1u<<(2*i+view)))continue;
                const bool first=view==0;
                auto* root=j.actor->Get3D(first);
                // Still persist the setting for a missing bone (e.g. a first
                // person mesh); only the immediate update of that bone is moot.
                if(ordinary && root && !root->GetObjectByName(node)){missingNode|=1u<<(2*i+view);continue;}
                auto start=Clock::now();
                co_await j.global("NiOverride","UpdateNodeTransform",j.ref(),first,true,node);
                refreshMs+=elapsed(start);
            }
        }else for(unsigned view=0;view<2;++view){
            unsigned bit=1u<<(2*i+view);
            scaleHints49[2*i+view]={};
            int stamp;
            bool unfinished;
            {std::scoped_lock g(exit41::lock);
             if(tracked && !exit41::scales.needed(bit)){skipped|=bit;continue;}
             stamp=exit41::scales.version;
             unfinished=(exit41::scales.needsUpdate&bit)!=0;
             exit41::scales.needsUpdate|=bit;}
            tried|=bit;
            auto start=Clock::now();
            auto removed=co_await j.global("NiOverride","RemoveNodeTransformScale",j.ref(),view==0,true,node,key);
            writeMs+=elapsed(start);
            if(!removed.IsBool())co_return -1;
            if(removed.GetBool() || recovery || unfinished){
                start=Clock::now();
                co_await j.global("NiOverride","UpdateNodeTransform",j.ref(),view==0,true,node);
                refreshMs+=elapsed(start);
            }
            {std::scoped_lock g(exit41::lock);exit41::scales.finish(bit,stamp);}
        }
    }
    if(!j.option && j.diagnostics)SKSE::log::info("[PSQ-PERF] exit.scale41 owner={} epoch={} checkedMask={:#05x} skippedMask={:#05x}",
        j.owner,j.epoch,tried,skipped);
    if(!trxChecked && provider && j.actor->Is3DLoaded()){
        const auto start=Clock::now();
        auto stored=co_await j.global("StorageUtil","GetFormValue",j.form(),String("PSQ_TRXFutaItem"),static_cast<RE::TESForm*>(nullptr));
        auto* armor=stored.IsObject()?stored.Unpack<RE::TESObjectARMO*>():nullptr;
        if(armor && j.actor->GetWornArmor(armor->GetFormID())==armor)
            co_await j.method(j.q,"SyncTRXFutaSize",j.actor);
        trxMs+=elapsed(start);
    }
    if(provider) co_await TransformBreastScale(j,j.option);
    if(provider&&j.observedRequest==1)coronation::scaleEdge50(j,true);
    if(j.diagnostics)transformCaller::Report(std::format("[PSQ-PERF] {}.scale49 owner={} epoch={} sameMask={:#05x} missingNodeMask={:#05x} trxMask={:#05x} checkMs={:.1f} writeRemoveMs={:.1f} refreshMs={:.1f} trxCheckAndSyncMs={:.1f}",
        j.option?"enter":"exit",j.owner,j.epoch,unchanged,missingNode,trxHandled,readMs,writeMs,refreshMs,trxMs),0);
    co_return 1;
}
int StartScale41(RE::StaticFunctionTag* tag,RE::TESQuest* q,RE::Actor* actor,int owner,int epoch,bool busy,bool apply){
    return StartJob(tag,actor,q,nullptr,owner,epoch,busy,scalePass41,apply,0.f);
}
}
