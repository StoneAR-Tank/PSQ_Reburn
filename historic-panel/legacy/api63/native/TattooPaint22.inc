namespace appearance22 {
enum class Kind { texture, color, amount };
struct Attribute {int key,index;Kind kind;};
constexpr Attribute attributes[]={{9,0,Kind::texture},{7,-1,Kind::color},{8,-1,Kind::amount},{0,-1,Kind::color},{1,-1,Kind::amount}};
Value Text(String v){Value r;r.SetString(v);return r;}
Value Color(int v){Value r;r.SetSInt(v);return r;}
Value Amount(float v){Value r;r.SetFloat(v);return r;}
bool Same(const Value& a,const Value& b,Kind kind){
    if(kind==Kind::texture)return String(a.GetString())==String(b.GetString());
    if(kind==Kind::color)return a.GetSInt()==b.GetSInt();
    return a.GetFloat()==b.GetFloat();
}
// A paint pass may span several VM replies. The object is held only for this
// pass, and never reused as a receipt after a load, rebuild or settings change.
enum class PaintPhase40 : unsigned { check, backup, write, apply };
struct PaintInvalidated40 {};
struct PaintPass40 {
    using Clock = std::chrono::steady_clock;
    Job& j;
    RE::NiPointer<RE::NiAVObject> root;
    int revision;
    PaintPhase40 phase{PaintPhase40::check};
    Clock::time_point since{};
    std::array<double,4> elapsed{};
    std::array<unsigned,4> calls{};
    unsigned nodes{};
    bool cached{};
    const char* receipt49{"full"};

    explicit PaintPass40(Job& job) : j(job), root(job.actor->Get3D(false)),
        revision(job.integer("TattooPresentationRevision")) {
        if(j.diagnostics)since=Clock::now();
    }
    void validate() const {
        if(!root || j.actor->Get3D(false)!=root.get() ||
           j.integer("TattooPresentationRevision")!=revision)throw PaintInvalidated40{};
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
    template<class... A> Request engine(A&&... args) {
        return {*this,j.engine(std::forward<A>(args)...)};
    }
    void report(int result) {
        if(!j.diagnostics)return;
        switchTo(phase);
        transformCaller::Report(std::format("[PSQ-PERF] tattoo.paint40 owner={} epoch={} result={} cached={} nodeChecks={} checkMs={:.1f} backupMs={:.1f} writeMs={:.1f} applyMs={:.1f} checkCalls={} backupCalls={} writeCalls={} applyCalls={} receipt49={}",
            j.owner,j.epoch,result,cached,nodes,elapsed[0],elapsed[1],elapsed[2],elapsed[3],calls[0],calls[1],calls[2],calls[3],receipt49));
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
    TattooStyle49(Job& j,int mode,float ratio){
        const bool custom=j.flag("EnableCustomTattooGlow");
        const bool tinted=j.flag("EnableBodyPaintTintChangeSatiation") && !(custom && j.flag("PreserveTattooGlowColor"));
        tint=tinted?j.integer("BPTintCurrentColor"):-1;
        opacity=j.flag("EnableBodyPaintAlphaChangeSatiation")?ratio:1.f;
        glow=mode && (custom || j.flag("EnableBodyPaintGlowTintChangeSatiation"))?j.integer("BPGTintCurrentColor"):0;
        intensity=mode && (custom || j.flag("EnableBodyPaintGlowAlphaChangeSatiation"))?j.field("BPGCurrentAlpha").GetFloat():0.f;
    }
    PaintPass40::Request differences(PaintPass40& pass,bool female,String node,String texture) const {
        return pass.global("PSQPaintReads44","Differences",pass.j.ref(),female,node,texture,tint,opacity,glow,intensity);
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
struct Overlay : PaintData {
    std::string node,prefix;
    bool female;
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
    Task update(Attribute a,Value desired,const String* expectedTexture=nullptr,bool allowMissing=false){
        // A different value needs a write regardless of presence. A matching
        // provider default still needs an explicit override if the key is absent.
        auto old=co_await read(a);
        if(expectedTexture){
            String live(old.GetString());
            if(expectedTexture->empty() || (allowMissing && EmptyTexture(live))){
                if(!EmptyTexture(live))co_return -1;
                auto material=co_await pass.global("NiOverride","GetNodePropertyString",j.ref(),false,String(node),9,0);
                if(!EmptyTexture(material.GetString()) && String(material.GetString())!=*expectedTexture)co_return -1;
            }else if(live!=*expectedTexture)co_return -1;
        }
        if(Same(old,desired,a.kind) && (co_await has(a)).GetBool())co_return 0;
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        co_await write(a,desired);
        co_return 1;
    }
    Task backup(){
        PaintPass40::Scope phase(pass,PaintPhase40::backup);
        for(const auto a:attributes){
            auto key=prefix+"_"+std::to_string(a.key);
            bool present=(co_await has(a)).GetBool();
            co_await setInt(key+"_Present",present);
            if(!present)continue;
            auto v=co_await read(a);
            if(a.kind==Kind::texture)co_await setString(key,v.GetString());
            else if(a.kind==Kind::color)co_await setInt(key,v.GetSInt());
            else co_await pass.global("StorageUtil","SetFloatValue",j.form(),String(key),v.GetFloat());
        }
        co_await setInt(prefix+"_Active",1);
        co_return 1;
    }
    Task release(bool owned,const char* legacyActive=nullptr){
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        if(owned)for(const auto a:attributes){
            auto key=prefix+"_"+std::to_string(a.key);
            auto v=a.kind==Kind::texture?Text("Actors\\Character\\slavetats\\blank.dds"):
                a.kind==Kind::color?Color(a.key==7?-1:0):Amount(0);
            if((co_await getInt(key+"_Present")).GetSInt()==1){
                if(a.kind==Kind::texture)v=co_await getString(key);
                else if(a.kind==Kind::color)v=co_await getInt(key);
                else v=co_await pass.global("StorageUtil","GetFloatValue",j.form(),String(key),0.f);
            }
            co_await write(a,v);
        }
        // Keep receipts until every original value has been restored.
        co_await unset("UnsetIntValue",legacyActive?std::string(legacyActive):prefix+"_Active");
        for(const auto a:attributes){
            auto key=prefix+"_"+std::to_string(a.key);
            co_await unset("UnsetIntValue",key+"_Present");
            co_await unset(a.kind==Kind::texture?"UnsetStringValue":a.kind==Kind::color?"UnsetIntValue":"UnsetFloatValue",key);
        }
        if(owned)j.field("TattooPresentationNeedsApply").SetBool(true);
        co_return owned;
    }
    Task draw(bool show,String texture,int glow,float ratio,const String* expectedTexture=nullptr,bool verifiedActive=false){
        // PlayerSlot returns observed only after matching an active receipt
        // against the live texture. Consume it only in this guarded paint pass.
        bool active=verifiedActive || (co_await getInt(prefix+"_Active")).GetSInt()==1;
        if(!show){
            if(active){
                auto current=co_await read(attributes[0]);
                co_return co_await release(String(current.GetString())==texture);
            }
            co_return 0;
        }
        if(!active)co_await backup();
        bool changed=!active;
        // The player slot may have been claimed while another region was
        // drawing. A builtin slot with an active receipt must still be ours.
        const String* expected=expectedTexture?expectedTexture:(active?&texture:nullptr);
        int textureResult=co_await update(attributes[0],Text(texture),expected,active && !expectedTexture);
        if(textureResult<0)co_return -1;
        changed|=textureResult!=0;
        TattooStyle49 style(j,glow,ratio);
        // Compare the four independent overrides in one VM dispatch. The live
        // texture check remains separate from PSQ's saved ownership receipt.
        auto mask=co_await style.differences(pass,female,String(node),texture);
        if(!mask.IsInt() || mask.GetSInt()<0 || mask.GetSInt()>15)co_return -1;
        const Value values[]={Color(style.tint),Amount(style.opacity),Color(style.glow),Amount(style.intensity)};
        for(unsigned i=0;i<4;++i)if(mask.GetSInt() & (1<<i)){
            PaintPass40::Scope phase(pass,PaintPhase40::write);
            co_await write(attributes[i+1],values[i]);
            changed=true;
        }
        co_return changed;
    }
};
bool EmptyTexture(String v){
    return v.empty() || v=="Actors\\Character\\Overlays\\Default.dds" || v=="textures\\Actors\\Character\\Overlays\\Default.dds" ||
           v=="Actors\\Character\\slavetats\\blank.dds" || v=="textures\\Actors\\Character\\slavetats\\blank.dds";
}
Task PlayerSlot(Job& j,PaintPass40& pass,bool show,bool ube,bool female,std::string& node,String& committed,String& observed){
    Overlay layer{{j,pass},"Body [Ovl6]","PSQ_DragonbornTattoo",true};
    if((co_await layer.getInt("PSQ_DragonbornTattoo_Active")).GetSInt()==1){
        auto old=co_await layer.read(attributes[0]);
        co_await layer.release(OwnsTattooTexture(nullptr,old.GetString()));
    }
    layer.prefix="PSQ_PlayerTattoo";
    auto stored=co_await layer.getString("PSQ_PlayerTattoo_Node");
    layer.node=stored.GetString();
    int limit=show?(co_await pass.global("NiOverride","GetNumBodyOverlays")).GetSInt():0;
    if(!layer.node.empty()){
        int slot=(co_await layer.getInt("PSQ_PlayerTattoo_Slot",-1)).GetSInt();
        layer.female=(co_await layer.getInt("PSQ_PlayerTattoo_Female",1)).GetSInt()==1;
        bool active=(co_await layer.getInt("PSQ_PlayerTattoo_Active")).GetSInt()==1;
        if(active){
            bool same=show && layer.female==female && slot>=0 && slot<limit && (slot!=5 || ube) &&
                      layer.node==std::format("Body [Ovl{}]",slot);
            if(same && !pass.hasNode(layer.node))co_return 0;
            auto saved=co_await layer.getString("PSQ_PlayerTattoo_Texture");
            auto live=co_await layer.read(attributes[0]);
            bool owned=!saved.GetString().empty() && String(live.GetString())==String(saved.GetString());
            if(!owned){
                // A save may fall between writing the texture and committing
                // its receipt. Recognize only the exact recorded replacement.
                auto pending=co_await layer.getString("PSQ_PlayerTattoo_PendingTexture");
                owned=!pending.GetString().empty() && String(live.GetString())==String(pending.GetString());
            }
            if(same && owned){node=layer.node;committed=String(saved.GetString());observed=String(live.GetString());co_return 1;}
            co_await layer.release(owned);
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
    for(int i=0;i<limit;++i){
        if(i==5 && !ube)continue;
        layer.node=std::format("Body [Ovl{}]",i);
        if(!pass.hasNode(layer.node))continue;
        auto saved=co_await layer.read(attributes[0]);
        if(!EmptyTexture(saved.GetString()))continue;
        auto live=co_await pass.global("NiOverride","GetNodePropertyString",j.ref(),false,String(layer.node),9,0);
        if(!EmptyTexture(live.GetString()))continue;
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        co_await layer.setString("PSQ_PlayerTattoo_Node",String(layer.node));
        co_await layer.setInt("PSQ_PlayerTattoo_Slot",i);
        co_await layer.setInt("PSQ_PlayerTattoo_Female",female);
        co_await layer.unset("UnsetIntValue","PSQ_PlayerTattoo_Deferred");
        j.field("TattooPresentationNeedsApply").SetBool(true);
        node=layer.node;co_return 1;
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
    j.field("TattooPresentationKey").SetString("");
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
    if(!status || !rank)co_return -1;
    bool succubus=static_cast<int>(status->value)==1;
    const int family = IsUBEActor(nullptr,j.actor);
    bool ube = family == 1;
    if (family < 0) ube = (co_await pass.global("psqracecompatibility","IsUBEActor",j.actor)).GetBool();
    auto* base = j.actor->GetActorBase();
    if (!base || j.actor->extraList.GetByType<RE::ExtraLeveledCreature>())
        base = (co_await pass.engine(j.actor,"Actor","GetLeveledActorBase")).Unpack<RE::TESNPC*>();
    if(!base)co_return -1;
    bool female=static_cast<int>(base->GetSex())==1;
    bool builtin=succubus && j.flag("HenshinTattoo") && !ube;
    bool selected=succubus && j.flag("EnableDragonbornSuccubusTattoo") && (!ube || female);
    String texture(TattooCatalogPath(j.integer("SuccubusTattooSelection"),static_cast<int>(rank->value),ube && selected));
    std::string node;
    String committed,observed;
    bool confirmed=false;
    int verifiedSlot=-1;
    auto signature=[&](const std::string& label){
        float alpha=j.flag("EnableBodyPaintAlphaChangeSatiation")?j.ratio:1.f;
        return std::format("22|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}",builtin,selected,texture.c_str(),glow,
            j.flag("EnableBodyPaintTintChangeSatiation"),j.flag("EnableBodyPaintAlphaChangeSatiation"),
            j.flag("EnableBodyPaintGlowTintChangeSatiation"),j.flag("EnableBodyPaintGlowAlphaChangeSatiation"),
            j.flag("EnableCustomTattooGlow"),j.flag("PreserveTattooGlowColor"),j.integer("BPTintCurrentColor"),
            j.integer("BPGTintCurrentColor"),j.field("BPGCurrentAlpha").GetFloat(),alpha,label,female);
    };
    if(builtin || selected){
        if(!TattooGradient(nullptr,j.quest,j.ratio))co_return -1;
        if(selected && !j.option && j.flag("TattooPresentationValid") && !j.flag("TattooPresentationNeedsApply") &&
           !j.flag("AppearanceRecoveryPending") && !j.flag("AppearanceRecoveryInProgress")){
            // Never use this shortcut to acquire, release or modify an overlay.
            // Builtin sets span multiple nodes and always use the normal binding path.
            const auto recent=playerPaint49;
            auto rootID=reinterpret_cast<std::uintptr_t>(pass.root.get());
            const auto raceID=j.actor->GetRace()?j.actor->GetRace()->GetFormID():0;
            if(!builtin && recent.slot>=0 && (ube || recent.slot!=5) && recent.root==rootID &&
               recent.owner==j.owner && recent.epoch==j.epoch && recent.revision==pass.revision &&
               recent.actor==j.actor->GetFormID() && recent.race==raceID && raceID &&
               PaintPass40::Clock::now()-recent.verified < std::chrono::seconds(30) &&
               j.field("TattooPresentationKey").GetString()==String(signature(recent.node))){
                auto geometry=[&] {return reinterpret_cast<std::uintptr_t>(pass.root->GetObjectByName(String(recent.node)));};
                ++pass.nodes;
                if(geometry()==recent.geometry){
                    TattooStyle49 style(j,glow,j.ratio);
                    auto visible=co_await pass.global("PSQPaintReads44","VisiblePlayerMatches49",j.ref(),female,String(recent.node),
                        recent.slot,texture,style.tint,style.opacity,style.glow,style.intensity);
                    if(visible.IsBool() && visible.GetBool() && geometry()==recent.geometry){
                        pass.cached=true;pass.receipt49="current-model";co_return 1;
                    }
                }
            }
            auto slot=co_await pass.global("PSQPaintReads44","ConfirmPlayerSlot49",j.ref(),female,texture);
            if(slot.IsInt() && slot.GetSInt()>=0 && (ube || slot.GetSInt()!=5)){
                auto candidate=std::format("Body [Ovl{}]",slot.GetSInt());
                if(pass.hasNode(candidate)){
                    node=std::move(candidate);committed=observed=texture;confirmed=true;verifiedSlot=slot.GetSInt();
                }
            }
            pass.receipt49=confirmed?"verified":"fallback";
        }
        if(!confirmed && !(co_await pass.global("NiOverride","HasOverlays",j.ref())).GetBool()){
            PaintPass40::Scope phase(pass,PaintPhase40::write);
            co_await pass.global("NiOverride","AddOverlays",j.ref());
            j.field("TattooPresentationNeedsApply").SetBool(true);
        }
    }
    if(!confirmed)co_await PlayerSlot(j,pass,selected,ube,female,node,committed,observed);
    bool ready=!selected || !node.empty();
    auto key=signature(node);
    auto remember=[&] {
        if(!confirmed || builtin || !j.actor->GetRace())return;
        auto* geometry=pass.root->GetObjectByName(String(node));
        if(geometry)playerPaint49={j.owner,j.epoch,pass.revision,verifiedSlot,j.actor->GetFormID(),j.actor->GetRace()->GetFormID(),
            reinterpret_cast<std::uintptr_t>(pass.root.get()),reinterpret_cast<std::uintptr_t>(geometry),node,PaintPass40::Clock::now()};
    };
    if(!j.option && ready && (!selected || (confirmed && observed==texture)) && !j.flag("TattooPresentationNeedsApply") && j.flag("TattooPresentationValid") &&
       j.field("TattooPresentationKey").GetString()==String(key)){
        if(!selected){pass.cached=true;co_return 1;}
        // Other overlay users may have changed color/opacity without changing the texture.
        TattooStyle49 style(j,glow,j.ratio);
        auto visible=co_await pass.global("PSQPaintReads44","VisiblePlayerMatches49",j.ref(),female,String(node),verifiedSlot,
            texture,style.tint,style.opacity,style.glow,style.intensity);
        if(visible.IsBool() && visible.GetBool()){remember();pass.cached=true;co_return 1;}
    }
    Overlay legacy{{j,pass},"Body [Ovl5]","PSQ_DefaultTattoo",true};
    if((co_await legacy.getInt("PSQ_DefaultTattooActive")).GetSInt()==1){
        auto current=co_await legacy.read(attributes[0]);
        co_await legacy.release(OwnsTattooTexture(nullptr,String(current.GetString())),"PSQ_DefaultTattooActive");
    }
    constexpr const char* nodes[]{"Body [Ovl5]","Hands [Ovl2]","Feet [Ovl2]","Face [Ovl2]"};
    constexpr const char* prefixes[]{"PSQ_BuiltinBody","PSQ_BuiltinHands","PSQ_BuiltinFeet","PSQ_BuiltinFace"};
    constexpr const char* textures[]{"PSQ\\Overlays\\body_0.dds","PSQ\\Overlays\\hand_0.dds","PSQ\\Overlays\\feet_0.dds","PSQ\\Overlays\\face_0.dds"};
    bool changed=false;
    // Old saves can still own any one of these nodes. Read all four receipts
    // in one provider dispatch when the builtin set is off, including on UBE.
    int releaseMask=15;
    if(!builtin){
        auto receipts=co_await pass.global("PSQPaintReads44","BuiltinReceipts",j.form());
        if(receipts.IsInt() && receipts.GetSInt()>=0 && receipts.GetSInt()<=15)
            releaseMask=receipts.GetSInt();
    }
    for(int i=0;i<4;++i){
        if(!(releaseMask & (1<<i)))continue;
        Overlay region{{j,pass},nodes[i],prefixes[i],true};
        changed|=(co_await region.draw(builtin,String(textures[i]),glow,j.ratio))>0;
    }
    if(selected && ready){
        Overlay player{{j,pass},node,"PSQ_PlayerTattoo",female};
        // An existing committed receipt already protects the same path across
        // a save. A new path must be journalled before changing the provider.
        const bool changingReceipt=committed.empty() || committed!=texture;
        if(changingReceipt){
            PaintPass40::Scope phase(pass,PaintPhase40::write);
            co_await player.setString("PSQ_PlayerTattoo_PendingTexture",texture);
        }
        int playerResult=co_await player.draw(true,texture,glow,j.ratio,&observed,!observed.empty());
        ready=playerResult>=0;
        changed|=playerResult>0;
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        if(ready && changingReceipt)co_await player.setString("PSQ_PlayerTattoo_Texture",texture);
        if(!confirmed || changingReceipt)
            co_await player.unset("UnsetStringValue","PSQ_PlayerTattoo_PendingTexture");
    }
    if(changed || j.flag("TattooPresentationNeedsApply")){
        PaintPass40::Scope phase(pass,PaintPhase40::apply);
        co_await pass.global("NiOverride","ApplyNodeOverrides",j.ref());
    }
    if(ready && j.integer("TattooPresentationRevision")==revision){
        j.field("TattooPresentationKey").SetString(String(key));
        j.field("TattooPresentationValid").SetBool(true);
        j.field("TattooPresentationNeedsApply").SetBool(false);
        remember();
    }else Invalidate(j);
    co_return 1;
}
Task Paint(Job& j){
    if((!SKSE::GetPluginInfo("skee") && !SKSE::GetPluginInfo("nioverride")) || !j.actor->Is3DLoaded()){
        Invalidate(j);co_return 1;
    }
    if(j.option)Invalidate(j);
    PaintPass40 pass(j);
    int result;
    try {
        pass.validate();
        result=co_await PaintFrame40(j,pass);
    }catch(const PaintInvalidated40&){
        Invalidate(j);
        pass.report(0);
        co_return 1;
    }
    pass.report(result);
    co_return result;
}
}
