namespace recovery40 {
using namespace appearance22;
using Head = RE::BGSHeadPart;
using Texture = RE::BGSTextureSet;
std::atomic_uint eyeWrites{};

void ClearField(Job& j,const char* name) {
    auto& v=j.field(name);
    v=Value(v.GetType());
}
Job::Request Swap(Job& j,Head* from,Head* to,bool meshOnly=false) {
    return {j,[&j,from,to,meshOnly](Callback& cb) {
        return ScheduleHeadSwap(nullptr,j.actor,j.actor->GetActorBase(),from,to,j.quest,j.race,
            j.owner,j.epoch,j.busy,meshOnly,[cb](int result) mutable {
                Value v;
                v.SetSInt(result);
                (*cb)(std::move(v));
            })==1;
    }};
}
Task RestoreHead(Job& j,bool hair) {
    const char* field=hair?"OrgHair":"OrgEyes";
    auto original=j.prop<Head>(field);
    if(original) {
        auto read=[&]{return ReadTransformHead(nullptr,j.actor->GetActorBase(),hair);};
        auto* current=read();
        if(!current || !j.actor->Is3DLoaded() || !j.actor->GetFaceNode()) co_return 0;
        if(current!=original) {
            if((co_await Swap(j,current,original)).GetSInt()!=1) co_return 0;
        } else if(hair) {
            auto v=co_await j.global("StorageUtil","GetFormValue",j.form(),String("PSQ_AppliedTransformHair"),static_cast<RE::TESForm*>(nullptr));
            auto* applied=v.IsObject()?v.Unpack<Head*>():nullptr;
            if(!applied) applied=catalog38::HairChoice(nullptr,j.quest,j.integer("SuccubusHairSelection"),j.owner,j.busy);
            if(j.prop<Head>(field)!=original || read()!=original || !j.actor->Is3DLoaded()) co_return 0;
            if(applied && applied!=original && (co_await Swap(j,applied,original,true)).GetSInt()!=1) co_return 0;
        }
        if(read()!=original || j.prop<Head>(field)!=original || !j.actor->GetFaceNode()) co_return 0;
        if(hair) co_await j.global("StorageUtil","UnsetFormValue",j.form(),String("PSQ_AppliedTransformHair"));
        if(read()!=original || j.prop<Head>(field)!=original || !j.actor->GetFaceNode()) co_return 0;
        ClearField(j,field);
    }
    if(!hair) ClearField(j,"AppliedTransformEyeTexture");
    co_return 1;
}
Task LegacySkin(Job& j) {
    if(!j.flag("TransformBodySaved")) co_return 1;
    if(!ClearAppliedBody37(j.q)) co_await j.method(j.q,"ClearAppliedTransformBody",j.owner,j.busy);
    if(!j.flag("TransformBodySaved")) co_return 1;
    auto* skin=j.prop<RE::TESObjectARMO>("TransformOriginalSkin");
    auto* head=j.prop<Head>("TransformOriginalHead");
    auto same=[&]{
        return j.flag("TransformBodySaved") && skin==j.prop<RE::TESObjectARMO>("TransformOriginalSkin") &&
            head==j.prop<Head>("TransformOriginalHead");
    };
    if(skin) {
        auto* base=j.actor->GetActorBase();
        if(!base || j.actor->extraList.GetByType<RE::ExtraLeveledCreature>()){
            auto v=co_await j.engine(j.actor,"Actor","GetLeveledActorBase");
            base=v.IsObject()?v.Unpack<RE::TESNPC*>():nullptr;
        }
        if(!base || !same()) co_return 0;
        if(base->skin!=skin) co_await j.engine(base,"ActorBase","SetSkin",skin);
    }
    if(!same()) co_return 0;
    if(head) {
        if(!j.actor->Is3DLoaded()) co_return 0;
        co_await j.engine(j.actor,"Actor","ChangeHeadPart",head);
        if(!same()) co_return 0;
    }
    if(skin || head) co_await j.engine(j.actor,"Actor","QueueNiNodeUpdate");
    if(!same()) co_return 0;
    ClearField(j,"AppliedTransformEyeTexture");
    ClearField(j,"TransformOriginalSkin");
    ClearField(j,"TransformOriginalHead");
    j.field("TransformBodySaved").SetBool(false);
    co_return 1;
}
Task Eyes(Job& j,bool toggle) {
    if(!j.flag("IsHenshined")) co_return 1;
    const bool replay=j.observedRequest==5 && j.action==lookRecovery40;
    const int requested=j.integer("SuccubusEyeMaterialSelection"),revisionAtStart=j.integer("AppearanceCacheRevision");
    if(replay && (requested!=j.menuChoice || revisionAtStart!=j.family)) co_return 0;
    if(toggle) {
        auto* target=j.prop<Head>("PSQSuccubusEyes");
        if(!j.flag("HenshinEyes") || !external33::HeadAllowed(nullptr,target,j.race) ||
            (co_await j.global("psqracecompatibility","ShouldPreserveHeadAppearance",j.actor)).GetBool())
            co_return co_await RestoreHead(j,false);
        if(!j.flag("IsHenshined") || !j.flag("HenshinEyes") || j.prop<Head>("PSQSuccubusEyes")!=target) co_return 0;
        auto* current=ReadTransformHead(nullptr,j.actor->GetActorBase(),false);
        if(!target) co_return 0;
        if(!current || !j.actor->Is3DLoaded() || !j.actor->GetFaceNode()){co_return 0;}
        if(!j.prop<Head>("OrgEyes")) j.field("OrgEyes").Pack(current);
        if(current!=target && (co_await Swap(j,current,target)).GetSInt()!=1){
            co_return 0;
        }
    }
    int revision=j.integer("AppearanceCacheRevision");
    if(j.integer("HeartEyeCatalogVersion")<1) co_await j.method(j.q,"MigrateHeartEyeSelection");
    int expected=j.integer("SuccubusEyeMaterialSelection");
    if(expected==0) {j.field("HenshinEyes").SetBool(false); co_return 1;}
    auto allow=[&](Texture* t,int step){return eyes38::ApplyStep(j,j.owner,j.busy,j.epoch,revision,expected,t,step);};
    if(!allow(nullptr,0))co_return 0;
    const auto begin=coronation::Clock::now();
    int direct=-1;
    if(coronation::installed && !toggle && j.observedRequest==4 && j.busy && !j.flag("AppearanceRecoveryInProgress")){
        auto plan=appearance22::CurrentPlan31(j.actor,j.quest,j.owner,j.epoch,true);
        if(plan && plan->roseMode>=0 && plan->roseRevision==revision)
            direct=external33::RacePolicy(nullptr,j.actor,plan->roseMode,1);
    }
    bool preserve=false;
    if(direct<0)preserve=(co_await j.global("psqracecompatibility","ShouldPreserveHeadAppearance",j.actor)).GetBool();
    if(!psq::coronation::allowHead(direct,preserve)||!allow(nullptr,0))co_return 0;
    const auto authorized=coronation::Clock::now();
    Texture* texture=nullptr;
    if(expected>0 && expected<=eyes38::Size(j)) {
        texture=eyes38::Resolve(j,j.owner,j.busy,j.epoch,revision,expected,String{},0);
    } else {
        auto [plugin,local]=eyes38::fromDisk501(expected,j.epoch,revision);
        if(local>0 && !plugin.empty() && allow(nullptr,0))
            texture=eyes38::Resolve(j,j.owner,j.busy,j.epoch,revision,expected,String(plugin.c_str()),local);
        if(!texture && allow(nullptr,0)){
        auto v=co_await j.method(j.q,"GetExternalEyeTexture",expected,j.owner,j.busy);
        texture=v.IsObject()?v.Unpack<Texture*>():nullptr;
        }
    }
    if(!texture) {
        if(allow(nullptr,1)) co_return co_await RestoreHead(j,false);
        co_return 0;
    }
    RE::NiPointer<RE::NiAVObject> root(j.actor->Get3D(false)), face(j.actor->GetFaceNode());
    auto target=j.prop<Head>("PSQSuccubusEyes");
    auto ready=[&]{return root && face && target && j.actor->Is3DLoaded() &&
        root.get()==j.actor->Get3D(false) && face.get()==j.actor->GetFaceNode() &&
        target==j.prop<Head>("PSQSuccubusEyes") && ReadTransformHead(nullptr,j.actor->GetActorBase(),false)==target;};
    if(!ready()){co_return 0;}
    if(!allow(texture,2))co_return 0;
    const auto resolved=coronation::Clock::now();
    co_await j.engine(j.actor,"Actor","SetEyeTexture",texture);
    if(coronation::installed && j.observedRequest==4)
        SKSE::log::info("{} eyes owner={} epoch={} cachedPolicy={} policyMs={:.2f} resolveMs={:.2f} eyeTextureAndReplyMs={:.2f}",
            coronation::trace,j.owner,j.epoch,direct>=0,appearance22::Ms31(begin,authorized),
            appearance22::Ms31(authorized,resolved),coronation::ms(resolved));
    if(!ready()){co_return 0;}
    if(!allow(texture,3))co_return 0;
    ++eyeWrites;
    co_return 1;
}
int Start(RE::StaticFunctionTag* tag,RE::Actor* actor,RE::TESQuest* q,int owner,int epoch,bool busy,int mode) {
    if(mode<0 || mode>4) return -1;
    return StartJob(tag,actor,q,nullptr,owner,epoch,busy,appearance22::lookRecovery40,false,0,{},false,mode);
}
void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("StartLookRecovery40","PSQAppearance",Start);
}
}
namespace appearance22 {
Task LookRecovery40(Job& j) {
    switch(j.observedRequest) {
    case 0: co_return co_await recovery40::LegacySkin(j);
    case 1: case 2: co_return co_await recovery40::RestoreHead(j,j.observedRequest==1);
    case 3: case 4: case 5: co_return co_await recovery40::Eyes(j,j.observedRequest!=4);
    default: co_return -1;
    }
}
Task EyeRetry41(Job& j) {
    // Compatibility entry for an obsolete delayed cosmetic job.
    co_return 0;
}
}
