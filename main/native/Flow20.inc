namespace flow20 {
constexpr int recover = -3, reject = -2, refused = 7;
enum class Outcome { advance, fail, refuse };
Outcome receipt(bool entering, int phase, int result, bool canRefuse)
{
    if (phase == 0) return Outcome::advance;
    if (entering && phase == 1 && result == 0 && canRefuse) return Outcome::refuse;
    const bool returnsNodes = phase == (entering ? 4 : 2);
    return (returnsNodes ? result >= 0 : result == 1) ? Outcome::advance : Outcome::fail;
}
enum EquipmentCommand { complete, wait, reveal, equipEx, pendingMain, pendingExtras, cancel = -1 };
struct Cursor {
    int phase, pass, index;
};
std::vector<int> afterPass(Cursor c, bool pending, bool manual)
{
    if (pending && c.pass < (manual ? 1 : 3)) return {wait, c.phase, c.pass+1, 0};
    if (pending) return {c.phase ? pendingExtras : pendingMain, c.phase, c.pass, 0};
    if (c.phase == 0) return {reveal, 1, 0, 0};
    return {complete, 1, c.pass, 0};
}
}

// The VM stack retains just the result of the last adapter and its ticket.
// All stage decisions, refusal rules, node refresh flags and failure routes live here.
std::vector<int> TransformStageInternal(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest,
    int owner, int epoch, bool entering, std::vector<int> previous, int result,bool deferGallery)
{
    const bool starting = previous.empty();
    if ((!starting && previous.size() != 4) || !IsReady(tag) ||
        !player || player != RE::PlayerCharacter::GetSingleton()) return {};
    int ticket = starting ? 0 : previous[0];
    int phase = starting ? 0 : previous[1];
    int nodes = starting ? 0 : previous[2];
    int body = starting ? 0 : previous[3];
    QuestObject script;
    int guard = GuardTransformWrite(player,quest,nullptr,owner,epoch,true,&script);
    if (guard == 1) {
        auto* savedRace = script->GetVariable("PlayerAppearanceRace");
        if (!savedRace) guard = 0;
        else if (savedRace->IsObject() && savedRace->GetObject() &&
                 savedRace->Unpack<RE::TESRace*>() != player->GetRace()) guard = -1;
    }
    auto& flow = entering ? entryFlow : exitFlow;
    std::scoped_lock guardFlow(entryMutex);
    if (guard != 1 || phase < 0 || phase > 6) {
        if (!starting) flow.Cancel(ticket);
        if (!entering && !starting) exitTiming29::Boundary(ticket,owner,epoch,flow20::recover);
        // Recovery checks the saved owner and epoch again, including a race change
        // before the first step. A duplicate Begin below has its own refusal result.
        return {ticket, flow20::recover, nodes, body};
    }
    if (starting) {
        auto* refreshBody = AutoField(script, "HenshinBody");
        if (!refreshBody || !refreshBody->IsBool()) return {};
        body = refreshBody->GetBool();
        ticket = flow.Begin(owner,epoch);
        if (ticket <= 0) return {ticket, flow20::reject, nodes, body};
    }
    bool canRefuse = false;
    if (entering && phase == 1 && result == 0) {
        auto* active = AutoField(script, "IsHenshined");
        auto* direction = AutoField(script, "AppearanceTransformDirection");
        canRefuse = active && active->IsBool() && !active->GetBool() &&
                    direction && direction->IsInt() && direction->GetSInt() == 1;
    }
    // Verify the actual issued ticket and stage even when an adapter refused.
    int next = flow.Advance(ticket,owner,epoch,phase);
    auto outcome = flow20::receipt(entering,phase,result,canRefuse);
    if (next < 0 || outcome != flow20::Outcome::advance) {
        flow.Cancel(ticket);
        next = next >= 0 && outcome == flow20::Outcome::refuse ? flow20::refused : flow20::recover;
    }
    if (galleryCompat::installed && entering && next==2 && !deferGallery) galleryCompat::select(true);
    if (galleryCompat::installed && !entering && next==0) galleryCompat::select(false);
    if (phase == (entering ? 4 : 2) && result >= 0) nodes = result > 0;
    if (!entering) {
        if (starting && next == 1) {
            auto* diagnostics = AutoField(script,"EnableEquipmentDiagnostics");
            exitTiming29::Begin(ticket,owner,epoch,diagnostics && diagnostics->IsBool() && diagnostics->GetBool());
        } else {
            exitTiming29::Boundary(ticket,owner,epoch,next);
        }
    }
    return {ticket,next,nodes,body};
}
std::vector<int> TransformStage(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest,
    int owner, int epoch, bool entering, std::vector<int> previous, int result) {
    return TransformStageInternal(tag,player,quest,owner,epoch,entering,std::move(previous),result,false);
}

