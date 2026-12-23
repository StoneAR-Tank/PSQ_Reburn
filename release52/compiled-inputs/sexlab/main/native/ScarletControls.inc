// Sliders edit the same quest fields the original two panel callbacks use. Keep
    // the last intent for each axis until Papyrus acknowledges the previous one.
    static constexpr int scaleID=260,scaleReset=262,scaleBoth=264,scaleGate=265,scaleMinus=267;
    static constexpr std::array scaleKeys{"SuccubusGenitals","SuccubusScrotum"};
    static constexpr std::array gateKeys{"EnableGenitalsChangeSuccubus","EnableScrotumChangeSuccubus"};
    static constexpr int panelMotion=281, panelHints=282, panelGlint=283, panelReverse=284, panelStep=285;
    static constexpr int soundMain=286, soundHover=287, soundGain=288, wheelDevice=289, cueFirst=290, resetPrefs=297;
    static constexpr int helpGlobal=299, undoID=300, resetSection=301;
    std::optional<scarlet::State> previousPrefs;
    int playing=-1;
    int scaleInFlight=-1;
    std::array<int,2> scaleQueue{},scaleUndo{};
    bool scaleCanUndo=false;
    const Row* byKey(std::string_view key) const{
        auto it=std::find_if(rows.begin(),rows.end(),[&](auto& row){return row.key==key;});
        return it!=rows.end()?&*it:nullptr;
    }
    int buttonFor(std::string_view key)const{
        const auto list=filtered();
        const auto first=tab==1?sheet:sheet*perSheet;
        for(int j=first;j<int(list.size()) && j<first+(tab==1?transformRowsPerSheet:perSheet);++j)
            if(list[j]->key==key)return rowId(j-first);
        return -1;
    }
    bool scalePage()const{
        return tab==1 && category==4 && transformPart==3 && transformSide==TransformSide::part &&
            !sidebarClosed && screen==Screen::rows;
    }
    bool scaleAvailable()const{
        const auto* equipment=byKey(transformSection?"PlayerHumanSchlong":"PlayerSuccubusSchlong");
        return equipment && !(equipment->flags&1) && (equipment->value.starts_with("TRX ") ||
            equipment->value=="UBE 原生部件" || equipment->value.starts_with("UBE Native"));
    }
    bool axisEnabled(int i)const{
        if(i<0 || i>1 || !scalePage() || !scaleAvailable())return false;
        auto* gate=byKey(gateKeys[i]);auto* axis=byKey(scaleKeys[i]);
        return axis && !(axis->flags&1) && gate && gate->toggleState.value_or(false) &&
            axis->sliderValue && std::isfinite(*axis->sliderValue);
    }
    int axisValue(int i)const{
        const auto* r=byKey(scaleKeys[i]);double value=r?r->sliderValue.value_or(1.):1.;
        return std::isfinite(value)?int(std::round(std::clamp(value,.25,3.)*100)):100;
    }
    void pumpScale(){
        if(pending)return;
        for(int i=0;i<2;++i)if(scaleQueue[i]){
            int raw=std::exchange(scaleQueue[i],0);
            selected={"Scale50:"+std::to_string(i),"slider",scaleKeys[i],{},0};
            scaleInFlight=i;
            request(Task::commit,raw*.01);
            return;
        }
    }
    bool setAxis(int i,int amount,bool history=true){
        if(!axisEnabled(i) || (pending && scaleInFlight<0))return false;
        amount=std::clamp(amount,25,300);
        if(amount==axisValue(i))return false;
        if(history){scaleUndo={axisValue(0),axisValue(1)};scaleCanUndo=true;}
        for(auto& r:rows)if(r.key==scaleKeys[i]){
            r.sliderValue=amount*.01;r.value=std::format("{:.2f}",*r.sliderValue);break;
        }
        scaleQueue[i]=amount;focus=scaleID+i;dirty=true;notice.clear();
        pumpScale();
        return true;
    }
    bool finishScale(const transform47::Result& r){
        if(r.task!=Task::commit || scaleInFlight<0)return false;
        scaleInFlight=-1;
        if(r.error){
            scaleQueue={};scaleCanUndo=false;notice=writeFailed();pages={};request(Task::draw);return true;
        }
        pages[4]=rows;
        pumpScale();
        return true;
    }
    bool bothAxes(bool undo){
        if(undo && !scaleCanUndo)return false;
        auto before=std::array{axisValue(0),axisValue(1)};
        bool changed=false;
        for(int i=0;i<2;i++)changed|=setAxis(i,undo?scaleUndo[i]:100,false);
        if(changed){scaleUndo=before;scaleCanUndo=!undo;}
        return changed;
    }
    bool moveScale(int id,int delta,bool fine,bool coarse,bool wheel,bool reset=false){
        if(!scalePage() || id<scaleID || id>scaleID+1)return false;
        const auto p=scarlet::get();
        int i=id-scaleID;
        return setAxis(i,reset?100:scarlet::nextPercent(axisValue(i),wheel && p.reverse?-delta:delta,p.step,fine,coarse));
    }
    bool scaleAction(int id,double ratio){
        if(!scalePage())return false;
        if(id==scaleBoth || id==resetSection || id==undoID)return bothAxes(id==undoID);
        if(id>=scaleID && id<scaleID+2){
            if(ratio>=0)return setAxis(id-scaleID,25+int(std::round(275*std::clamp(ratio,0.,1.))));
            return false;
        }
        if(id>=scaleReset && id<scaleReset+2)return setAxis(id-scaleReset,100);
        if(id>=scaleMinus && id<scaleMinus+4)return moveScale(scaleID+(id-scaleMinus)/2,(id-scaleMinus)%2?1:-1,false,false,false);
        if(id>=scaleGate && id<scaleGate+2 && !pending && scaleAvailable()){
            int i=id-scaleGate;const auto* gate=byKey(gateKeys[i]);
            if(!gate || (gate->flags&1))return false;
            selected=*gate;selected.key="Scale50:"+std::to_string(i);scaleCanUndo=false;
            request(Task::commit,gate->toggleState.value_or(false)?-1.:axisValue(i)*.01);return true;
        }
        return false;
    }
    bool prefPage()const{return tab==4 && screen==Screen::rows && category>=4;}
    bool editPref(int id,double ratio=-1,int direction=1,bool reset=false){
        if(!prefPage())return false;
        auto s=scarlet::get();
        auto old=s;
        if(id==soundMain)s.audio=!s.audio;
        else if(id==soundHover && s.audio)s.hover=!s.hover;
        else if(id==soundGain && s.audio && ratio>=0)s.volume=std::clamp(int(std::round(ratio*100)),0,100);
        else if(id==panelMotion)s.effects=!s.effects;
        else if(id==panelHints)s.tips=!s.tips;
        else if(id==panelGlint)s.glints=!s.glints;
        else if(id==panelReverse)s.reverse=!s.reverse;
        else if(id==panelStep){
            constexpr int list[]{1,5,10};
            int i=s.step==1?0:s.step==5?1:2;
            s.step=reset?5:list[(i+(direction<0?2:1))%3];
        }else if(id==wheelDevice){
            s.wheel=reset?0:(s.wheel+(direction<0?2:1))%3;
        }else if(id==undoID && previousPrefs){
            auto restore=*previousPrefs;
            s.audio=restore.audio;s.volume=restore.volume;s.hover=restore.hover;
            s.effects=restore.effects;s.tips=restore.tips;s.glints=restore.glints;s.reverse=restore.reverse;s.step=restore.step;s.wheel=restore.wheel;
        }else if(id==resetPrefs || id==resetSection){
            if(category==5){s.audio=s.hover=1;s.volume=100;}
            else{s.effects=s.tips=s.glints=1;s.reverse=0;s.step=5;s.wheel=0;}
        }else return false;
        if(old==s)return false;
        if(id==undoID)previousPrefs.reset();else previousPrefs=old;
        scarlet::update([&](auto& shared){
            shared.audio=s.audio;shared.volume=s.volume;shared.hover=s.hover;
            shared.effects=s.effects;shared.tips=s.tips;shared.glints=s.glints;shared.reverse=s.reverse;shared.step=s.step;shared.wheel=s.wheel;
        });
        dirty=true;return true;
    }
