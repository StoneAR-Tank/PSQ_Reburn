// Leaf owns visibility, canvas owns only private pixels. Empty, partial and
// fully settled frames all pass through the same compare-and-release logic.
    std::unique_ptr<ReadSurface52> read;
    bool proxy{},readOnly{};
    float warmAt{};
    void clearShell(){
        if(shell&&prop&&prop->effectData.get()==shell.get())prop->SetEffectShaderData({});
        shell={};restoreGlow();
    }
    void reveal(){
        if(hidden&&geom&&geom->GetAppCulled()&&!ownership.Contains(geom.get()))geom->SetAppCulled(false);
        hidden=false;
    }
    bool conceal(){
        if(!geom||ownership.Contains(geom.get())||(!hidden&&geom->GetAppCulled()))return false;
        clearShell();hidden=true;
        if(!geom->GetAppCulled())geom->SetAppCulled(true);
        return true;
    }
#include "PanelPass.inc"
    void play(Canvas52* canvas,float t,float attached,const rc::Director& d){
        using Pass=art52::Pass;
        using Phase=art52::Phase;
        using Fabric=art52::Fabric;
        proxy=holding=waistLight=false;
        if(retired||!geom||!prop)return;
        if(ownership.Contains(geom.get())||!matches()||(!hidden&&geom->GetAppCulled())||
           prop.get()!=geom->GetGeometryRuntimeData().shaderProperty.get()){
            retire();return;
        }
        if(!canvas||!canvas->allow){
            if(!readOnly)apply(t,attached,&d);
            else reveal();
            return;
        }
        auto& stage=*canvas;
        const bool delayed=!d.reverse&&!original&&!d.has(group);
        const bool settled=!d.reverse&&!original&&((d.expired&rc::nth(group))||
            attached>rc::adapter::latestArrival||(delayed&&t>rc::Director::lastMount));
        const float hit=delayed?rc::finish+1:(std::max)({d.contact[group],attached,rc::strike[group]});
        const float off=(std::max)(d.shatter[group],(std::min)(hit+.26f,rc::finish-.2f));
        bool fold=group==rc::wing&&(!read||!read->animated);
        Phase phase=settled?Phase{}:Phase::at(stage.clock,original,group,hit,off,fold);
        if(paired(stage,d,phase,t,attached))return;
        const bool incoming=!original&&!d.reverse&&!settled;
        const bool aim=incoming&&t>=rc::strike[group]-.235f&&t<=hit+.10f;
        const bool prefetch=original&&t>=warmAt&&t<(d.reverse?.21f:rc::score52::strip.start);
        if(prefetch||aim||phase.needsMesh()||(readOnly&&phase.pass==Pass::Shell)){
            if(!read)read=std::make_unique<ReadSurface52>();
            if(!read->valid||phase.needsMesh()||aim||phase.pass==Pass::Shell){
                if(readOnly&&phase.pass==Pass::Shell)phase={Pass::Weave,1,1,phase.age};
                bool preview=!phase.needsMesh();
                if(preview&&!aim)stage.capture(*read,geom.get());
                else{
                    auto edges=stage.scratch.edgeCount,lines=stage.scratch.strokeCount;
                    auto result=stage.trace(*read,geom.get(),group,phase,preview);
                    if(!preview){
                        if(result==Fabric::Empty){
                            phase.pass=phase.pass==Pass::Flake?Pass::Plain:Pass::Empty;
                        }else if(result==Fabric::Cut&&stage.draw(phase,prop.get(),keepCutouts(geom.get(),prop.get()))){
                            proxy=true;
                            // Fracture is an overlay. The real material shows
                            // through each opening. Folded wings instead use
                            // a textured pose underneath the fragment layer.
                            if(phase.pass==Pass::Flake){
                                clearShell();reveal();
                                if(phase.spread<1&&!read->animated&&group==rc::wing){
                                    auto under=Phase{Pass::Fold,1,phase.spread};
                                    if(stage.trace(*read,geom.get(),group,under,false)==Fabric::Cut&&
                                       stage.draw(under,prop.get(),true))conceal();
                                }
                            }else conceal();
                            return;
                        }else if(result==Fabric::Plain){
                            phase.pass=original?Pass::Dim:Pass::Plain;
                        }else if(result==Fabric::Shell){
                            phase.pass=Pass::Shell;
                        }else{
                            stage.scratch.edgeCount=edges;stage.scratch.strokeCount=lines;
                            // A cold GPU read can still be in flight. Keep
                            // the timed shader on the real object this frame.
                            if(!readOnly)apply(t,attached,&d);
                            else reveal();
                            return;
                        }
                    }
                }
            }
        }
        if(phase.pass==Pass::Empty){holding=true;conceal();return;}
        if(phase.pass==Pass::Plain){clearShell();reveal();return;}
        if(readOnly){reveal();return;}
        if(phase.pass==Pass::Shell){
            const float a=gentle?.66f:.96f;
            auto stageCue=rc::adapter::Surface{a,gentle?.55f:.94f,false,phase.age,off-t};
            apply(t,attached,&d,&stageCue);return;
        }
        if(phase.pass==Pass::Dim){
            const float w=d.reverse?rc::score52::returnLight.smooth(t):rc::score52::ignition.smooth(t);
            auto stageCue=rc::adapter::Surface{w*(gentle?.38f:.71f),w*(gentle?.41f:.84f),false,t,1.f};
            apply(t,attached,&d,&stageCue);return;
        }
        apply(t,attached,&d);
    }
