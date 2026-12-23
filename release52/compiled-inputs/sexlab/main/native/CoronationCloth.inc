namespace coronation {
// A lease lives on one unique, rendered leaf, never on a shared parent, a material or a base mesh.
// A newer magic effect is authoritative; never restore null over it.
static std::string_view nodeName(Geo* g){
    return g->name.c_str()?g->name.c_str():"";
}
static bool sensitive(Geo* g,Property* p){
    using F=RE::BSShaderMaterial::Feature;
    if(!p->material||p->material->GetType()!=RE::BSShaderMaterial::Type::kLighting)return true;
    switch(p->material->GetFeature()){
        case F::kFaceGen:case F::kFaceGenRGBTint:case F::kHairTint:case F::kEye:return true;
        default:break;
    }
    const auto name=nodeName(g);
    auto* texture=p->GetBaseTexture();
    const char* resolved=texture?texture->name.c_str():nullptr;
    // BodySlide/UBE skins embedded in a cuirass can be renamed BaseShape or
    // 3BA1. Check the source path as well as the live texture after swaps.
    auto* m=static_cast<RE::BSLightingShaderMaterialBase*>(p->material);
    auto set=m->GetTextureSet();
    const char* path=set?set->GetTexturePath(RE::BSTextureSet::Textures::kDiffuse):nullptr;
    if(resolved&&*resolved&&rc::adapter::protectedShape(name,resolved))return true;
    if(path&&*path)return rc::adapter::protectedShape(name,path);
    return !resolved||!*resolved;
}
static float wipeOffset(Player* player,AV* root,Geo* g,unsigned k,float stagger){
    if(!std::isfinite(root->world.scale)||root->world.scale<.001f)return stagger;
    const auto x=root->world.Invert();
    const float h=(x*g->worldBound.center).z-(x*player->GetPosition()).z;
    const float r=g->worldBound.radius/root->world.scale;
    return rc::dissolve[k]-rc::adapter::wipe(k,h,r,stagger);
}
static bool keepCutouts(Geo* g,Property* p){
    // Alpha on an opaque normal/metallic atlas is frequently a packing channel,
    // not coverage. Honor real alpha-tested lace, glass and vertex transparency.
    return bool(g->GetGeometryRuntimeData().alphaProperty) ||
        p->flags.any(Property::EShaderPropertyFlag::kVertexAlpha,Property::EShaderPropertyFlag::kPremultAlpha);
}
static float shapeDelay(AV* root,Geo* g,unsigned group){
    if(!std::isfinite(root->world.scale)||root->world.scale<.001f)return 0.f;
    return rc::adapter::seam(group,(root->world.Invert()*g->worldBound.center).z,
                             g->worldBound.radius/root->world.scale);
}
static float shapeSpan(Geo* g){
    const auto r=g->worldBound.radius;
    return std::isfinite(r)&&r>2.f&&r<125.f?r*2.f:160.f;
}
// Only borrow a lighting property's existing, per-instance emission.
// Never allocate an engine-owned colour or enable a shader permutation.
static RE::BSLightingShaderProperty* emission(Property* p){
    if(!p||!p->flags.any(Property::EShaderPropertyFlag::kOwnEmit)||
       !p->material||p->material->GetType()!=RE::BSShaderMaterial::Type::kLighting)return nullptr;
    auto* light=netimmerse_cast<RE::BSLightingShaderProperty*>(p);
    return light&&light->emissiveColor?light:nullptr;
}
// Animated projected light is private to the effect. Fixed-white fallback
// keeps the same contact and release when the transfer texture is missing.
static void project(Glow& shell,const rc::adapter::Surface& s,Geo* g){
    const auto p=rc::adapter::sweep(s.elapsed,s.releaseIn,shapeSpan(g));
    const bool moving=transfer&&(s.elapsed<.17f||s.releaseIn<.046f);
    shell->baseTexture=moving?transfer:white;
    shell->baseTextureProjectedUVs=moving;
    shell->textureClampMode=RE::BSGraphics::TextureAddressMode::kClampSClampT;
    shell->boundDiameter=p.diameter;
    shell->uScale=1.f;shell->uOffset=0.f;
    shell->vScale=moving?p.scale:1.f;shell->vOffset=moving?p.v:0.f;
    shell->baseFillAlpha=s.fill;shell->baseRimAlpha=s.edge;
    shell->baseFillScale=1.f+(gentle?.24f:1.f)*p.flash;
}
struct Leaf {
    Ref<Geo> geom;
    Ref<Property> prop;
    Glow shell;
    unsigned group{};
    bool original{},hidden{},retired{};
    float delay{};
    Form item{};
    bool bodyPart{},holding{};
    unsigned references{};
    unsigned sourceGroup{rc::none};
    const void* leasedMaterial{};
    const void* leasedDiffuse{};
    // An occupied effect slot is never replaced. Only a unique nonskin
    // property can lend its own colour and gain during the real light cue.
    const void* tint{};
    const void* priorFx{};
    std::array<float,4> originalGlow{},writtenGlow{};
    bool emitting{};
    bool matches()const{
        if(readOnly)return true;
        if(!tint)return prop->effectData.get()==shell.get();
        auto* p=emission(prop.get());
        return p&&p->emissiveColor==tint&&prop->effectData.get()==priorFx;
    }
    bool glowing()const{return proxy||((emitting||shell)&&matches());}
    void restoreGlow(){
        if(!emitting)return;
        emitting=false;
        auto* p=emission(prop.get());
        if(!p||p->emissiveColor!=tint)return;
        auto& c=*p->emissiveColor;
        float* fields[]{&c.red,&c.green,&c.blue,&p->emissiveMult};
        // Yield to later writes, including a standalone edit of the gain.
        for(unsigned i=0;i<4;++i)if(*fields[i]==writtenGlow[i])*fields[i]=originalGlow[i];
    }
    void light(const rc::adapter::Surface& stage){
        if(stage.hide||geom->GetAppCulled()||(stage.fill<=0.f&&stage.edge<=0.f)){
            restoreGlow();return;
        }
        auto* p=emission(prop.get());
        if(!p||p->emissiveColor!=tint){retire();return;}
        auto& c=*p->emissiveColor;
        const std::array<float,4> now{c.red,c.green,c.blue,p->emissiveMult};
        if(emitting&&now!=writtenGlow){retire();return;}
        if(!emitting){
            for(float x:now)if(!std::isfinite(x)){retire();return;}
            originalGlow=now;
        }
        const auto glow=rc::adapter::radiance(gentle);
        const float strength=std::clamp((std::max)(stage.fill,stage.edge),0.f,1.f);
        auto blend=[&](unsigned i,float x){return originalGlow[i]+strength*(x-originalGlow[i]);};
        c.red=blend(0,1.f);c.green=blend(1,glow.g/glow.r);c.blue=blend(2,glow.b/glow.r);
        p->emissiveMult=blend(3,(std::max)(originalGlow[3],glow.r));
        writtenGlow={c.red,c.green,c.blue,p->emissiveMult};emitting=true;
    }
    void retire(){
        if(retired)return;
        restoreGlow();
        if(shell&&prop&&prop->effectData.get()==shell.get())prop->SetEffectShaderData({});
        if(hidden&&geom&&geom->GetAppCulled()&&!ownership.Contains(geom.get()))geom->SetAppCulled(false);
        proxy=false;read.reset();retired=true;
    }
#include "atelier/SurfacePass.inc"
    void apply(float t,float firstAttach=0.f,const rc::Director* d=nullptr,const rc::adapter::Surface* forced=nullptr){
        if(retired)return;
        if(prop.get()!=geom->GetGeometryRuntimeData().shaderProperty.get() ||
           !matches()||ownership.Contains(geom.get())){
            retire();return;
        }
        const auto cue=forced?*forced:rc::adapter::surface(t,group,original,gentle,delay,firstAttach,d);
        holding=bodyPart&&cue.hide;
        const auto stage=holding?rc::adapter::bodyLight(cue,original,gentle,d&&d->reverse,t):cue;
        if(tint){if(!stage.hide)reveal();light(stage);return;}
        if(stage.hide&&!bodyPart){
            // Retain no effect on an outward, already dissolved piece. Its
            // geometry may immediately be recycled by the equipment queue.
            if(shell&&prop->effectData.get()==shell.get())prop->SetEffectShaderData({});
            shell={};
            if(!hidden&&!geom->GetAppCulled()){geom->SetAppCulled(true);hidden=true;}
            if(hidden&&!geom->GetAppCulled())geom->SetAppCulled(true);
            return;
        }
        if(hidden&&geom->GetAppCulled()&&!ownership.Contains(geom.get()))geom->SetAppCulled(false);
        hidden=false;
        if(stage.fill<=0.f&&stage.edge<=0.f){
            if(!original)retire();
            else if(shell&&prop->effectData.get()==shell.get()){
                prop->SetEffectShaderData({});
                shell={};
            }
            return;
        }
        if(!shell){
            shell=RE::make_smart<RE::BSEffectShaderData>();
            if(!shell){retire();return;}
            shell->baseTexture=white;
            const auto glow=rc::adapter::radiance(gentle);
            shell->fillColor=RE::NiColorA(glow.r,glow.g,glow.b,1.f);
            shell->rimColor=RE::NiColorA(glow.rr,glow.rg,glow.rb,1.f);
            shell->edgeExponent=glow.power;
            shell->ignoreTextureAlpha=true;
            shell->ignoreBaseGeomTexAlpha=!keepCutouts(geom.get(),prop.get());
            project(shell,stage,geom.get());
            prop->SetEffectShaderData(shell);
        }else{
            const bool previous=shell->baseTextureProjectedUVs;
            project(shell,stage,geom.get());
            // Invalidate a cached engine pass only at texture mode changes.
            // Continuous color/UV uniforms do not require a rebind.
            if(previous!=shell->baseTextureProjectedUVs)prop->SetEffectShaderData(shell);
        }
    }
};
#include "atelier/BodyLight.inc"
struct Wardrobe {
    Canvas52* canvas{};
    Seams52 seams;
    using Armor=RE::TESObjectARMO;
    struct Slot {Ref<AV> model;Form item{};unsigned group{rc::none};bool old{},bodyPart{};};
    // The biped root often survives an asynchronous mesh replacement. Keep
    // only its selected branch nodes alive. A child address is a comparison
    // key here, never dereferenced unless it is still on the live branch.
    struct Branch{
        Ref<Node> node;
        std::vector<const AV*> children;
        bool culled{};
        explicit Branch(Node* n):node(n),culled(n->GetAppCulled()){
            if(!culled)for(const auto& c:n->GetChildren())if(c)children.push_back(c.get());
        }
        bool changed()const{
            if(node->GetAppCulled()!=culled||ownership.Contains(node.get()))return true;
            if(culled)return false;
            size_t i=0;
            for(const auto& c:node->GetChildren())if(c){
                if(i==children.size()||children[i++]!=c.get())return true;
            }
            return i!=children.size();
        }
    };
    std::vector<Branch> branches;
    // A live part can be returned by Visibility50 without changing its clone,
    // material or children. Watch only the blocked subtree roots, never change
    // their cull flags or cache a negative eligibility across the handoff.
    std::vector<Ref<AV>> withheld;
    bool handedOff{};
    std::array<Slot,32> slots{};
    std::vector<Leaf> leases;
    // Capturing raw addresses of rejected materials would leave us unable
    // to tell a NiOverride replacement from a tree edit. Recheck actual
    // shader bindings even on a stable clone, without following stale pointers.
    struct Watch {
        Ref<Geo> geo;
        Property* shader{};
        const void* material{};
        const void* diffuse{};
        bool culled{},owned{},foreign{},shared{};
        bool changed()const{
            auto* p=geo->GetGeometryRuntimeData().shaderProperty.get();
            if(p!=shader||ownership.Contains(geo.get())!=owned)return true;
            if(!p)return false;
            if(material!=p->material||(p->material&&diffuse!=p->GetBaseTexture()))return true;
            return (culled&&!geo->GetAppCulled())||(foreign&&!p->effectData)||(shared&&p->GetRefCount()==1);
        }
    };
    std::vector<Watch> watched;
    std::array<Form,6> ids{};
    std::vector<std::pair<Form,rc::Group>> extra;
    rc::adapter::Plan policy{};
    IDs stripIds,galleryForms;
    IDs protectedIds,before,chosen;
    unsigned mask{},seen{},visible{},late{},rebuilds{},skips{},bound{},retained{};
    unsigned outgoingPasses[6]{},outgoingFrame{},galleryFrames{};
    std::array<float,6> lastOutgoing{};
    unsigned originalLit{},sharedSkips{},foreignSkips{},maskedSkips{},unusable{},galleryRestored{};
    unsigned emissionBinds{},emissionLit{},emissionOld{};
    // Ever-seen masks, not a final snapshot: most outgoing roots have already
    // gone when the return completes. A second Gallery pass is idempotent.
    unsigned heldOld{},heldNew{},selfCull{},otherCull{},blockedOnBind{};
    std::array<float,6> firstLit{},lastLit{};
    std::array<unsigned,6> litPasses{};
    // Do not reset these receipts when the same body or SMP branch is rebuilt.
    std::array<float,6> firstAttach{};
    bool stripIssued{},equipped{};
    rc::Director director;
    rc::Dressing dressing;
    Form wingSpell{},adornment{};
    rc::model::Book* recipe{};
    bool deferPlans{};
    IDs outgoingIDs;
    bool safe{},gallery{};
    Form readyToShed(const rc::ShedWindow& window)const{
        if(!safe||stripIssued||director.reverse)return 0;
        for(const auto& part:leases){
            const auto item=part.item;
            if(!part.original||part.retired||!window.pending(item)||!before.contains(item)||
               chosen.contains(item)||protectedIds.contains(item)||part.group<rc::wrist||
               (!part.hidden&&!part.holding))continue;
            // Every observed segment of a multi-mesh item has to pass the
            // end of its own wipe. No guess based on the slot alone.
            bool done=true;
            for(const auto& piece:leases)if(piece.item==item&&
                (piece.retired||!piece.original||(!piece.hidden&&!piece.holding)||
                 ownership.Contains(piece.geom.get()))){done=false;break;}
            if(done)return item;
        }
        return 0;
    }
    unsigned classify(Form id,unsigned slot)const{
        for(unsigned i=0;i<6;i++)if(ids[i]&&ids[i]==id)return i;
        for(const auto& [form,g]:extra)if(form==id)return g;
        return rc::adapter::bySlot(slot);
    }
    void configure(Job& j,const std::vector<RE::TESForm*>& selected,const std::vector<RE::TESForm*>& strip){
        auto protect=appearance22::ReadProtectedArmor42(nullptr,j.actor);
        if(protect.size()!=13||!RE::TESDataHandler::GetSingleton())return;
        safe=true;
        protectedIds=Convert(protect);
        chosen=Convert(selected);
        if(auto* list=j.prop<RE::BGSListForm>("OrgArmorList"))before=Convert(appearance22::ListContents(list));
        stripIds=Convert(strip);
        auto locks=reserved52::current(j.actor);
        for(auto& item:locks.actor)if(locks.protects(item.id,item.slots))protectedIds.insert(item.id);
        for(auto* f:selected)if(auto* a=f?f->As<Armor>():nullptr){
            auto id=a->GetFormID();
            if(reserved52::device(a)||locks.protects(id,unsigned(a->GetSlotMask().underlying()))||
               (before.contains(id)&&!stripIds.contains(id)))protectedIds.insert(id);
        }
        policy.hideAccessories=j.roseHide;
        for(auto* f:selected)if(auto* item=f?f->As<Armor>():nullptr)
            if(!protectedIds.contains(item->GetFormID()))
                policy.replacing|=static_cast<std::uint32_t>(item->GetSlotMask().underlying());
        for(unsigned part=0;part<6;part++){
            auto* f=AutoField(j.q,outfitPlanner28::pieceFields[part]);
            auto* a=f&&f->IsObject()?f->Unpack<Armor*>():nullptr;
            if(!a||!chosen.contains(a->GetFormID())||protectedIds.contains(a->GetFormID()))continue;
            auto group=unsigned(rc::pieceToGroup[part]);ids[group]=a->GetFormID();mask|=rc::nth(group);
        }
        if(dsr52::active(j.actor)){
            for(auto* f:selected)if(f&&!protectedIds.contains(f->GetFormID())){
                auto i=dsr52::classify(f->As<Armor>());
                if(i<0)continue;
                auto group=i==psq::seducer::horns?rc::crown:i==psq::seducer::tail?rc::belt:
                           i==psq::seducer::wings?rc::wing:rc::wrist;
                if(!ids[group])ids[group]=f->GetFormID();
                else if(group==rc::wrist)continue; // also render the gloves
                mask|=rc::nth(group);
            }
            if(dsr52::permitMagic(nullptr,j.actor))mask|=rc::nth(rc::wing);
        }
        for(auto* f:selected)if(f&&f->As<Armor>()&&!protectedIds.contains(f->GetFormID())&&
            std::find(ids.begin(),ids.end(),f->GetFormID())==ids.end()){
            auto slot=outfitPlanner28::Identify(*RE::TESDataHandler::GetSingleton(),f->As<Armor>());
            // A composite veil and a blindfold can have different ARMA
            // masks. Their PSQ identity, not the first occupied bit, wins.
            if(f==weilong::selectedHead())adornment=f->GetFormID();
            auto k=dsr52::active(j.actor)&&dsr52::classify(f->As<Armor>())==psq::seducer::claws?rc::wrist:
                f->GetFormID()==adornment?rc::crown:
                slot.part>=0&&slot.part<6?rc::pieceToGroup[slot.part]:
                rc::adapter::primary(static_cast<std::uint32_t>(f->As<Armor>()->GetSlotMask().underlying()),rc::chest);
            extra.emplace_back(f->GetFormID(),k);mask|=rc::nth(k);
        }
        auto* awu=AutoField(j.q,"AWUWingID");
        if(field(j.q,"HenshinWings")&&awu&&awu->IsInt()&&awu->GetSInt()>0){
            if(auto* data=RE::TESDataHandler::GetSingleton();data&&
                (data->LookupLoadedModByName("Animated Wings Ultimate.esp")||
                 data->LookupLoadedLightModByName("Animated Wings Ultimate.esp"))&&
                data->LookupForm<RE::SpellItem>(awu->GetSInt(),"Animated Wings Ultimate.esp"))mask|=rc::nth(rc::wing);
        }
        director.wave.mask=mask;
        gallery=galleryCompat::installed.load();
        // Only capture already visible, non-ledger transmog pieces. The presence
        // of the DLL alone never grants control over a newly attached item.
        auto* actor=Player::GetSingleton();
        if(gallery&&actor&&j.actor==actor){
            const auto& b=actor->GetBiped(false);
            if(b)for(unsigned i=0;i<32;++i){
                if(rc::adapter::skipSlot(i))continue;
                auto& r=b->objects[i];
                auto* item=r.item?r.item->As<Armor>():nullptr;
                if(!item||!r.partClone||item==actor->GetSkin()||r.partClone->GetAppCulled())continue;
                const Form form=item->GetFormID();
                if(before.contains(form)||protectedIds.contains(form))continue;
                auto* worn=actor->GetWornArmor(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(rc::nth(i)));
                if(worn!=item)galleryForms.insert(form);
            }
        }
    }
    void configureReturn(Job& j,const std::vector<RE::TESForm*>& ledger={}){
        // Snapshot the worn PSQ fields before restoration mutates them. No
        // inventory traversal for unrelated forms, no ownership by slot alone.
        std::vector<RE::TESForm*> selected;
        for(unsigned part=0;part<6;++part){
            auto* f=AutoField(j.q,outfitPlanner28::pieceFields[part]);
            auto* a=f&&f->IsObject()?f->Unpack<Armor*>():nullptr;
            if(a)selected.push_back(a);
        }
        for(auto* f:ledger)if(f&&f->As<Armor>()&&std::find(selected.begin(),selected.end(),f)==selected.end())
            selected.push_back(f);
        configure(j,selected,{});
        if(!safe)return;
        director.reverse=true;
        outgoingIDs=chosen;chosen=before;
        // Do not cull a human piece which already survived or is also the
        // selected suit. Recovery items are owned by the restoration pass.
        for(auto id:before)outgoingIDs.erase(id);
        for(auto id:protectedIds){outgoingIDs.erase(id);chosen.erase(id);}
    }
    void release(){
        if(canvas)canvas->clear();
        seams={};
        for(auto& leaf:leases)leaf.retire();
        director.mounted=0;
        leases.clear();branches.clear();watched.clear();withheld.clear();handedOff=false;slots={};visible=0;
    }
    void handover(AV* node){
        if(!node){handedOff=true;return;} // final receipt, refresh every occupied slot
        for(auto& leaf:leases)if(leaf.geom.get()==node&&!leaf.retired&&(leaf.hidden||leaf.holding)){
            leaf.retire();handedOff=true;
        }
    }
    // Report the real attachment and last applied frame, independent of the
    // nominal score. All of these are read-only observations of the last model.
    void report(rc::Key key,float lag)const{
        seams.report(key);
        SKSE::log::info("{} emission owner={} epoch={} binds={} incoming={:02X} outgoing={:02X} mounted={:02X}",
            trace,key.owner,key.epoch,emissionBinds,emissionLit,emissionOld,director.mounted);
        SKSE::log::info("{} coverage owner={} epoch={} dcf={} oldHeld={:02X} newHeld={:02X} selfCull={:02X} otherCull={:02X} blockedOnBind={:02X}",
            trace,key.owner,key.epoch,dynamicCover,heldOld,heldNew,selfCull,otherCull,blockedOnBind);
        SKSE::log::info("{} surfaces owner={} epoch={} oldLit={:02X} restoreLagMs={:.1f} galleryClears={} galleryBatches={} sharedSkips={} foreignSkips={} skinSkips={} unusable={} alphaWrites=0",
            trace,key.owner,key.epoch,originalLit,lag*1000.f,galleryRestored,galleryFrames,sharedSkips,foreignSkips,maskedSkips,unusable);
        SKSE::log::info("{} reuse owner={} epoch={} newLeases={} reusedLeases={} inspectionPasses={} originalLight={:02X} fitted={}",
            trace,key.owner,key.epoch,bound,retained,rebuilds,director.outgoing,director.wave.fitted);
        for(unsigned k=0;k<6;++k){
            if(!(mask&rc::nth(k)))continue;
            unsigned roots=0,covered=0,leaves=0,culled=0,residual=0;
            float minimum=1.f,maximum=0.f;
            for(const auto& slot:slots)if(slot.model&&!slot.old&&slot.group==k){
                ++roots;covered+=slot.model->GetAppCulled();
            }
            for(const auto& part:leases)if(!part.original&&part.group==k){
                ++leaves;culled+=part.geom->GetAppCulled();
                if(part.glowing())++residual;
                if(part.prop->material){
                    const float alpha=part.prop->QMaterialAlpha();
                    minimum=(std::min)(minimum,alpha);maximum=(std::max)(maximum,alpha);
                }
            }
            SKSE::log::info("{} owner={} epoch={} surfaceResult group={} outgoingLitPasses={} form={:08X} firstLitMs={:.1f} lastLitMs={:.1f} passes={} roots={} covered={} leaves={} culled={} alphaMin={:.3f} alphaMax={:.3f} residual={}",
                trace,key.owner,key.epoch,k,outgoingPasses[k],ids[k],firstLit[k]*1000.f,lastLit[k]*1000.f,litPasses[k],roots,covered,leaves,culled,leaves?minimum:-1.f,leaves?maximum:-1.f,residual);
        }
    }
    void refresh(Player* actor,float t,rc::Key key,float local=-1.f){
        if(local<0.f)local=t;
        // A group acquired on the first tick after a long frame can still be
        // late. Record this before the snapshot marks that group as present.
        for(unsigned group=0;group<6;++group){
            const auto bit=rc::nth(group);
            if(!director.reverse&&(mask&bit)&&!(seen&bit)&&t>director.wave.cross[group]+2.f/30.f)late|=bit;
        }
        auto* root=actor?actor->Get3D(false):nullptr;
        if(!root){release();director.present=director.spell=0;return;}
        const auto& b=actor->GetBiped(false);
        if(!b){release();director.present=director.spell=0;return;}
        auto* skin=actor->GetSkin();
        bool changed=handedOff||std::any_of(withheld.begin(),withheld.end(),
            [](const auto& branch){return !ownership.Contains(branch.get());});
        std::array<Slot,32> current{};
        for(unsigned i=0;i<32;i++){
            auto& record=b->objects[i];
            auto* n=record.partClone.get();auto* item=record.item?record.item->As<Armor>():nullptr;
            if(item&&n&&n!=root){
                auto& s=current[i];s.model.reset(n);s.item=item->GetFormID();
                // Retain excluded roots in the blocked set, including skin shared by several slots.
                const auto bits=static_cast<std::uint32_t>(item->GetSlotMask().underlying());
                const bool saved=before.contains(s.item),selected=chosen.contains(s.item);
                if(slots[i].item!=s.item&&item!=skin&&reserved52::device(item))protectedIds.insert(s.item);
                const bool keep=protectedIds.contains(s.item)||item==skin;
                const bool switching=policy.outgoing(saved,stripIds.contains(s.item),
                    psq::visibility::Eligible(bits,saved,selected,keep,item==skin),gallery&&!stripIssued&&galleryForms.contains(s.item),selected,bits);
                auto role=rc::roleOf(item==skin,i,keep,selected,switching,false,stripIssued);
                if(!director.reverse&&saved&&selected&&!stripIds.contains(s.item))
                    role=rc::OutfitLeaf::skip;
                if(director.reverse){
                    role=rc::OutfitLeaf::skip;
                    if(!keep&&!rc::adapter::skipSlot(i)){
                        if(outgoingIDs.contains(s.item))role=rc::OutfitLeaf::outgoing;
                        else if(stripIssued&&saved&&(bits&policy.replacing))role=rc::OutfitLeaf::incoming;
                    }
                }
                if(role!=rc::OutfitLeaf::skip){
                    s.group=classify(s.item,i);s.old=role==rc::OutfitLeaf::outgoing;
                    const auto addon=record.addon?static_cast<std::uint32_t>(record.addon->GetSlotMask().underlying()):0u;
                    s.bodyPart=rc::adapter::retainCover(i,bits,addon,s.group,
                        s.group<rc::none&&ids[s.group]==s.item,dynamicCover);
                }
            }
            auto& p=current[i];auto& o=slots[i];
            changed|=p.model.get()!=o.model.get()||p.item!=o.item||p.group!=o.group||p.old!=o.old||p.bodyPart!=o.bodyPart;
        }
        if(!changed)changed=std::any_of(branches.begin(),branches.end(),[](const auto& b){return b.changed();});
        if(!changed)changed=std::any_of(watched.begin(),watched.end(),[](const Watch& w){return w.changed();});
        // If a third-party effect temporarily wins on an already acquired leaf,
        // release the old reference without clearing the foreign effect. Watch
        // that property for its disappearance. Rebuilds reuse firstAttach.
        if(!changed)for(auto& part:leases){
            if(!part.retired && (!part.matches()||
                part.geom->GetGeometryRuntimeData().shaderProperty.get()!=part.prop.get()||
                part.prop->material!=part.leasedMaterial||
                (part.prop->material&&part.prop->GetBaseTexture()!=part.leasedDiffuse)||
                (!part.readOnly&&part.prop->GetRefCount()!=part.references))){
                changed=true;break;
            }
        }
        if(changed){
            // A biped change on a different slot must not unbind every
            // existing highlight. Keep only exact matches after a fresh
            // tree and ownership walk. This cache lives for this call only.
            struct Prior {
                std::vector<Leaf> rows;
                ~Prior(){for(auto& leaf:rows)leaf.retire();}
            } prior{std::move(leases)};
            leases.clear();leases.reserve(prior.rows.size());
            // Tiny wardrobes fit in cache. Large SMP assemblies can have
            // hundreds of visible leaves; avoid a quadratic rescan on each
            // asynchronous slot replacement.
            std::unordered_map<Geo*,std::size_t> lookup;
            if(prior.rows.size()>32){
                lookup.reserve(prior.rows.size());
                for(size_t i=0;i<prior.rows.size();++i)lookup.emplace(prior.rows[i].geom.get(),i);
            }
            branches.clear();watched.clear();withheld.clear();handedOff=false;visible=0;
            slots=std::move(current);rebuilds++;
            std::unordered_set<AV*> blocked,touched;
            for(auto& slot:slots)if(slot.group==rc::none&&slot.model)blocked.insert(slot.model.get());
            auto visit=[&](auto&& self,AV* n,const Slot& s,unsigned depth)->void{
                if(!n||depth>40||touched.size()>2048||blocked.contains(n)||!touched.insert(n).second)return;
                if(s.bodyPart&&n->GetAppCulled())blockedOnBind|=rc::nth(s.group);
                if(ownership.Contains(n)){withheld.emplace_back(n);return;}
                if(auto* g=n->AsGeometry()){
                    auto* p=g->GetGeometryRuntimeData().shaderProperty.get();
                    auto match=prior.rows.end();
                    if(lookup.empty())match=std::find_if(prior.rows.begin(),prior.rows.end(),
                        [g](const auto& l){return l.geom.get()==g;});
                    else if(auto it=lookup.find(g);it!=lookup.end())match=prior.rows.begin()+it->second;
                    bool reused=false;
                    if(match!=prior.rows.end()){
                        auto& old=*match;
                        // A changed shader/material, increased sharing or a
                        // changed form must pass the original eligibility tests.
                        reused=!old.retired&&p&&p==old.prop.get()&&p->material&&
                            p->material==old.leasedMaterial&&p->GetBaseTexture()==old.leasedDiffuse&&
                            (old.readOnly||p->GetRefCount()==old.references)&&old.matches()&&
                            (old.readOnly||old.tint||p->AcceptsEffectData())&&old.item==s.item&&old.original==s.old&&old.sourceGroup==s.group&&
                            old.bodyPart==(s.bodyPart||(dynamicCover&&old.group!=s.group))&&
                            (old.hidden||!g->GetAppCulled())&&!sensitive(g,p);
                        if(!reused){
                            old.retire();
                            old.prop.reset(static_cast<Property*>(nullptr));
                        }
                    }
                    watched.push_back({Ref<Geo>(g),p,p?p->material:nullptr,p&&p->material?p->GetBaseTexture():nullptr,
                        !reused&&g->GetAppCulled(),ownership.Contains(g),bool(!reused&&p&&p->effectData),bool(!reused&&p&&p->GetRefCount()!=1)});
                    if(reused){
                        leases.emplace_back(std::move(*match));
                        match->retired=true;++retained;return;
                    }
                    if(g->GetAppCulled())return;
                    if(!p||!p->material){++skips;++unusable;return;}
                    const bool shared=p->GetRefCount()!=1;
                    const bool proxyOK=canvas&&canvas->armed&&g->AsTriShape()!=nullptr;
                    if(shared&&!proxyOK){++skips;++sharedSkips;return;}
                    const rc::Policy rule{true,sensitive(g,p),false,protectedIds.contains(s.item),s.group<6,bool(p->effectData),false,false};
                    if(rule.body||rule.protectedPart||!rule.eligible){++skips;++maskedSkips;return;}
                    const bool borrow=!rule.canMask()||!p->AcceptsEffectData();
                    auto* lamp=borrow&&!shared?emission(p):nullptr;
                    if(!proxyOK&&borrow&&!lamp){++skips;if(p->effectData)++foreignSkips;else ++unusable;return;}
                    const auto suggested=static_cast<rc::Group>(s.group);
                    // A "Cuff" in a known ear/veil composite is an ear cuff,
                    // even if an unrelated outfit uses that name for sleeves.
                    const unsigned k=adornment&&s.item==adornment?rc::crown:
                        recipe&&!s.old?recipe->infer(s.item,nodeName(g),suggested):
                        rc::adapter::byLeaf(nodeName(g),suggested);
                    if(k>=rc::none){++skips;++unusable;return;}
                    float delay=rc::adapter::stagger(s.item,k);
                    if(s.old)delay=wipeOffset(actor,root,g,k,delay);
                    else delay+=shapeDelay(root,g,k);
                    const bool keep=s.bodyPart||(dynamicCover&&k!=s.group);
                    leases.push_back({Ref<Geo>(g),Ref<Property>(p),{},k,s.old,false,false,delay,s.item,keep});
                    auto& fresh=leases.back();
                    fresh.readOnly=shared||(borrow&&!lamp);
                    fresh.warmAt=(director.reverse?.01f:.05f)+(director.reverse?.14f:.31f)*float((leases.size()-1)%14)/14.f;
                    fresh.references=p->GetRefCount();fresh.sourceGroup=s.group;
                    fresh.leasedMaterial=p->material;fresh.leasedDiffuse=p->GetBaseTexture();
                    if(lamp){
                        fresh.tint=lamp->emissiveColor;fresh.priorFx=p->effectData.get();++emissionBinds;
                    }
                    ++bound;
                    if(!s.old&&!(seen&rc::nth(k))){
                        mask|=rc::nth(k);
                        seen|=rc::nth(k);firstAttach[k]=t;
                        if(!director.reverse&&t>director.wave.cross[k]+2.f/30.f)late|=rc::nth(k);
                        SKSE::log::info("{} owner={} epoch={} meshAttached group={} form={:08X} localMs={:.1f} arrival={}",trace,key.owner,key.epoch,k,s.item,1000*local,
                            t>rc::adapter::latestArrival?"settled":(t>rc::burst[k]-.085f?"short-reveal":(t>rc::strike[k]+.05f?"catch-up":"on-time")));
                    }
                }else if(auto* node=n->AsNode()){
                    branches.emplace_back(node);
                    if(node->GetAppCulled())return;
                    for(const auto& c:node->GetChildren())if(c)self(self,c.get(),s,depth+1);
                }
            };
            // A second slot may alias a torso root or one of its children.
            // Claim body attachments before any cosmetic sibling, not in
            // numeric slot order. Excluded roots still have absolute priority.
            for(bool body:{true,false})for(auto& s:slots)
                if(s.bodyPart==body&&s.group!=rc::none&&s.model)visit(visit,s.model.get(),s,0);
        }
        unsigned mounted=0,leaving=0;
        for(const auto& s:slots){
            if(s.group>=rc::none||!s.model||s.model->GetAppCulled()||ownership.Contains(s.model.get()))continue;
            if(director.reverse&&s.old&&outgoingIDs.contains(s.item))leaving|=rc::nth(s.group);
            if(!director.reverse&&!s.old&&chosen.contains(s.item))mounted|=rc::nth(s.group);
        }
        if(canvas)canvas->begin(root,t,director.reverse);
        unsigned extraPanel=0;
        if(!director.reverse)for(auto& leaf:leases)if(leaf.divide(canvas)){
            extraPanel=rc::nth(rc::belt);
            if(!(seen&extraPanel))firstAttach[rc::belt]=t;
            seen|=extraPanel;mask|=extraPanel;director.wave.mask|=extraPanel;
        }
        director.observeMounts(t,mounted|extraPanel,leaving);
        unsigned present=extraPanel,received=0;
        for(const auto& leaf:leases)if(!leaf.original&&!leaf.retired&&
            (leaf.hidden||!leaf.geom->GetAppCulled())&&!ownership.Contains(leaf.geom.get())){
            present|=rc::nth(leaf.group);
            // A sleeve embedded in a torso must not acknowledge independent
            // gloves. Only an issued, matching ARMO can do that.
            if(auto* row=dressing.find(leaf.item,leaf.group);row&&t>=row->issued){
                if(row->attached<0.f)row->attached=t;
                received|=rc::nth(leaf.group);
            }
        }
        // The biped observer, the post-Gallery observer and the equipment
        // receipt can visit in any order at the same time stamp. Collect all
        // candidates for one render interval before assigning the launch.
        for(unsigned k=0;k<6;++k)if(firstAttach[k]>=t&&!(director.sent&rc::nth(k)))present&=~rc::nth(k);
        // Dynamic wings use only our own actor-space emitters. Do not count
        // this as an attached armor or successful surface pass.
        director.spell=(wingSpell&&!director.reverse&&hasWing(actor,wingSpell))?rc::nth(rc::wing):0u;
        const unsigned scheduled=director.assigned;
        // Planned parts are physically absent until their ray arrives. Light
        // the first renderable leaf even on the post-Gallery observation.
        director.receive(t,received);
        if(!deferPlans)director.update(t,present,visible);
        if(scheduled!=director.assigned)for(unsigned k=0;k<6;++k){
            if(!((scheduled^director.assigned)&rc::nth(k)))continue;
            SKSE::log::info("{} plan owner={} epoch={} group={} attachedMs={:.1f} launchMs={:.1f} contactMs={:.1f} shatterMs={:.1f}",
                trace,key.owner,key.epoch,k,firstAttach[k]*1000,director.launch[k]*1000,director.contact[k]*1000,director.shatter[k]*1000);
        }
        visible=0;
        for(auto& leaf:leases){
            auto* row=leaf.original?nullptr:dressing.find(leaf.item,leaf.group);
            leaf.play(canvas,t,row&&row->attached>=0.f?row->attached:firstAttach[leaf.group],director);
            if(leaf.retired)continue;
            if(leaf.bodyPart){
                const auto bit=rc::nth(leaf.group);
                if(leaf.hidden)selfCull|=bit;
                else if(leaf.geom->GetAppCulled())otherCull|=bit;
                if(leaf.holding){
                    (leaf.original?heldOld:heldNew)|=bit;
                    continue; // standing light is not a contact, sound or shatter receipt
                }
            }
            if(!leaf.glowing()||(!leaf.proxy&&(leaf.hidden||leaf.geom->GetAppCulled())))continue;
            if(leaf.emitting)(leaf.original?emissionOld:emissionLit)|=rc::nth(leaf.group);
            if(leaf.original){originalLit|=rc::nth(leaf.group);outgoingFrame|=rc::nth(leaf.group);continue;}
            if(row&&!row->lit&&row->attached>=0.f){
                row->lit=true;
                SKSE::log::info("{} weaveLit owner={} epoch={} form={:08X} group={} mountMs={:.1f} lightMs={:.1f} gapMs={:.1f}",
                    trace,key.owner,key.epoch,row->form,row->group,row->attached*1000,t*1000,(t-row->attached)*1000);
            }
            visible|=rc::nth(leaf.group);
            if(leaf.waistLight)visible|=rc::nth(rc::belt);
        }
        if(canvas&&canvas->allow){
            auto start=Clock::now();
            seams.paint(actor,root,slots,leases,canvas,changed);
            canvas->seamMs+=Canvas52::elapsed(start);
        }
        for(unsigned i=0;i<6;i++)if(outgoingFrame&rc::nth(i)){
            if(!outgoingPasses[i]||lastOutgoing[i]!=local)++outgoingPasses[i];
            lastOutgoing[i]=local;
        }
        director.outgoing|=outgoingFrame;
        outgoingFrame=0;
        director.lit|=visible;
        if(!director.reverse)director.wave.fracture|=originalLit;
        for(unsigned k=0;k<6;++k)if(visible&rc::nth(k)){
            if(!litPasses[k])firstLit[k]=director.firstLight[k]=local;
            if(!litPasses[k]||lastLit[k]!=local)++litPasses[k];
            lastLit[k]=local;
        }
    }
};
}
