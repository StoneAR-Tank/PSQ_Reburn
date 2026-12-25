namespace appearance22 {
using Clock24 = std::chrono::steady_clock;
double Millis24(Clock24::time_point start,Clock24::time_point end=Clock24::now()){
    return std::chrono::duration<double,std::milli>(end-start).count();
}

bool Contains24(const Forms& forms,RE::TESForm* f){
    return std::find(forms.begin(),forms.end(),f)!=forms.end();
}

// A ledger index is a claim on a count, never on every copy of a base form.
Task ReleaseClaim24(Job& j,RE::TESObjectARMO* armor,int index){
    if(index>=0){
        int fast=ReleaseLedgerPart(nullptr,j.actor,armor,j.race,j.quest,j.owner,j.epoch,j.busy,index);
        co_return fast>0?1:-1;
    }
    auto state=ReadArmorState(nullptr,j.actor,armor);
    if(state.size()!=2)co_return -1;
    if(state[1]){
        auto* manager=RE::ActorEquipManager::GetSingleton();
        if(!manager)co_return -1;
        manager->UnequipObject(j.actor,armor,nullptr,1,nullptr,false,false,false,true);
    }
    co_return 1;
}

Task CleanTail24(Job& j,RE::BGSListForm* list,const Forms& protection,RE::TESObjectARMO* armor,bool useLedger){
    if(!j.current() || !list || protection.size()!=13)co_return -1;
    if(!armor || j.flag("IsHenshined") || Contains24(protection,armor))co_return 0;
    if(auto* data=RE::TESDataHandler::GetSingleton()){
        if(!CatalogTail30(*data,armor))co_return 0;
    }else{
        auto checked=co_await j.method(j.q,"IsPSQTransformTail",armor);
        if(!checked.IsBool() || !j.current() || j.flag("IsHenshined"))co_return -1;
        if(!checked.GetBool())co_return 0;
    }
    if(list->HasForm(armor)){
        co_await j.engine(list,"FormList","RemoveAddedForm",static_cast<RE::TESForm*>(armor));
        if(!j.current() || j.flag("IsHenshined") || list->HasForm(armor))co_return -1;
    }
    if(j.prop<RE::TESObjectARMO>("OrgTail")==armor)
        j.field("OrgTail").Pack(static_cast<RE::TESObjectARMO*>(nullptr));
    auto pending=j.field("TransformEquipmentRecoveryItems").Unpack<Forms>();
    if(std::erase(pending,armor))j.field("TransformEquipmentRecoveryItems").Pack(pending);
    int index=-1;
    if(j.flag("TransformInventoryLedgerReady")){
        auto items=j.field("TransformInventoryItems").Unpack<Forms>();
        auto at=std::find(items.begin(),items.end(),armor);
        if(at!=items.end())index=int(at-items.begin());
    }
    if(useLedger && index>=0){
        auto base=j.field("TransformInventoryBaseline").Unpack<std::vector<int>>();
        auto added=j.field("TransformInventoryAdded").Unpack<std::vector<int>>();
        if(index>=int(base.size()) || index>=int(added.size()))co_return -1;
        bool primary=false;
        for(auto field:{"OrgArmor","OrgGloves","OrgBoots","OrgHorns","OrgWings"})
            primary|=j.prop<RE::TESObjectARMO>(field)==armor;
        if(!primary && ((base[index]==0 && added[index]==1) || (base[index]>0 && added[index]==0)))co_return 1;
    }
    co_return co_await ReleaseClaim24(j,armor,index);
}

Task ExitRestore(Job& j){
    exitTiming29::ReturnSpan returnSpan(j.owner,j.epoch);
    auto start=Clock24::now();
    auto* list=j.prop<RE::BGSListForm>("OrgArmorList");
    if(!list)co_return -1;

    Forms protection, main, extra;
    const int nativeProtection = co_await Protection30(j, protection);
    const auto afterProtection=j.diagnostics?Clock24::now():start;
    if(j.diagnostics) SKSE::log::info("[PSQ-PERF] exit.reads30 owner={} epoch={} nativeProtection={}",j.owner,j.epoch,nativeProtection);
    if(!j.flag("IsHenshined")){
        auto* worn=j.actor->GetWornArmor(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(1024),true);
        Forms candidates{j.prop<RE::TESObjectARMO>("OrgTail"),worn,j.prop<RE::TESObjectARMO>("PSQSuccubusTail")};
        auto pending=j.field("TransformEquipmentRecoveryItems").Unpack<Forms>();
        candidates.insert(candidates.end(),pending.begin(),pending.end());
        IDs seen;
        for(auto* f:candidates)if(f && seen.insert(f->GetFormID()).second){
            if((co_await CleanTail24(j,list,protection,f->As<RE::TESObjectARMO>(),true))<0)co_return -1;
        }
    }
    const auto afterTail=j.diagnostics?Clock24::now():start;
    auto original=ListContents(list);
    auto add=[&](RE::TESForm* f){
        if(!f || Contains24(main,f) || Contains24(extra,f))return;
        auto* armor=f->As<RE::TESObjectARMO>();
        (armor && (armor->GetSlotMask().underlying() & 140u) ? main : extra).push_back(f);
    };
    for(const char* field:{"OrgArmor","OrgGloves","OrgBoots","OrgHorns","OrgWings","OrgTail"}){
        auto* armor=j.prop<RE::TESObjectARMO>(field);
        add(armor);
        if(armor && !Contains24(original,armor) && !list->HasForm(armor))list->AddForm(armor);
    }
    for(auto* f:original){
        if(!f || Contains24(main,f) || Contains24(extra,f))continue;
        auto* armor=f->As<RE::TESObjectARMO>();
        if(armor && (armor->GetSlotMask().underlying() & 1024u) && !Contains24(protection,f)){
            int removed=co_await CleanTail24(j,list,protection,armor,false);
            if(removed<0)co_return -1;
            if(removed>0)continue;
        }
        add(f);
    }
    Forms plan=main;
    plan.insert(plan.end(),extra.begin(),extra.end());
    Forms ledger=j.flag("TransformInventoryLedgerReady")?j.field("TransformInventoryItems").Unpack<Forms>():Forms{};
    Forms unavailable=plan;
    unavailable.insert(unavailable.end(),ledger.begin(),ledger.end());
    const auto afterPlanning=j.diagnostics?Clock24::now():start;
    RetryDeferredClaims(j.actor,j.quest,j.q,protection,unavailable);
    const auto afterDeferred=j.diagnostics?Clock24::now():start;
    Forms selected;
    for(const char* field:{"PSQSuccubusBoots","PSQSuccubusCuirass","PSQSuccubusGauntlets","PSQSuccubusHorns","PSQSuccubusWings","PSQSuccubusTail"}){
        auto* armor=j.prop<RE::TESObjectARMO>(field);
        if(!armor || Contains24(selected,armor) || Contains24(plan,armor) || Contains24(protection,armor) || Contains24(ledger,armor))continue;
        selected.push_back(armor);
        if((co_await ReleaseClaim24(j,armor,-1))<0)co_return -1;
    }
    for(size_t i=0;i<ledger.size();++i){
        if(!ledger[i])continue;
        auto* armor=ledger[i]->As<RE::TESObjectARMO>();
        if(!armor || Contains24(plan,armor) || Contains24(protection,armor) || list->HasForm(armor))continue;
        if((co_await ReleaseClaim24(j,armor,int(i)))<0)co_return -1;
    }
    if(j.flag("TransformInventoryLedgerReady")){
        j.field("TransformInventoryLedgerReady").SetBool(false);
        j.field("TransformInventoryItems")=j.field("EmptyFormArray");
        j.field("TransformInventoryBaseline")=j.field("EmptyIntArray");
        j.field("TransformInventoryAdded")=j.field("EmptyIntArray");
    }
    auto afterCleanup=Clock24::now();
    auto saved=j.field("OriginalCopyForms").Unpack<Forms>();
    auto keys=j.field("OriginalCopyKeys").Unpack<std::vector<String>>();
    std::vector<int> cursor;
    Clock24::time_point afterMain{};
    bool checkedNextUpdate[2]{};
    Forms restoreProtection=protection;
    bool deferredMain=false;
    unsigned confirmed=0, scans=0, reused=0;
    while(true){
        std::vector<int> fallbackState;
        cursor=RestoreGearPass55(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,j.busy,plan,int(main.size()),int(plan.size()),restoreProtection,saved,keys,cursor,false,&confirmed,&scans,&fallbackState);
        if(cursor.size()!=4 || cursor[0]<0)co_return -1;
        if(cursor[0]==flow20::wait){
            const int phase=cursor[1];
            if(phase<0 || phase>1)co_return -1;
            if(!checkedNextUpdate[phase]){
                checkedNextUpdate[phase]=true;
                cursor[2]=0;
                cursor[3]=int(plan.size()); // verify only; do not resubmit on this update
                co_await j.nextUpdate();
            }else co_await j.global("Utility","Wait",0.1f);
        }else if(cursor[0]==flow20::pendingMain || cursor[0]==flow20::reveal){
            if(cursor[0]==flow20::pendingMain){
                // Unresolved primary gear keeps priority. Only attempt independent
                // extras, and commit the complete original list to the recovery ledger.
                deferredMain=true;
                std::uint32_t primarySlots=0;
                for(auto* f:main){
                    auto* armor=f?f->As<RE::TESObjectARMO>():nullptr;
                    if(!armor)co_return -1;
                    primarySlots|=armor->GetSlotMask().underlying();
                }
                for(auto* f:extra){
                    auto* item=f?f->As<RE::TESObjectARMO>():nullptr;
                    if(item && (item->GetSlotMask().underlying()&primarySlots)) restoreProtection.push_back(item);
                }
                cursor={flow20::reveal,1,0,0};
            }
            afterMain=Clock24::now();
            Restore(nullptr);
        }else if(cursor[0]==flow20::equipEx){
            if(cursor[3]<=0 || static_cast<size_t>(cursor[3])>plan.size())co_return -1;
            auto* f=plan[cursor[3]-1];
            auto* selectedArmor=f?f->As<RE::TESObjectARMO>():nullptr;
            if(!selectedArmor || !j.current())co_return -1;
            auto& state=fallbackState;
            ++reused;
            if(state.empty()){
                bool canEquip=false;
                {
                    const auto mask=selectedArmor->GetSlotMask().underlying();
                    auto inv=j.actor->GetInventory([&](RE::TESBoundObject& obj){
                        auto* armor=obj.As<RE::TESObjectARMO>();
                        return &obj==f || (armor && (armor->GetSlotMask().underlying() & mask));
                    },true);
                    auto entry=inv.find(selectedArmor);
                    canEquip=entry!=inv.end() && entry->second.first>0 &&
                        std::none_of(inv.begin(),inv.end(),[](const auto& row){
                            return row.second.first>0 && row.second.second && row.second.second->IsWorn();
                        });
                }
                if(canEquip)co_await j.engine(j.actor,"Actor","EquipItemEx",f,0,false,true);
            }
            // Ordinary occupied slots remain pending until the next bounded pass.
            if(state.size()==2 && state[0]>0 && state[1]==0)
                co_await j.engine(j.actor,"Actor","EquipItemEx",f,0,false,true);
        }else break;
    }
    j.originalsRecorded=true; // OrgArmorList still contains all planned originals.
    auto finish=Clock24::now();
    int receipt=CommitOriginalLedger(nullptr,j.actor,j.quest,j.race,j.owner,j.epoch,j.busy,plan,int(plan.size()),protection,saved,keys);
    auto afterCommit=Clock24::now();
    if(receipt<0)co_return -1;
    if(receipt==0){
        transformCaller::Report(std::format("[PSQ-RECOVERY] exit ledger retained; owner={} originals={}",j.owner,plan.size()));
        co_return 3;
    }
    if(!ListContents(list).empty()){
        co_await j.engine(list,"FormList","Revert");
        if(!j.current() || !ListContents(list).empty())co_return 3;
    }
    if(receipt>1){
        std::string missing;
        for(auto* form:j.field("TransformEquipmentRecoveryItems").Unpack<Forms>()){
            auto* a=form?form->As<RE::TESObjectARMO>():nullptr;
            if(!a)continue;
            auto* name=a->GetName();
            SKSE::log::warn("[PSQ-B06] pending owner={} id={:08X} item={}",j.owner,a->GetFormID(),name?name:"");
            if(missing.empty())missing=name&&*name?std::string(name):std::format("{:08X}",a->GetFormID());
        }
        co_await j.global("Debug","Notification",String("$PSQ_EquipmentRecoveryPending"));
        if(!missing.empty()&&j.current()){
            if(receipt>2)missing+=std::format(" (+{})",receipt-2);
            co_await j.global("Debug","Notification",String(missing.c_str()));
        }
    }
    if(afterMain==Clock24::time_point{})afterMain=finish;
    if(j.diagnostics)transformCaller::Report(std::format(
        "[PSQ-PERF] exit.return24 owner={} main={} extras={} pending={} outcome={} cleanupMs={:.1f} mainMs={:.1f} extrasMs={:.1f} commitMs={:.1f} finalizeMs={:.1f} protectionMs={:.1f} tailMs={:.1f} planAndTailRefsMs={:.1f} deferredClaimsMs={:.1f} releaseMs={:.1f} confirmChecks55={} inventoryScans55={} fallbackReadsReused56={} deferredMain={}",
        j.owner,main.size(),extra.size(),receipt-1,cursor[0],Millis24(start,afterCleanup),
        Millis24(afterCleanup,afterMain),Millis24(afterMain,finish),Millis24(finish,afterCommit),
        Millis24(afterCommit),Millis24(start,afterProtection),Millis24(afterProtection,afterTail),
        Millis24(afterTail,afterPlanning),Millis24(afterPlanning,afterDeferred),Millis24(afterDeferred,afterCleanup),confirmed,scans,reused,deferredMain));
    co_return 1;
}

bool ClearReturnedFields(RE::StaticFunctionTag*,RE::Actor* actor,RE::TESQuest* quest,RE::TESRace* race,int owner,int epoch,bool busy){
    ScriptObject q;
    if(!actor || actor!=RE::PlayerCharacter::GetSingleton() || GuardTransformWrite(actor,quest,race,owner,epoch,busy,&q)!=1)return false;
    std::array<Value*,6> fields{};
    size_t index=0;
    for(auto name:{"OrgArmor","OrgGloves","OrgBoots","OrgHorns","OrgWings","OrgTail"}){
        fields[index]=AutoField(q,name);
        if(!fields[index++])return false;
    }
    for(auto* field:fields)field->Pack(static_cast<RE::TESObjectARMO*>(nullptr));
    return true;
}

// Only one temporary preset can belong to the player. Save fields remain authoritative.
struct BodyTimer24 {RE::FormID quest{};int owner{},epoch{},request{};Clock24::time_point sent;};
std::mutex bodyTimeLock;
BodyTimer24 bodyTime;
void ResetBodyTimer(){std::scoped_lock guard(bodyTimeLock);bodyTime={};}
void Observe24(RE::TESQuest* quest,int owner,int epoch,int request,int status){
    if(!quest || !status)return;
    std::scoped_lock guard(bodyTimeLock);
    if(!bodyTime.request || bodyTime.quest!=quest->GetFormID() || bodyTime.owner!=owner || bodyTime.epoch!=epoch || bodyTime.request!=request)return;
    transformCaller::Report(std::format("[PSQ-PERF] body.switch24 owner={} epoch={} request={} status={} switchObservedMs={:.1f}",owner,epoch,request,status,Millis24(bodyTime.sent)));
    bodyTime={};
}
int SettleTimed(RE::StaticFunctionTag* tag,RE::TESQuest* quest,int owner,int epoch,bool busy,int request,int status){
    auto result=SettleBodyChange(tag,quest,owner,epoch,busy,request,status);
    Observe24(quest,owner,epoch,request,status);
    return result;
}
Task ReadBodyReceipt(Job& j,int request,bool wait){
    if(!j.q || !BodyChangeRequest(j.q).valid() || request<=0 || !j.current())co_return -1;
    auto valid=[&]{return j.integer("BCNGBodyRequest")==request && j.integer("BCNGBodyRequestLoad")==j.epoch &&
        j.integer("BCNGBodyRequestOwner")==j.owner;};
    if(!valid())co_return -1;
    const String preset(j.field("BCNGBodyRequestPreset").GetString());
    const bool apply=j.flag("BCNGBodyRequestActive");
    auto settledElsewhere=[&]{
        return j.integer("BCNGBodyRequest")==0 && j.integer("BCNGBodyStatus")==1 &&
            j.integer("BCNGBodyRequestOwner")==j.owner && j.integer("BCNGBodyAppliedLoad")==j.epoch &&
            j.flag("BCNGBodyOwned")==apply && j.field("BCNGBodyAppliedPreset").GetString()==preset;
    };
    Clock24::time_point clockReadStarted{};
    double budgetMs{};
    constexpr unsigned maxReads=32; // Also bounded if a timer provider returns prematurely.
    for(unsigned reads=1;valid();++reads){
        Value result;
#if defined(PSQ_PROVIDER_OBSKIN)
        try{result=co_await j.global("PSQOSkinRelay","GetRequestStatus",j.actor,request);}
#else // PSQ_PROVIDER_OBSKIN
        try{result=co_await j.global("BCNGPSQBridge","GetRequestStatus",j.actor,request);}
#endif // PSQ_PROVIDER_OBSKIN
        catch(const Job::DispatchRejected&){result=Value{};}
        if(!valid())co_return settledElsewhere()?1:-1;
        if(!result.IsInt()){
            SettleTimed(nullptr,j.quest,j.owner,j.epoch,j.busy,request,-4);
            co_return -1;
        }
        if(result.GetSInt()!=0)co_return SettleTimed(nullptr,j.quest,j.owner,j.epoch,j.busy,request,result.GetSInt())>0?1:-1;
        if(!wait || reads==maxReads)co_return 0;
        if(reads==1){
            // Only pending synchronous joins need a deadline. Saved timestamps use
            // the game's clock; the steady clock bounds this invocation after sampling.
            clockReadStarted=Clock24::now();
            auto real=co_await j.global("Utility","GetCurrentRealTime");
            if(!valid())co_return settledElsewhere()?1:-1;
            if(!real.IsFloat() || !std::isfinite(real.GetFloat()))co_return 0;
            const float seconds=2.f-(real.GetFloat()-j.field("BCNGBodyRequestStarted").GetFloat());
            if(!std::isfinite(seconds) || seconds<=0.f)co_return 0;
            budgetMs=1000.0*(std::min)(seconds,2.f);
            // GetRequestStatus and GetCurrentRealTime have both yielded. Give the
            // provider one more asynchronous read before starting a timer.
            continue;
        }
        const double leftMs=budgetMs-Millis24(clockReadStarted);
        if(leftMs<=0.0)co_return 0;
        const float delay=static_cast<float>((std::min)(reads<=3?30.0:100.0,leftMs)/1000.0);
        co_await j.global("Utility","WaitMenuMode",delay);
    }
    co_return valid()?0:settledElsewhere()?1:-1;
}
Task BodyCapability33(Job& j) {
    if (j.epoch>0 && j.integer("BCNGBodyAPIVerifiedLoad")==j.epoch) co_return 1;
    int candidate=external33::BodyCandidate(nullptr);
    if (!candidate) co_return 0;
#if defined(PSQ_PROVIDER_OBSKIN)
    auto actual=co_await j.global("PSQOSkinRelay","GetVersion");
#else // PSQ_PROVIDER_OBSKIN
    auto actual=co_await j.global("BCNGPSQBridge","GetVersion");
#endif // PSQ_PROVIDER_OBSKIN
    if (!actual.IsInt() || actual.GetSInt()!=candidate || j.integer("PSQLoadEpoch")!=j.epoch) co_return 0;
    j.field("BCNGBodyAPIVerifiedLoad").SetSInt(j.epoch);
    co_return 1;
}
Task JoinRequest(Job& j){
    if (!(co_await BodyCapability33(j))) co_return -1;
    co_return co_await ReadBodyReceipt(j,j.observedRequest,true);
}
Task BodyRequest(Job& j){
    auto start=Clock24::now();
    bool apply=j.option;
    if(!j.q || !BodyChangeRequest(j.q).valid() || !j.current())co_return 0;

    if (!(co_await BodyCapability33(j))){
        if(!apply && !j.flag("BCNGBodyOwned") && j.integer("BCNGBodyRequest")<=0){
            j.field("BCNGBodyNeedsSync").SetBool(false);co_return 1;
        }
        j.field("BCNGBodyStatus").SetSInt(-2);j.field("BCNGBodyNeedsSync").SetBool(true);co_return 0;
    }
    if(apply){
#if defined(PSQ_PROVIDER_OBSKIN)
        auto ready=co_await j.global("PSQOSkinRelay","IsReady");
#else // PSQ_PROVIDER_OBSKIN
        auto ready=co_await j.global("BCNGPSQBridge","IsReady");
#endif // PSQ_PROVIDER_OBSKIN
        if(!ready.IsBool() || !ready.GetBool()){
            j.field("BCNGBodyStatus").SetSInt(0);j.field("BCNGBodyNeedsSync").SetBool(true);co_return 0;
        }
    }
    int request=j.integer("BCNGBodyRequest");
    bool reuse=request>0 && j.integer("BCNGBodyRequestOwner")==j.owner && j.integer("BCNGBodyRequestLoad")==j.epoch &&
        j.flag("BCNGBodyRequestActive")==apply && j.field("BCNGBodyRequestPreset").GetString()==j.preset;
    if(!reuse){
        if(request<=0 && j.integer("BCNGBodyAppliedLoad")==j.epoch &&
           j.field("BCNGBodyAppliedPreset").GetString()==j.preset && j.flag("BCNGBodyOwned")==apply){
            j.field("BCNGBodyNeedsSync").SetBool(false);
            if(j.flag("EnableEquipmentDiagnostics"))transformCaller::Report(std::format("[PSQ-PERF] body.cached24 owner={} epoch={} apply={} prepareMs={:.1f}",j.owner,j.epoch,apply,Millis24(start)));
            co_return 1;
        }
        if(apply){
            if(!j.flag("TransformBodyCatalogReady")){
#if defined(PSQ_PROVIDER_OBSKIN)
                auto ids=co_await j.global("PSQOSkinRelay","GetPresetIds",j.actor);
#else // PSQ_PROVIDER_OBSKIN
                auto ids=co_await j.global("BCNGPSQBridge","GetPresetIds",j.actor);
#endif // PSQ_PROVIDER_OBSKIN
                if(!ids.IsArray() || !ids.GetArray() || !ids.GetArray()->type_info().IsString()){
                    j.field("BCNGBodyStatus").SetSInt(-3);co_return 0;
                }
                j.field("BCNGBodyPresetIds")=ids;j.field("TransformBodyCatalogReady").SetBool(true);
                for(auto field:{"TransformBodyBaseLow","TransformBodyBaseHigh"})j.field(field)=j.field("EmptyFloatArray");
                j.field("TransformBodySliders")=j.field("EmptyStringArray");
            }
            const auto& catalog=j.field("BCNGBodyPresetIds");
            if(!catalog.IsArray() || !catalog.GetArray() || !catalog.GetArray()->type_info().IsString()){
                j.field("TransformBodyCatalogReady").SetBool(false);
                j.field("BCNGBodyStatus").SetSInt(-3);co_return 0;
            }
            auto ids=catalog.Unpack<std::vector<String>>();
            if(j.preset.empty() || std::find(ids.begin(),ids.end(),j.preset)==ids.end()){
                j.field("BCNGBodyStatus").SetSInt(-3);co_return 0;
            }
#if defined(PSQ_PROVIDER_OBSKIN)
            auto name=co_await j.global("PSQOSkinRelay","GetPresetName",j.preset);
#else // PSQ_PROVIDER_OBSKIN
            auto name=co_await j.global("BCNGPSQBridge","GetPresetName",j.preset);
#endif // PSQ_PROVIDER_OBSKIN
            if(!name.IsString() || name.GetString().empty()){j.field("BCNGBodyStatus").SetSInt(-3);co_return 0;}
        }
        if((co_await coronation::bodyWindow50(j))<0)co_return 0;
        auto real=co_await j.global("Utility","GetCurrentRealTime");
        if(!j.current() || !real.IsFloat() || !std::isfinite(real.GetFloat()))co_return 0;
        auto sent=Clock24::now();
        // Persist intent before the provider yields so a revoked owner cannot leave an untracked morph.
        bool wasOwned=j.flag("BCNGBodyOwned");
        j.field("BCNGBodyNeedsSync").SetBool(true);
        j.field("BCNGBodyAppliedLoad").SetSInt(-1);
        if(apply)j.field("BCNGBodyOwned").SetBool(true);
        Value submitted;
#if defined(PSQ_PROVIDER_OBSKIN)
        if(coronation::matches(coronation::id(j))&&!coronation::live->anticipating&&
            coronation::live->reversing!=apply&&j.actor==RE::PlayerCharacter::GetSingleton()){
            auto& run=*coronation::live;
            try{run.morph.obBefore(RE::PlayerCharacter::GetSingleton(),run.timing.local);}
            catch(const std::exception&){run.morph.ob.pending=false;}
        }
#endif // PSQ_PROVIDER_OBSKIN
        try{
#if defined(PSQ_PROVIDER_OBSKIN)
            if(apply)submitted=co_await j.global("PSQOSkinRelay","ApplyTemporaryPreset",j.actor,j.preset);
            else submitted=co_await j.global("PSQOSkinRelay","ClearTemporaryPreset",j.actor);
#else // PSQ_PROVIDER_OBSKIN
            if(apply)submitted=co_await j.global("BCNGPSQBridge","ApplyTemporaryPreset",j.actor,j.preset);
            else submitted=co_await j.global("BCNGPSQBridge","ClearTemporaryPreset",j.actor);
#endif // PSQ_PROVIDER_OBSKIN
        }catch(const Job::DispatchRejected&){submitted=Value{};}
        if(!j.current())co_return 0;
        request=submitted.IsInt()?submitted.GetSInt():-4;
        auto returned=Clock24::now();
        if(request<=0 && apply)j.field("BCNGBodyOwned").SetBool(wasOwned);
        int recorded=RecordBodyChange(nullptr,j.quest,j.owner,j.epoch,j.busy,request,apply,j.preset,real.GetFloat());
        coronation::dispatchResult50(j,recorded==1);
#if defined(PSQ_PROVIDER_OBSKIN)
        if(coronation::matches(coronation::id(j))&&coronation::live->reversing!=apply)
            coronation::live->morph.obResult(recorded==1&&request>0);
#endif // PSQ_PROVIDER_OBSKIN
        if(j.flag("EnableEquipmentDiagnostics"))transformCaller::Report(std::format("[PSQ-PERF] body.prepare24 owner={} epoch={} request={} apply={} prepareMs={:.1f} submitMs={:.1f}",j.owner,j.epoch,request,apply,Millis24(start,sent),Millis24(sent,returned)));
        if(recorded!=1)co_return 0;
        {std::scoped_lock guard(bodyTimeLock);bodyTime={}; if(j.flag("EnableEquipmentDiagnostics"))bodyTime={j.quest->GetFormID(),j.owner,j.epoch,request,sent};}
    }
    auto receipt=co_await ReadBodyReceipt(j,request,j.waitForBody);
    coronation::dispatchResult50(j,receipt>=0);
    co_return receipt<0?0:1;
}
}
