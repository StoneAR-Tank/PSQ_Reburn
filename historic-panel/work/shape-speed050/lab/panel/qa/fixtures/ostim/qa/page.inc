struct Page {
    std::vector<Row> rows;
    int slot=-1;
    RE::FormID actor{};
    std::string member;
    void add(std::string key,std::string label,std::string value,int flags,std::string kind) {
        label=translate(std::move(label));value=translate(std::move(value));
        if(key=="SetHairColor")label="采用当前发色";
        if(key=="SetSkinColor")label="采用当前肤色";
        if(label.empty()){label=std::move(value);value.clear();}
        rows.push_back({std::move(key),std::move(kind),std::move(label),std::move(value),flags,slot,actor,member});
    }
    void toggle(const char* key,const char* label,bool on,int flags=0){
        add(key,label,on?"$PSQPanel_On":"$PSQPanel_Off",flags,"toggle");
        rows.back().toggleState=on;
    }
    void slider(const char* key,const char* label,float value,bool percent=false,int flags=0){add(key,label,std::string_view(key)=="DrainValueMultipliers"?std::format("{:.2f} ×",value):panel46::number(value)+(percent?"%":""),flags,"slider");rows.back().sliderValue=value;}
    void color(const char* key,const char* label,int rgb){add(key,label,std::format("#{:06X}",rgb&0xffffff),0,"color");}
    void header(std::string label){add("Header",std::move(label),"",1,"read");}
    void read(std::string label,std::string value){auto key=label.starts_with("$PSQ_Thrall")?label:"Read";add(key,std::move(label),std::move(value),1,"read");}
    void subject(int seat,RE::Actor* target){
        slot=seat;actor=target->GetFormID();
        const char* name=target->GetDisplayFullName();member=name?name:"";
    }
};
void RosterMember(Page& p,int i,RE::Actor* target){
    const auto suffix=std::to_string(i);
    p.subject(i,target);p.header(p.member);
    p.read("$PSQ_ThrallStatus",target->IsDead()?"$PSQ_ThrallDead":"$PSQ_ThrallAlive");
    p.read("$PSQ_ThrallLevel",std::to_string(target->GetLevel()));
    p.add("ThrallSkillDetails"+suffix,"$PSQ_ThrallSkills","$PSQ_ThrallSkillsView",0,"text");
    p.read("$PSQ_ThrallSkillRate","+50%");
    auto* race=target->GetRace();
    const auto* name=race?race->GetName():nullptr;
    p.read("$PSQ_ThrallRace",name && *name?name:"—");
    p.add("ThrallTattoo"+suffix,"$PSQ_ThrallTattoo","…",1,"menu");
    constexpr std::array pools{RE::ActorValue::kHealth,RE::ActorValue::kMagicka,RE::ActorValue::kStamina};
    constexpr std::array captions{"$PSQ_ThrallHealth","$PSQ_ThrallMagicka","$PSQ_ThrallStamina"};
    const auto* owner=target->AsActorValueOwner();
    auto amount=[](float n){
        if(!std::isfinite(n))return std::string("—");
        return std::to_string(int(std::clamp(double(n),double(INT_MIN),double(INT_MAX))));
    };
    for(size_t n=0;n<pools.size();++n)
        p.read(captions[n],owner?amount(owner->GetActorValue(pools[n]))+" / "+amount(target->GetActorValueMax(pools[n])):"—");
    p.read("$PSQ_ThrallJoined","…");
    p.add("ThrallEyes"+suffix,"$PSQ_ThrallEyes","…",1,"menu");
    p.add("ThrallRecall"+suffix,"$PSQ_ThrallRecall","$PSQ_Execute",0,"text");
    p.add("ThrallRelease"+suffix,"$PSQ_ThrallRelease","$PSQ_Execute",0,"text");
}