// Carry no game pointers over a wait. Every call can resume from the VM's
// integer cursor; each pass rechecks wear after the complete set of submissions.
std::vector<int> RestoreGearPass55(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest,
    RE::TESRace* race, int owner, int epoch, bool busy, const std::vector<RE::TESForm*>& plan,
    int mainCount, int used, const std::vector<RE::TESForm*>& protectedForms,
    const std::vector<RE::TESForm*>& saved, const std::vector<RE::BSFixedString>& keys, const std::vector<int>& prior, bool manual, unsigned* confirmed, unsigned* scans, std::vector<int>* fallbackState=nullptr)
{
    using namespace flow20;
    if (!player || player != RE::PlayerCharacter::GetSingleton() || !IsReady(tag) ||
        used < 0 || mainCount < 0 || mainCount > used || size_t(used) > plan.size() ||
        (!prior.empty() && prior.size()!=4)) return {};
    if (GuardTransformWrite(player,quest,race,owner,epoch,busy)!=1) return {cancel,0,0,0};
    if (galleryCompat::installed && prior.empty() && !manual) galleryCompat::select(false);
    Cursor c{0,0,0};
    if (!prior.empty()) {
        if (prior[0]!=wait && prior[0]!=reveal && prior[0]!=equipEx) return {};
        c={prior[1],prior[2],prior[3]};
    }
    if (c.phase<0 || c.phase>1 || c.pass<0 || c.pass>3 || c.index<0 || c.index>used) return {};
    auto protectedIds=Convert(protectedForms);
    auto piece=[&](int i) -> RE::TESObjectARMO* {
        if (!plan[i] || protectedIds.contains(plan[i]->GetFormID())) return nullptr;
        auto* armor=plan[i]->As<RE::TESObjectARMO>();
        if (!armor) return nullptr;
        bool isMain=manual ? (armor->GetSlotMask().underlying() & 140)!=0 : i<mainCount;
        return isMain==(c.phase==0) ? armor : nullptr;
    };
    auto keyFor=[&](RE::TESObjectARMO* item) {
        auto at=std::find(saved.begin(),saved.end(),item);
        size_t i=at-saved.begin();
        return at==saved.end() || i>=keys.size() ? RE::BSFixedString{} : keys[i];
    };
    for (int i=c.index; i<used; ++i) {
        auto* item=piece(i);
        if (!item) continue;
        if (GuardTransformWrite(player,quest,race,owner,epoch,busy)!=1) return {cancel,0,0,0};
        auto key=keyFor(item);
        if (!key.empty()) {
            OriginalCopyAction(tag,player,item,key,quest,race,owner,epoch,busy,true,!manual);
            continue;
        }
        auto state=ReadExitArmorState(tag,player,item,race,!manual);
        if (state.size()==2 && (state[0]==0 || state[1]==1 || (!manual && state[1]==2))) continue;
        if (manual || state.size()!=2 || SubmitCheckedArmor55(tag,player,item,quest,race,owner,epoch,busy,true,&state)==0) {
            // Consumed only by the synchronous native caller, before any yield.
            if(fallbackState) *fallbackState=std::move(state);
            return {equipEx,c.phase,c.pass,i+1};
        }
    }
    bool unresolved=false;
    ArmorConfirmation55 confirmation(player,race,plan);
    for(int i=0;i<used;++i) {
        auto* item=piece(i);
        if (!item) continue;
        auto key=keyFor(item);
        if (!key.empty()) unresolved=OriginalCopyAction(tag,player,item,key,quest,race,owner,epoch,busy,false,!manual)!=2;
        else {
            if (confirmed) ++*confirmed;
            auto state=confirmation.read(item);
            unresolved=state.size()!=2 || (state[0]!=0 && state[1]!=1);
        }
        if(unresolved) break;
    }
    if (scans && confirmation.scanned()) ++*scans;
    return GuardTransformWrite(player,quest,race,owner,epoch,busy)==1 ? afterPass(c,unresolved,manual) : std::vector<int>{cancel,0,0,0};
}
std::vector<int> RestoreGearStep(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest,
    RE::TESRace* race, int owner, int epoch, bool busy, std::vector<RE::TESForm*> plan,
    int mainCount, int used, std::vector<RE::TESForm*> protectedForms,
    std::vector<RE::TESForm*> saved, std::vector<RE::BSFixedString> keys, std::vector<int> prior, bool manual)
{
    return RestoreGearPass55(tag,player,quest,race,owner,epoch,busy,plan,mainCount,used,protectedForms,saved,keys,prior,manual,nullptr,nullptr);
}
int GearRetryRequest(RE::StaticFunctionTag* tag, RE::TESQuest* quest, RE::Actor* player,
    int action, int request, int owner, int epoch, bool menu, float now, float deadline)
{
    if (!IsReady(tag) || !quest || !player || player!=RE::PlayerCharacter::GetSingleton()) return 0;
    auto script=GameplayQuest(quest);
    if (!script) return 0;
    auto* serial=script->GetVariable("EquipmentRecoveryRequest");
    auto* queued=script->GetVariable("EquipmentRecoveryRequestQueued");
    auto* previousOwner=script->GetVariable("EquipmentRecoveryRequestOwner");
    auto* previousLoad=script->GetVariable("EquipmentRecoveryRequestLoad");
    if (!serial || !serial->IsInt() || !queued || !queued->IsBool() ||
        !previousOwner || !previousOwner->IsInt() || !previousLoad || !previousLoad->IsInt()) return 0;
    if (action==2) {
        if (serial->GetSInt()==request) queued->SetBool(false);
        return 1;
    }
    if (action==1) {
        int current=CheckRecoveryRequest(tag,player,quest,request,owner,epoch);
        if (current!=1) return current;
        if (menu || !player->Is3DLoaded()) return now<deadline ? 2 : -1;
        queued->SetBool(false);
        return 1;
    }
    if (action!=0 || player->IsDead() || GuardTransformWrite(player,quest,nullptr,owner,epoch,false)!=1) return -1;
    for (auto* name : {"IsHenshined","IsHenshinchu","AppearanceEditBusy","AppearanceRecoveryPending","UninstallPrepared","UninstallCleanupBusy"}) {
        auto* flag=AutoField(script,name);
        if (!flag || !flag->IsBool()) return 0;
        if (flag->GetBool()) return -1;
    }
    auto saved=LedgerArray(script,"TransformEquipmentRecoveryItems");
    auto* originals=AutoField(script,"OrgArmorList");
    auto* list=originals && originals->IsObject() ? originals->Unpack<RE::BGSListForm*>() : nullptr;
    if ((!saved || saved->size()==0) && (!list || (list->forms.empty() && (!list->scriptAddedTempForms || list->scriptAddedTempForms->empty())))) return -1;
    if (queued->GetBool() && previousOwner->GetSInt()==owner && previousLoad->GetSInt()==epoch) return -2;
    int next=serial->GetSInt();
    next = next<=0 || next==INT_MAX ? 1 : next+1;
    serial->SetSInt(next);
    previousOwner->SetSInt(owner);
    previousLoad->SetSInt(epoch);
    queued->SetBool(true);
    return next;
}
std::vector<int> ClaimEditTicket(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest, int epoch)
{
    if (!IsReady(tag) || !player || player!=RE::PlayerCharacter::GetSingleton()) return {};
    auto script=GameplayQuest(quest);
    if (!script) return {};
    auto* owner=AutoField(script,"AppearanceOperationId");
    auto* busy=AutoField(script,"AppearanceEditBusy");
    auto* epochField=script->GetVariable("PSQLoadEpoch");
    auto* entryLoad=script->GetVariable("TransformEntryLoadEpoch");
    auto* pending=AutoField(script,"AppearanceRecoveryPending");
    auto* recovering=AutoField(script,"AppearanceRecoveryInProgress");
    if (!owner||!owner->IsInt()||!busy||!busy->IsBool()||!epochField||!epochField->IsInt()||
        !entryLoad||!entryLoad->IsInt()||!pending||!pending->IsBool()||!recovering||!recovering->IsBool()) return {};
    auto* queue=script->GetVariable("QueuedTransformEpoch");
    const bool manual=queue&&queue->IsInt()&&queue->GetSInt()==epoch;
    if (epochField->GetSInt()!=epoch || busy->GetBool() || (pending->GetBool()&&!recovering->GetBool())){
        if(manual)SKSE::log::info("[PSQ-CAST] phase=refused epoch={} currentEpoch={} edit={} pending={}",
            epoch,epochField->GetSInt(),busy->GetBool(),pending->GetBool());
        return {-1,epoch};
    }
    for (auto* name: {"::IsHenshinchu_var", "BodySelectionRefreshBusy", "StatPoolEditBusy", "::UninstallPrepared_var", "::UninstallCleanupBusy_var"}) {
        auto* blocked=script->GetVariable(name);
        if (!blocked || !blocked->IsBool()) return {};
        if (blocked->GetBool()){
            if(manual)SKSE::log::info("[PSQ-CAST] phase=refused epoch={} writer={}",epoch,name);
            return {-1,epoch};
        }
    }
    int oldOwner=owner->GetSInt();
    if (oldOwner<0 || oldOwner==INT_MAX) return {-1,epoch};
    owner->SetSInt(oldOwner+1);
    entryLoad->SetSInt(epoch);
    busy->SetBool(true);
    if(manual){
        const auto stamp=timeline49::lastSignal.exchange(0);
        SKSE::log::info("[PSQ-CAST] phase=claim epoch={} owner={} vmToClaimMs={:.2f}",
            epoch,oldOwner+1,stamp>0?(timeline49::micros()-stamp)/1000.:-1.);
    }
    return {oldOwner+1,epoch};
}

