namespace appearance22 {
enum class Kind { texture, color, amount };
struct Attribute {int key,index;Kind kind;};
constexpr Attribute attributes[]={{9,0,Kind::texture},{7,-1,Kind::color},{8,-1,Kind::amount},{0,-1,Kind::color},{1,-1,Kind::amount}};
Value Text(String v){Value r;r.SetString(v);return r;}
Value Color(int v){Value r;r.SetSInt(v);return r;}
Value Amount(float v){Value r;r.SetFloat(v);return r;}
bool Same(const Value& a,const Value& b,Kind kind){
    if(kind==Kind::texture)return psq::tattoo::sameTexture(a.GetString(),b.GetString());
    if(kind==Kind::color)return a.GetSInt()==b.GetSInt();
    return a.GetFloat()==b.GetFloat();
}
// A paint pass may span several VM replies. The object is held only for this
// pass, and never reused as a receipt after a load, rebuild or settings change.
enum class PaintPhase40 : unsigned { check, backup, write, apply };
struct PaintInvalidated40 {};
psq::tattoo::EditCycle inkCycle;
static std::atomic_bool inkV5Armed{false};
static bool transformInkOnly(Job& j){
    return tattooVisibility42::transformOnly || (tattooVisibility42::effective(j.actor,j.integer("SuccubusTattooSelection"))==psq::scarlet::inkV5 && j.flag("EnableDragonbornSuccubusTattoo"));
}
struct PaintPass40 {
    const unsigned long long stampID=inkCycle.epoch.load();
    const bool editing=stampID&1,repair=inkCycle.pending(stampID);
    using Clock = std::chrono::steady_clock;
    Job& j;
    RE::NiPointer<RE::NiAVObject> root;
    int revision;
    bool visible;
    PaintPhase40 phase{PaintPhase40::check};
    Clock::time_point since{};
    std::array<double,4> elapsed{};
    std::array<unsigned,4> calls{};
    unsigned nodes{};
    int newPlayerSlot=-1;
    bool cached{}, selectedMissing{}, added{}, missingPlayerNode{};
    psq::tattoo::SlotAudit body;
    bool cacheHit(std::string_view node){
        std::scoped_lock guard(jobsLock);
        cached=true;
        if(!psq::tattoo::publishCached(mountToken,mountRetry.generation,node,tattooStatus,tattooNodes))return false;
        lastTattooFailure.clear();return true;
    }
    std::string activeNodes;
    unsigned long long mountToken;
    const unsigned long long startedBeforeEvent=TattooEventStamp();
    psq::tattoo::RegionResults regions;
    const char* receipt49{"full"};

