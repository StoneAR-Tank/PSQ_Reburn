    bool bodyProportionPage() const {
        return transformSide==TransformSide::part && transformPart==8 && transformSection==0;
    }

    panel46::ProportionChanges shapeChanges;
    bool writingShape() const{return shapeChanges.writing>=0;}
    // Only the active proportions page owns the editable height. Other pages
    // continue to show their last snapshot, even if they use the same slider IDs.
    std::string heightCard(std::string cached) const {
        if(tab!=1 || category!=4 || screen!=Screen::rows || !bodyProportionPage())return cached;
        const auto& height=panel46::bodyProportionSliders[0];
        for(const auto& r:rows)if(r.key==height.key && r.sliderValue && std::isfinite(*r.sliderValue)){
            const double n=editingProportion==height.id ? editedProportion : *r.sliderValue;
            if(std::isfinite(n))return panel46::sliderValueText(height.key,n);
        }
        return cached;
    }
    void rejectBody(std::string message){
        for(auto& r:rows){
            const auto* spec=panel46::bodyProportionSlider(r.key);
            if(!spec)continue;
            if(auto prior=shapeChanges.confirmed[panel46::bodyAxis(spec->id)]){
                r.sliderValue=*prior;r.value=panel46::sliderValueText(spec->key,*prior);
            }
        }
        editingProportion=-1;
        shapeChanges.clear();pages[4].reset();notice=std::move(message);dirty=true;
        request(Task::draw);
    }
    void pumpBody(){
        if(pending)return;
        const int i=shapeChanges.pop();
        if(i<0)return;
        auto* row=byKey(panel46::bodyProportionSliders[i].key);
        if(!row || (row->flags&1)){
            rejectBody(writeFailed());return;
        }
        selected=*row;
        value=shapeChanges.sent=*shapeChanges.latest[i];
        shapeChanges.latest[i].reset();
        request(Task::commit,value);
    }
    bool finishBody(const transform47::Result& r){
        if(r.task!=Task::commit || !writingShape())return false;
        const int axis=std::exchange(shapeChanges.writing,-1);
        if(r.error || r.key!=panel46::bodyProportionSliders[axis].key){
            rejectBody(r.message.empty()?writeFailed():r.message);return true;
        }
        shapeChanges.confirmed[axis]=shapeChanges.sent;
        if(shapeChanges.queued()){pumpBody();return true;}
        // One authoritative read after a burst, never between queued writes.
        shapeChanges.clear();pages[4].reset();
        if(!r.message.empty())notice=r.message;
        request(Task::draw);return true;
    }
    bool commitBodyProportion(const panel46::BodyProportionSlider& slider,double ratio) {
        if(sidebarClosed || sidebarProgress()>.05f || !std::isfinite(ratio) || ratio<0. || (pending&&!writingShape()))return false;
        auto row=std::find_if(rows.begin(),rows.end(),[&](const Row& r){return r.key==slider.key;});
        if(row==rows.end() || !row->sliderValue || !std::isfinite(*row->sliderValue) || (row->flags&1))return false;
        const double next=slider.at(ratio);
        if(std::abs(*row->sliderValue-next)<.000001)return false;
        const int axis=panel46::bodyAxis(slider.id);
        if(axis<0)return false;
        if(!shapeChanges.confirmed[axis])shapeChanges.confirmed[axis]=*row->sliderValue;
        row->sliderValue=next;row->value=panel46::sliderValueText(slider.key,next);
        shapeChanges.set(axis,next);
        dirty=true;focus=slider.id;notice.clear();
        pumpBody();return true;
    }
    bool nudgeBody(int id,int ticks,bool reset){
        if(tab!=1 || screen!=Screen::rows || !bodyProportionPage())return false;
        const int i=panel46::bodyAxis(id);
        if(i<0)return false;
        const auto& slider=panel46::bodyProportionSliders[i];
        auto* row=byKey(slider.key);
        if(!row || (row->flags&1) || !row->sliderValue || !std::isfinite(*row->sliderValue))return false;
        const double from=editingProportion==id?editedProportion:*row->sliderValue;
        const double target=std::clamp(reset?100./slider.displayFactor:from+ticks*slider.step,slider.low,slider.high);
        editingProportion=-1;
        return commitBodyProportion(slider,(target-slider.low)/(slider.high-slider.low));
    }

    bool editBodyProportion(std::string_view key,int multiplier=1) {
        if(editingProportion<0)return false;
        for(const auto& slider:panel46::bodyProportionSliders){
            if(slider.id!=editingProportion)continue;
            if(key=="left" || key=="right"){
                editedProportion=std::clamp(editedProportion+(key=="left"?-slider.step:slider.step)*multiplier,
                                            slider.low,slider.high);
            }else if(key=="ok" || key=="back"){
                editingProportion=-1;
                if(key=="ok")commitBodyProportion(slider,(editedProportion-slider.low)/(slider.high-slider.low));
            }else if(key!="up" && key!="down")return false;
            dirty=true;
            return true;
        }
        return false;
    }

