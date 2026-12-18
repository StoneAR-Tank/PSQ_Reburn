namespace snapshot50 {
using Job=appearance22::Job;
using Quest=RE::TESQuest;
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
    void slider(const char* key,const char* label,float value,bool percent=false,int flags=0){add(key,label,panel46::number(value)+(percent?"%":""),flags,"slider");}
    void color(const char* key,const char* label,int rgb){add(key,label,std::format("#{:06X}",rgb&0xffffff),0,"color");}
    void header(std::string label){add("Header",std::move(label),"",1,"read");}
    void read(std::string label,std::string value){add("Read",std::move(label),std::move(value),1,"read");}
    bool publish(int id) {
        bool accepted=false;
        edit(id,[&](Result& r){if(r.task==Task::draw){r.rows=std::move(rows);accepted=true;}});
        return accepted;
    }
    void subject(int seat,RE::Actor* target){
        slot=seat;actor=target->GetFormID();
        const char* name=target->GetDisplayFullName();member=name?name:"";
    }
};
bool job(Job& j,Quest* q,int ticket){
    if(!q||!Valid(nullptr,ticket))return false;
    j.quest=q;j.q=GameplayQuest(q);return bool(j.q);
}
bool Transform(Tag*,int id,Quest* q,std::vector<String> labels,std::vector<float> amounts,std::vector<int> modes) {
    Job j;
    if(labels.size()!=10||amounts.size()!=6||modes.size()!=7||!job(j,q,id))return false;
    Page p;
    try {
#include "PanelTransformRows50.inc"
    }catch(const std::exception&){return false;}
    return p.publish(id);
}
bool Drain(Tag*,int id,Quest* q) {
    Job j;if(!job(j,q,id))return false;
    Page p;
    try {
#include "PanelDrainRows50.inc"
    }catch(const std::exception&){return false;}
    return p.publish(id);
}
void RosterHeading(Page& p,int count,int capacity){
    p.read("$PSQ_ThrallCapacity",std::to_string(count)+" / "+std::to_string(capacity));
    p.read("$PSQ_ThrallUnlock","7级1名，8级2名，9级3名，10级4名");
    p.add("ThrallRefresh","$PSQ_ThrallRefresh","$PSQ_Execute",0,"text");
    p.read("$PSQ_ThrallRule","$PSQ_ThrallRuleValue");
    p.header("$PSQ_ThrallRoster");
}
bool RosterOverview(int id,Quest* q){
    Job j;
    auto* holder=weilong::form<Quest>(41485);
    if(!holder || !job(j,q,id))return false;
    try{
        std::array<RE::Actor*,4> members{};
        int count=0;
        for(int i=0;i<4;++i){members[i]=ThrallAt(holder,i);if(members[i])++count;}
        const bool eligible=runtime34::Succubus(j) && !j.flag("UninstallPrepared") && !j.flag("UninstallCleanupBusy");
        Page p;RosterHeading(p,count,eligible?psq::rules::ThrallCapacity(runtime34::Rank(j)):0);
        for(int i=0;i<4;++i)if(members[i]){p.subject(i,members[i]);p.header(p.member);}
        return p.publish(id);
    }catch(const std::exception&){return false;}
}
bool Thralls(Tag*,int id,Quest* q,std::vector<RE::Actor*> members,std::vector<String> tattoos,
            std::vector<String> eyes,std::vector<float> joined,std::vector<int> settings){
    Job j;if(!job(j,q,id)||members.size()!=4||tattoos.size()!=4||eyes.size()!=4||joined.size()!=4||settings.size()!=4)return false;
    Page p;
    try{
        p.header("$PSQ_ThrallMagic");
        auto* player=j.prop<RE::Actor>("PlayerRef");
        if(!player)return false;
        auto* curse=j.prop<RE::SpellItem>("SuccubusCurseSpell");
        auto* cloak=j.prop<RE::SpellItem>("SuccubusArousalCloakSpell");
        bool manual=runtime34::AbilityMode(j)==2;
        p.toggle("SuccubusCurseSpell","$PSQ_ThrallSpell",curse&&player->HasSpell(curse),!manual||runtime34::Rank(j)<7);
        p.toggle("SuccubusArousalCloakSpell",cloak?cloak->GetName():"",cloak&&player->HasSpell(cloak),!manual);
        RosterHeading(p,settings[0],settings[1]);
        const float today=runtime34::Global(j,"GameDaysPassed");
        for(int i=0;i<4;++i){
            auto* target=members[i];if(!target)continue;
            const auto suffix=std::to_string(i);p.subject(i,target);p.header(p.member);
            p.read("$PSQ_ThrallStatus",target->IsDead()?"$PSQ_ThrallDead":"$PSQ_ThrallAlive");
            p.read("$PSQ_ThrallLevel",std::to_string(target->GetLevel()));
            p.add("ThrallSkillDetails"+suffix,"$PSQ_ThrallSkills","$PSQ_ThrallSkillsView",0,"text");
            p.read("$PSQ_ThrallSkillRate","+50%");
            auto* race=target->GetRace();p.read("$PSQ_ThrallRace",race?race->GetName():"");
            p.add("ThrallTattoo"+suffix,"$PSQ_ThrallTattoo",tattoos[i].c_str(),!settings[2],"menu");
            constexpr std::array pools{RE::ActorValue::kHealth,RE::ActorValue::kMagicka,RE::ActorValue::kStamina};
            constexpr std::array captions{"$PSQ_ThrallHealth","$PSQ_ThrallMagicka","$PSQ_ThrallStamina"};
            const auto* actorValues=target->AsActorValueOwner();
            for(size_t n=0;n<pools.size();++n)
                p.read(captions[n],std::to_string(int(actorValues->GetActorValue(pools[n])))+" / "+std::to_string(int(target->GetActorValueMax(pools[n]))));
            p.read("$PSQ_ThrallJoined",std::to_string(int(today-joined[i]))+" 天");
            p.add("ThrallEyes"+suffix,"$PSQ_ThrallEyes",eyes[i].c_str(),!settings[3],"menu");
            p.add("ThrallRecall"+suffix,"$PSQ_ThrallRecall","$PSQ_Execute",0,"text");
            p.add("ThrallRelease"+suffix,"$PSQ_ThrallRelease","$PSQ_Execute",0,"text");
        }
    }catch(const std::exception&){return false;}
    return p.publish(id);
}
bool Detail(Tag*,int id,int slot,RE::Actor* target,std::vector<String> skills,std::vector<String> names){
    if(!Valid(nullptr,id)||!target||slot<0||slot>3||skills.size()!=names.size())return false;
    Page p;p.subject(slot,target);
    p.add("ThrallSkillsBack","$PSQ_ThrallSkillsBack","",0,"text");p.header(p.member);
    p.read("$PSQ_ThrallSkillRate","+50%");p.header("$PSQ_ThrallSkillsBase");
    const auto* actorValues=target->AsActorValueOwner();
    for(size_t i=0;i<skills.size();++i){
        auto av=RE::ActorValueList::LookupActorValueByName(skills[i].c_str());
        if(static_cast<unsigned>(av)>=static_cast<unsigned>(RE::ActorValue::kTotal))return false;
        p.read(names[i].c_str(),panel46::number(actorValues->GetBaseActorValue(av)));
    }
    return p.publish(id);
}
// The live widget is the receipt. A load, external widget setter, or SkyUI reset
// therefore cannot leave a process-local cache telling a new widget it is current.
std::vector<float> HudPlan(Tag*,Quest* host,float ratio,bool force,float alpha){
    if(!host||!std::isfinite(ratio)||!std::isfinite(alpha))return {};
    auto* vm=VM::GetSingleton();auto* policy=vm?vm->GetObjectHandlePolicy():nullptr;
    Job bar,widget,owner;
    if(!policy||!vm->FindBoundObject(policy->GetHandleForObject(host->GetFormType(),host),"SuccubusEnergyBarUpdate",bar.q)||!bar.q)return {};
    try{
        widget.q=bar.field("EnergyBar").GetObject();
        if(!widget.q)return {};
        owner.quest=bar.prop<Quest>("PSQ");
        owner.q=owner.quest?GameplayQuest(owner.quest):nullptr;
        if(!owner.q)return {};
        auto* data=RE::TESDataHandler::GetSingleton();
        auto* identity=data?data->LookupForm<RE::TESGlobal>(0xDAF,"PSQ PlayerSuccubusQuest.esm"):nullptr;
        const float desired=bar.flag("EnegyBarVisible")&&identity&&int(identity->value)==1?100.f:0.f;
        const float current=(std::max)(0.f,runtime34::Global(owner,"SuccubusEnergy"));
        const float max=(std::max)(0.f,owner.field("MaxEnergy").GetFloat());
        constexpr std::array thresholds{"ColorChangeThreshould01","ColorChangeThreshould02","ColorChangeThreshould03"};
        constexpr std::array first{"EnergyBarColor1A","EnergyBarColor2A","EnergyBarColor3A","EnergyBarColor4A"};
        constexpr std::array second{"EnergyBarColor1B","EnergyBarColor2B","EnergyBarColor3B","EnergyBarColor4B"};
        size_t tier=0;while(tier<thresholds.size()&&ratio<bar.field(thresholds[tier]).GetFloat())++tier;
        int a=bar.integer(first[tier]),b=bar.integer(second[tier]);
        if(a<0||a>0xffffff||b<0||b>0xffffff)return {};
        const bool numbers=current!=widget.field("EnergyCurrent").GetFloat()||max!=widget.field("EnergyMaximum").GetFloat();
        const bool colors=a!=widget.integer("_primaryColor")||b!=widget.integer("_secondaryColor")||widget.integer("_flashColor")!=-1;
        const bool push=force||(desired>0&&alpha==0);
        return {desired,current,max,float(a),float(b),float(desired!=alpha),float(numbers),float(push||ratio!=widget.field("_percent").GetFloat()),
                float(colors),float(push)};
    }catch(const std::exception&){return {};}
}
void Bind(RE::BSScript::IVirtualMachine* vm){
    vm->RegisterFunction("Transform","PSQPanel50",Transform);
    vm->RegisterFunction("Drain","PSQPanel50",Drain);
    vm->RegisterFunction("Thralls","PSQPanel50",Thralls);
    vm->RegisterFunction("Detail","PSQPanel50",Detail);
    vm->RegisterFunction("HudPlan","PSQPanel50",HudPlan);
}
}