    auto storageInt18(const char* key,int fallback){
        return j.global("StorageUtil","GetIntValue",j.form(),String(key),fallback);
    }
    explicit PaintPass40(Job& job) : j(job), root(job.actor->Get3D(false)),
        revision(job.integer("TattooPresentationRevision")),
        visible(!editing && psq::tattoo::visible(transformInkOnly(job), job.flag("IsHenshined"))) {
        {std::scoped_lock guard(jobsLock);mountToken=mountRetry.generation;}
        if(j.diagnostics)since=Clock::now();
    }
    void validate() const {
        if(!j.actor || !root || j.actor->Get3D(false)!=root.get() ||
           j.integer("TattooPresentationRevision")!=revision ||
           stampID!=inkCycle.epoch.load() || visible!=(!editing && psq::tattoo::visible(transformInkOnly(j), j.flag("IsHenshined"))))throw PaintInvalidated40{};
    }
    bool hasNode(const std::string& name) {
        validate();
        ++nodes;
        return root->GetObjectByName(String(name))!=nullptr;
    }
    void switchTo(PaintPhase40 next) {
        if(j.diagnostics) {
            auto now=Clock::now();
            elapsed[static_cast<unsigned>(phase)]+=std::chrono::duration<double,std::milli>(now-since).count();
            since=now;
        }
        phase=next;
    }
    struct Scope {
        PaintPass40& pass;
        PaintPhase40 previous;
        Scope(PaintPass40& p,PaintPhase40 next):pass(p),previous(p.phase){pass.switchTo(next);}
        ~Scope(){pass.switchTo(previous);}
    };
    struct Request {
        PaintPass40& pass;
        Job::Request request;
        bool await_ready() const noexcept {return false;}
        bool await_suspend(std::coroutine_handle<> h) {
            pass.validate();
            ++pass.calls[static_cast<unsigned>(pass.phase)];
            return request.await_suspend(h);
        }
        Value await_resume() {
            pass.validate();
            return request.await_resume();
        }
    };
    template<class... A> Request global(A&&... args) {
        return {*this,j.global(std::forward<A>(args)...)};
    }
    struct OptionalReader : Request {
        bool rejected=false;
        bool await_suspend(std::coroutine_handle<> h) {
            try{return Request::await_suspend(h);}
            catch(const Job::DispatchRejected&){rejected=true;return false;}
        }
        Value await_resume(){return rejected?Value{}:Request::await_resume();}
    };
    template<class... A> OptionalReader reader(const char* name,A&&... args){
        return {global("PSQPaintReads44",name,std::forward<A>(args)...)};
    }
    template<class... A> Request engine(A&&... args) {
        return {*this,j.engine(std::forward<A>(args)...)};
    }
    void report(int result) {
        if(!j.diagnostics)return;
        switchTo(phase);
        transformCaller::Report(std::format("[PSQ-PERF] tattoo.paint40 source={} owner={} epoch={} result={} cached={} nodeChecks={} checkMs={:.1f} backupMs={:.1f} writeMs={:.1f} applyMs={:.1f} checkCalls={} backupCalls={} writeCalls={} applyCalls={} receipt49={} missingNodeMask={} occupiedSlotMask={} failedRegionMask={} selectedMissing={} limit={}",
            j.backgroundPaint?"background":"foreground",j.owner,j.epoch,result,cached,nodes,elapsed[0],elapsed[1],elapsed[2],elapsed[3],calls[0],calls[1],calls[2],calls[3],receipt49,regions.missingNodes,regions.unavailableSlots,regions.failedDraws,selectedMissing,body.limit));
    }
};
struct PaintData {
    Job& j;
    PaintPass40& pass;
    PaintPass40::Request getInt(std::string key,int fallback=0){return pass.global("StorageUtil","GetIntValue",j.form(),String(key),fallback);}
    PaintPass40::Request getString(std::string key){return pass.global("StorageUtil","GetStringValue",j.form(),String(key),String(""));}
    PaintPass40::Request setInt(std::string key,int value){return pass.global("StorageUtil","SetIntValue",j.form(),String(key),value);}
    PaintPass40::Request setString(std::string key,String value){return pass.global("StorageUtil","SetStringValue",j.form(),String(key),value);}
    PaintPass40::Request unset(const char* fn,std::string key){return pass.global("StorageUtil",fn,j.form(),String(key));}
};
bool EmptyTexture(String v);
struct TattooStyle49 {
    int tint,glow;
    float opacity,intensity;
    TattooStyle49(Job& j,int mode,float ratio,int index=0){
        const auto config=scarlet::get().ink[index];
        if(config.active){
            const auto color=scarlet::sample(config,ratio);
            tint=color.color;opacity=color.alpha;glow=color.glow;intensity=color.intensity;
            return;
        }
        const bool custom=j.flag("EnableCustomTattooGlow");
        const bool tinted=j.flag("EnableBodyPaintTintChangeSatiation") && !(custom && j.flag("PreserveTattooGlowColor"));
        tint=tinted?j.integer("BPTintCurrentColor"):-1;
        opacity=psq::tattoo::opacity(j.flag("EnableBodyPaintAlphaChangeSatiation"),ratio);
        glow=mode && (custom || j.flag("EnableBodyPaintGlowTintChangeSatiation"))?j.integer("BPGTintCurrentColor"):0;
        intensity=mode && (custom || j.flag("EnableBodyPaintGlowAlphaChangeSatiation"))?j.field("BPGCurrentAlpha").GetFloat():0.f;
    }
    PaintPass40::OptionalReader differences(PaintPass40& pass,bool female,String node,String texture) const {
        return pass.reader("Differences",pass.j.ref(),female,node,texture,tint,opacity,glow,intensity);
    }
};
// Read only on the main-thread paint continuation. Addresses are identity tokens:
// never retain a model or dereference a pointer from an earlier pass.
struct PlayerPaintReceipt49 {
    int owner{},epoch{},revision{},slot=-1;
    RE::FormID actor{},race{};
    std::uintptr_t root{},geometry{};
    std::string node;
    PaintPass40::Clock::time_point verified{};
};
PlayerPaintReceipt49 playerPaint49;
#include "InkNative.inc"
static void resetPlayerReceipt(){std::scoped_lock g(inkNative::mutex);playerPaint49={};}
static void resetInkMemory(){std::scoped_lock g(inkNative::mutex);playerPaint49={};inkNative::leases.clear();}
static PlayerPaintReceipt49 lastPlayerReceipt(){std::scoped_lock g(inkNative::mutex);return playerPaint49;}
struct Overlay : PaintData {
    std::string node,prefix;
    bool female;
    int inkIndex=0;
    PaintPass40::Request has(Attribute a){return pass.global("NiOverride","HasNodeOverride",j.ref(),female,String(node),a.key,a.index);}
    PaintPass40::Request read(Attribute a){
        auto fn=a.kind==Kind::texture?"GetNodeOverrideString":a.kind==Kind::color?"GetNodeOverrideInt":"GetNodeOverrideFloat";
        return pass.global("NiOverride",fn,j.ref(),female,String(node),a.key,a.index);
    }
    PaintPass40::Request write(Attribute a,const Value& v){
        if(a.kind==Kind::texture)return pass.global("NiOverride","AddNodeOverrideString",j.ref(),female,String(node),a.key,a.index,String(v.GetString()),true);
        if(a.kind==Kind::color)return pass.global("NiOverride","AddNodeOverrideInt",j.ref(),female,String(node),a.key,a.index,v.GetSInt(),true);
        return pass.global("NiOverride","AddNodeOverrideFloat",j.ref(),female,String(node),a.key,a.index,v.GetFloat(),true);
    }
    Task exclusive(String expected){
        if(expected.empty())co_return 0;
        const std::string area=node.substr(0,node.find(' '));
        const int slot=psq::tattoo::overlaySlot(node,area);
        if(slot<0 || (area!="Body" && area!="Face" && area!="Hands" && area!="Feet"))co_return 0;
        try {
            const auto set=co_await has({6,-1,Kind::texture});
            if(!set.IsBool() || set.GetBool())co_return 0;
            int claimed=0;
            if(external33::PluginLoaded(nullptr,"SlaveTats.esp")){
                auto c=co_await pass.global("SlaveTats","get_applied_tattoo_in_slot",j.actor,String(area),slot);
                if(!c.IsInt() || c.GetSInt()!=0)co_return 0;
                claimed=c.GetSInt();
            }
            bool compatible=true;
            if(pass.hasNode(node)){
                auto live=co_await pass.global("NiOverride","GetNodePropertyString",j.ref(),false,String(node),9,0);
                compatible=live.IsString() && (EmptyTexture(live.GetString()) || psq::tattoo::sameTexture(live.GetString(),expected));
            }
            auto stored=co_await read(attributes[0]);
            co_return psq::tattoo::unclaimed(false,claimed,compatible,stored.IsString() &&
                         psq::tattoo::sameTexture(stored.GetString(),expected));
        }catch(const Job::DispatchRejected&){co_return 0;}
    }
    Task freeSlot(const char* area,int slot){
        using Reason=psq::tattoo::Rejection;
        if(slot<0 || !pass.hasNode(node))co_return 0;
        auto stored=co_await read(attributes[0]);
        if(!stored.IsString())co_return 0;
        std::string path(stored.GetString());
        Reason why=Reason::stored;
        if(psq::tattoo::availableTexture(path,psq::tattoo::configuredBlank())){
            auto live=co_await pass.global("NiOverride","GetNodePropertyString",j.ref(),false,String(node),9,0);
            if(!live.IsString())co_return 0;
            path=live.GetString();why=Reason::liveDiffuse;
            if(psq::tattoo::availableTexture(path,psq::tattoo::configuredBlank())){
                // A missing or ambiguous TextureSet response is not a lease.
                auto set=co_await has({6,-1,Kind::texture});
                if(!set.IsBool() || set.GetBool())why=Reason::txst;
                else if(external33::PluginLoaded(nullptr,"SlaveTats.esp")){
                    why=Reason::slaveTats;
                    try {
                        auto claim=co_await pass.global("SlaveTats","get_applied_tattoo_in_slot",j.actor,String(area),slot);
                        if(claim.IsInt() && claim.GetSInt()==0)co_return 1;
                    }catch(const Job::DispatchRejected&){/* A loaded catalog must confirm the slot is free. */}
                }else co_return 1;
            }
        }
        const bool body=std::string_view(area)=="Body";
        std::string alpha="n/a";
        if(j.diagnostics || (body && pass.body.needsSample(slot))){
            auto value=co_await pass.global("NiOverride","GetNodePropertyFloat",j.ref(),false,String(node),8,-1);
            if(value.IsFloat())alpha=std::format("{:.3f}",value.GetFloat());
        }
        if(body)pass.body.reject(slot,why,path,alpha);
        if(j.diagnostics)transformCaller::Report(std::format("[PSQ-TATTOO] {} slot={} {}={} alpha={}",area,slot,psq::tattoo::reasonNames[static_cast<unsigned>(why)],path,alpha));
        co_return 0;
    }
    Task update(Attribute a,Value desired,const String* expectedTexture=nullptr,bool allowMissing=false,const char* area="Body",int slot=-1){
        // A different value needs a write regardless of presence. A matching
        // provider default still needs an explicit override if the key is absent.
        auto old=co_await read(a);
        if(expectedTexture){
            if(!old.IsString())co_return -1;
            String live(old.GetString());
            if(expectedTexture->empty()){
                // Backup and journal writes yield to the VM. Recheck third-party
                // claims, including a blank SlaveTats slot, at acquisition time.
                if(slot<0 || !(co_await freeSlot(area,slot)))co_return -1;
                // SlaveTats is asynchronous. Re-read the stored diffuse last.
                auto latest=co_await read(attributes[0]);
                if(!pass.hasNode(node) || !latest.IsString() ||
                   !psq::tattoo::availableTexture(latest.GetString(),psq::tattoo::configuredBlank()) ||
                   !psq::tattoo::sameTexture(latest.GetString(),live))co_return -1;
            }else if(allowMissing && EmptyTexture(live)){
                if(!psq::tattoo::availableTexture(live,psq::tattoo::configuredBlank()))co_return -1;
                auto material=co_await pass.global("NiOverride","GetNodePropertyString",j.ref(),false,String(node),9,0);
                if(!psq::tattoo::availableTexture(material.GetString(),psq::tattoo::configuredBlank()) && !psq::tattoo::sameTexture(material.GetString(),*expectedTexture))co_return -1;
            }else if(!psq::tattoo::sameTexture(live,*expectedTexture))co_return -1;
            else if(!(co_await exclusive(*expectedTexture)))co_return -1;
        }
        if(Same(old,desired,a.kind) && (co_await has(a)).GetBool())co_return 0;
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        co_await write(a,desired);
        co_return 1;
    }
    // Snapshot StorageUtil only while VM is available. Cache the pre-PSQ values,
    // never the live tattoo as its own backup. On reload rebuild once per lease.
    Task prepare(inkNative::Entry& e,bool active){
        if(!active)co_return 1;
        {
            std::scoped_lock g(inkNative::mutex);
            auto i=inkNative::leases.find(prefix);
            if(i!=inkNative::leases.end() && i->second.node==node && i->second.female==female){
                e=i->second;co_return 1;
            }
        }
        for(unsigned i=0;i<5;++i){
            auto a=attributes[i];auto key=prefix+"_"+std::to_string(a.key);
            auto mark=co_await getInt(key+"_Present");
            if(!mark.IsInt())co_return 0;
            if(!mark.GetSInt())continue;
            e.present[i]=true;
            if(!i){
                auto old=co_await getString(key);
                if(!old.IsString())co_return 0;
                if(!old.GetString().empty())e.before[i].String(std::string(old.GetString()).c_str());
            }else if(a.kind==Kind::color){
                auto old=co_await getInt(key);if(!old.IsInt())co_return 0;e.before[i].Int(old.GetSInt());
            }else{
                auto old=co_await pass.global("StorageUtil","GetFloatValue",j.form(),String(key),0.f);
                if(!old.IsFloat()||!std::isfinite(old.GetFloat()))co_return 0;e.before[i].Float(old.GetFloat());
            }
        }
        co_return 1;
    }
    Task backup(inkNative::Entry& e){
        PaintPass40::Scope phase(pass,PaintPhase40::backup);
        for(const auto a:attributes){
            auto key=prefix+"_"+std::to_string(a.key);
            bool present=(co_await has(a)).GetBool();
            co_await setInt(key+"_Present",present);
            if(!present)continue;
            auto v=co_await read(a);
            const auto i=a.key==9?0:a.key==7?1:a.key==8?2:a.key==0?3:4;
            e.present[i]=true;
            if(!i){if(!v.GetString().empty())e.before[i].String(std::string(v.GetString()).c_str());}
            else if(a.kind==Kind::color)e.before[i].Int(v.GetSInt());
            else e.before[i].Float(v.GetFloat());
            if(a.kind==Kind::texture)co_await setString(key,v.GetString());
            else if(a.kind==Kind::color)co_await setInt(key,v.GetSInt());
            else co_await pass.global("StorageUtil","SetFloatValue",j.form(),String(key),v.GetFloat());
        }
        co_await setInt(prefix+"_Active",1);
        co_return 1;
    }
    Task release(bool owned,String marker={},const char* legacyActive=nullptr){
        inkPulse::flow::drop(prefix);
        {std::scoped_lock g(inkNative::mutex);inkNative::leases.erase(prefix);}
        if(owned)owned=co_await exclusive(marker);
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        if(owned)j.field("TattooPresentationNeedsApply").SetBool(true);
        // Diffuse is also the ownership marker. Restore it last so a model
        // reset after any style write can resume from the intact receipt.
        if(owned)for(size_t remaining=std::size(attributes);remaining>0;--remaining){
            const auto a=attributes[remaining-1];
            auto key=prefix+"_"+std::to_string(a.key);
            auto v=a.kind==Kind::texture?Text(String(psq::tattoo::configuredBlank().c_str())):
                a.kind==Kind::color?Color(a.key==7?-1:0):Amount(0);
            if((co_await getInt(key+"_Present")).GetSInt()==1){
                if(a.kind==Kind::texture){
                    auto old=co_await getString(key);
                    if(!old.GetString().empty())v=old;
                }
                else if(a.kind==Kind::color)v=co_await getInt(key);
                else v=co_await pass.global("StorageUtil","GetFloatValue",j.form(),String(key),0.f);
            }
            auto current=co_await read(attributes[0]);
            if(!current.IsString() || !psq::tattoo::sameTexture(current.GetString(),marker))co_return 0;
            if(!(co_await exclusive(marker)))co_return 0;
            co_await write(a,v);
        }
        // Keep receipts until every original value has been restored.
        co_await unset("UnsetIntValue",legacyActive?std::string(legacyActive):prefix+"_Active");
        if(inkIndex==2 || inkIndex==3){
            co_await unset("UnsetStringValue",prefix+"_InkPath");
            co_await unset("UnsetStringValue",prefix+"_InkNext");
        }
        for(const auto a:attributes){
            auto key=prefix+"_"+std::to_string(a.key);
            co_await unset("UnsetIntValue",key+"_Present");
            co_await unset(a.kind==Kind::texture?"UnsetStringValue":a.kind==Kind::color?"UnsetIntValue":"UnsetFloatValue",key);
        }
        co_return owned;
    }
    Task draw(bool show,String texture,int glow,float ratio,const String* expectedTexture=nullptr,bool verifiedActive=false,const char* area="Body",int slot=-1,bool confirmedPlayer=false){
        // PlayerSlot returns observed only after matching an active receipt
        // against the live texture. Consume it only in this guarded paint pass.
        bool active=verifiedActive || (co_await getInt(prefix+"_Active")).GetSInt()==1;
        if(!show){
            if(active){
                auto current=co_await read(attributes[0]);
                co_return co_await release(psq::tattoo::sameTexture(current.GetString(),texture),texture);
            }
            co_return 0;
        }
        inkNative::Entry entry(female,node);
        if(!active)co_await backup(entry);
        const bool prepared=(inkNative::legacy||inkNative::modern) && (co_await prepare(entry,active));
        bool changed=!active;
        // Recheck ownership after drawing any other region.
        const String* expected=expectedTexture?expectedTexture:(active?&texture:nullptr);
        // ConfirmPlayerSlot49 has checked the stored diffuse. Differences below
        // rechecks it before the style writes. New slots still need the full claim.
        int textureResult=0;
        if(!confirmedPlayer)
            textureResult=co_await update(attributes[0],Text(texture),expected,active && !expectedTexture,area,slot);
        if(textureResult<0){
            // Preserve the pre-write journal for interrupted VM calls, but
            // drop a rejected lease without restoring anything to the node.
            if(!active)co_await release(false);
            co_return -1;
        }
        changed|=textureResult!=0;
        if(active && !textureResult){
            // A rebuilt mesh can still be blank while the stored override
            // already equals the requested texture.
            auto live=co_await pass.global("NiOverride","GetNodePropertyString",j.ref(),false,String(node),9,0);
            if(EmptyTexture(live.GetString()))j.field("TattooPresentationNeedsApply").SetBool(true);
            else if(!psq::tattoo::sameTexture(live.GetString(),texture) &&
                    (!expectedTexture || !psq::tattoo::sameTexture(live.GetString(),*expectedTexture))) co_return -1;
        }
        TattooStyle49 style(j,glow,ratio,inkIndex);
        auto publish=[&]{
            if(pass.stampID==inkCycle.epoch.load()){
                if(inkV5Armed.load())inkPulse::flow::bind(prefix,node,texture.c_str(),style.opacity);
                else inkPulse::flow::drop(prefix);
            }
            if(!prepared)return;
            entry.energy=ratio;
            auto& v=entry.expected;
            v[0].String(texture.c_str());v[1].Int(style.tint);v[2].Float(style.opacity);
            v[3].Int(style.glow);v[4].Float(style.intensity);
            std::scoped_lock g(inkNative::mutex);
            if(pass.stampID==inkCycle.epoch.load()){inkNative::leases.insert_or_assign(prefix,entry);if(style.intensity>0)inkPulse::wakeDaily();}
        };
        // Compare the four independent overrides in one VM dispatch. The live
        // texture check remains separate from PSQ's saved ownership receipt.
        auto mask=co_await style.differences(pass,female,String(node),texture);
        const Value values[]={Color(style.tint),Amount(style.opacity),Color(style.glow),Amount(style.intensity)};
        if(!mask.IsInt() || mask.GetSInt()<0 || mask.GetSInt()>15){
            // An older or absent read helper may not recognize a normalized
            // path. Re-check ownership before falling back to direct reads.
            auto current=co_await read(attributes[0]);
            if(!current.IsString() || !psq::tattoo::sameTexture(current.GetString(),texture))co_return -1;
            for(unsigned i=0;i<4;++i){
                auto owner=co_await read(attributes[0]);
                if(!owner.IsString() || !psq::tattoo::sameTexture(owner.GetString(),texture))co_return -1;
                changed|=(co_await update(attributes[i+1],values[i]))>0;
            }
            publish();co_return changed;
        }
        for(unsigned i=0;i<4;++i)if(mask.GetSInt() & (1<<i)){
            auto owner=co_await read(attributes[0]);
            if(!owner.IsString() || !psq::tattoo::sameTexture(owner.GetString(),texture))co_return -1;
            PaintPass40::Scope phase(pass,PaintPhase40::write);
            co_await write(attributes[i+1],values[i]);
            changed=true;
        }
        publish();co_return changed;
    }
    // Only a positive match on both native layers may bypass the old VM probe.
    // A receipt alone is not evidence of current ownership. release() still
    // verifies exclusivity and rechecks ownership before each individual write.
    bool confirmedBuiltin18(String texture) {
        auto* actor=RE::PlayerCharacter::GetSingleton();
        if(!actor||j.actor!=actor||(!inkNative::legacy&&!inkNative::modern)||!pass.hasNode(node))return false;
        inkNative::Entry e(female,node);
        inkNative::Access a{actor,e,RE::BSFixedString(e.node)};
        if(a.hasSet())return false;
        auto stored=a.read(0);
        if(!psq::tattoo::sameTexture(stored.path,texture.c_str()))return false;
        return stored.matches(a.read(0,true));
    }
    Task drawBuiltin(bool show,String texture,int glow,float ratio,const char* area,int slot,String original){
        String previous=original;
        const bool variable=inkIndex==2 || inkIndex==3;
        const auto receipt=prefix+"_InkPath";
        const auto pending=prefix+"_InkNext";
        auto validPath=[&](String path){
            if(path.empty())return false;
            if(psq::tattoo::sameTexture(path,original))return true;
            for(int rank=2;rank<=10;++rank)
                if(psq::tattoo::sameTexture(path,InkRegionV5(inkIndex==3?1:3,rank)))return true;
            return false;
        };
        bool active=(co_await getInt(prefix+"_Active")).GetSInt()==1;
        const std::string region=area;
        int preferred=slot;
        if(active){
            auto savedNode=co_await getString(prefix+"_Node");
            int fallback=psq::tattoo::sameTexture(savedNode.GetString(),std::format("{} [Ovl0]",region))?0:preferred;
            slot=(co_await getInt(prefix+"_Slot",fallback)).GetSInt();
            node=std::format("{} [Ovl{}]",region,slot);
            // Older builtin layers always used the female override table.
            const bool oldFemale=psq::tattoo::receiptFemale((co_await getInt(prefix+"_Sex",1)).GetSInt());
            if(variable){
                const bool desiredSex=female;female=oldFemale;
                auto saved=co_await getString(receipt);
                if(saved.IsString() && validPath(String(saved.GetString())))previous=String(saved.GetString());
                auto live=co_await read(attributes[0]);
                if(!live.IsString())co_return -1;
                if(!psq::tattoo::sameTexture(live.GetString(),previous)){
                    auto next=co_await getString(pending);
                    if(next.IsString() && validPath(String(next.GetString())) && psq::tattoo::sameTexture(live.GetString(),next.GetString())){
                        previous=String(next.GetString());
                        co_await setString(receipt,previous);
                    }
                }
                female=desiredSex;
            }
            if(oldFemale!=female || !show){
                const bool desiredFemale=female;
                female=oldFemale;
                int released;
                if(confirmedBuiltin18(previous))released=co_await release(true,previous);
                else released=co_await draw(false,previous,glow,ratio);
                female=desiredFemale;
                if(!show)co_return released;
                active=false;
            }
        }
        if(!show)co_return 0;
        auto fn=region=="Body"?"GetNumBodyOverlays":region=="Hands"?"GetNumHandOverlays":region=="Feet"?"GetNumFeetOverlays":"GetNumFaceOverlays";
        const int limit=(co_await pass.global("NiOverride",fn)).GetSInt();
        if(region=="Body")pass.body.limit=limit;
        if(active && slot>=0 && slot<limit && !pass.hasNode(node)){
            if(region=="Body")pass.body.reject(slot,psq::tattoo::Rejection::missingNodes,node,"n/a");
            co_return -2;
        }
        if(active){
        auto current=co_await read(attributes[0]);
        if(slot<0 || slot>=limit || !psq::tattoo::sameTexture(current.GetString(),previous)){
            // Another writer acquired the slot. Dispose only of PSQ's receipt.
            co_await release(psq::tattoo::sameTexture(current.GetString(),previous),previous);
            active=false;
        }
        if(active && !(co_await exclusive(previous))){
            co_await release(false);
            active=false;
        }
        if(active){
            if(!variable || psq::tattoo::sameTexture(previous,texture))
                co_return co_await draw(true,texture,glow,ratio,&texture,true);
            co_await setString(pending,texture);
            int changed=co_await draw(true,texture,glow,ratio,&previous,true);
            if(changed>=0){
                co_await setString(receipt,texture);
                co_await unset("UnsetStringValue",pending);
            }
            co_return changed;
        }
        }
        bool missing=false,found=false;
        for(int i=limit;i>0;){
            slot=--i;
            node=std::format("{} [Ovl{}]",region,slot);
            if(!pass.hasNode(node)){missing=true;if(region=="Body")pass.body.reject(slot,psq::tattoo::Rejection::missingNodes,node,"n/a");if(j.diagnostics)transformCaller::Report(std::format("[PSQ-TATTOO] {} slot={} missingNode",area,slot));continue;}
            
            if(co_await freeSlot(area,slot)){found=true;break;}
        }
        if(!found)co_return missing?-2:-3;
        co_await setInt(prefix+"_Slot",slot);
        co_await setString(prefix+"_Node",String(node));
        co_await setInt(prefix+"_Sex",psq::tattoo::receiptSex(female));
        if(variable){
            co_await unset("UnsetStringValue",pending);
            co_await setString(receipt,texture);
        }
        const String empty;
        co_return co_await draw(true,texture,glow,ratio,&empty,false,area,slot);
    }
};
bool EmptyTexture(String v){
    return psq::tattoo::availableTexture(v,psq::tattoo::configuredBlank());
}
Task PlayerSlot(Job& j,PaintPass40& pass,bool show,bool reserveFive,bool female,std::string& node,String& committed,String& observed){
    Overlay layer{{j,pass},"Body [Ovl6]","PSQ_DragonbornTattoo",true};
    if((co_await layer.getInt("PSQ_DragonbornTattoo_Active")).GetSInt()==1){
        auto old=co_await layer.read(attributes[0]);
        co_await layer.release(OwnsTattooTexture(nullptr,old.GetString()),String(old.GetString()));
    }
    layer.prefix="PSQ_PlayerTattoo";
    auto stored=co_await layer.getString("PSQ_PlayerTattoo_Node");
    layer.node=stored.GetString();
    int limit=show?(co_await pass.global("NiOverride","GetNumBodyOverlays")).GetSInt():0;
    if(show){pass.body={};pass.body.limit=limit;}
    if(layer.node.empty() && pass.repair){
        const int s=(co_await layer.getInt("PSQ_PlayerTattoo_Slot",-1)).GetSInt();
        if(s>=0 && s<1024)layer.node=std::format("Body [Ovl{}]",s);
    }
    if(!layer.node.empty()){
        int slot=(co_await layer.getInt("PSQ_PlayerTattoo_Slot",psq::tattoo::fallbackPlayerSlot(layer.node))).GetSInt();
        layer.female=psq::tattoo::receiptFemale((co_await layer.getInt("PSQ_PlayerTattoo_Female",0)).GetSInt());
        bool active=(co_await layer.getInt("PSQ_PlayerTattoo_Active")).GetSInt()==1;
        if(active && psq::tattoo::overlaySlot(layer.node,"Body")>=0){
            bool same=show && layer.female==female && slot>=0 && slot<limit && (slot!=5 || !reserveFive) &&
                      layer.node==std::format("Body [Ovl{}]",slot);
            auto saved=co_await layer.getString("PSQ_PlayerTattoo_Texture");
            auto live=co_await layer.read(attributes[0]);
            bool owned=!saved.GetString().empty() && psq::tattoo::sameTexture(live.GetString(),saved.GetString());
            if(!owned){
                // A save may fall between writing the texture and committing
                // its receipt. Recognize only the exact recorded replacement.
                auto pending=co_await layer.getString("PSQ_PlayerTattoo_PendingTexture");
                owned=!pending.GetString().empty() && psq::tattoo::sameTexture(live.GetString(),pending.GetString());
                if(same && owned){
                    // Commit the observed pending change before a different new
                    // selection can replace the journal entry.
                    saved=pending;
                    co_await layer.setString("PSQ_PlayerTattoo_Texture",String(saved.GetString()));
                }
            }
            if(owned && !(co_await layer.exclusive(String(live.GetString()))))owned=false;
            if(same && owned){
                if(!pass.hasNode(layer.node)){pass.missingPlayerNode=true;pass.body.reject(slot,psq::tattoo::Rejection::missingNodes,layer.node,"n/a");co_return 0;} // Covered gear does not revoke ownership.
                node=layer.node;committed=String(saved.GetString());observed=String(live.GetString());co_return 1;}
            co_await layer.release(owned,String(live.GetString()));
        }
    }
    // With no recorded slot these fields are inert. Forced refresh and
    // invalidated/load passes also clean partial receipts from old saves.
    if(!layer.node.empty() || (!show && (j.option || !j.flag("TattooPresentationValid")))){
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        co_await layer.unset("UnsetStringValue","PSQ_PlayerTattoo_Node");
        co_await layer.unset("UnsetStringValue","PSQ_PlayerTattoo_Texture");
        co_await layer.unset("UnsetStringValue","PSQ_PlayerTattoo_PendingTexture");
        co_await layer.unset("UnsetIntValue","PSQ_PlayerTattoo_Female");
        co_await layer.unset("UnsetIntValue","PSQ_PlayerTattoo_Slot");
    }
    layer.female=female;
    for(int next=limit;next>0;){
        const int i=--next;
        if(i==5 && reserveFive)continue;
        layer.node=std::format("Body [Ovl{}]",i);
        if(!pass.hasNode(layer.node)){pass.missingPlayerNode=true;pass.body.reject(i,psq::tattoo::Rejection::missingNodes,layer.node,"n/a");if(j.diagnostics)transformCaller::Report(std::format("[PSQ-TATTOO] Body slot={} missingNode",i));continue;}
        if(!(co_await layer.freeSlot("Body",i)))continue;
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        co_await layer.setString("PSQ_PlayerTattoo_Node",String(layer.node));
        co_await layer.setInt("PSQ_PlayerTattoo_Slot",i);
        co_await layer.setInt("PSQ_PlayerTattoo_Female",psq::tattoo::receiptSex(female));
        co_await layer.unset("UnsetIntValue","PSQ_PlayerTattoo_Deferred");
        j.field("TattooPresentationNeedsApply").SetBool(true);
        pass.newPlayerSlot=i;node=layer.node;co_return 1;
    }
    if(show){
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        co_await layer.setInt("PSQ_PlayerTattoo_Deferred",1);
    }
    co_return 0;
}
void Invalidate(Job& j){
    auto& rev=j.field("TattooPresentationRevision");
    rev.SetSInt(static_cast<int>(static_cast<unsigned>(rev.GetSInt())+1));
    j.field("TattooPresentationValid").SetBool(false);
    j.field("TattooPresentationNeedsApply").SetBool(true);
    if(!inkCycle.pending(inkCycle.epoch.load()))j.field("TattooPresentationKey").SetString("");
}
static bool hasPaintDDS(const char* file){
    return file && *file && external33::InstalledResource((std::string("Data/textures/")+file).c_str());
}
// Keep writes independent of the cache path. The parent owns all references
// for the lifetime of this nested task, including on cancellation.
Task PaintLayersB02(Job& j,PaintPass40& pass,bool confirmed,bool builtin,bool selected,bool female,
                    int mask,int glow,String texture,int v5Rank,bool& missingAsset,std::string& node,
                    String& committed,String& observed,bool& ready){
    Overlay legacy{{j,pass},"Body [Ovl5]","PSQ_DefaultTattoo",true};
    // ConfirmPlayerSlot49 also rejects both legacy receipts and uncommitted writes.
    if(!confirmed && (co_await legacy.getInt("PSQ_DefaultTattooActive")).GetSInt()==1){
        auto current=co_await legacy.read(attributes[0]);
        co_await legacy.release(OwnsTattooTexture(nullptr,String(current.GetString())),String(current.GetString()),"PSQ_DefaultTattooActive");
    }
    constexpr const char* nodes[]{"Body [Ovl5]","Hands [Ovl2]","Feet [Ovl2]","Face [Ovl2]"};
    constexpr const char* prefixes[]{"PSQ_BuiltinBody","PSQ_BuiltinHands","PSQ_BuiltinFeet","PSQ_BuiltinFace"};
    constexpr const char* textures[]{"PSQ\\Overlays\\body_0.dds","PSQ\\Overlays\\hand_0.dds","PSQ\\Overlays\\feet_0.dds","PSQ\\Overlays\\face_0.dds"};
    constexpr const char* areas[]{"Body","Hands","Feet","Face"};
    constexpr int slots[]{5,2,2,2};
    bool changed=false;
    // Old saves can still own any one of these nodes. Read all four receipts
    // in one provider dispatch when the builtin set is off, including on UBE.
    int releaseMask=15;
    if(!builtin){
        // SKEE controls live overrides, not persisted receipt ownership.
        // Never infer an empty receipt from an unloaded / hidden node.
        if(inkNative::legacy||inkNative::modern){
            TideBatch flags;
            for(auto key:{"PSQ_BuiltinBody_Active","PSQ_BuiltinHands_Active","PSQ_BuiltinFeet_Active","PSQ_BuiltinFace_Active"})
                flags.add(pass.storageInt18(key,0));
            auto read=flags.issue(j);co_await read;
            if(!j.current())co_return -1;
            if(flags.ok())for(unsigned i=0;i<4;++i)
                if(flags[i].IsInt()&&flags[i].GetSInt()!=1)releaseMask&=~(1<<i);
        }else{
            auto receipts=co_await pass.reader("BuiltinReceipts",j.form());
            if(receipts.IsInt() && receipts.GetSInt()>=0 && receipts.GetSInt()<=15)
                releaseMask=receipts.GetSInt();
        }
    }
    bool reserveFive=false;
    for(int i=0;i<4;++i){
        if(!(releaseMask & (1<<i)))continue;
        bool use=builtin && (mask&(1<<i));
        const std::string path=use && v5Rank?InkRegionV5(i,v5Rank):std::string(textures[i]);
        if(use&&!hasPaintDDS(path.c_str())){missingAsset=true;use=false;}
        Overlay region{{j,pass},nodes[i],prefixes[i],female,scarlet::receiptToRegion[i]};
        const int result=co_await region.drawBuiltin(use,String(path),glow,j.ratio,areas[i],slots[i],String(textures[i]));
        if(use && result>=0){if(!pass.activeNodes.empty())pass.activeNodes+=", ";pass.activeNodes+=region.node;}
        if(i==0 && use)reserveFive=region.node=="Body [Ovl5]" && result!=-3;
        pass.regions.record(i,result);
        changed |= result>0;
    }
    if(confirmed){
        Overlay verified{{j,pass},node,"PSQ_PlayerTattoo",female};
        if(!(co_await verified.exclusive(texture))){
            confirmed=false;node.clear();committed=String();observed=String();
        }
    }
    if(!confirmed)co_await PlayerSlot(j,pass,selected,reserveFive,female,node,committed,observed);
    ready=!selected || !node.empty();

    if(selected && ready){
        Overlay player{{j,pass},node,"PSQ_PlayerTattoo",female};
        // An existing committed receipt already protects the same path across
        // a save. A new path must be journalled before changing the provider.
        const bool changingReceipt=committed.empty() || !psq::tattoo::sameTexture(committed,texture);
        if(changingReceipt){
            PaintPass40::Scope phase(pass,PaintPhase40::write);
            co_await player.setString("PSQ_PlayerTattoo_PendingTexture",texture);
        }
        int playerResult=co_await player.draw(true,texture,glow,j.ratio,&observed,!observed.empty(),"Body",pass.newPlayerSlot,confirmed && !builtin && releaseMask==0);
        ready=playerResult>=0;
        if(ready){
            if(!pass.activeNodes.empty())pass.activeNodes+=", ";
            pass.activeNodes+=node;
        }else pass.regions.record(4,playerResult);
        changed|=playerResult>0;
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        if(ready && changingReceipt)co_await player.setString("PSQ_PlayerTattoo_Texture",texture);
        if(ready && (!confirmed || changingReceipt))
            co_await player.unset("UnsetStringValue","PSQ_PlayerTattoo_PendingTexture");
    }
    if(changed || j.flag("TattooPresentationNeedsApply")){
        PaintPass40::Scope phase(pass,PaintPhase40::apply);
        co_await pass.global("NiOverride","ApplyNodeOverrides",j.ref());
    }
    co_return 1;
}
static unsigned finishPaintB02(PaintPass40& pass,bool builtin,bool selected,bool succubus,bool missingAsset,bool& ready){
    pass.selectedMissing=selected && !ready;
    ready=ready && pass.regions.complete() && !missingAsset;
    pass.validate();
    unsigned retryMs=0;
    {std::scoped_lock guard(jobsLock);
     if(pass.mountToken==mountRetry.generation){
        bool missing=pass.regions.missingNodes || (pass.selectedMissing && pass.missingPlayerNode);
        tattooStatus=!pass.visible?"Hidden":!succubus?"Inactive":missingAsset?"Changed":missing?"Covered":pass.regions.failedDraws?"Changed":!ready?"Full":(!builtin&&!selected)?"Inactive":"Active";
        tattooNodes=pass.activeNodes;
        // Do not present a failed hand/face/foot allocation as body exhaustion.
        bodySlotLimit=(pass.selectedMissing || (pass.regions.unavailableSlots&1u))?pass.body.limit:-1;
        if(!ready){
            auto summary=std::format("{} selectedMissing={} regionMissing={} regionFull={} regionFailed={}",pass.body.summary(),
                pass.selectedMissing,pass.regions.missingNodes,pass.regions.unavailableSlots,pass.regions.failedDraws);
            if(missingAsset)summary+=" missing PSQ overlay texture";
            if(psq::tattoo::newFailure(lastTattooFailure,summary))SKSE::log::warn("[PSQ-TATTOO] slot search failed: {}",summary);
        }else lastTattooFailure.clear();
        if(ready)mountRetry.cancel();
        else if(!missingAsset && !pass.regions.failedDraws){
            // RaceMenu may already have registered overlays while geometry
            // and ownership are still changing. Never clear them to make room.
            const bool unresolved=missing || pass.selectedMissing || pass.regions.unavailableSlots;
            retryMs=mountRetry.delay(pass.added || pass.repair || pass.j.option,unresolved);
        }
     }}
    return retryMs;
}
// Restore an interrupted B04 ledger only with a complete, independently saved
// presentation stamp. Never infer ownership from a filename, colour or slot alone.
Task RecoverInk(Job& j,PaintPass40& pass,bool female){
    const String key(j.field("TattooPresentationKey").GetString());
    const auto a=psq::tattoo::stamp(key.c_str());
    if(a.slot<0 || a.female!=female)co_return 0;
    // BSFixedString passes view.data() to a C-string constructor. Terminate
    // both slices, otherwise the trailing style/sex fields become part of the name.
    const String texture{std::string(a.texture)},label{std::string(a.node)};
    if(!OwnsTattooTexture(nullptr,texture))co_return 0;
    Overlay old{{j,pass},std::string(a.node),"PSQ_PlayerTattoo",female};
    auto stored=co_await old.getString("PSQ_PlayerTattoo_Node");
    TideBatch ink18;
    for(auto key:{"PSQ_PlayerTattoo_Active","PSQ_PlayerTattoo_Slot","PSQ_PlayerTattoo_Female"})
        ink18.add(pass.storageInt18(key,ink18.calls.size()==1?-1:0));
    auto requests18=ink18.issue(j);
    co_await requests18;
    if(!j.current()||!ink18.ok()||!ink18[0].IsInt()||!ink18[1].IsInt()||!ink18[2].IsInt())co_return 0;
    const auto& active=ink18[0];const auto& slot=ink18[1];const auto& sex=ink18[2];
    if(!stored.GetString().empty() && stored.GetString()!=label)co_return 0;
    if(slot.GetSInt()!=-1 && slot.GetSInt()!=a.slot)co_return 0;
    if(sex.GetSInt() && sex.GetSInt()!=psq::tattoo::receiptSex(female))co_return 0;
    const auto saved=co_await old.getString("PSQ_PlayerTattoo_Texture");
    if(active.GetSInt()==1 && !stored.GetString().empty() && !saved.GetString().empty() &&
       slot.GetSInt()==a.slot && sex.GetSInt())co_return 0;
    if(!saved.GetString().empty() && !psq::tattoo::sameTexture(saved.GetString(),texture))co_return 0;
    auto pending=co_await old.getString("PSQ_PlayerTattoo_PendingTexture");
    if(!pending.GetString().empty() && !psq::tattoo::sameTexture(pending.GetString(),texture))co_return 0;
    const int limit=(co_await pass.global("NiOverride","GetNumBodyOverlays")).GetSInt();
    if(a.slot>=limit)co_return 0;
    const auto diff=co_await pass.reader("Differences",j.ref(),female,label,texture,a.tint,a.opacity,a.glow,a.intensity);
    if(!diff.IsInt() || diff.GetSInt()!=0)co_return 0;
    const bool free=co_await old.exclusive(texture);
    if(!psq::tattoo::recoverable(a,limit,female,true,true,free))co_return 0;
    co_await old.setString("PSQ_PlayerTattoo_Node",label);
    co_await old.setInt("PSQ_PlayerTattoo_Slot",a.slot);
    co_await old.setInt("PSQ_PlayerTattoo_Female",psq::tattoo::receiptSex(female));
    co_await old.setString("PSQ_PlayerTattoo_Texture",texture);
    co_await old.setInt("PSQ_PlayerTattoo_Active",1);
    SKSE::log::info("[PSQ-TATTOO] recovered B04 stamp slot={}",a.slot);
    co_return 1;
}
Task PaintFrame40(Job& j,PaintPass40& pass){
    const int revision=pass.revision;
    int glow=j.integer("TattooGlowMode");
    if(glow<0 || glow>2){
        if(j.flag("EnableCustomTattooGlow"))glow=j.flag("PreserveTattooGlowColor")?1:2;
        else if(j.flag("EnableBodyPaintGlowTintChangeSatiation") || j.flag("EnableBodyPaintGlowAlphaChangeSatiation")){
            glow=2;j.field("CustomTattooGlowColor").SetSInt(j.integer("BPGTintColorStart"));
        }else glow=0;
        j.field("TattooGlowMode").SetSInt(glow);
        j.field("EnableCustomTattooGlow").SetBool(glow!=0);
        j.field("PreserveTattooGlowColor").SetBool(glow==1);
    }
    auto* status=j.prop<RE::TESGlobal>("PlayerIsSuccubus");
    auto* rank=j.prop<RE::TESGlobal>("SuccubusRank");
    if(!status || !rank || !std::isfinite(rank->value) || !std::isfinite(status->value) || !std::isfinite(j.ratio))co_return 1;
    const int level=static_cast<int>(std::clamp(rank->value,1.f,10.f));
    bool succubus=status->value>=1.f && status->value<2.f;
    const int family = IsUBEActor(nullptr,j.actor);
    bool ube = family == 1;
    if (family < 0) ube = (co_await pass.global("psqracecompatibility","IsUBEActor",j.actor)).GetBool();
    auto* base = j.actor->GetActorBase();
    if (!base || j.actor->extraList.GetByType<RE::ExtraLeveledCreature>())
        base = (co_await pass.engine(j.actor,"Actor","GetLeveledActorBase")).Unpack<RE::TESNPC*>();
    if(!base)co_return 1;
    bool female=static_cast<int>(base->GetSex())==1;
    if(pass.repair)co_await RecoverInk(j,pass,female);
    const auto config=scarlet::get();
    int mask=config.validMask(j.flag("HenshinTattoo"));
    const int pattern=tattooVisibility42::effective(j.actor,j.integer("SuccubusTattooSelection"));
    const bool v5=pattern==psq::scarlet::inkV5 && j.flag("EnableDragonbornSuccubusTattoo");
    inkV5Armed.store(v5);
    if(v5)mask=ube||!female?0:psq::scarlet::inkMaskV5(level);
    auto [builtin,selected]=psq::tattoo::layers(pass.visible,succubus,ube,female,
        mask!=0,j.flag("EnableDragonbornSuccubusTattoo") && psq::scarlet::validMark(pattern));
    if(v5 && (ube||!female))selected=false;
    String texture(TattooCatalogPath(pattern,level,ube && selected));
    // Missing option assets must never replace live textures with the purple
    // placeholder. Release only the affected ownership receipts, retaining all
    // other independent regions and the saved selection.
    bool missingAsset=selected && !hasPaintDDS(texture.c_str());
    selected=selected && !missingAsset;
    if(!selected||!v5)inkPulse::flow::clear();
    auto feedback=[&](const std::string& label){
        if(!selected || missingAsset){inkPulse::reset();return;}
        inkPulse::observe(j,label,texture,pattern,level,config.effects!=0);
    };
    std::string node;
    String committed,observed;
    bool confirmed=false;
    int verifiedSlot=-1;
    auto signature=[&](const std::string& label){
        // Ignore changes to unused legacy channels, especially the delayed satiety tick.
        std::string abdomen;
        if(selected){
            TattooStyle49 applied(j,glow,j.ratio);
            abdomen=std::format("501|{}|{}|{}|{}|{}|{}|{}|{}",texture.c_str(),applied.tint,applied.opacity,
                applied.glow,applied.intensity,label,female,config.ink[0].active);
            if(!builtin && !mask)return abdomen;
        }
        float alpha=psq::tattoo::opacity(j.flag("EnableBodyPaintAlphaChangeSatiation"),j.ratio);
        auto paint=scarlet::sample(config.ink[0],j.ratio);
        return std::format("50:{}:{}:{}:{}:{}:{}|",mask,config.ink[0].active,paint.color,paint.alpha,paint.glow,paint.intensity)+std::format("22|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}",builtin,selected,texture.c_str(),glow,
            j.flag("EnableBodyPaintTintChangeSatiation"),j.flag("EnableBodyPaintAlphaChangeSatiation"),
            j.flag("EnableBodyPaintGlowTintChangeSatiation"),j.flag("EnableBodyPaintGlowAlphaChangeSatiation"),
            j.flag("EnableCustomTattooGlow"),j.flag("PreserveTattooGlowColor"),j.integer("BPTintCurrentColor"),
            j.integer("BPGTintCurrentColor"),j.field("BPGCurrentAlpha").GetFloat(),alpha,label,female)+(selected?"|"+abdomen:"");
    };
    if(builtin || selected){
        if(!TattooGradient(nullptr,j.quest,j.ratio))co_return 1;
        if(!pass.repair && selected && !j.option && (!builtin || (j.flag("TattooPresentationValid") && !j.flag("TattooPresentationNeedsApply"))) &&
           !j.flag("AppearanceRecoveryPending") && !j.flag("AppearanceRecoveryInProgress")){
            // Never use this shortcut to acquire, release or modify an overlay.
            // Builtin sets span multiple nodes and always use the normal binding path.
            const auto recent=lastPlayerReceipt();
            auto rootID=reinterpret_cast<std::uintptr_t>(pass.root.get());
            const auto raceID=j.actor->GetRace()?j.actor->GetRace()->GetFormID():0;
            if(!builtin && j.flag("TattooPresentationValid") && !j.flag("TattooPresentationNeedsApply") &&
               recent.slot>=0 && recent.root==rootID &&
               recent.owner==j.owner && recent.epoch==j.epoch && recent.revision==pass.revision &&
               recent.actor==j.actor->GetFormID() && recent.race==raceID && raceID &&
               PaintPass40::Clock::now()-recent.verified < std::chrono::seconds(30) &&
               j.field("TattooPresentationKey").GetString()==String(signature(recent.node))){
                auto geometry=[&] {return reinterpret_cast<std::uintptr_t>(pass.root->GetObjectByName(String(recent.node)));};
                ++pass.nodes;
                if(geometry()==recent.geometry){
                    TattooStyle49 style(j,glow,j.ratio);
                    auto visible=co_await pass.reader("VisiblePlayerMatches49",j.ref(),female,String(recent.node),
                        recent.slot,texture,style.tint,style.opacity,style.glow,style.intensity);
                    if(visible.IsBool() && visible.GetBool() && geometry()==recent.geometry){
                        if(pass.cacheHit(recent.node))feedback(recent.node);
                        pass.receipt49="current-model";co_return 1;
                    }
                }
            }
            auto slot=co_await pass.reader("ConfirmPlayerSlot49",j.ref(),female,texture);
            if(slot.IsInt() && slot.GetSInt()>=0 && (!builtin || !(mask&1) || slot.GetSInt()!=5)){
                auto candidate=std::format("Body [Ovl{}]",slot.GetSInt());
                if(pass.hasNode(candidate)){
                    node=std::move(candidate);committed=observed=texture;confirmed=true;verifiedSlot=slot.GetSInt();
                }
            }
            pass.receipt49=confirmed?"verified":"fallback";
        }
        if(!confirmed && !(co_await pass.global("NiOverride","HasOverlays",j.ref())).GetBool()){
            PaintPass40::Scope phase(pass,PaintPhase40::write);
            pass.added=true;
            co_await pass.global("NiOverride","AddOverlays",j.ref());
            j.field("TattooPresentationNeedsApply").SetBool(true);
        }
    }
    bool ready=!selected || !node.empty();
    auto key=signature(node);
    auto remember=[&] {
        if(!confirmed || builtin || !j.actor->GetRace())return;
        auto* geometry=pass.root->GetObjectByName(String(node));
        if(geometry){
            std::scoped_lock g(inkNative::mutex);
            if(pass.stampID!=inkCycle.epoch.load())return;
            playerPaint49={j.owner,j.epoch,pass.revision,verifiedSlot,j.actor->GetFormID(),j.actor->GetRace()->GetFormID(),
            reinterpret_cast<std::uintptr_t>(pass.root.get()),reinterpret_cast<std::uintptr_t>(geometry),node,PaintPass40::Clock::now()};}
    };
    const auto prior=lastPlayerReceipt();
    if(!pass.repair && !missingAsset && !builtin && !j.option && ready && (!selected || (confirmed && psq::tattoo::sameTexture(observed,texture))) && !j.flag("TattooPresentationNeedsApply") && j.flag("TattooPresentationValid") &&
       (j.field("TattooPresentationKey").GetString()==String(key) ||
        (psq::tattoo::coalesce(j.backgroundPaint,selected,confirmed,mask,pass.newPlayerSlot) &&
          std::string_view(j.field("TattooPresentationKey").GetString()).starts_with("501|") &&
          prior.owner==j.owner && prior.epoch==j.epoch && prior.revision==pass.revision &&
          prior.slot==verifiedSlot && prior.node==node &&
          prior.root==reinterpret_cast<std::uintptr_t>(pass.root.get())))){
        if(!selected){std::scoped_lock guard(jobsLock);tattooStatus=pass.visible?"Inactive":"Hidden";tattooNodes.clear();pass.cached=true;co_return 1;}
        // Other overlay users may have changed color/opacity without changing the texture.
        TattooStyle49 style(j,glow,j.ratio);
        auto visible=co_await pass.reader("VisiblePlayerMatches49",j.ref(),female,String(node),verifiedSlot,
            texture,style.tint,style.opacity,style.glow,style.intensity);
        if(visible.IsBool() && visible.GetBool()){if(pass.cacheHit(node)){
            j.field("TattooPresentationKey").SetString(String(key));remember();feedback(node);
        }co_return 1;}
    }
    co_await PaintLayersB02(j,pass,confirmed,builtin,selected,female,mask,glow,texture,v5?level:0,missingAsset,node,committed,observed,ready);
    const auto retryMs=finishPaintB02(pass,builtin,selected,succubus,missingAsset,ready);
    if(ready)key=signature(node);
    if(ready){
        j.field("TattooPresentationKey").SetString(String(key));
        j.field("TattooPresentationValid").SetBool(true);
        j.field("TattooPresentationNeedsApply").SetBool(false);
        inkCycle.finish(pass.stampID);
        remember();
        feedback(node);
    }else{
        // Successful regions already applied. Keep ownership receipts for those
        // regions and leave a single request for the next model/settings event.
        j.field("TattooPresentationKey").SetString("");
        j.field("TattooPresentationValid").SetBool(false);
        j.field("TattooPresentationNeedsApply").SetBool(false);
        DeferAfterTattooDraw(j.quest->GetFormID(),pass.startedBeforeEvent);
        if(retryMs)RetryMount(j.quest->GetFormID(),retryMs,pass.mountToken);
    }
    co_return ready ? 1 : 0;
}
Task Paint(Job& j){
    inkPulse::stop();
    if(!j.actor||!j.quest||!j.q)co_return 1;
    if(((external33::PluginVersion(nullptr,"skee")<0) && (external33::PluginVersion(nullptr,"nioverride")<0))){
        inkPulse::reset();Invalidate(j);co_return 1;
    }
    if(!j.actor->Is3DLoaded()){
        {std::scoped_lock guard(jobsLock);mountRetry.cancel();tattooStatus="Covered";tattooNodes.clear();}
        Invalidate(j);
        DeferTattooPaint(j.quest->GetFormID());
        co_return 1;
    }
    // Use the regular ownership-aware release path, even if a previous save cached its overlay.
    if(psq::scarlet::retireOldMark(j) || j.option){Invalidate(j);std::scoped_lock guard(jobsLock);mountRetry.cancel();}
    PaintPass40 pass(j);
    if(pass.editing)co_return 1;
    int result;
    try {
        pass.validate();
        result=co_await PaintFrame40(j,pass);
    }catch(const PaintInvalidated40&){
        Invalidate(j);
        DeferAfterTattooDraw(j.quest->GetFormID(),pass.startedBeforeEvent);
        pass.report(0);
        co_return 1;
    }
    if(pass.cached){std::scoped_lock guard(jobsLock);if(pass.mountToken==mountRetry.generation)mountRetry.cancel();}
    pass.report(result);
    co_return result==0 ? 1 : result; // A deferred cosmetic never aborts transformation.
}
}
