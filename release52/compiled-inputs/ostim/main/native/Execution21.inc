namespace execution21 {
using VM = RE::BSScript::Internal::VirtualMachine;
using Result = RE::BSScript::Variable;
using Callback = RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor>;
struct Receipt { int owner, epoch; bool done{}; int result{}; unsigned activePolls{}; Callback observer{}; bool readOnly{}; };
std::mutex receiptMutex;
std::unordered_map<int, Receipt> receipts;
int sequence{};
void Reset() { std::scoped_lock guard(receiptMutex); receipts.clear(); }
class Completed final : public RE::BSScript::IStackCallbackFunctor {
public:
    Completed(int key,int owner,int epoch) : key_(key),owner_(owner),epoch_(epoch) {}
    void operator()(Result value) override {
        Callback notify;
        {
        std::scoped_lock guard(receiptMutex);
        if (auto it=receipts.find(key_); it!=receipts.end()) {
            if(it->second.done || it->second.owner!=owner_ || it->second.epoch!=epoch_) return;
            if (value.IsObject()) {
                auto* form=value.Unpack<RE::TESForm*>();
                it->second.result=form?static_cast<int>(form->GetFormID()):0;
            } else it->second.result=value.IsInt()?value.GetSInt():value.IsBool()?int(value.GetBool()):1;
            it->second.done=true;
            notify=std::move(it->second.observer);
        }
        }
        if(notify)(*notify)(Result{});
    }
    void SetObject(const ScriptObject& object) override { context_=object; }
private:
    int key_,owner_,epoch_;
    ScriptObject context_;
};
int Issue(int owner,int epoch,auto submit,bool readOnly=false) {
    int key;
    {
        std::scoped_lock guard(receiptMutex);
        std::erase_if(receipts,[&](const auto& row){return row.second.epoch!=epoch || row.second.owner!=owner;});
        if (receipts.size()>=128) return -1;
        do { sequence=sequence==INT_MAX?1:sequence+1; } while(receipts.contains(sequence));
        key=sequence;
        receipts.emplace(key,Receipt{owner,epoch}).first->second.readOnly=readOnly;
    }
    Callback callback{new Completed(key,owner,epoch)};
    try{if (submit(callback)) return key;}catch(const std::exception&){}
    std::scoped_lock guard(receiptMutex);
    receipts.erase(key);
    return -1;
}
// A receipt carries only a scalar. Engine objects are resolved anew after every yield.
int Poll(int key,int owner,int epoch,int& value) {
    std::scoped_lock guard(receiptMutex);
    auto it=receipts.find(key);
    if (it==receipts.end() || it->second.owner!=owner || it->second.epoch!=epoch) return -1;
    if (!it->second.done) {
        auto* ui=RE::UI::GetSingleton();
        if(ui && !ui->GameIsPaused() && ++it->second.activePolls>=3600){
            receipts.erase(it);
            return -1;
        }
        return 0;
    }
    value=it->second.result;
    receipts.erase(it);
    return 1;
}
struct Calls {
    VM* vm;
    int owner,epoch;
    template<class... A> int method(ScriptObject object,const char* name,A... args) {
        if (!vm || !object || !name || !*name) return -1;
        const std::string_view fn=name;
        return Issue(owner,epoch,[&](Callback& cb){return vm->DispatchMethodCall(object,name,RE::MakeFunctionArguments(std::move(args)...),cb);},fn=="HasTransformSlot52State" || fn=="HasNiOverrideRuntime" || fn=="IsRetiredFutaArmor");
    }
    template<class... A> int global(const char* cls,const char* name,A... args) {
        if(!vm || !cls || !*cls || !name || !*name)return -1;
        const std::string_view fn=name;
        return Issue(owner,epoch,[&](Callback& cb){return vm->DispatchStaticCall(cls,name,RE::MakeFunctionArguments(std::move(args)...),cb);},fn=="GetIntValue" || fn=="GetFormValue" || fn=="GetTintMaskColor" || fn=="GetNumTintsByType" || fn=="ShouldPreserveAppearance" || fn=="ShouldPreserveBCNGBody" || fn=="ShouldPreserveHeadAppearance");
    }
};
// Read-only tasklet hint. Zero means the executor deferred starting a job and
// has nothing to poll. A new pending ticket gets one synchronized look before
// backoff. Terminal receipts are consumed by ExecuteTransform, never here.
int TransformPumpWait26(RE::StaticFunctionTag*,int ticket,int previousTicket,int owner,int epoch){
    if(ticket==0)return 2;
    bool pending=false;
    if(ticket>0){
        std::scoped_lock guard(receiptMutex);
        auto it=receipts.find(ticket);
        pending=it!=receipts.end() && it->second.owner==owner && it->second.epoch==epoch && !it->second.done;
    }else if(ticket<=-2 && ticket!=INT_MIN){
        pending=appearance22::PendingForPump(-ticket,owner,epoch);
    }
    if(!pending)return 0;
    return ticket==previousTicket ? 2 : 1;
}
template<class T> T* property(const ScriptObject& s,const char* name) {
    auto* f=AutoField(s,name);
    return f && f->IsObject() ? f->Unpack<T*>() : nullptr;
}
// Void Papyrus methods acknowledge completion by returning to the callback.
// Only methods with a result are allowed to veto the next gear substage.
int GearCallbackReceipt(int group,int step,int result) {
    if ((group==1 && step==4) || (group==3 && step==6) ||
        (group==5 && (step==8 || step==10 || step==11))) return 1;
    return result;
}
// Group 0 executes the appearance phase; groups 1, 3 and 5 run equipment phases.
// The saved cursor is advanced only after an engine or provider call has returned.
// Lifetime is the owning Pump31 coroutine. A suspended provider or main-thread
// callback is charged to the step that requested it, including its resume.
struct ExitLookTiming36 {
    using Clock = std::chrono::steady_clock;
    Clock::time_point since{};
    std::array<double, 9> elapsed{};
    unsigned visited{};
    std::array<double,10> recoveryMs{};
    const char* slotRoute="unvisited";
    Clock::time_point detailSince{};
    int detail{-1};
    void part(int step,int part) {
        auto now=Clock::now();
        if(detail>=0) recoveryMs[detail]+=std::chrono::duration<double,std::milli>(now-detailSince).count();
        detail=step==45?(part<3?0:part<6?1:part==6?2:-1):
               step==61?(part==0||part==1?3:part==2?4:5):
               step==44?6:step==48?(part==0?7:part==1?8:9):-1;
        detailSince=now;
    }
    int active{-1};
    void next(int step) {
        const auto now=Clock::now();
        if (active>=0) elapsed[active]+=std::chrono::duration<double,std::milli>(now-since).count();
        active=(step>=41 && step<=48) ? step-41 : step==61 ? 8 : -1;
        if (active>=0) visited |= 1u<<active;
        since=now;
    }
};
// Native-only entry point after primary gear. Finish at the original entry cursor.
constexpr int earlyHair58 = 70;
std::vector<int> ExecuteHeld31(const ScriptObject& held, RE::StaticFunctionTag* tag, RE::ActiveEffect* effect,RE::Actor* actor,RE::TESQuest* quest,
        int owner,int epoch,int group,int start,float clock,std::vector<int> cursor,ExitLookTiming36* timing=nullptr, RE::FormID* earlyApplied=nullptr,bool compatibility=false, appearance22::Job* parent=nullptr,bool pauseBeforeStrip=false) {
    auto fail=[&](const char* reason)->std::vector<int>{
        transformCaller::Report(std::format("[PSQ-RECOVERY] execution failed; owner={}; epoch={}; group={}; step={}; part={}; receipt={}; reason={}",
            owner,epoch,group,cursor.empty()?start:cursor[0],cursor.size()>1?cursor[1]:-1,cursor.size()>2?cursor[2]:-1,reason));
        return {-1};
    };
    if (!IsReady(tag) || !actor || actor!=RE::PlayerCharacter::GetSingleton() || (group!=0 && group!=1 && group!=3 && group!=5)) return fail("input");
    QuestObject q;
    if (GuardTransformWrite(actor,quest,nullptr,owner,epoch,true,&q)!=1) return fail("ownership");
    auto* race=q->GetVariable("PlayerAppearanceRace");
    if (!race || (race->IsObject() && race->GetObject() && race->Unpack<RE::TESRace*>()!=actor->GetRace())) return fail("race");
    auto* vm=VM::GetSingleton();
    auto* handles=vm?vm->GetObjectHandlePolicy():nullptr;
    if(!handles)return fail("virtual machine");
    ScriptObject fx=held ? held : transformCaller::Resolve(effect,quest,owner);
    if (!group && (!fx || !handles)) return fail("appearance context");
    Calls call{vm,owner,epoch};
    if (cursor.empty()) {
        const auto* choice=AutoField(q,"SuccubusHairSelection");
        const bool early=held && !group && start==0 && choice && choice->IsInt() && choice->GetSInt()>0 &&
            actor->Is3DLoaded() && actor->GetFaceNode();
        cursor={early ? earlyHair58 : start,early ? 0 : -1,1,0,0,0,0};
    }
    if (cursor.size()!=7) return {-1};
    auto& step=cursor[0]; auto& sub=cursor[1]; auto& result=cursor[2]; auto& refresh=cursor[3]; auto& token=cursor[4];
    if(token==-1 || token==INT_MIN)return fail("invalid ticket");
    auto& savedValue=cursor[5]; auto& secondValue=cursor[6];
    auto flag=[&](const char* name){auto* v=AutoField(q,name); return v && v->IsBool() && v->GetBool();};
    auto number=[&](const char* name){auto* v=AutoField(q,name); return v && v->IsInt()?v->GetSInt():0;};
    auto head=[&](int id){return RE::TESForm::LookupByID<RE::BGSHeadPart>(static_cast<unsigned>(id));};
    // Only PSQ-owned AWU spells may be removed. Leave conflicts and foreign wings to the existing handler.
    auto syncWing=[&](bool earlyWing=false) {
        // A pre-TRX attempt may only use the existing synchronous first
        // grant. Never start a second VM call for a conflict or replacement.
        auto delegate=[&](){return earlyWing?0:call.method(q,"SyncAWUWing");};
        auto* ownedField=q->GetVariable("AWUOwnedWing");
        auto* id=AutoField(q,"AWUWingID");
        if (!ownedField || !id || !id->IsInt()) return delegate();
        auto* owned=ownedField->IsObject()?ownedField->Unpack<RE::SpellItem*>():nullptr;
        const bool active=flag("IsHenshined") && flag("HenshinWings") && !flag("UninstallPrepared") && !flag("UninstallCleanupBusy");
        if ((!active || id->GetSInt()==0) && !owned) return 0;
        auto* data=RE::TESDataHandler::GetSingleton();
        const bool entry=held && parent && parent->action==appearance22::stages31 && (group==5 || earlyWing) && !compatibility;
        if (data && active && id->GetSInt()>0 && (owned || entry)) {
            const auto begin=std::chrono::steady_clock::now();
            auto* selected=data->LookupForm<RE::SpellItem>(id->GetSInt(),"Animated Wings Ultimate.esp");
            if (selected && selected==owned && actor->HasSpell(selected)) return 0;
            // Mirror SyncAWUWing only for a first grant on the game-thread entry job.
            // Never acquire a pre-existing wing or bypass replacement/conflict handling.
            if (entry && selected && !owned && (ownedField->IsNoneObject() ||
                (ownedField->IsObject() && !ownedField->GetObject())) &&
                !flag("AppearanceRecoveryPending") && !flag("AppearanceRecoveryInProgress") &&
                !flag("AppearanceRecoveryRequested") && property<RE::Actor>(q,"PlayerRef")==actor &&
                !actor->HasSpell(selected)) {
                for (auto key:{2048u,2051u}) {
                    auto* keyword=data->LookupForm<RE::BGSKeyword>(key,"Animated Wings Ultimate.esp");
                    if (keyword && actor->HasMagicEffectWithKeyword(keyword)) return delegate();
                }
                auto* generation=q->GetVariable("AWUControlGeneration");
                auto* checks=q->GetVariable("AWUControlChecks");
                auto* removeSpell=q->GetVariable("AWUMayRemoveSpell");
                auto* removePower=q->GetVariable("AWUMayRemovePower");
                if (generation && generation->IsInt() && checks && checks->IsInt() &&
                    removeSpell && removeSpell->IsBool() && removePower && removePower->IsBool()) {
                    auto missing=[&](unsigned local) {
                        auto* control=data->LookupForm<RE::SpellItem>(local,"Animated Wings Ultimate.esp");
                        return control && !actor->HasSpell(control);
                    };
                    const bool spellMissing=missing(2652), powerMissing=missing(2653);
                    generation->SetSInt(generation->GetSInt()==INT_MAX?0:generation->GetSInt()+1);
                    checks->SetSInt(0);
                    const bool added=actor->AddSpell(selected);
                    if (added) {
                        removeSpell->SetBool(removeSpell->GetBool() || spellMissing);
                        removePower->SetBool(removePower->GetBool() || powerMissing);
                        ownedField->Pack(selected);
                    }
                    if (parent->diagnostics || !added)
                        SKSE::log::info("[PSQ-PERF] enter.wingNative owner={} epoch={} added={} elapsedMs={:.3f}",
                            owner,epoch,added,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count());
                    return 0;
                }
            }
        }
        return delegate();
    };
    const auto preservation=[&](int kind,const char* original){
        const int mode=held && !compatibility && !group && start==0 ? coronation::policy(parent,kind) : -1;
        if(mode<0)return call.global("psqracecompatibility",original,actor);
        result=mode;
        return 0;
    };
    auto selectedHairID=[&] {
        auto* part=catalog38::HairChoice(nullptr,quest,number("SuccubusHairSelection"),owner,true);
        return part ? static_cast<int>(part->GetFormID()) : 0;
    };
    auto clear=[&](const char* name){auto* v=AutoField(q,name); if(v && v->IsObject())*v=Result(v->GetType());};
    // Use the same owner/epoch receipt as VM calls. A face write completes
    // after the game-thread work, so the next step can safely inspect its result.
    auto awaitFaceWrite=[&](auto submit){
        return Issue(owner,epoch,[&](Callback& cb){
            auto complete=[cb](int status){
                Result value;
                value.SetSInt(status);
                (*cb)(std::move(value));
            };
            int accepted=submit(complete);
            if(accepted!=1)complete(accepted);
            return true;
        });
    };
    auto swapHead=[&](RE::BGSHeadPart* from,RE::BGSHeadPart* to,bool meshOnly,bool verifyVisible=false){
        return awaitFaceWrite([&](auto complete){
            return ScheduleHeadSwap(tag,actor,actor->GetActorBase(),from,to,quest,actor->GetRace(),owner,epoch,true,meshOnly,std::move(complete),verifyVisible);
        });
    };
    if(token<=-2){
        int status=appearance22::Poll(tag,-token,quest,owner,epoch);
        if(status==2)return cursor;
        if(status<0)return fail("appearance task");
        token=0;result=status;
    }
    bool deferred=false;
    auto nativeTask=[&](int action,bool option,float ratio,RE::BSFixedString label={},bool waitForBody=false,int request=0){
        if(compatibility && !group && action != appearance22::scalePass41) {
            switch(action) {
            case appearance22::progress32:return call.method(q,"TouchAppearanceOperation",owner,label);
            case appearance22::beginVisual:return call.method(fx,"BeginTransformVisual",actor,option);
            case appearance22::strip32:return call.method(q,"StripTransformAccessories",owner,true);
            case appearance22::paint:return call.method(q,"ChangeBodyPaint",ratio,true);
            case appearance22::bodyDispatch33:return call.method(q,"RequestBCNGBodyChange",option,label,owner,true,waitForBody);
            case appearance22::lookRecovery40:return call.method(q,request==2?"RestoreOriginalPlayerEyes":"RestoreLegacyTransformSkin",owner,true);
            case appearance22::slotCleanup43:return call.method(q,"ExitTRXTargetFuta",actor,true);
            case appearance22::slotProbe41:return call.method(q,"HasTransformSlot52State",actor);
            case appearance22::energyClock32:return call.method(q,"ResetTransformEnergyClock");
            default:return -1;
            }
        }
        int ticket=appearance22::StartJob(tag,actor,quest,effect,owner,epoch,true,action,option,ratio,label,waitForBody,request,fx,{},0,static_cast<bool>(held));
        if(ticket==-2){--sub;deferred=true;return 0;}
        if (held && ticket>=2 && !appearance22::PendingForPump(ticket,owner,epoch)) {
            result=appearance22::Poll(tag,ticket,quest,owner,epoch);
            return result<0 ? -1 : 0;
        }
        return ticket>=2?-ticket:-1;
    };
    if (token>0) {
        int status=Poll(token,owner,epoch,result);
        if (!status) return cursor;
        if (status<0) return fail("callback receipt");
        if(!group && step==6){std::scoped_lock g(exit41::lock);exit41::scales.unknown();}
        result=GearCallbackReceipt(group,step,result);
        token=0;
    }
    auto syncRankCost=[&]() -> int {
        if (held && runtime34::Bind<runtime34::SyncCost>::Call(nullptr,quest,false)) return 0;
        return call.method(q,"SyncRankMagicCostReduction");
    };
    auto trace=[&](const char* label){
        if(held) return nativeTask(appearance22::progress32,false,0.f,RE::BSFixedString(label));
        if(!fx || (!held && !effect)) return call.method(q,"TouchAppearanceOperation",owner,RE::BSFixedString(label));
        return call.method(fx,"ContinueAppearance",RE::BSFixedString(label));
    };
    auto idle=[&](const char* name) {
        auto* form=property<RE::TESIdleForm>(fx,name);
        auto* process=actor->GetActorRuntimeData().currentProcess;
        return form && process && process->PlayIdle(actor,form,nullptr);
    };
    for(int guard=0;guard<128;++guard) {
        if (sub<0) {
            int next=group? GearSubstage(tag,actor,quest,owner,epoch,group,step,result)
                          : AdvanceAppearanceLook(tag,actor,quest,owner,epoch,step==earlyHair58 ? 0 : step,result!=0,refresh!=0);
            if (next<0) return fail("stage receipt");
            if (next==100 || next==101) return {group?(next==100?1:0):next-100};
            refresh=next>=256;
            step=next & 255; sub=0; result=1;
            // Only the native prelude yields here. Resume the same cursor after the
            // primary undress receipt, before any accessory, scale or body write.
            if (pauseBeforeStrip && !group && step==int(LookAction::stripAccessories)) return cursor;
            if (timing) timing->next(step);
            // One native continuation between face/body and the 52 lane.
            // The VM cursor is unchanged for older saves and recovery.
            if(!group&&step==int(LookAction::release52)&&parent&&parent->roseReturn&&parent->rosePlayed&&
               !parent->roseMet&&!compatibility&&start==40)return cursor;
            if (!group && flag("EnableEquipmentDiagnostics")) {
                const char* phase=nullptr;
                switch (step) {
                case 8: phase="eyes"; break;
                case 9: phase="body request"; break;
                case 11: phase="skin"; break;
                case 12: phase="tattoo"; break;
                case 13: phase="hair selection"; break;
                case 14: phase="hair tint"; break;
                case 15: phase="hair and tattoo complete"; break;
                default: break;
                }
                if (phase) SKSE::log::info("PSQ entry owner={} epoch={} phase={}",owner,epoch,phase);
            }
        }
        if(compatibility && !group && sub==0) {
            // Enter the existing script operation for this stage only. The spell
            // entry point (and thus charging energy or starting the idle) is never called.
            switch(step){
            case 8:case 44:token=call.method(q,step==8?"ApplySelectedSuccubusEyes":"RestoreOriginalPlayerEyes",owner,true);break;
            case 9:case 45:token=call.method(q,step==9?"ApplyTransformBodyMorphs":"RestoreTransformBodyMorphs",false,owner,true);break;
            case 11:case 14:token=call.method(q,step==11?"ApplyTransformSkinColor":"ApplyTransformHairColor",true,owner,true);break;
            case 13:case 61:token=call.method(q,step==13?"ApplySelectedTransformHair":"RestoreTransformHair",owner,true);break;
            case 46:case 47:token=call.method(q,step==46?"RestoreTransformSkinColor":"RestoreOriginalPlayerHairColor",owner,true);break;
            case 48:token=call.method(q,"ReleaseTransformSlot52",true,owner,true);break;
            default:break;
            }
            if(token<0)return fail("standard appearance dispatch");
            if(token>0){sub=-1;return cursor;}
        }
        const int part=sub++;
        if(timing)timing->part(step,part);
        bool consumed=false;
        if (group) {
            if (!part) switch(step) {
            case 1: { auto* choice=AutoField(q,"SuccubusOutfitSelection"); if(!choice || !choice->IsInt())return fail("outfit selection");
                      token=held ? nativeTask(appearance22::entryChoice32,false,0.f) : call.method(q,"ApplyEntryOutfitSelection28",choice->GetSInt(),owner,true);break; }
            case 2: token=trace("enter.outfit_resolve");break;
            case 3: token=nativeTask(appearance22::snapshot,false,0.f);break;
            case 4: token=held ? nativeTask(appearance22::captureHair32,false,0.f) : call.method(q,"CaptureOriginalTransformHair",owner);break;
            case 5: token=trace("enter.equipment_snapshot");break;
            case 6: token=held ? nativeTask(appearance22::equipPhase32,true,clock) : call.method(q,"EquipTransformPartsPhase",owner,true,true,clock);break;
            case 7: token=trace("enter.primary_equipment");break;
            case 8:
                if(parent&&parent->roseSkipTRX&&group==5&&held&&parent->current()){
                    result=1;consumed=true;token=0;
                }else token=call.method(q,"EnterTRXTargetFuta",actor);
                break;
            case 9: token=trace("enter.pre_equipment");break;
            case 10: token=syncWing();if(!token) result=1;break;
            case 11:
                if(held&&parent&&parent->rosePlayed&&!compatibility)coronation::noteWing(*parent);
                token=held ? nativeTask(appearance22::equipPhase32,false,0.f) : call.method(q,"EquipTransformPartsPhase",owner,true,false,0.f);break;
            case 12: token=trace("enter.equipment_apply");break;
            default:return {-1};
            } else consumed=true;
        } else switch(step) {
        case 2:
            if(part==0 && held && parent && pauseBeforeStrip && !compatibility && parent->roseArmed &&
               coronation::open(*parent,property<RE::TESIdleForm>(fx,"IdleHenshin"),parent->roseSelected,parent->roseStrip)){
                consumed=true;sub=4;token=0;break;
            }
            if(part==0) {
                if(coronation::installed){token=0;break;}
                if(auto* sound=property<RE::TESForm>(q,"SoundHenshinMoan")) {
                    const auto h=handles->GetHandleForObject(sound->GetFormType(),sound);
                    token=Issue(owner,epoch,[&](Callback& cb){return vm->DispatchMethodCall(h,"Sound","Play",RE::MakeFunctionArguments(static_cast<RE::TESObjectREFR*>(actor)),cb);});
                }
            } else if(part==1) token=nativeTask(appearance22::beginVisual,true,0.f);
            else if(part==2 || part==3) {
                if(part==2 && !coronation::installed) ritual039::PlayEntry(nullptr,actor,property<RE::TESIdleForm>(fx,"IdleHenshin"));
                // v0.5 henshin order: wings come after the body, in the accessory phase.
                token=0;
                sub=4;
                consumed=true;
            }
            else consumed=true;
            break;
        case 6: case 43: {
            if(!part || part==22){
                token=nativeTask(appearance22::scalePass41,step==6,0.f,{},false,parent&&parent->rosePlayed&&!compatibility?1:0);
                if(!deferred)sub=23;
                break;
            }
            if(part==23){consumed=true;break;}
            // Older saved cursors resume at the original provider step.
            if(step==6){std::scoped_lock g(exit41::lock);exit41::scales.unknown();}
            static constexpr const char* nodes[]{"NPC","NPC L Butt","NPC R Butt","NPC Genitals01 [Gen01]","NPC GenitalsScrotum [GenScrot]"};
            static constexpr const char* toggles[]{"EnableHeightChangeSuccubus","EnableButtChangeSuccubus","EnableButtChangeSuccubus","EnableGenitalsChangeSuccubus","EnableScrotumChangeSuccubus"};
            static constexpr const char* scales[]{"SuccubusHeight","SuccubusButt","SuccubusButt","SuccubusGenitals","SuccubusScrotum"};
            if (!part) { token=call.method(q,"HasNiOverrideRuntime");break; }
            if (part==1 && !result) sub=22;
            else if (part<=20) {
                const int node=(part-1)/4;
                const int action=(part-1)%4;
                RE::BSFixedString name(nodes[node]);
                auto* ref=static_cast<RE::TESObjectREFR*>(actor);
                if(step==6){
                    if(!flag(toggles[node])){sub=5+4*node;break;}
                    if(action<2){
                        auto* scale=AutoField(q,scales[node]);
                        if(!scale || !scale->IsFloat())return {-1};
                        token=call.global("NiOverride","AddNodeTransformScale",ref,action==0,true,name,RE::BSFixedString("PSQ"),scale->GetFloat());
                    }else token=call.global("NiOverride","UpdateNodeTransform",ref,action==2,true,name);
                }else if(action%2==0)
                    token=call.global("NiOverride","RemoveNodeTransformScale",ref,action==0,true,name,RE::BSFixedString("PSQ"));
                else if(result || flag("AppearanceRecoveryPending") || flag("AppearanceRecoveryInProgress"))
                    token=call.global("NiOverride","UpdateNodeTransform",ref,action==1,true,name);
                break;
            }
            if(part<=21)token=call.method(q,"SyncTRXFutaSize",actor);
            else consumed=true;
            break;
        }
        case 8: {
            auto* eyes=property<RE::BGSHeadPart>(q,"PSQSuccubusEyes");
            if (part==0) token=preservation(0,"ShouldPreserveAppearance");
            else if(part==1 && !result) result=external33::HeadAllowed(nullptr,eyes,actor->GetRace());
            else {
                if (part==2 && result && eyes) {
                    auto* base=actor->GetActorBase(); auto* original=ReadTransformHead(tag,base,false);
                    auto* saved=AutoField(q,"OrgEyes");
                    if(original && saved && original!=eyes && actor->Is3DLoaded()){
                        if(flag("EnableEquipmentDiagnostics"))
                            transformCaller::Report(std::format("[PSQ-EYES] enter.swap owner={} from={:08X} to={:08X}",owner,original->GetFormID(),eyes->GetFormID()));
                        if(!property<RE::BGSHeadPart>(q,"OrgEyes"))saved->Pack(original);
                        token=swapHead(original,eyes,false);
                        break;
                    }else if(flag("EnableEquipmentDiagnostics")){
                        transformCaller::Report(std::format("[PSQ-EYES] enter.skip owner={} same={} loaded={}",owner,original==eyes,actor->Is3DLoaded()));
                    }
                }
                consumed=true;
            }
            break;
        }
        case 9: case 45: {
            const bool enter=step==9;
            // Body Change owns preset application. All phase ordering and wait decisions here are PSQ's.
            if(part==0) {
                auto* last=q->GetVariable("BCNGLegacyMorphCleanupEpoch");
                auto* retired=q->GetVariable("BCNGLegacyMorphsRetired");
                if (!last || !last->IsInt() || !retired || !retired->IsBool())
                    token=call.method(q,"CleanupLegacyPSQBodyMorphs",owner,true);
                else if (last->GetSInt()!=epoch) {
                    if (retired->GetBool()) last->SetSInt(epoch);
                    else token=call.method(q,"CleanupLegacyPSQBodyMorphs",owner,true);
                }
            }
            else if(part==1) {
                if (!enter && !appearance22::ClearAppliedBody37(q)) token=call.method(q,"ClearAppliedTransformBody",owner,true);
            } else if(part==2) {
                const bool saved=flag("TransformBodySaved");
                if(saved && held && race->IsObject() && race->GetObject() && race->Unpack<RE::TESRace*>()==actor->GetRace())
                    token=nativeTask(appearance22::lookRecovery40,false,0.f);
                else if(saved || (!enter && (!race->IsObject() || !race->GetObject() || race->Unpack<RE::TESRace*>()!=actor->GetRace())))
                    token=call.method(q,"RestoreLegacyTransformSkin",owner,true);
            } else if(part==3) {
                auto* normalized=q->GetVariable("PSQOutfitModelsNormalized");
                if ((!normalized || !normalized->IsBool() || !normalized->GetBool()) &&
                    !runtime34::Bind<outfitPerks38::NormalizeSources>::Call(nullptr,quest,owner,true))
                    token=call.method(q,"ApplyPSQOutfitBodyModels",false,owner,true);
            }
            else if(part==4 && enter) token=preservation(2,"ShouldPreserveBCNGBody");
            else if(part==5 && enter) {
                if(result || !flag("HenshinBody") || !flag("IsHenshined")) {consumed=true;break;}
                auto* ids=q->GetVariable("BCNGBodyPresetIds");
                auto arr=ids && ids->IsArray()?ids->GetArray():nullptr;
                auto* id=q->GetVariable("BCNGSelectedPresetId");
                auto* version=q->GetVariable("TransformPresetCatalogVersion");
                auto* ready=q->GetVariable("TransformBodyCatalogReady");
                int i=number("SuccubusBodySelection")-1;
                if(!id || !id->IsString() || !version || !ready)return {-1};
                if(version->GetSInt()<2 || !ready->GetBool() || id->GetString().empty() || i<0 ||
                   !arr || unsigned(i)>=arr->size() || (*arr)[i].GetString()!=id->GetString())
                    token=call.method(q,"MigrateTransformPresetCatalog",owner,true);
            } else if(part==6) {
                auto* clearOnly=q->GetVariable("BCNGBodyClearOnly");
                auto* sync=q->GetVariable("BCNGBodyNeedsSync");
                auto* id=q->GetVariable("BCNGSelectedPresetId");
                if(!clearOnly || !sync || !id || !id->IsString())return {-1};
                clearOnly->SetBool(!enter);
                if(enter){
                    sync->SetBool(true);
                    if(id->GetString().empty() || number("SuccubusBodySelection")<=0){
                        if(auto* status=q->GetVariable("BCNGBodyStatus"))status->SetSInt(-3);
                        consumed=true;break;
                    }
                }
                bool defer=flag("IsHenshinchu") && number("AppearanceTransformDirection")==(enter?1:2) && !flag("AppearanceRecoveryInProgress");
                RE::BSFixedString preset(enter?id->GetString().data():"");
                const bool parallel=held&&parent&&!compatibility&&defer&&
                    coronation::parkable50(*parent,enter,preset);
                token=held ? nativeTask(appearance22::bodyDispatch33,enter,0.f,preset,!defer)
                           : call.method(q,"RequestBCNGBodyChange",enter,preset,owner,true,!defer);
                if(parallel&&token<=-2){
                    // Only the provider commit is deferred; optical binds and
                    // the normal per-slot ledger keep their original timing.
                    parent->morphTicket50=-token;token=0;result=1;
                }
            } else if(part>=7) consumed=true;
            break;
        }
        case 11: case 46: {
            bool restoring=step==46;
            if(restoring && part==0 && !flag("TransformSkinOriginalSaved") && !number("OrgSkinColor")) {
                result=0;consumed=true;break;
            }
            if(part==0 && !restoring)token=preservation(0,"ShouldPreserveAppearance");
            else if(part==1) {
                if(!restoring && (result || !flag("IsHenshined") || !flag("HenshinSkin"))) {result=0;consumed=true;break;}
                token=call.global("Game","GetNumTintsByType",6);
            } else if(part==2) {
                if(result<=0){result=0;consumed=true;break;}
                token=call.global("Game","GetTintMaskColor",6,0);
            } else if(part==3) {
                auto plan=SkinTintRequest(tag,actor,quest,actor->GetRace(),owner,epoch,true,restoring,!restoring,result);
                if(plan.size()!=2 || plan[0]<=0){result=0;consumed=true;break;}
                savedValue=plan[1]; token=call.global("Game","SetTintMaskColor",savedValue,6,0);
            } else if(part==4 || part==6) token=call.global("Game","GetTintMaskColor",6,0);
            else if(part==5){
                if(result!=savedValue){
                    RE::SendHUDMessage::ShowHUDMessage(psq::localization::Display("肤色写入失败，原肤色备份已保留。", "The skin color is written failure, the original skin color backup has been retained.", "皮膚の色が書かれなくなり、オリジナルの皮膚の色のバックアップが保存されています。", "膚色寫入失敗，原膚色備份已保留。", "피부 색상은 실패로 작성되었으며 원본 피부 색상 백업이 유지되었습니다."));result=0;consumed=true;break;
                }
                token=call.global("Game","UpdateTintMaskColors");
            } else if(part>=7){result=result==savedValue && (!restoring || FinishSkinRestore(tag,actor,quest,actor->GetRace(),owner,epoch,true,savedValue,result));consumed=true;}
            break;
        }
        case earlyHair58:
        case 13: if(part<10) {
            if(!part)result=selectedHairID();
            else if(part==1) {
                savedValue=result; auto* enabled=AutoField(q,"HenshinHair");
                if(!enabled)return {-1};
                enabled->SetBool(head(savedValue)!=nullptr);
                if(!flag("IsHenshined")){consumed=true;break;}
                if(!head(savedValue)){
                    if(step==earlyHair58) consumed=true;
                    else {sub=4;result=0;}
                    break;
                }
                token=preservation(1,"ShouldPreserveHeadAppearance");
            } else if(part==2) {
                if(result){sub=4;result=0;break;}
                result=external33::HeadAllowed(nullptr,head(savedValue),actor->GetRace());
            } else if(part==3 || part==4) {
                if(!result) {
                    if(step!=earlyHair58 && property<RE::BGSHeadPart>(q,"OrgHair"))sub=10;
                    else consumed=true;
                    break;
                }
                auto* current=ReadTransformHead(tag,actor->GetActorBase(),true);
                if(step==earlyHair58 && (!actor->Is3DLoaded() || !actor->GetFaceNode())){consumed=true;break;}
                if(!current){consumed=true;break;}
                if(current==head(savedValue)){
                    // A body refresh may have restored the original mesh without restoring the NPC record.
                    auto* original=property<RE::BGSHeadPart>(q,"OrgHair");
                    if(step==13 && earlyApplied && *earlyApplied==current->GetFormID() && original && original!=current){
                        sub=7; // Early swap already recorded ownership.
                        token=swapHead(original,current,true,true);
                    } else consumed=true;
                    break;
                }
                if(!property<RE::BGSHeadPart>(q,"OrgHair"))AutoField(q,"OrgHair")->Pack(current);
                secondValue=static_cast<int>(current->GetFormID());sub=5;
            } else if(part==5){
                token=swapHead(head(secondValue),head(savedValue),false);
            } else if(part==6 && result==1 && head(savedValue) && ReadTransformHead(tag,actor->GetActorBase(),true)==head(savedValue)){
                if(step==earlyHair58 && earlyApplied)*earlyApplied=static_cast<RE::FormID>(savedValue);
                token=call.global("StorageUtil","SetFormValue",static_cast<RE::TESForm*>(actor),RE::BSFixedString("PSQ_AppliedTransformHair"),static_cast<RE::TESForm*>(head(savedValue)));
            } else consumed=true;
            break;
        }
        // A disabled or incompatible selection during entry uses the same
        // guarded restoration as exit. The original exit cursor numbers stay valid.
        [[fallthrough]];
        case 61: {
            const int startPart=step==61?0:10;
            const int phase=part-startPart;
            auto* base=actor->GetActorBase();
            auto* original=property<RE::BGSHeadPart>(q,"OrgHair");
            if(!original){consumed=true;break;}
            if(phase==0){
                savedValue=static_cast<int>(original->GetFormID());
                auto* current=ReadTransformHead(tag,base,true);
                if(!current || !actor->Is3DLoaded() || !actor->GetFaceNode()){consumed=true;break;}
                if(current!=original) {
                    // This swap uses the current and original records. Only the mesh-only case needs a receipt lookup.
                    sub=startPart+2;result=0;
                } else token=call.global("StorageUtil","GetFormValue",static_cast<RE::TESForm*>(actor),RE::BSFixedString("PSQ_AppliedTransformHair"),static_cast<RE::TESForm*>(nullptr));
            } else if(phase==1 && !head(result)) result=selectedHairID();
            else if(phase<=2) {
                if(original!=head(savedValue)){consumed=true;break;}
                auto* current=ReadTransformHead(tag,base,true);
                auto* applied=head(result);
                if(!current){consumed=true;break;}
                sub=startPart+5;
                if(current!=original)token=swapHead(current,original,false);
                else if(applied && applied!=original)token=swapHead(applied,original,true);
                else result=1;
            } else if(phase==5){
                if(result!=1 || original!=head(savedValue) || !actor->GetFaceNode() || ReadTransformHead(tag,base,true)!=original){consumed=true;break;}
                sub=startPart+3;
                token=call.global("StorageUtil","UnsetFormValue",static_cast<RE::TESForm*>(actor),RE::BSFixedString("PSQ_AppliedTransformHair"));
            } else {
                if(phase==3 && head(savedValue)==original && actor->GetFaceNode() &&
                    ReadTransformHead(tag,base,true)==original) clear("OrgHair");
                consumed=true;
            }
            break;
        }
        case 48: {
            auto* original=property<RE::TESObjectARMO>(q,"OrgSlot52");
            auto canRestore=[&]{
                if(!original)return false;
                const auto state=ReadArmorState(tag,actor,original);
                return state.size()==2 && state[0]>0 && state[1]==0;
            };
            auto fullCleanup=[&](bool normal){
                const bool tracked=held && normal && actor->GetRace() &&
                    exit41::Tracked(quest->GetFormID(),actor->GetRace()->GetFormID(),epoch);
                if(!tracked){
                    // Saved Papyrus frames and recovery continue through their original entry.
                    if(timing) timing->slotRoute=normal?"full-untracked":"full-recovery";
                    return call.method(q,"ExitTRXTargetFuta",actor,true);
                }
                return nativeTask(appearance22::slotCleanup43,true,0.f,{},false,parent&&parent->roseReturn&&parent->rosePlayed&&!compatibility?1:0);
            };
            if(part==0){
                savedValue=original?static_cast<int>(original->GetFormID()):0;
                const bool normal=number("AppearanceTransformDirection")==2 && !flag("AppearanceRecoveryPending") &&
                    !flag("AppearanceRecoveryRequested") && !flag("AppearanceRecoveryInProgress") && !flag("UninstallCleanupBusy") &&
                    !flag("UninstallPrepared");
                if(normal && held && actor->GetRace() && exit41::Tracked(quest->GetFormID(),actor->GetRace()->GetFormID(),epoch))
                    token=nativeTask(appearance22::slotProbe41,false,0.f);
                else if(normal && !original && !flag("HenshinPenis"))token=call.method(q,"HasTransformSlot52State",actor);
                else result=1;
            }else if(part==1){
                const bool normal=!flag("AppearanceRecoveryPending") && !flag("AppearanceRecoveryRequested") && !flag("AppearanceRecoveryInProgress") &&
                    !flag("UninstallPrepared") && !flag("UninstallCleanupBusy") &&
                    savedValue==(original?static_cast<int>(original->GetFormID()):0);
                if(timing) timing->slotRoute="full";
                if(result==4 && normal){
                    if(timing) timing->slotRoute="retained";
                    clear("OrgSlot52");consumed=true;break;
                }
                if(normal && ((result==0 && !original) || (result==5 && original))){
                    std::vector<RE::TESObjectARMO*> retired;
                    for(auto name:{"FemaleSchlongA","FemaleSchlongB","FemaleSchlongC","FemaleSchlongD","FemaleSchlongE"})
                        retired.push_back(property<RE::TESObjectARMO>(q,name));
                    bool legacyFree=std::none_of(retired.begin(),retired.end(),[](auto* a){return a!=nullptr;}) ||
                        NoLegacyArmor(tag,actor,retired);
                    if(result==5){
                        // Continue at the existing retired-item and ownership guards.
                        if(legacyFree){if(timing) timing->slotRoute="original-only";break;}
                        token=fullCleanup(normal);
                    }else if(legacyFree){
                        if(timing) timing->slotRoute="empty";
                        consumed=true;break;
                    }else{
                        if(timing) timing->slotRoute="legacy-only";
                        sub=7;token=call.method(q,"RemoveLegacyFutaItems",actor);
                    }
                }
                else token=fullCleanup(normal);
            }else if(part==2 && original && canRestore()){
                if(parent&&parent->roseReturn&&parent->rosePlayed&&!compatibility)
                    result=appearance22::tide52::retired(*parent,original)?1:0;
                else token=call.method(q,"IsRetiredFutaArmor",original);
            }
            else if(part==3 && !result && canRestore())
                token=call.global("StorageUtil","GetIntValue",static_cast<RE::TESForm*>(actor),RE::BSFixedString("PSQ_HasPenis"),0);
            else if(part==4){
                if(result!=1 && canRestore()){
                    auto* manager=RE::ActorEquipManager::GetSingleton();
                    if(!manager)return {-1};
                    manager->EquipObject(actor,original,nullptr,1,nullptr,false,false,false,false);
                }
                clear("OrgSlot52");consumed=true;
            }else {if(part<7)clear("OrgSlot52");consumed=true;}
            break;
        }
        case 44: {
            if(held) {
                if(part==0)token=nativeTask(appearance22::lookRecovery40,false,0.f,{},false,2);
                else consumed=true;
                break;
            }
            auto* original=property<RE::BGSHeadPart>(q,"OrgEyes");
            auto* current=ReadTransformHead(tag,actor->GetActorBase(),false);
            if(original && (!actor->Is3DLoaded() || !actor->GetFaceNode())) {consumed=true;break;}
            if(!part && original && current && current!=original && actor->Is3DLoaded()){
                savedValue=static_cast<int>(original->GetFormID());
                token=swapHead(current,original,false);
                break;
            }
            if(original && (!current || current!=original || (part && (result!=1 || head(savedValue)!=original)))){consumed=true;break;}
            if(original)clear("OrgEyes");
            clear("AppliedTransformEyeTexture");consumed=true;break;
        }
        case 14: case 47: {
            bool restoring=step==47;
            auto* base=actor->GetActorBase();
            if(!base){result=0;consumed=true;break;}
            auto* original=property<RE::BGSColorForm>(q,"OrgHairColor");
            auto* selected=property<RE::BGSColorForm>(q,"PSQSuccubusHairColor");
            if(!restoring && !part)token=preservation(1,"ShouldPreserveHeadAppearance");
            else if(!restoring && part==1){
                if(result || !flag("IsHenshined") || !flag("HenshinHairColor")){result=0;consumed=true;break;}
                if(!original && base->headRelatedData && base->headRelatedData->hairColor) {
                    original=base->headRelatedData->hairColor;
                    AutoField(q,"OrgHairColor")->Pack(original);
                }
                if(!original || !selected){result=0;consumed=true;break;}
                auto h=handles->GetHandleForObject(selected->GetFormType(),selected);
                token=Issue(owner,epoch,[&](Callback& cb){return vm->DispatchMethodCall(h,"ColorForm","SetColor",RE::MakeFunctionArguments(number("PSQSuccubusHairColorInt")),cb);});
            } else if(part==3) {
                if(restoring && result==1 && original && original->GetFormID()==static_cast<unsigned>(savedValue))clear("OrgHairColor");
                consumed=true;
            } else {
                auto* color=restoring?original:selected;
                if(!color){result=0;consumed=true;break;}
                savedValue=static_cast<int>(color->GetFormID());
                sub=3;
                token=awaitFaceWrite([&](auto complete){
                    return ScheduleHairTint(tag,actor,base,color,quest,actor->GetRace(),owner,epoch,true,std::move(complete));
                });
            }
            break;
        }
        case 32:
            if(part==0){
                if(held&&parent&&parent->rosePlayed&&parent->roseReturn&&!compatibility&&coronation::actualWing(*parent)){
                    parent->roseWingLater=true;token=0;
                }else token=syncWing();
            }
            else if(part==1) token=held ? nativeTask(appearance22::energyClock32,false,0.f) : call.method(q,"ResetTransformEnergyClock");
            else if(part==2) token=syncRankCost();
            else if(part==3){
                if(held&&parent&&!compatibility&&parent->roseReturn&&parent->rosePlayed){
                    consumed=true;token=0;
                }else token=nativeTask(appearance22::beginVisual,false,0.f);
            }
            else consumed=true;
            break;
        case 33:
            if(parent&&parent->roseReturn&&parent->rosePlayed)consumed=true;
            else if(!part && idle("IdleDisHenshin")) token=call.global("Utility","Wait",0.25f);
            else consumed=true;
            break;
        default:
            if(part) {
                if ((step==3||step==5||step==10||step==15||step==34||step==49||step==62) && result!=1) return {-1};
                consumed=true;break;
            }
            switch(step) {
            case 1:token=syncRankCost();break;
            case 3:token=trace(pauseBeforeStrip?"enter.visual_before_primary":"enter.visual_after_primary");break;
            case 4:token=held ? nativeTask(appearance22::strip32,false,0.f) : call.method(q,"StripTransformAccessories",owner,true);break;
            case 5:
                if(held&&parent&&!compatibility&&parent->rosePlayed&&parent->option&&
                   parent->current()&&coronation::manual(*parent)&&coronation::matches(coronation::id(*parent))&&
                   flag("HenshinWings")&&number("AWUWingID")>0){
                    syncWing(true);coronation::noteWing(*parent);
                }
                token=trace("enter.strip_accessories");break;
            case 10:token=trace("enter.body_morphs");break;
            case 12:{
                // The owned native chain always paints after body, gear and node refresh.
                // Invalidate now so the final pass also reapplies unchanged materials.
                auto* active=property<RE::TESGlobal>(q,"PlayerIsSuccubus");
                if(parent && parent->action==appearance22::stages31 && !compatibility && active && active->value==1.f &&
                   !flag("AppearanceRecoveryInProgress") && !flag("AppearanceRecoveryPending")){
                    appearance22::Invalidate(*parent);
                    if(flag("EnableEquipmentDiagnostics"))
                        SKSE::log::info("[PSQ-PERF] entry.paintAtFinish owner={} epoch={}",owner,epoch);
                    consumed=true;
                    break;
                }
                auto* cap=AutoField(q,"MaxEnergy"); auto* energy=property<RE::TESGlobal>(q,"SuccubusEnergy");
                if(!energy || !cap || !cap->IsFloat())return {-1};
                float ratio=cap->GetFloat()>0?std::clamp(energy->value/cap->GetFloat(),0.f,1.f):0.f;
                token=nativeTask(appearance22::paint,true,ratio);break;
            }
            case 15:token=trace("enter.hair_and_tattoo");break;
            case 31:token=held ? nativeTask(appearance22::energyClock32,true,0.f) : call.method(q,"SettleTransformEnergy");break;
            case 34:token=trace("exit.visual_and_idle");break;
            case 41:{
                if(!held || !parent || compatibility || start!=40){
                    token=call.method(q,"RemoveTransformBuffSafely",owner,-1);break;
                }
                // Same entry as the installed PEX, including pool generation and
                // pending refresh on contention. Never replay a partially applied edit.
                const auto begin=std::chrono::steady_clock::now();
                const int status=entry23::SyncBonus(nullptr,actor,quest,owner,epoch,-1,false,false,true);
                SKSE::log::info("[PSQ-PERF] exit.attributes native owner={} epoch={} status={} elapsedMs={:.3f}",
                    owner,epoch,status,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count());
                if(status<0)return fail("remove bonus");
                consumed=true;break;
            }
            case 49:token=trace("exit.body_hair_restore");break;
            case 62:token=trace("exit.model_refresh");break;
            default:return {-1};
            }
        }
        if(deferred || token<=-2)return cursor;
        if(token<0)return fail("dispatch");
        if(token>0)return cursor;
        if(consumed) sub=-1;
    }
    return {-1};
}
}
namespace execution21 {
std::vector<int> ExecuteTransform(RE::StaticFunctionTag* tag, RE::ActiveEffect* effect,RE::Actor* actor,RE::TESQuest* quest,
        int owner,int epoch,int group,int start,float clock,std::vector<int> cursor) {
    return ExecuteHeld31({},tag,effect,actor,quest,owner,epoch,group,start,clock,std::move(cursor));
}
static int EquipChecked52(RE::StaticFunctionTag* tag,RE::Actor* actor,RE::TESQuest* quest,RE::TESRace* race,
    int owner,int epoch,bool busy,bool main,bool diagnostics,float elapsed, std::vector<RE::TESForm*> parts,
    std::vector<RE::TESForm*> protectedForms,RE::TESRace* plannedRace,int family,RE::FormID single) {
    QuestObject q;
    if(GuardTransformWrite(actor,quest,race,owner,epoch,busy,&q)!=1) return -1;
    if(CheckEquipmentContext(tag,actor,race,plannedRace,family)!=1) return 0;
    auto* chest=property<RE::TESObjectARMO>(q,"PSQSuccubusCuirass");
    auto* boots=property<RE::TESObjectARMO>(q,"PSQSuccubusBoots");
    auto enabled=[&](const char* key){auto* f=AutoField(q,key);return f && f->IsBool() && f->GetBool();};
    auto blocked=Convert(protectedForms);
    if(parts.size()>=2 && parts[0]==boots && parts[1]==chest) std::swap(parts[0],parts[1]);
    auto* wing=property<RE::TESObjectARMO>(q,"PSQSuccubusWings");
    // A provider can equip new gear between the snapshot and either phase.
    // Never evict an item we cannot restore, including a protected multi-slot piece.
    auto* originals=property<RE::BGSListForm>(q,"OrgArmorList");
    if(!originals) return -1;
    std::uint32_t slots=0;
    for(auto* form:parts) {
        auto* item=form?form->As<RE::TESObjectARMO>():nullptr;
        if(item && !blocked.contains(item->GetFormID())) slots|=item->GetSlotMask().underlying();
    }
    std::uint32_t reserved=0;
    std::vector<RE::TESObjectARMO*> worn;
    for(std::uint32_t bit=1;bit;bit<<=1) {
        if(!(slots&bit)) continue;
        auto* item=actor->GetWornArmor(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(bit));
        if(!item) continue;
        if(blocked.contains(item->GetFormID())) reserved|=item->GetSlotMask().underlying();
        else if(std::find(parts.begin(),parts.end(),item)==parts.end()){
            if(!originals->HasForm(item)) reserved|=item->GetSlotMask().underlying();
            else if(std::find(worn.begin(),worn.end(),item)==worn.end()) worn.push_back(item);
        }
    }
    if(reserved){
        slots=0;
        for(auto* form:parts){
            auto* item=form?form->As<RE::TESObjectARMO>():nullptr;
            if(!item || blocked.contains(item->GetFormID())) continue;
            const auto mask=item->GetSlotMask().underlying();
            if(mask&reserved) blocked.insert(item->GetFormID());
            else slots|=mask;
        }
        if(diagnostics) SKSE::log::info("[PSQ-PERF] enter.reserved owner={} epoch={} mask={:08X}",owner,epoch,reserved);
    }
    if(main) {
        auto* manager=RE::ActorEquipManager::GetSingleton();
        if(!manager) return 0;
        unsigned removed=0;
        for(auto* item:worn) {
            if(!(item->GetSlotMask().underlying()&slots)) continue;
            if(single&&(item->GetFormID()!=single||item==actor->GetSkin()||
               !psq::coronation::ShedWindow::allowed(item->GetSlotMask().underlying())))continue;
            if(GuardTransformWrite(actor,quest,race,owner,epoch,busy)!=1) return -1;
            manager->UnequipObject(actor,item,nullptr,1,nullptr,false,false,false,false);
            if(single)return actor->GetWornArmor(single)!=item?1:0;
            ++removed;
        }
        if(single)return 0;
        if(diagnostics) SKSE::log::info("[PSQ-PERF] enter.undress owner={} epoch={} slots={:08X} removed={}",owner,epoch,slots,removed);
        return 1;
    }
    {
        auto* horns=property<RE::TESObjectARMO>(q,"PSQSuccubusHorns");
        auto* tail=property<RE::TESObjectARMO>(q,"PSQSuccubusTail");
        std::stable_partition(parts.begin(),parts.end(),[&](RE::TESForm* form){
            auto* item=form?form->As<RE::TESObjectARMO>():nullptr;
            return item && (item==horns || item==tail || item==wing);
        });
    }
    auto start=std::chrono::steady_clock::now();
    ArmorConfirmation55 batchView(actor,race,parts);
    bool inventoryChanged=false;
    unsigned checks=0, writes=0;
    for(auto* form:parts) {
        auto* item=form?form->As<RE::TESObjectARMO>():nullptr;
        if(!item || blocked.contains(item->GetFormID())) continue;
        bool torso=item==chest && enabled("HenshinCuirass");
        if(inventoryChanged && CheckEquipmentContext(tag,actor,race,plannedRace,family)!=1) return 0;
        auto delta=std::chrono::duration<float>(std::chrono::steady_clock::now()-start).count();
        if(torso)timeline49::Watch(owner,epoch,item->GetFormID(),actor->GetWornArmor(RE::BIPED_MODEL::BipedObjectSlot::kBody)==item);
        if(diagnostics && (torso || (item==boots && enabled("HenshinBoots")))) WatchPrimaryEquip(tag,owner,epoch,torso?0:1,item,elapsed+delta);
        bool changed=false;
        int status=EquipLedgerObserved56(tag,actor,item,race,quest,owner,epoch,busy,
            !inventoryChanged ? &batchView : nullptr,&changed);
        if(diagnostics)
            SKSE::log::info("[PSQ-GEAR] confirm owner={} epoch={} form={:08X} batch={} requested={} result={}",
                owner,epoch,item->GetFormID(),parts.size(),changed,status);
        if (diagnostics && item==wing)
            SKSE::log::info("[PSQ-PERF] wing.equip owner={} epoch={} main={} form={:08X} changed={} status={} batchMs={:.1f}",owner,epoch,main,item->GetFormID(),changed,status,delta*1000.f);
        if(status<=0)return status;
        ++checks;
        writes+=changed;
        inventoryChanged|=changed;
    }
    if(diagnostics) SKSE::log::info("[PSQ-PERF] enter.gear56 owner={} epoch={} primary={} checked={} equipRequests={} alreadyWorn={}",owner,epoch,main,checks,writes,checks-writes);
    return 1;
}
int EquipBatch(RE::StaticFunctionTag* tag,RE::Actor* actor,RE::TESQuest* quest,RE::TESRace* race,
    int owner,int epoch,bool busy,bool main,bool diagnostics,float elapsed,std::vector<RE::TESForm*> parts,
    std::vector<RE::TESForm*> protectedForms,RE::TESRace* plannedRace,int family){
    return EquipChecked52(tag,actor,quest,race,owner,epoch,busy,main,diagnostics,elapsed,
        std::move(parts),std::move(protectedForms),plannedRace,family,0);
}
int StripBatch(RE::StaticFunctionTag* tag,RE::Actor* actor,RE::TESQuest* quest,RE::TESRace* race,
    int owner,int epoch,bool busy,bool hiding,std::vector<RE::TESForm*> pieces) {
    auto* manager=RE::ActorEquipManager::GetSingleton();
    if(!manager)return 0;
    ArmorConfirmation55 stripView(actor,race,pieces);
    bool changed=false;
    if(GuardTransformWrite(actor,quest,race,owner,epoch,busy)!=1)return -1;
    for(auto* form:pieces) {
        auto* item=form?form->As<RE::TESObjectARMO>():nullptr;
        if(!item || (hiding && !(item->GetSlotMask().underlying() & psq::visibility::keepEquipRules)))continue;
        if(changed && GuardTransformWrite(actor,quest,race,owner,epoch,busy)!=1)return -1;
        auto state=changed ? ReadArmorState(tag,actor,item) : stripView.read(item);
        if(state.size()!=2)return 0;
        if(state[0]<0)return -1;
        if(state[1]==1){
            changed=true;
            stripView.invalidate();
            manager->UnequipObject(actor,item,nullptr,1,nullptr,false,false,false,false);
        }
    }
    return 1;
}
std::vector<int> ExecuteRestore(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,RE::TESRace* race,
    int owner,int epoch,bool busy,std::vector<RE::TESForm*> plan,int mainCount,int used,std::vector<RE::TESForm*> protect,
    std::vector<RE::TESForm*> saved,std::vector<RE::BSFixedString> keys,std::vector<int> cursor,bool manual) {
    QuestObject q;
    if(GuardTransformWrite(actor,quest,race,owner,epoch,busy,&q)!=1)return {-1};
    Calls call{VM::GetSingleton(),owner,epoch};
    if(!cursor.empty()) {
        if(cursor.size()!=5)return {-1};
        int result;
        int status=Poll(cursor.back(),owner,epoch,result);
        if(status==0)return cursor;
        if(status<0)return {-1};
        cursor.pop_back();
        constexpr int checkMenu = -31;
        if(cursor[0]==checkMenu){
            if(result)return {flow20::pendingMain};
            cursor[0]=flow20::wait;
        }else if(cursor[0]==flow20::wait && manual){
            int token=call.global("Utility","IsInMenuMode");
            if(token<=0)return {-1};
            cursor[0]=checkMenu;
            cursor.push_back(token);
            return cursor;
        }
    }
    for(int i=0;i<3;++i) {
        cursor=RestoreGearStep(tag,actor,quest,race,owner,epoch,busy,plan,mainCount,used,protect,saved,keys,cursor,manual);
        if(cursor.size()!=4)return {-1};
        int token=0;
        switch(cursor[0]){
        case flow20::wait: token=call.global("Utility",manual?"WaitMenuMode":"Wait",0.1f);break;
        case flow20::equipEx: {
            int index=cursor[3]-1;
            if(index<0 || index>=used || !plan[index])return {-1};
            token=call.method(q,"RestoreOriginalWithReceipt",plan[index]->As<RE::TESObjectARMO>(),protect,owner,busy,!manual,epoch,
                              std::vector<float>{},std::vector<RE::TESObjectARMO*>{});
            break;
        }
        case flow20::reveal:
            if(manual)continue;
            token=call.method(q,"RestoreOriginalEquipmentVisibility");break;
        default:return {cursor[0]};
        }
        if(token<=0)return {-1};
        cursor.push_back(token);return cursor;
    }
    return {-1};
}
}