int OpenTransformDirection(RE::StaticFunctionTag* tag,RE::Actor* player,RE::TESQuest* quest,int owner,int epoch)
{
    if (!IsReady(tag) || !player || player!=RE::PlayerCharacter::GetSingleton()) return -1;
    if (!dsr52::mayStart(player)) return -1;
    QuestObject script;
    if (GuardTransformWrite(player,quest,nullptr,owner,epoch,true,&script)!=1) return -1;
    auto* expected=script->GetVariable("PlayerAppearanceRace");
    auto* active=AutoField(script,"IsHenshined");
    auto* direction=AutoField(script,"AppearanceTransformDirection");
    auto* snapshot=AutoField(script,"AppearanceSnapshotReady");
    if (!expected||!active||!active->IsBool()||!direction||!direction->IsInt()||!snapshot||!snapshot->IsBool()) return -1;
    if (expected->IsObject() && expected->GetObject() && expected->Unpack<RE::TESRace*>()!=player->GetRace()) return -1;
    int next=active->GetBool()?2:1;
    if (!externalFormCompat::OnTransformDirectionOpened(next,owner,epoch,script)) return -1;
    direction->SetSInt(next);
    snapshot->SetBool(next==2);
    auto* original = next==2 ? AutoField(script,"OrgArmor") : nullptr;
    timeline49::Begin(player,owner,epoch,next,original&&original->IsObject()?original->Unpack<RE::TESObjectARMO*>():nullptr);
    SKSE::log::info("[PSQ-CAST] phase=direction owner={} epoch={} direction={}",owner,epoch,next);
    return next;
}
int GearSubstage(RE::StaticFunctionTag* tag, RE::Actor* player, RE::TESQuest* quest, int owner, int epoch,
    int group, int completed, int receipt)
{
    if (!IsReady(tag) || !player || player!=RE::PlayerCharacter::GetSingleton()) return -1;
    QuestObject script;
    if (GuardTransformWrite(player,quest,nullptr,owner,epoch,true,&script)!=1) return -1;
    auto* expected=script->GetVariable("PlayerAppearanceRace");
    if (!expected || (expected->IsObject() && expected->GetObject() &&
        expected->Unpack<RE::TESRace*>()!=player->GetRace())) return -1;
    if (group==1 && (completed==1 || completed==3) && receipt==0) return 101;
    if (receipt!=1) return -1;
    if (group==1) {
        if (completed==4) {
            auto* snapshot=AutoField(script,"AppearanceSnapshotReady");
            if (!snapshot || !snapshot->IsBool()) return -1;
            snapshot->SetBool(true);
        }
        return completed>=0 && completed<5 ? completed+1 : completed==5 ? 100 : -1;
    }
    if (group==3) return completed==0 ? 6 : completed==6 ? 7 : completed==7 ? 100 : -1;
    if (group==5) return completed==0 ? 8 : completed>=8 && completed<12 ? completed+1 : completed==12 ? 100 : -1;
    return -1;
}
