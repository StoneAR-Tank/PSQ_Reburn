namespace appearance22 {
Task Shader(Job& j,RE::TESEffectShader* effect,float duration){
    if(!effect)co_return 0;
    int result=duration<0?StopOwnedShader(nullptr,j.actor,effect,j.quest,j.race,j.owner,j.epoch):
        PlayOwnedShader(nullptr,j.actor,effect,duration,j.quest,j.race,j.owner,j.epoch);
    if(!result){
        try {
            if(duration<0)co_await j.engine(effect,"EffectShader","Stop",j.ref());
            else co_await j.engine(effect,"EffectShader","Play",j.ref(),duration);
        } catch (const Job::DispatchRejected&) {
            SKSE::log::warn("[PSQ-VISUAL] skipped EffectShader.{} form={:08X} owner={} epoch={} action={} reason=dispatch rejected",
                duration<0?"Stop":"Play",effect->GetFormID(),j.owner,j.epoch,int(j.action));
            co_return 0;
        }
    }
    co_return result<0?0:1;
}
Task Motion(Job& j,RE::BGSReferenceEffect* effect,float duration){
    if(!effect)co_return 0;
    int result=RitualMotion(nullptr,j.actor,effect,duration,j.quest,j.race,j.owner,j.epoch);
    if(!result){
        try {
            if(duration<0)co_await j.engine(effect,"VisualEffect","Stop",j.ref());
            else co_await j.engine(effect,"VisualEffect","Play",j.ref(),duration,static_cast<RE::TESObjectREFR*>(nullptr));
        } catch (const Job::DispatchRejected&) {
            SKSE::log::warn("[PSQ-VISUAL] skipped VisualEffect.{} form={:08X} owner={} epoch={} action={} reason=dispatch rejected",
                duration<0?"Stop":"Play",effect->GetFormID(),j.owner,j.epoch,int(j.action));
            co_return 0;
        }
    }
    co_return result<0?0:1;
}
Task Visual(Job& j){
    const bool enter=j.option;
    auto& actor=*j.actor;
    auto* rankField=j.fx->GetVariable("TransformVisualRank");
    auto* artField=j.fx->GetVariable("TransformArt");
    auto* artRank=j.fx->GetVariable("TransformArtRank");
    auto* motionStarted=j.fx->GetVariable("NativeMotionStarted");
    if(!rankField || !artField || !artRank || !motionStarted)co_return -1;
    const bool interrupt=j.action==interruptVisual || (j.action==beginVisual && j.flag("AppearanceRecoveryInProgress"));
    int rank=std::clamp(rankField->GetSInt(),1,10);
    if(j.action==beginVisual && !interrupt){
        auto* level=j.prop<RE::TESGlobal>("SuccubusRank");
        if(!level)co_return -1;
        rank=std::clamp(static_cast<int>(level->value),1,10);
    }
    auto art=ReadTransformArt(nullptr,rank);
    if(art.size()!=8)co_return -1;
    auto shader=[&](int i){return art[i]?art[i]->As<RE::TESEffectShader>():nullptr;};
    auto motion=[&](int i){return art[i]?art[i]->As<RE::BGSReferenceEffect>():nullptr;};
    auto visible=[&]{return actor.Is3DLoaded() && !actor.IsDead();};
    auto finished=[&]{return visible() && !j.flag("IsHenshinchu") && j.flag("IsHenshined")==enter;};
    const int start=enter?4:5, finish=enter?6:7;
    if(interrupt){
        for(int i=4;i<8;++i)co_await Motion(j,motion(i),-1.f);
        co_await Shader(j,shader(2),-1.f);
        co_return 1;
    }
    if(j.action==beginVisual){
        co_await Shader(j,shader(2),-1.f);
        bool played=false;
        if(visible()){
            for(int i=4;i<8;++i)co_await Motion(j,motion(i),-1.f);
            played=(co_await Motion(j,motion(start),120.f))==1;
        }
        motionStarted->SetBool(played);
        rankField->SetSInt(rank);artField->Pack(art);artRank->SetSInt(rank);
        if(shader(0) && shader(1)){
            co_await Shader(j,shader(0),-1.f);co_await Shader(j,shader(1),-1.f);
            if(!enter)co_await Shader(j,shader(1),0.65f+(rank-1)*0.035f);
            co_await Shader(j,shader(0),120.f);
        }
        co_return 1;
    }
    if(j.flag("AppearanceRecoveryInProgress") || !finished())co_return 1;
    co_await j.global("Utility","Wait",0.1f);
    if(!finished())co_return 1;
    co_await Shader(j,shader(0),-1.f);co_await Shader(j,shader(1),-1.f);
    bool glow=false;
    if(enter && shader(2)){
        co_await Shader(j,shader(2),-1.f);
        glow=(co_await Shader(j,shader(2),6.f))==1;
    }
    if(motionStarted->GetBool()){
        motionStarted->SetBool(false);
        if(!visible())co_return 1;
        co_await Motion(j,motion(start),-1.f);
        if(motion(finish)){co_await Motion(j,motion(finish),-1.f);co_await Motion(j,motion(finish),2.f);}
    }else if(shader(0) && shader(1)){
        if(!enter)co_await Shader(j,shader(0),0.45f+(rank-1)*0.025f);
        else if(!glow && art[3]){
            co_await j.global("Utility","Wait",0.6f);
            if(finished()) {
                try {
                    co_await j.engine(art[3],"Spell","Cast",j.ref(),j.ref());
                } catch (const Job::DispatchRejected&) {
                    SKSE::log::warn("[PSQ-VISUAL] skipped Spell.Cast form={:08X} owner={} epoch={} action={} reason=dispatch rejected",
                        art[3]->GetFormID(),j.owner,j.epoch,int(j.action));
                }
            }
        }
    }
    co_return 1;
}
}
