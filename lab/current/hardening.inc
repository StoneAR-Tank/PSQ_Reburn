namespace continuity {
using namespace outfits;
void masks(){
    unsigned decisions=0;
    auto body=[](unsigned i){return i==2||i==3||i==4||i==7||i==8;};
    for(unsigned i=0;i<=32;++i)for(unsigned a=0;a<=32;++a)for(unsigned b=0;b<=32;++b)
    for(auto k:{crown,wing,chest,wrist,belt,boots,none})
    for(bool explicitPiece:{false,true})for(bool dcf:{false,true}){
        const bool ok=i<32&&i!=22&&k!=none;
        const bool keep=body(i)||body(a)||body(b)||(explicitPiece?(k==chest||k==wrist||k==boots):dcf);
        CHECK(adapter::retainCover(i,a==32?0:nth(a),b==32?0:nth(b),k,explicitPiece,dcf)==(ok&&keep));
        ++decisions;
    }
    std::cout<<"coverage decisions="<<decisions<<"\n";
}
void reused(){
    for(bool dcf:{false,true})for(bool arm:{false,true})for(bool node:{false,true}){
        Assembly a(false,true);dynamicCover=dcf;
        auto& w=a.w;
        w.stripIssued=true;
        Geo body,extra;Node parent;
        body.name="Cloth";extra.name="Corset";parent.set({&body,&extra});
        // Lower-index accessory shares this coverage leaf. A single child
        // alias may not acquire permission to hide an entire torso.
        a.p.set(0,node?static_cast<AV*>(&parent):static_cast<AV*>(&body),&a.horn);
        a.p.set(2,&parent,&a.top);
        a.sample(1.20f,true);
        CHECK(!body.hidden&&!extra.hidden&&body.mat.effectData&&extra.mat.effectData);
        CHECK(w.bound==2&&w.heldNew==nth(chest)&&!w.visible);
        a.p.set(2,nullptr,nullptr);
        a.sample(1.25f,true);
        CHECK(body.hidden&&!body.mat.effectData);
        // Reuse the exact same pointer but change only a live ARMA or ARMO.
        RE::TESObjectARMO coveringAddon{987u,nth(8)};
        if(arm)a.p.objects[0].addon=&coveringAddon;
        else a.horn.slots|=nth(3);
        a.sample(1.28f,true);
        CHECK(!body.hidden&&body.mat.effectData&&!w.visible&&!w.selfCull);
        a.p.set(22,&body,&a.top);
        a.sample(1.31f,true);
        CHECK(!body.hidden&&!body.mat.effectData);
        a.p.set(22,nullptr,nullptr);
        a.p.set(0,&body,&a.horn);a.p.objects[0].addon=&coveringAddon;
        a.sample(1.35f,true);CHECK(!body.hidden&&body.mat.effectData);
        w.handover(&body);
        CHECK(!body.mat.effectData&&!body.hidden);
        ownership.blocked=&body;body.hidden=true;
        a.sample(1.37f,true);CHECK(body.hidden&&!body.mat.effectData);
        ownership.blocked=nullptr;body.hidden=false;
        a.sample(1.39f,true);CHECK(body.mat.effectData&&!body.hidden&&!w.visible);
        a.clean();CHECK(!body.hidden&&!extra.hidden&&!body.mat.effectData&&!extra.mat.effectData);
    }
}
void turnover(){
    unsigned examined=0;
    for(bool dcf:{false,true})for(bool gallery:{false,true})for(bool soft:{false,true})
    for(float swap:{.51f,.889f,1.28f,1.665f,1.958f,2.124f,2.34f,2.46f,2.551f,2.62f,3.9832f}){
        Assembly a(true,gallery);dynamicCover=dcf;gentle=soft;
        auto& w=a.w;
        bool human=false,finished=false;
        for(unsigned i=0;i<260;++i){
            const float t=float(i)/60;
            if(t>=swap&&!human){
                human=true;w.stripIssued=true;
                a.p.set(2,&a.original,&a.dress);
                for(auto idx:{3,7,10,14})a.p.set(idx,nullptr,nullptr);
            }
            if(t<returnEnd)a.sample(t,gallery);
            else if(!finished){a.clean();finished=true;}
            CHECK(!a.human.hidden&&!a.skirt.hidden&&!a.hidden()&&!w.selfCull);
            if(human)for(auto* g:a.cloth)CHECK(!g->mat.effectData);
            // Return group 2 (chest) starts at 1.29+(5-2)*0.050 = 1.44s.
            if(!finished&&human&&t<1.44f)CHECK(!(w.visible&nth(chest)));
            if(!finished&&human&&t>=1.44f&&t<1.81f)CHECK(w.visible&nth(chest));
            if(finished)CHECK(!a.human.mat.effectData&&!a.skirt.mat.effectData);
            ++examined;
        }
        CHECK(finished&&human);
    }
    std::cout<<"return handoff samples="<<examined<<"\n";
}
void cancellation(){
    unsigned interrupts=0;
    for(bool dcf:{false,true})for(bool gallery:{false,true})for(bool soft:{false,true})for(bool reverse:{false,true}){
        const float start=reverse?0.f:2.7118f;
        for(int i=0;float(i)/120.f<(reverse?returnEnd:finish-start);++i){
            Assembly a(reverse,gallery);dynamicCover=dcf;gentle=soft;
            if(!reverse){a.w.stripIssued=true;a.mount();}
            const float stop=start+float(i)/120;
            for(float v:{start,start+.0351f,3.37f,3.81f,4.63f,5.39f})if(v<stop)a.sample(v,gallery);
            a.sample(stop,gallery);
            CHECK(!a.hidden()&&!a.w.selfCull);
            if(i%3==0){a.p.loaded=false;a.sample(stop,gallery);}
            if(i%3==1){a.p.biped=false;a.sample(stop,gallery);}
            a.clean();a.clean();++interrupts;
        }
    }
    std::cout<<"coverage interrupt tests="<<interrupts<<"\n";
}
void externalEffects(){
    for(bool reverse:{true,false})for(bool gallery:{true,false}){
        Assembly a(reverse,gallery);
        if(!reverse){a.mount();a.w.stripIssued=true;}
        const auto t=reverse?.88f:2.7118f;
        a.torso.hidden=true;
        a.sample(t,gallery);
        CHECK(a.torso.hidden&&!a.corset.mat.effectData&&(a.w.blockedOnBind&nth(chest)));
        a.torso.hidden=false;a.sample(t+.01f,gallery);
        CHECK(a.corset.mat.effectData&&!a.hidden());
        a.corset.hidden=true;a.sample(t+.02f,gallery);
        CHECK(a.corset.hidden&&(a.w.otherCull&nth(chest))&&!a.w.selfCull);
        a.corset.hidden=false;
        auto fx=RE::make_smart<RE::BSEffectShaderData>();fx->edgeExponent=8.375f;
        a.glove.mat.effectData=fx;
        a.sample(t+.03f,gallery);
        CHECK(a.glove.mat.effectData==fx&&fx->edgeExponent==8.375f&&!a.hidden());
        a.glove.mat.effectData={};a.sample(t+.04f,gallery);
        CHECK(a.glove.mat.effectData&&!a.hidden());
        a.glove.mat.effectData=fx;
        a.w.release();CHECK(a.glove.mat.effectData==fx&&!a.glove.hidden);
        a.glove.mat.effectData={};
        a.clean();
    }
}
void customArmor(){
    unsigned casesRun=0;
    for(bool dcf:{false,true})for(int i=0;i<32;++i)for(bool fromQuest:{false,true}){
        Assembly a(false,false);
        dynamicCover=dcf;auto& w=a.w;w.stripIssued=true;
        Geo unknown;unknown.name="mesh_01";unknown.mat.cutout=true;
        RE::TESObjectARMO item{0x0023622,nth(i)};
        w.chosen.insert(item.id);
        if(fromQuest)w.ids[chest]=item.id;
        a.p.set(2,nullptr,nullptr);a.p.set(i,&unknown,&item);
        a.sample(1.31f,false);
        if(i==22){CHECK(!unknown.hidden&&!unknown.mat.effectData);}
        else if(dcf||fromQuest||i==2||i==3||i==4||i==7||i==8){
            CHECK(unknown.mat.effectData&&!unknown.hidden&&!unknown.mat.effectData->ignoreBaseGeomTexAlpha);
            CHECK(!w.visible&&!w.director.lit);
        }else{CHECK(unknown.hidden&&!unknown.mat.effectData);}
        a.clean();CHECK(!unknown.hidden&&!unknown.mat.writes&&!unknown.mat.effectData);++casesRun;
    }
    std::cout<<"custom armor handoffs="<<casesRun<<"\n";
}
void moreTests(){
    cases("all slots x ARMO/ARMA masks, clipper present or absent and reserved exclusions",masks);
    cases("multi-slot root alias, occupied 52, same pointer changing ARMA and ownership",reused);
    cases("physical return before, within and after the visual clock",turnover);
    cases("release every 1/120s, duplicate close, root loss and biped loss",cancellation);
    cases("external culling, interrupted shader lease and reacquisition",externalEffects);
    cases("all 32 custom slots with and without Dynamic Clipping Fix",customArmor);
}
}
