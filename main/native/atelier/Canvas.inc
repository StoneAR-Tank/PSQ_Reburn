// Only nodes under the additional PSQ performance tree can be output pages.
// Buffer replacement happens under the renderer's recursive critical section.
struct Page52 {
    Ref<RE::BSTriShape> node;
    Store52* store{};
    Property* shader{};
    RE::BSEffectShaderMaterial* material{};
    Ref<RE::NiSourceTexture> base;
    float baseScale{};
    bool opaque{};
    // Only the private, CPU-posed page may change its shader. Retain the
    // original while a detached lighting property is in use.
    Ref<Property> originalFx;
    Ref<RE::BSLightingShaderProperty> natural;
    bool toEffect(){
        if(!natural)return owned();
        if(!node||!originalFx||originalFx.get()!=shader)return false;
        auto& d=node->GetGeometryRuntimeData();
        if(d.rendererData!=store||d.shaderProperty.get()!=natural.get())return false;
        d.shaderProperty=originalFx;
        originalFx=nullptr;natural=nullptr;
        shader->lastRenderPassState=(std::numeric_limits<std::int32_t>::max)();
        return owned();
    }
    bool toSkin(RE::BSLightingShaderProperty* lit){
        if(!lit||!lit->material||lit->effectData||!node)return false;
        auto& d=node->GetGeometryRuntimeData();
        if(natural.get()==lit)return d.shaderProperty.get()==lit&&d.rendererData==store;
        if(!toEffect())return false;
        blend(true);
        if(!opaque)return false;
        originalFx.reset(shader);natural.reset(lit);
        d.shaderProperty.reset(lit);
        lit->lastRenderPassState=(std::numeric_limits<std::int32_t>::max)();
        return true;
    }
    art52::gpu::Channel channel;
    art52::PageBudget::Limits limit{};
    bool init(Node* root,unsigned i){
        auto id=Name(std::format("PSQAtelier{:02}",i));
        auto* obj=root->GetObjectByName(id);
        if(!obj||!obj->AsTriShape())return false;
        node.reset(obj->AsTriShape());node->SetAppCulled(true);
        auto& dst=node->GetGeometryRuntimeData();
        auto& n=node->GetTrishapeRuntimeData();
        shader=dst.shaderProperty.get();store=dst.rendererData;
        limit=art52::PageBudget::limits(i);
        if(!store||!shader||!shader->material||dst.skinInstance||
           shader->material->GetType()!=RE::BSShaderMaterial::Type::kEffect||
           n.vertexCount!=limit.v||n.triangleCount!=limit.t)return false;
        auto matches=[](const auto& token){
            const auto desc=std::bit_cast<uint64_t>(token);
            return (desc&15)==8&&((desc>>44)&59u)==59u;
        };
        if(!matches(dst.vertexDesc)&&!matches(store->vertexDesc))return false;
        material=static_cast<RE::BSEffectShaderMaterial*>(shader->material);
        base=material->sourceTexture;
        if(!base&&white)base.reset(netimmerse_cast<RE::NiSourceTexture*>(white.get()));
        baseScale=material->baseColorScale;
        return bool(base)&&store->vertexBuffer&&store->indexBuffer;
    }
    bool owned()const{
        if(!node||!material||!store)return false;
        auto& d=node->GetGeometryRuntimeData();
        return d.rendererData==store&&d.shaderProperty.get()==shader&&shader->material==material;
    }
    void hide(){if(node&&!node->GetAppCulled())node->SetAppCulled(true);}
    void finish(){
        if(!node)return;
        hide();
        if(store&&node->GetGeometryRuntimeData().rendererData==store)
            channel.detach(store->vertexBuffer,store->indexBuffer);
        if(toEffect()){
            blend(false);shader->SetMaterialAlpha(1.f);
            auto& n=node->GetTrishapeRuntimeData();
            n.triangleCount=uint16_t(limit.t);
            n.vertexCount=uint16_t(limit.v);
            material->sourceTexture=base;material->baseColorScale=baseScale;
            shader->lastRenderPassState=(std::numeric_limits<std::int32_t>::max)();
        }
        node=nullptr;base=nullptr;shader=nullptr;store=nullptr;material=nullptr;
    }
    void blend(bool solid){
        if(solid==opaque)return;
        auto* alpha=node->GetGeometryRuntimeData().alphaProperty.get();
        if(!alpha||alpha->GetRefCount()!=1)return;
        // A diffuse packing channel must never punch holes in a solid boot.
        alpha->SetAlphaBlending(!solid);alpha->SetAlphaTesting(!solid);
        opaque=solid;shader->lastRenderPassState=(std::numeric_limits<std::int32_t>::max)();
    }
    bool send(const art52::gpu::Pipe& pipe,const art52::Stream& batch,RE::NiSourceTexture* tex,float scale,float alpha,bool solid,RE::BSLightingShaderProperty* lit){
        if(!(lit?toSkin(lit):toEffect())||!channel.attach(pipe,store->vertexBuffer,store->indexBuffer,limit)||
            !channel.send(pipe,batch))return false;
        if(!lit){
            auto* target=tex?tex:base.get();
            if(material->sourceTexture.get()!=target){
                material->sourceTexture.reset(target);
                shader->lastRenderPassState=(std::numeric_limits<std::int32_t>::max)();
            }
            blend(solid);shader->SetMaterialAlpha(alpha);
            material->baseColorScale=scale;
        }
        auto& n=node->GetTrishapeRuntimeData();
        n.triangleCount=uint16_t(batch.indices.size()/3u);
        n.vertexCount=uint16_t(batch.vertices.size());
        node->SetAppCulled(false);
        return true;
    }
};
struct Canvas52 {
    using Budget=art52::PageBudget;
    using Fabric=art52::Fabric;
    std::array<Page52,Budget::total> pages{};
    Budget budget{};
    art52::Placement space;
    Fabric scratch;
    art52::Frame clock{};
    RE::NiTransform inverse{};
    bool armed{},allow{};
    unsigned attempts{};
    uint64_t lastUsed{},unusable{};
    size_t bytes{},maxBytes{};
    unsigned cuts{},empty{},stages{},errors{},poseMiss{},fx{},pins{},frames{};
    unsigned stableReads{},lockedReads{},uploads{},surfaceFills{};
    double waitMs{},captureMs{},transferMs{},seamMs{};
    static double elapsed(Clock::time_point begin){
        return std::chrono::duration<double,std::milli>(Clock::now()-begin).count();
    }
    void open(Node* root){
        if(!root||!privateTree||armed||attempts>=4)return;
        ++attempts;
        auto* stage=root->GetObjectByName(Name("PSQ_AtelierStage"));
        if(!stage||!stage->AsNode()){
            if(attempts==4)SKSE::log::warn("[PSQ-ATELIER] fallback missing private stage");
            return;
        }
        Guard52 guard;
        if(!guard.pipe){
            if(attempts==4)SKSE::log::warn("[PSQ-ATELIER] fallback device not ready");
            return;
        }
        unusable=0;
        for(unsigned i=0;i<pages.size();++i){
            auto& p=pages[i];
            bool ok=p.init(stage->AsNode(),i);
            for(unsigned j=0;j<i&&ok;++j){
                auto& q=pages[j];
                if(q.node&&(q.store==p.store||q.material==p.material||q.shader==p.shader)){
                    ok=false;unusable|=1ull<<j;
                }
            }
            if(!ok)unusable|=1ull<<i;
        }
        constexpr uint64_t mask=(1ull<<Budget::cloth)-1;
        if((unusable&mask)==mask){
            if(attempts==4)SKSE::log::error("[PSQ-ATELIER] no writable private cloth pages; unmodified biped retained");
            return;
        }
        // Only this PSQ-exclusive branch is made visible, after its pages
        // have been individually initialized and hidden.
        stage->SetAppCulled(false);
        attempts=0;armed=true;
        for(unsigned k=0;k<6;++k){
            auto ref=rc::fallback();
            for(int j=0;j<2;++j)space.goal[k][j]={ref[k][j].x,ref[k][j].y,ref[k][j].z};
        }
        SKSE::log::info("[PSQ-ATELIER] pages={}/{} rejected={:09X} mode=private",pages.size()-std::popcount(unusable),pages.size(),unusable);
    }
    void clear(){
        if(!armed)return;
        for(auto bits=lastUsed;bits;bits&=bits-1)pages[std::countr_zero(bits)].hide();
        lastUsed=0;allow=false;budget.used=unusable;
        space.clear();scratch.reset();
    }
    void stop(){
        if(!armed)return;
        SKSE::log::info("[PSQ-ATELIER] liveSeal frames={} fallback={} rayMask={:02X}",submitted54,fallback54,sent54);
        clear();Guard52 guard;
        for(auto& p:pages)p.finish();
        armed=false;
        SKSE::log::info("[PSQ-ATELIER] renderCosts frames={} stable={} locked={} uploads={} seams={} waitMs={:.3f} inputMs={:.3f} uploadMs={:.3f} seamMs={:.3f}",
            frames,stableReads,lockedReads,uploads,surfaceFills,waitMs,captureMs,transferMs,seamMs);
        SKSE::log::info("[PSQ-ATELIER] samples={} read={} cropped={} blank={} pins={:02X} drawFX={} maxKiB={} captureMisses={} refused={} pages={:09X} impacts={:02X}",
            frames,stages,cuts,empty,pins,fx,maxBytes/1024,poseMiss,errors,unusable,crown.contacts);
    }
    void begin(AV* root,float t,bool reverse){
        if(!armed)return;
        const auto retained=lastUsed&(~0ull<<Budget::cloth);
        lastUsed&=~retained;
        clear();lastUsed=retained;
        if(!root||!std::isfinite(root->world.scale)||root->world.scale<.001f||!std::isfinite(t))return;
        inverse=root->world.Invert();
        space.sole=sole54;
        clock=art52::sample(reverse?art52::Direction::Restore:art52::Direction::Enter,t);
        bytes=0;allow=true;++frames;
    }
    void observe(rc::Targets& poses,float fit,float floor){
        if(!(fit>.18f&&fit<6)||!std::isfinite(floor))return;
        space.fit=fit;space.floor=floor;
        for(unsigned k=0;k<6;++k)for(int j=0;j<2;++j){
            auto& p=poses[k][j];
            space.goal[k][j]={p.x,p.y,p.z};
            auto& hit=space.found[k][j];
            if(allow&&hit.found()){
                auto w=hit.p;p={w.x,w.y,w.z};pins|=1u<<k;
            }
        }
        space.top=std::clamp((space.goal[0][0].z+space.goal[0][1].z)*.5f+6.f,118.f,188.f);
    }
    bool write(int index,const art52::Stream& stream,RE::NiSourceTexture* tex,float gain,float alpha=1.f,bool opaque=false,RE::BSLightingShaderProperty* lit=nullptr){
        if(!armed||index<0||index>=int(pages.size())||(unusable&(1ull<<index)))return false;
        auto& dest=pages[index];
        auto start=Clock::now();
        Guard52 guard;
        waitMs+=elapsed(start);start=Clock::now();
        if(!dest.send(guard.pipe,stream,tex,gain,alpha,opaque,lit)){
            ++errors;dest.hide();return false;
        }
        transferMs+=elapsed(start);++uploads;if(lit)++surfaceFills;
        lastUsed|=1ull<<index;
        bytes+=stream.vertices.size()*32+stream.indices.size()*2;
        maxBytes=(std::max)(maxBytes,bytes);
        return true;
    }
    bool draw(art52::Phase phase,Property* prop,bool lace){
        size_t start=0;
        auto before=budget.used;
        auto rollback=[&](){
            for(auto bits=budget.used&~before;bits;bits&=bits-1)pages[std::countr_zero(bits)].hide();
            budget.used=before;return false;
        };
        auto& cut=scratch.cut;
        auto* tex=(phase.textured()||lace)&&prop?prop->GetBaseTexture():nullptr;
        float alpha=prop?prop->QMaterialAlpha():1.f;
        alpha=std::isfinite(alpha)?std::clamp(alpha,0.f,1.f):1.f;
        const bool solid=phase.textured()&&!lace&&alpha>.999f;
        const float gain=phase.textured()?1.87f:(gentle?1.04f:1.53f);
        while(start<cut.indices.size()){
            int i=budget.next((std::min)(cut.vertices.size(),cut.indices.size()-start),(cut.indices.size()-start)/3);
            if(i<0){++errors;return rollback();}
            auto limit=Budget::limits(i);
            auto end=scratch.batch(phase,lace,gentle?.84f:1.f,start,limit.v,limit.t);
            if(phase.pass==art52::Pass::Flake||phase.pass==art52::Pass::Weave)
                for(auto& v:scratch.upload.vertices)v.pos+=crown.camera.eye*.036f;
            if(end==start||!write(i,scratch.upload,tex,gain,alpha,solid))return rollback();
            start=end;budget.used|=1ull<<i;
        }
        ++cuts;return true;
    }
#include "Emit.inc"
    bool capture(ReadSurface52& view,Geo* g){
        if(view.retained(g,clock)){++stableReads;return true;}
        auto previous=view.captures;
        auto start=Clock::now();
        Guard52 guard;
        waitMs+=elapsed(start);start=Clock::now();
        const auto ok=view.capture(g,guard.pipe,clock.time);
        captureMs+=elapsed(start);++lockedReads;
        if(ok)view.verifiedAt=clock.time;
        stages+=view.captures-previous;
        return ok;
    }
    Fabric::Result trace(ReadSurface52& view,Geo* g,unsigned k,art52::Phase phase,bool inspect){
        if(!capture(view,g)||!view.locate(g,inverse)){
            if(!view.waiting)++poseMiss;
            return Fabric::Invalid;
        }
        if(view.animated)phase.spread=1;
        auto result=scratch.trace(view.mesh,view.rig,k,space,phase,inspect,phase.pass==art52::Pass::Weave&&phase.progress>=.995f);
        if(result==Fabric::Empty)++empty;
        if(result==Fabric::Invalid)++poseMiss;
        return result;
    }
};
