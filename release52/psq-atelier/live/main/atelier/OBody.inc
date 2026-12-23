// Only compiled by the OBody variant. The relay still owns the only
    // authoritative preset transaction, including reversal and its ticket.
    struct OSession {
        struct Read final:morphRace50::Body::Values {
            art52::OBLayer52 layer;
            void Visit(morphRace50::Ref*,const char* name,const char* key,float x)override{
                layer.accept(name,key,x);
            }
        };
        art52::OBLayer52 before,after;
        art52::ReceiptWindow52 window{};
        bool pending{},submitted{},moving{};
        float pollAfter{};
        unsigned checks{};
    } ob;
    void obBefore(Player* p,float time){
        auto* api=morphRace50::api;
        if(!api||admit.active||!p||!p->Is3DLoaded()||!p->GetActorBase()||
           p->GetActorBase()->GetFormID()!=baseID||!ob.window.arm(time,admit.reverse))return;
        auto* ui=RE::UI::GetSingleton();
        if(!ui||ui->IsMenuOpen(RE::RaceSexMenu::MENU_NAME)||api->HasBodyMorphKey(p,m50::renderKey))return;
        OSession::Read previous;api->VisitMorphValues(p,previous);
        if(previous.layer.invalid||!m50::additive(*api,p))return;
        ob.before=std::move(previous.layer);
        ob.pending=true;ob.pollAfter=time;ob.checks=0;
    }
    void obResult(bool success){
        if(!ob.pending)return;
        if(!success){ob.pending=false;return;}
        ob.submitted=true;
    }
    void obFrame(Player* p,AV* host,float time){
        if(!ob.pending||!ob.submitted)return;
        auto* r=morphRace50::api;
        auto* ui=RE::UI::GetSingleton();
        auto finish=[&](){
            ob.pending=ob.moving=false;
            restoreGeometry(p);
        };
        if(!r||!ui||!p||!p->GetActorBase()||p->GetActorBase()->GetFormID()!=baseID||
           p->GetActorBase()->GetWeight()!=weight||r->HasBodyMorphKey(p,m50::renderKey)||
           ui->IsMenuOpen(RE::RaceSexMenu::MENU_NAME)||time>=ob.window.end){
            finish();return;
        }
        if(!ob.moving&&time<ob.pollAfter)return;
        const bool changedBody=inspect501(p);
        if(!assessedClone||assessedClone==stamp(host)||!safePreview||usingRoyal){
            if(visibleSample)restoreGeometry(p);
            return;
        }
        auto generation=morph54::outfitRevision50.load(std::memory_order_acquire);
        auto replaced=outfitRevision!=generation;
        auto changed=topology.changed(collect(p,host))||replaced||changedBody;
        if(!ob.moving||time>=ob.pollAfter||changed){
            OSession::Read current;r->VisitMorphValues(p,current);
            ob.pollAfter=time+(ob.moving?.048f:.012f);++ob.checks;
            if(current.layer.invalid){finish();return;}
            if(!ob.moving){
                if(!ob.before.difference(current.layer,plan))return;
                if(!ob.window.arm(time,admit.reverse)){finish();return;}
                ob.after=std::move(current.layer);
                ob.moving=true;
                SKSE::log::info("[PSQ-ATELIER] OBody start={:.3f} end={:.3f} channels={} reverse={}",
                    ob.window.start,ob.window.end,plan.channels.size(),admit.reverse);
            }else if(ob.after.values!=current.layer.values){
                // A new assignment belongs to its owner. Never bend it toward
                // the previous cast or reset any persistent morph key.
                finish();return;
            }
        }
        const auto phase=ob.window.at(time);
        if(phase>=1.f){finish();return;}
        if(visibleSample&&!rate.draw(plan,phase,time,changed,false))return;
        outfitRevision=generation;
        const auto started=Clock::now();
        visibleSample=true;
        if(fast.draw(*r,p,plan,1-phase,false,false,changedBody,replaced,true))
            rate.record(phase,time,ms(started),changed);
    }
