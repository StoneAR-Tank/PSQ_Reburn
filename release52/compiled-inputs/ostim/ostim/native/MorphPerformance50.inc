// Inside coronation. Everything below except ScaleReply::operator() runs on
// the same game-thread pulse as wardrobe/halo. Replies own values only.
namespace m50=psq::morph50;
#include "RoyalMorph50.inc"
#include "FastMorphB04.inc"
static int policy(Job*,int);

struct ScaleValues50 {
    std::array<std::atomic<float>,5> before{};
};
class ScaleReply50 final:public RE::BSScript::IStackCallbackFunctor {
    std::shared_ptr<ScaleValues50> values;
    unsigned index;
    ScriptObject object;
public:
    ScaleReply50(std::shared_ptr<ScaleValues50> v,unsigned n):values(std::move(v)),index(n){}
    void operator()(Value v)override{
        if(v.IsFloat()&&m50::positive(v.GetFloat()))values->before[index].store(v.GetFloat());
    }
    void SetObject(const ScriptObject& o)override{object=o;}
};
// A late receipt never holds a pose, model pointer or RaceMenu key alive.
// It only asks the already-running owner to reconcile at its terminal event.
struct LateBody50 {Key key; RE::FormID base; bool savedLayer;};
static std::optional<LateBody50> lateBody50;
static void canonical50(Player* p){
    if(!p||!p->Is3DLoaded()||!morphRace50::api)return;
    auto& api=*morphRace50::api;
    if(api.HasBodyMorphKey(p,m50::renderKey))return;
    m50::Scope<morphRace50::Body,Player> clear{api,p};
    royal50::Borrow baked(p);
    // Make a fresh zero-body draw possible even with no other keys.
    api.SetMorph(p,m50::resetName,m50::renderKey,1.f);
    api.ApplyBodyMorphs(p,false);
    clear.clear();
}
static void reconcile50(Key key) try {
    if(!lateBody50 || lateBody50->key!=key)return;
    const auto receipt=*lateBody50;
    lateBody50.reset();
    auto* p=Player::GetSingleton();
    if(!morphRace50::api||!p||!p->GetActorBase()||p->GetActorBase()->GetFormID()!=receipt.base)return;
    const bool changed=morphRace50::api->HasBodyMorphKey(p,m50::providerKey)!=receipt.savedLayer;
    if(!changed)canonical50(p);
    SKSE::log::info("[PSQ-MORPH] terminal owner={} epoch={} providerChanged={}",key.owner,key.epoch,changed);
}catch(const std::exception& e){SKSE::log::warn("[PSQ-MORPH] terminal redraw {}",e.what());}
struct MorphPerformance50 {
    std::uintptr_t assessedClone{};
    RE::FormID assessedForm{};
    bool assessed{},assessedArmor{},hasTri{},safePreview{true},usingRoyal{};
    // BodySlide and SMP can replace a complete branch under the very same
    // partClone. Compare the observed topology; never dereference old nodes.
    struct BodyNode {
        std::uintptr_t node{};
        unsigned tag{},depth{};
        bool operator==(const BodyNode&)const=default;
    };
    struct Resource {std::string raw;bool found;};
    std::vector<BodyNode> branch;
    std::vector<Resource> resources;
    struct Inspection {unsigned visited{},tags{};bool changed{},missing{},limited{};};
    unsigned probe(std::string_view raw,Inspection& report){
        if(raw.size()>4096){report.missing=true;return 0;}
        unsigned index=0;
        for(const auto& row:resources){
            ++index;
            if(row.raw==raw){report.missing|=!row.found;return index;}
        }
        if(index>=64){report.limited=true;return 0;}
        auto path=m50::triPath(raw);
        const bool found=path&&external33::HasResource(path->c_str());
        resources.push_back({std::string(raw),found});
        report.missing|=!found;
        return index+1;
    }
    void inspectBranch(AV* object,const Name& key,Inspection& report,unsigned depth=0){
        if(!object||report.limited)return;
        if(report.visited>=512||depth>16){report.limited=true;return;}
        BodyNode ticket{stamp(object),0,depth};
        if(auto* entry=object->GetExtraData(key)){
            ++report.tags;
            auto* tag=netimmerse_cast<RE::NiStringExtraData*>(entry);
            if(tag&&tag->value&&*tag->value)ticket.tag=probe(tag->value,report);
            else report.missing=true;
        }
        if(report.visited==branch.size()){branch.push_back(ticket);report.changed=true;}
        else if(branch[report.visited]!=ticket){branch[report.visited]=ticket;report.changed=true;}
        ++report.visited;
        if(auto* node=object->AsNode())for(const auto& child:node->GetChildren()){
            if(report.limited)break;
            if(child)inspectBranch(child.get(),key,report,depth+1);
        }
    }
    bool inspect501(Player* p,bool force=false){
        if(!p){assessedClone=assessedForm=0;assessedArmor=safePreview=assessed=hasTri=usingRoyal=false;return true;}
        auto& rig=p->GetBiped(false);
        if(!rig){assessedClone=assessedForm=0;assessedArmor=safePreview=assessed=hasTri=usingRoyal=false;return true;}
        auto& part=rig->objects[2];
        auto* av=part.partClone.get();
        auto* item=part.item;
        auto form=item?item->GetFormID():0u;
        bool armor=item && item!=p->GetSkin() && item->As<RE::TESObjectARMO>();
        Inspection report{};
        if(armor&&av&&av!=p->Get3D(false))inspectBranch(av,Name("BODYTRI"),report);
        if(report.visited!=branch.size()){branch.resize(report.visited);report.changed=true;}
        const bool available=report.tags&&!report.limited&&!report.missing;
        const bool borrowed=armor&&!report.tags&&!report.limited&&royal50::tag&&royal50::candidate(p);
        const bool preview=!armor || available || borrowed;
        if(!force && assessed && assessedArmor==armor && assessedClone==stamp(av) && assessedForm==form &&
           hasTri==available && safePreview==preview && usingRoyal==borrowed && !report.changed)return false;
        const bool shouldLog=force||!assessed||assessedForm!=form||hasTri!=available||
            safePreview!=preview||usingRoyal!=borrowed;
        assessed=true;assessedArmor=armor;assessedClone=stamp(av);assessedForm=form;
        hasTri=available;safePreview=preview;usingRoyal=borrowed;
        if(shouldLog)SKSE::log::info("[PSQ-MORPH] slot32={:08X} armor={} cuirassHasBodyTri={} preview={} privatePatch={} tags={} unreadable={} bounded={} probes={}",
            form,armor,hasTri,safePreview,usingRoyal,report.tags,report.missing,report.limited,resources.size());
        return true;
    }
    static constexpr std::array<const char*,5> bones{
        appearance22::scaleNodes41[0],appearance22::scaleNodes41[1],appearance22::scaleNodes41[2],
        appearance22::transformBreastScale::names[0],appearance22::transformBreastScale::names[1]};
    std::array<m50::Scale,5> pose{};
#if defined(PSQ_B04_GAME)
    std::array<psq::bone04::Route,5> scaleRoutes{};
#endif
    AV* scaleBone(AV* host,unsigned i){
#if defined(PSQ_B04_GAME)
        static const std::array<Name,5> names{bones[0],bones[1],bones[2],bones[3],bones[4]};
        return scaleRoutes[i].find(host,names[i]);
#else
        return host->GetObjectByName(Name(bones[i]));
#endif
    }
    std::shared_ptr<ScaleValues50> readings;
    m50::Plan plan;
    float prayerChest{};
    unsigned vacantFrames{};
    fastB04::Presenter fast{};
    m50::Cadence rate;
    m50::Admission admit;
    m50::Attachments<65> topology;
    std::string preset;
    Callback boundary;
    bool savedLayer{}, visibleSample{}, activeScale{};
    RE::FormID baseID{};
    unsigned royalSamples{}, deferrals{}, outfitRevision{};
    float weight{};
    static std::uintptr_t stamp(const void* n){return reinterpret_cast<std::uintptr_t>(n);}
    void setupPose(Job& j,Player* p,AV* root){
        if(!external33::HasNiOverride(nullptr))return;
        const bool female=p->GetActorBase()->GetSex()==RE::SEX::kFemale;
        const float chest=female?appearance22::transformBreastScale::percent.load()/100.f:1.f;
        auto scale=[&](const char* enabled,const char* value){
            try{
                if(!j.flag(enabled))return 1.f;
                const auto& f=j.field(value); // includes Papyrus auto-property backing fields
                return f.IsFloat()?f.GetFloat():1.f;
            }catch(const std::exception&){return 1.f;}
        };
        const float height=scale("EnableHeightChangeSuccubus","SuccubusHeight");
        const float hips=scale("EnableButtChangeSuccubus","SuccubusButt");
        const std::array<float,5> config{height,hips,hips,chest,chest};
        readings=std::make_shared<ScaleValues50>();
        for(unsigned i=0;i<bones.size();++i){
            if(!admit.reverse&&config[i]==1.f)continue;
            auto* bone=root->GetObjectByName(Name(bones[i]));
            if(!bone||!m50::positive(config[i]))continue;
            auto& s=pose[i];
            s.start(bone->local.scale,admit.reverse?1.f:config[i],admit.reverse?config[i]:1.f);
            if(!s.ready)continue;
            s.observe(stamp(root),stamp(bone),bone->local.scale);
            activeScale=true;
            // An old transformed save may have a different PSQ value than
            // today's slider. Query the PSQ key while the outgoing skeleton
            // is still on screen. Never block an equip or an animation.
            Callback cb{new ScaleReply50(readings,i)};
            auto req=j.global("NiOverride","GetNodeTransformScale",j.ref(),false,true,
                Name(bones[i]),Name(i<3?"PSQ":"PSQ_TransformBreastScale"));
            req.submit(cb);
        }
    }
    const char* setupBody(Job& j,Player* p){
        auto* api=morphRace50::api;
        if(!api || external33::BodyCandidate(nullptr)==4)return "obody-observe-relay"; // No BCNG preview morph layer for this provider.
        if(j.integer("BCNGBodyRequest")>0)return "existing-request";
        if(auto* ui=RE::UI::GetSingleton();!ui||ui->IsMenuOpen(RE::RaceSexMenu::MENU_NAME))return "editing";
        m50::Values desired,providerFinal;
        if(!admit.reverse){
            if(!j.flag("HenshinBody")||j.integer("SuccubusBodySelection")<=0)return "preset-off";
            if(policy(&j,2)!=0)return "race-preserved";
            auto* id=j.q->GetVariable("BCNGSelectedPresetId");
            if(!id||!id->IsString()||id->GetString().empty())return "no-preset-id";
            preset=id->GetString();
            if(j.integer("TransformPresetCatalogVersion")<2)return "catalog-migrating";
            if(j.flag("TransformBodyCatalogReady")){
                auto* ids=j.q->GetVariable("BCNGBodyPresetIds");
                auto a=ids&&ids->IsArray()?ids->GetArray():nullptr;
                const unsigned n=unsigned(j.integer("SuccubusBodySelection")-1);
                if(!a||n>=a->size()||!(*a)[n].IsString()||(*a)[n].GetString()!=id->GetString())
                    return "selection-changed";
            }
            auto selected=m50::Selection::parse(preset);
            if(!selected)return "invalid-source-id";
            auto parsed=m50::cachedPreset("Data/CalienteTools/BodySlide/SliderPresets",*selected,weight,j.roseFamily==1,&providerFinal);
            if(!parsed)return "preset-unreadable";
            desired=std::move(*parsed);
        }
        morphRace50::Capture capture;
        api->VisitMorphValues(p,capture);
#if defined(PSQ_B04_GAME)
        prayerChest=prayer04::chest(capture.snapshot.normal)+prayer04::chest(capture.snapshot.temporary);
#endif
        savedLayer=capture.snapshot.owned;
        if(admit.reverse&&!savedLayer)return "no-psq-layer";
        if(!admit.reverse&&savedLayer)return "existing-psq-layer";
        if(capture.snapshot.preview||capture.snapshot.invalid)return "external-preview";
        if(!plan.prepare(capture.snapshot,desired,admit.reverse,providerFinal))return "unchanged";
        const char* reason="non-additive";
        const bool supported=m50::additive(*api,p,&reason);
        SKSE::log::info("[PSQ-MORPH] probe owner={} epoch={} state={}",j.owner,j.epoch,reason);
        if(!supported)return reason;
        admit.active=true;
        return "enabled";
    }
    void begin(Job& j,Player* p,AV* root,bool reverse){
        if(!p||!root||!p->GetActorBase()||!j.q||!j.current())return;
        const auto t=Clock::now();
        if(lateBody50)reconcile50(lateBody50->key);
        baseID=p->GetActorBase()->GetFormID();weight=p->GetActorBase()->GetWeight();
        admit.reverse=reverse;
        try{setupPose(j,p,root);}catch(const std::exception& e){
            SKSE::log::warn("[PSQ-MORPH] node preview skipped {}",e.what());
        }
        const char* reason="provider-error";
        try{inspect501(p,true);reason=setupBody(j,p);}catch(const std::exception& e){
            SKSE::log::warn("[PSQ-MORPH] body preview skipped {}",e.what());
        }
        const auto split=preset.find('\x1f');
        SKSE::log::info("[PSQ-MORPH] begin owner={} epoch={} reverse={} body={} preset={} engineWeight={:.3f} channels={} maxDelta={:.4f} heightPSQ={:.4f}->{:.4f} setupMs={:.3f}",
            j.owner,j.epoch,reverse,reason,split==std::string::npos?"live":preset.substr(split+1),weight,
            plan.channels.size(),plan.amplitude,pose[0].old,pose[0].desired,ms(t));
    }
    void fitWindow(bool replaceTorso){
        if(replaceTorso&&admit.active&&assessed)
            admit.transit.start(admit.reverse,assessedForm,assessedArmor);
    }
    float drawn(float time) const{
        if(admit.accepted)return 1.f;
        if(admit.failed)return 0.f;
        if(admit.transit.enabled&&admit.active&&!admit.suspended){
            if(visibleSample&&rate.previous>=0.f)return rate.previous;
            if(!assessedClone)return 0.f;
        }
        return admit.phase(time);
    }
    float fraction(float time) const {
        const auto v=drawn(time);
        return admit.reverse?1.f-v:v;
    }
    void scaleEdge(bool done){
        if(!activeScale)return;
        for(unsigned i=0;i<pose.size();++i){
            auto& s=pose[i];
            if(!s.ready)continue;
            if(!done){
                if(readings)s.baseline(readings->before[i].load());
                s.commitBegin();
            }else s.commitEnd();
        }
    }
    std::array<m50::ScaleSample,5> evaluated{};
    unsigned stableBones{},rootUpdates{},nodeCalls{},stackedUpdates{};
    bool deferredRoot06{};
    float lastRoot18=-10.f, meshTick18=-10.f, swapTick18=-10.f;
    void nodes(AV* root,float time,bool release,bool meshChanged=false){
        if(!root||!activeScale)return;
        const auto clock=m50::timing(admit.reverse);
        const float height=clock.height.at(time), body=admit.transit.enabled&&!admit.failed?drawn(time):clock.shape.at(time);
        ++nodeCalls;
        std::array<AV*,5> changed{};
        bool touched=false,smallHeight06=false;
        for(unsigned i=0;i<bones.size();++i){
            auto& s=pose[i];
            if(!s.ready)continue;
            auto* n=scaleBone(root,i);
            if(!n){evaluated[i]={};continue;}
            if(!release&&!s.read&&readings&&!s.started)s.baseline(readings->before[i].load());
            auto& last=evaluated[i];
            const float at=i?body:height;
            if(!release && last.repeat(stamp(root),stamp(n),at,n->local.scale,s.to,s.segment,s.anchor)){
                ++stableBones;continue;
            }
            // Coalesce only sub-pixel height deltas. Never mask a new graph,
            // external scale write, changed endpoint, commit or cancellation.
            if(!i && !release && !meshChanged && at>0.f && at<1.f && s.sampled &&
               last.repeat(stamp(root),stamp(n),last.phase,n->local.scale,s.to,s.segment,s.anchor)
               && std::abs(at-last.phase)*std::abs(s.to-s.from)<.004f && !s.segment){
                smallHeight06=time-lastRoot18<.075f;
            }
            auto next=release?s.release(stamp(root),stamp(n),n->local.scale):
                s.draw(stamp(root),stamp(n),n->local.scale,i?body:height);
            if(next){n->local.scale=*next;changed[i]=n;touched=true;}
            last={stamp(root),stamp(n),at,n->local.scale,s.to,s.segment,s.anchor};
        }
        // Local writes are immediately visible to animation traversal. Flush pending
        // hierarchy work on a quiet tick or at the ownership handoff.
        if(!release && meshChanged){
            deferredRoot06|=touched;
            return;
        }
        if(smallHeight06 && changed[0]){
            deferredRoot06=true;return;
        }
        if(deferredRoot06 && (release||height>=1.f||time-lastRoot18>=.075f)){
            changed[0]=scaleBone(root,0);
            touched=true;
        }
        if(touched){
            deferredRoot06=false;
            if(changed[0])lastRoot18=time;
            // Only one subtree refresh after writing all local scales.
            // Keep heel offsets, translation, rotation and the actor unchanged.
            auto* top=scaleBone(root,0);
            // Local breast/hip edits do not require updating the entire
            // character, equipment and physics tree once height has settled.
            if(!changed[0] && !release){
                for(auto* node:changed)if(node){RE::NiUpdateData data{};node->Update(data);}
                return;
            }
            if(top){++rootUpdates;stackedUpdates+=meshChanged;RE::NiUpdateData update{};top->Update(update);}
        }
    }
    static m50::Attachments<65>::Ids collect(Player* p,AV* host){
        m50::Attachments<65>::Ids current{};
        current[0]=stamp(host);
        const auto& b=p->GetBiped(false);
        if(b)for(unsigned i=0;i<32;++i){
            auto& r=b->objects[i];
            current[1+2*i]=stamp(r.partClone.get());
            current[2+2*i]=stamp(r.item);
        }
        return current;
    }
    void wake(){
        auto ticket=std::move(boundary);
        if(ticket)(*ticket)(Value{});
    }
    void restoreGeometry(Player* p){
        if(!visibleSample||!p||!p->Is3DLoaded()||!morphRace50::api)return;
        visibleSample=false;
        fast.reset();
        canonical50(p);
    }
#include "atelier/OBody.inc"
    void drawBody(Player* p,AV* host,float time){
        if(ob.pending){obFrame(p,host,time);return;}
        if(!admit.active||admit.accepted)return;
        if(!morphRace50::api){admit.reject();return;}
        auto& api=*morphRace50::api;
        if(admit.failed){restoreGeometry(p);return;}
        auto* ui=RE::UI::GetSingleton();
        if(!ui||!p->GetActorBase() || p->GetActorBase()->GetFormID()!=baseID ||
            p->GetActorBase()->GetWeight()!=weight || api.HasBodyMorphKey(p,"BodyChangeNGPreview") ||
            api.HasBodyMorphKey(p,"BodyChangerNGPreview") ||
            ui->IsMenuOpen(RE::RaceSexMenu::MENU_NAME)){
            admit.reject();restoreGeometry(p);return;
        }
        // Body Change owns its key. The moment it changes, its own
        // synchronous update wins. Never add a second copy of the curve.
        if(api.HasBodyMorphKey(p,m50::providerKey)!=savedLayer){
            admit.success();visibleSample=false;return;
        }
        if(!admit.transit.enabled&&!(admit.phase(time)>0.f))return;
        const auto priorForm=assessedForm;
        const bool changedBody=inspect501(p);
        if(changedBody&&priorForm!=assessedForm)swapTick18=time;
        const bool attached=assessed&&assessedClone&&assessedClone!=stamp(host);
        admit.transit.observe(time,assessedForm,attached,assessedArmor);
        const float u=admit.phase(time);
        if(!(u>0.f))return;
        // An absent body is not a no-TRI cuirass. Avoid an expensive full
        // repaint of the departing biped and never stall the final provider.
        // Invalidate the cache even if the same address is recycled on reattach.
        if(admit.transit.enabled&&!attached){
            topology.invalidate();fast.reset();++vacantFrames;return;
        }
        const auto generation=morph54::outfitRevision50.load(std::memory_order_acquire);
        const bool outfitChanged=generation!=outfitRevision;
        const bool changed=topology.changed(collect(p,host))||outfitChanged||changedBody;
        outfitRevision=generation;
        admit.suspended=!safePreview&&(admit.reverse||time>=1.155f);
        if(!safePreview){
            restoreGeometry(p);
            return; // height, placement and BCNG's final authoritative request remain independent
        }
        if(time==swapTick18&&u<1.f){
            topology.invalidate();fast.reset();return;
        }
        if(!rate.draw(plan,u,time,changed,usingRoyal))return;
        if(api.HasBodyMorphKey(p,m50::renderKey)){
            // Another synchronous draw owns it. Never clear an unowned key.
            admit.reject();visibleSample=false;return;
        }
        const auto start=Clock::now();
        royal50::Borrow baked(p);
        if(usingRoyal&&!baked.clone){admit.reject();restoreGeometry(p);return;}
        // Passive slot notifications must not advance the body a second time
        // inside the render budget. Only bind new pieces to the current pose.
        const bool attachOnly=admit.transit.enabled && changed && visibleSample &&
            rate.previous>0.f && u<1.f && !rate.due(u,time,false,plan.amplitude);
        const float at=attachOnly?rate.previous:u;
        // Installed temporary keys are scoped to the synchronous callback.
        visibleSample=true;
        if(!fast.draw(api,p,plan,at,bool(baked.clone),admit.reverse,changedBody,outfitChanged,u<1.f&&(!boundary||admit.hold(time))))return;
        if(baked.clone)++royalSamples;
        const auto cost=ms(start);
        if(attachOnly){
            ++rate.rebound;++rate.samples;rate.total+=cost;
            rate.peak=(std::max)(rate.peak,cost);
        }else rate.record(at,time,cost,changed);
    }
    // The existing gallery observer can see newly attached clones after
    // actor update. Rebind at the SAME clock point. It cannot submit a
    // provider job, advance time, consume a contact or replay audio.
    void rebind(Player* p,AV* host,float time,bool observer=true){
        if(!p||!host)return;
        const auto before=rate.samples;
        try{drawBody(p,host,time);}
        catch(const std::exception& e){
            if(ob.pending){ob.pending=false;restoreGeometry(p);}
            admit.reject();
            SKSE::log::warn("[PSQ-MORPH] sample stopped {}",e.what());
        }
        if(before!=rate.samples)meshTick18=time;
        if(p->Get3D(false)==host)nodes(host,time,false,observer||meshTick18==time);
    }
    void frame(Player* p,AV* host,float time){
        rebind(p,host,time,false);
        if(boundary&&!admit.hold(time))wake();
    }
    void end(Key key,bool interrupted,bool sameWorld,float time){
        auto* p=sameWorld?Player::GetSingleton():nullptr;
        if(p&&p->GetActorBase()&&p->GetActorBase()->GetFormID()==baseID&&p->Is3DLoaded()){
            try{
                nodes(p->Get3D(false),time,true);
                // Do not roll back the last rendered frame just because the
                // async BCNG request is one frame behind the final pose.
                if(visibleSample && admit.awaitingEndpoint(interrupted,rate.previous)){
                    lateBody50=LateBody50{key,baseID,savedLayer};
                    visibleSample=false;
                }else if(visibleSample)restoreGeometry(p);
            }catch(const std::exception& e){SKSE::log::warn("[PSQ-MORPH] release {}",e.what());}
        }
        if(sameWorld)wake();
        else boundary={};
        const auto& x=fast.stats;
        const auto& w=admit.transit;
        SKSE::log::info("[PSQ-MORPH] render04 owner={} epoch={} reverse={} window={} released={:.3f} from={:.3f} until={:.3f} fallback={} targeted={} full={} parts={} reboundParts={} coalesced={} taggedReads={} cacheHits={} aliases={} keys={} drawMs={:.3f} unboundPasses={} emptyTriSkips={}",
            key.owner,key.epoch,admit.reverse,w.enabled,w.releaseAt,w.enabled?w.motion.begin:m50::timing(admit.reverse).shape.begin,
            admit.deadline(),w.fallback,x.targeted,x.full,x.parts,x.rebindParts,x.coalesced,x.scanned,x.reused,x.aliases,x.keys,rate.total,vacantFrames,x.emptySkipped);
        SKSE::log::info("[PSQ-MORPH] nodeCalls={} stableBones={} rootUpdates={} withMesh={}",nodeCalls,stableBones,rootUpdates,stackedUpdates);
        SKSE::log::info("[PSQ-MORPH] end owner={} epoch={} reverse={} interrupted={} samples={} bindSamples={} bakedSamples={} avgMs={:.3f} peakMs={:.3f} shapeProgress={:.4f} nodeWrites={}/{}/{} nodeFrom={:.4f} nodeTo={:.4f} heightKeyRead={} bodyParked={} submitted={} observed={} rejected={} microSkips={}",
            key.owner,key.epoch,admit.reverse,interrupted,rate.samples,rate.rebound,royalSamples,rate.total/(std::max)(1u,rate.samples),
            rate.peak,rate.previous,pose[0].samples,pose[1].samples+pose[2].samples,pose[3].samples+pose[4].samples,
            pose[0].from,pose[0].to,pose[0].read,deferrals,admit.submitted,admit.accepted,admit.failed,rate.merged);
    }
};
