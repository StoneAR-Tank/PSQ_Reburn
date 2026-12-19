// Inside appearance22, after CurrentPlan31. Planning queues IDs only. At
// contact the same checks run again, with current protection and worn masks.
// Only the original inventory ledger may grant an item or record a receipt.
static int PlanRose31(Job& j,bool headOnly,unsigned form=0,unsigned expectedSlots=0,bool earlyBody18=false){
    namespace lane=psq::coronation::lanes;
    using Armor=RE::TESObjectARMO;
    using Mask=lane::Mask;
    auto started=Clock31::now();
    auto skipped=[&](const char* reason){
        SKSE::log::info("{} issue owner={} epoch={} lane={} skipped={} elapsedMs={:.3f}",
            coronation::trace,j.owner,j.epoch,headOnly?"independentHead":"afterBody",reason,Ms31(started,Clock31::now()));
        return 0;
    };
    if(!j.current())return -1;
    if(!j.rosePlayed||!j.option||j.action!=stages31||!j.flag("TransformInventoryLedgerReady")||
       !coronation::manual(j)||!coronation::matches(coronation::id(j))||
       j.actor!=RE::PlayerCharacter::GetSingleton()||j.actor!=j.prop<RE::Actor>("PlayerRef"))return skipped("ownership");
    const auto snapshot=CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,true);
    if(!snapshot||snapshot->race!=j.race||snapshot->parts!=j.roseSelected||
       j.roseRevision!=j.integer("AppearanceCacheRevision"))return skipped("plan-changed");
    auto protection=ReadProtectedArmor42(nullptr,j.actor);
    if(protection.size()!=13)return skipped("protected-list");
    auto protectedIDs=Convert(protection);
    auto bits=[](Armor* a)->Mask{return a?Mask(a->GetSlotMask().underlying()):0u;};
    auto* crown=j.prop<Armor>("PSQSuccubusHorns");
    auto* adornment=weilong::selectedHead();
    auto* wings=j.prop<Armor>("PSQSuccubusWings");
    if(dsr52::active(j.actor)&&dsr52::choice(psq::seducer::horns)==psq::seducer::race)
        crown=dsr52::style(psq::seducer::horns);
    const bool dynamic=j.integer("AWUWingID")!=0||j.prop<RE::SpellItem>("AWUOwnedWing");
    Mask reserved=lane::slot52;
    for(auto key:{"PlayerHumanSchlong","PlayerSuccubusSchlong","OrgSlot52",
                  "FemaleSchlongA","FemaleSchlongB","FemaleSchlongC","FemaleSchlongD","FemaleSchlongE"})
        reserved|=bits(j.prop<Armor>(key));
    std::array<Mask,32> worn{};
    Mask requested{};
    std::vector<lane::Part> pieces;
    pieces.reserve(snapshot->parts.size());
    for(auto* f:snapshot->parts){
        auto* a=f?f->As<Armor>():nullptr;
        const auto mask=bits(a);
        // Leave conflicting alternatives to the original transaction. Splitting
        // overlapping items would change the winner and could expose a hole.
        if(mask&requested)for(size_t n=0;n<pieces.size();++n)
            if(snapshot->parts[n]!=f)reserved|=pieces[n].slots&mask;
        pieces.push_back({mask,crown&&a==crown,!a||protectedIDs.contains(a->GetFormID())||(a==wings&&dynamic),adornment&&a==adornment});
        requested|=mask;
    }
    if(!requested)return skipped("no-mask");
    for(unsigned i=0;i<32;++i)if((requested|reserved)&(1u<<i)){
        auto* a=j.actor->GetWornArmor(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(1u<<i));
        worn[i]=bits(a);
        if(a&&protectedIDs.contains(a->GetFormID()))reserved|=worn[i];
    }
    const auto danger=lane::closure(reserved,pieces,worn);
    Forms early;
    unsigned deferred=0,queued=0;
    for(size_t i=0;i<pieces.size();++i){
        const auto& row=pieces[i];
        bool isolated=row.crown||row.adornment;
        if(isolated){
            for(size_t n=0;n<pieces.size();++n)if(n!=i&&(pieces[n].slots&row.slots))isolated=false;
            for(auto m:worn)if((m&row.slots)&&(m&~(row.adornment?lane::adornmentSlots:lane::independentHead)))isolated=false;
        }
        auto when=lane::classify(row,danger,isolated);
        if(when==lane::Lane::finalCheck){++deferred;continue;}
        if(headOnly&&when!=lane::Lane::afterStrip)continue;
        if(earlyBody18&&(when!=lane::Lane::afterBody||row.crown||row.adornment))continue;
        auto* item=snapshot->parts[i];
        if(!form){
            if(coronation::stagePart(j,item->GetFormID(),row.slots,headOnly))++queued;
        }else if(item->GetFormID()==form&&row.slots==expectedSlots&&early.empty()){
            early.push_back(item);
        }
    }
    if(!form){
        coronation::armParts(j);
        SKSE::log::info("{} weavePlan owner={} epoch={} lane={} queued={} blocked={} localMs={:.1f}",
            coronation::trace,j.owner,j.epoch,headOnly?"independentHead":"afterBody",queued,deferred,coronation::actorMs(j));
        return queued?1:0;
    }
    if(early.empty())return skipped("all-deferred");
    float elapsed=0;
    {
        std::scoped_lock g(timeline49::mutex);
        if(timeline49::run.matches(j.owner,j.epoch))elapsed=float(timeline49::run.elapsed()/1000.);
    }
    const auto issuedCount=early.size();
    const int result=execution21::EquipBatch(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,true,false,j.diagnostics,
        elapsed,std::move(early),std::move(protection),snapshot->race,snapshot->family);
    SKSE::log::info("{} issue owner={} epoch={} lane={} requested={} blocked={} conflict={:08X} result={} localMs={:.1f} elapsedMs={:.3f}",
        coronation::trace,j.owner,j.epoch,headOnly?"independentHead":"afterBody",issuedCount,deferred,danger,result,coronation::actorMs(j),Ms31(started,Clock31::now()));
    // Keep step 11 authoritative. EquipLedgerObserved56 is idempotent on
    // already-worn parts, and rechecks reservations after any provider replies.
    return result;
}
static int PrimeRose31(Job& j,bool headOnly){
    return PlanRose31(j,headOnly);
}
static int IssueRose31(int job,int owner,int epoch,unsigned form,unsigned slots,bool headOnly){
    auto j=Find(job);
    if(!form||!slots||!j||j->id!=job||j->status!=2||!j->busy||j->owner!=owner||j->epoch!=epoch||
       !j->current()||!coronation::matches(coronation::id(*j)))return -1;
    if(!coronation::worthPreparing(*j))return -1;
    return PlanRose31(*j,headOnly,form,slots);
}
