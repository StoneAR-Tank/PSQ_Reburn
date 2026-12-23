std::unique_ptr<art52::Panels> panels;
    bool waistLight{};
    bool divide(Canvas52* stage){
        if(retired||original||group!=rc::chest||!stage||!stage->allow||stage->clock.direction==art52::Direction::Restore||
           !geom||stage->clock.time>5.9f||stage->clock.time<rc::strike[rc::chest]-.32f)return false;
        if(!read)read=std::make_unique<ReadSurface52>();
        if(!stage->capture(*read,geom.get()))return false;
        if(!panels)panels=std::make_unique<art52::Panels>();
        return panels->build(read->mesh,read->captures);
    }
    bool paired(Canvas52& stage,const rc::Director& d,art52::Phase top,float t,float attached){
        using Pass=art52::Pass;
        using Phase=art52::Phase;
        using Fabric=art52::Fabric;
        if(!panels||!panels->ready||!read||!read->valid||read->captures!=panels->revision||
           !geom||d.reverse||original||top.pass==Pass::Empty||top.pass==Pass::Plain||top.pass==Pass::Dim||
           !read->locate(geom.get(),stage.inverse))return false;
        auto wait=(std::max)({attached,d.contact[rc::belt],rc::strike[rc::belt]});
        Phase lower=Phase::at(stage.clock,false,rc::belt,wait,d.shatter[rc::belt],false);
        if(top.pass==Pass::Shell&&lower.pass==Pass::Shell&&!readOnly){
            waistLight=true;return false;
        }
        auto originalBudget=stage.budget.used;
        auto before=stage.scratch.edgeCount,lines=stage.scratch.strokeCount;
        auto abort=[&](){
            for(auto bits=stage.budget.used&~originalBudget;bits;bits&=bits-1)stage.pages[std::countr_zero(bits)].hide();
            stage.budget.used=originalBudget;stage.scratch.edgeCount=before;stage.scratch.strokeCount=lines;
            waistLight=proxy=false;return false;
        };
        bool settled=true,any=false;
        for(int i=0;i<2;++i){
            unsigned k=i?rc::belt:rc::chest;
            auto phase=i?lower:top;
            const auto& mesh=panels->pieces[i];
            settled&=phase.pass!=Pass::Weave&&phase.pass!=Pass::Empty;
            if(phase.pass==Pass::Plain)continue;
            if(phase.pass==Pass::Empty){
                if(wait-t<.24f)stage.scratch.trace(mesh,read->rig,k,stage.space,phase,true);
                continue;
            }
            if(phase.pass==Pass::Shell)phase={Pass::Weave,1,1};
            auto result=stage.scratch.trace(mesh,read->rig,k,stage.space,phase,false,true);
            if(result==Fabric::Empty)continue;
            if(result!=Fabric::Cut||!stage.draw(phase,prop.get(),keepCutouts(geom.get(),prop.get())))return abort();
            any=true;if(i)waistLight=true;
        }
        if(settled){clearShell();reveal();}else if(!conceal())return abort();
        holding=!any&&!settled;proxy=any;
        return true;
    }
