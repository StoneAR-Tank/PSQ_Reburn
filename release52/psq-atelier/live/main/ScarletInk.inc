namespace ink50 {
constexpr std::array areas{"方案","身体","面部","双手","双脚"};
constexpr std::array original{"","身体纹身","面部纹身","手部纹身","足部纹身"};
constexpr std::array glowNames{"关闭","原色发光","自定义色发光"};
using Job=snapshot50::Job;
using Ink=scarlet::Ink;
struct Field{const char* key;const char* label;int section;const char* type;int Ink::*member;};
constexpr Field fields[]{
    {"tint","基础颜色",1,"color",&Ink::tint},{"opacity","不透明度",1,"slider",&Ink::opacity},
    {"mode","发光模式",1,"menu",&Ink::mode},{"glow","发光颜色",1,"color",&Ink::glow},{"intensity","发光强度",1,"slider",&Ink::intensity},
    {"tintEnergy","随能量调整纹身颜色",2,"toggle",&Ink::colorByEnergy},{"alphaEnergy","随能量调整透明度",2,"toggle",&Ink::alphaByEnergy},
    {"glowEnergy","随能量调整发光颜色",2,"toggle",&Ink::shineByEnergy},{"powerEnergy","随能量调整发光强度",2,"toggle",&Ink::powerByEnergy},
    {"high","满能量 · 纹身",2,"color",&Ink::high},{"low","低能量 · 纹身",2,"color",&Ink::low},
    {"shineHigh","满能量 · 发光",2,"color",&Ink::shineHigh},{"shineLow","低能量 · 发光",2,"color",&Ink::shineLow}
};
bool start(Job& j){
    j.quest=weilong::form<RE::TESQuest>(0xd62);
    j.actor=RE::PlayerCharacter::GetSingleton();
    if(!j.quest||!j.actor)return false;
    j.q=GameplayQuest(j.quest);return bool(j.q);
}
Ink defaults(Job& j){
    Ink ink;
    auto color=[&](const char* key,int def){
        auto* v=AutoField(j.q,key);return v && v->IsInt()?v->GetSInt()&0xffffff:def;
    };
    ink.mode=std::clamp(j.integer("TattooGlowMode"),0,2);
    ink.glow=color("CustomTattooGlowColor",ink.glow);
    ink.high=color("BPTintColorStart",ink.high);ink.low=color("BPTintColorEnd",ink.low);
    ink.shineHigh=color("BPGTintColorStart",ink.glow);ink.shineLow=color("BPGTintColorEnd",ink.shineLow);
    ink.colorByEnergy=j.flag("EnableBodyPaintTintChangeSatiation");
    ink.alphaByEnergy=j.flag("EnableBodyPaintAlphaChangeSatiation");
    ink.shineByEnergy=j.flag("EnableBodyPaintGlowTintChangeSatiation");
    ink.powerByEnergy=j.flag("EnableBodyPaintGlowAlphaChangeSatiation");
    if(auto* v=j.q->GetVariable("BPGCurrentAlpha");v && v->IsFloat() && std::isfinite(v->GetFloat()) && v->GetFloat()>0)
        ink.intensity=int(std::round(std::clamp(v->GetFloat(),0.f,3.f)*100.f));
    return ink;
}
bool blocked(int i,Job& j){
    auto* a=j.actor;auto* base=a?a->GetActorBase():nullptr;
    return IsUBEActor(nullptr,a)==1 && (i!=0 || !base || int(base->GetSex())==0);
}
bool supportsV5(Job& j){
    return tattooVisibility42::canUseFull(j.actor);
}
bool allowed(const Ink& v,std::string_view id){
    if(id=="glow" || id=="glowEnergy")return v.mode==2;
    if(id=="intensity"||id=="powerEnergy")return v.mode!=0;
    if(id=="shineHigh"||id=="shineLow")return v.mode==2 && v.shineByEnergy;
    if(id=="high"||id=="low")return v.colorByEnergy;
    return true;
}
scarlet::InkSnapshot capture(Job& j,const scarlet::State& cfg){
    return {cfg,tattooVisibility42::effective(j.actor,j.integer("SuccubusTattooSelection")),j.flag("HenshinTattoo"),j.flag("EnableDragonbornSuccubusTattoo")};
}
void rows(Job& j,std::vector<Row>& list){
    const auto cfg=scarlet::get();
    const int mask=cfg.validMask(j.flag("HenshinTattoo"));
    const bool skee=external33::HasNiOverride(nullptr);
    const bool ube=IsUBEActor(nullptr,j.actor)==1;
    const auto now=capture(j,cfg);
    const int pattern=now.mark;
    const int lv=std::clamp(runtime34::Rank(j),1,10);
    const bool chosen=pattern==scarlet::inkV5;
    const bool v5=chosen && now.active;
    const int linked=scarlet::inkMaskV5(lv);
    Ink init=defaults(j);
    for(int i=0;i<5;++i){
        bool enabled=i?bool(mask&scarlet::maskByRegion[i]):now.active;
        const bool incompatible=blocked(i,j);
        if(v5 && i)enabled=bool(linked&scarlet::maskByRegion[i]);
        if(incompatible)enabled=false;
        const auto& style=cfg.ink[i].active?cfg.ink[i]:init;
        auto add=[&](std::string k,const char* type,std::string label,std::string value,int page=0,bool disabled=false)->Row&{
            list.push_back({"Ink:"+k,type,std::move(label),std::move(value),disabled?1:0,i,0,{},page});return list.back();
        };
        auto toggle=[&](std::string k,std::string label,bool on,int section,bool disabled){
            auto& r=add(k,"toggle",label,on?"$PSQPanel_On":"$PSQPanel_Off",section,disabled);r.toggleState=on;
        };
        toggle("active",i?"启用本部位":chosen?"启用全身纹身":!pattern?"启用腹部进化":"启用固定图案",enabled,0,!skee || incompatible || (v5 && i));
        if(incompatible)add("compat","read","当前身形",i?"当前身形不支持此纹身":"此身形暂不支持",0,true);
        if(i==0){
            auto& mark=add("design","menu","纹身图案",chosen?"全身进化":!pattern?"腹部进化":std::string("固定 · ")+scarlet::designs[pattern],0,!skee || incompatible);
            mark.member=chosen?"full":pattern?"fixed":"belly";
            mark.sliderValue=chosen?0:pattern?pattern:8+lv;
            if(chosen)toggle("evolve","逐纹流光",tattooVisibility42::flowOn,0,!skee||incompatible||!v5);
            else toggle("evolve",!pattern?"腹部随等级变化":supportsV5(j)?"启用全身进化":"启用腹部进化",!pattern,0,!skee||incompatible);
        }else add("only","read","纹身图案",v5?(i==1?"请在身体页调整配色":i==2?"3 级开启面纹":i==3?"2 级开启手纹":"不显示足纹"):original[i],0,true);
        for(auto& f:fields){
            int v=style.*f.member;
            std::string_view kind=f.type;
            bool disabled=!skee || incompatible || !enabled || !allowed(style,f.key);
            if(kind=="toggle")toggle(f.key,f.label,v!=0,f.section,disabled);
            else{
                auto& r=add(f.key,f.type,f.label,kind=="color"?std::format("#{:06X}",v):kind=="menu"?glowNames[v]:std::to_string(v)+"%",f.section,disabled);
                r.sliderValue=v;
            }
        }
    }
    auto common=[&](const char* key,const char* label,bool on,bool disabled){
        list.push_back({key,"toggle",label,on?"$PSQPanel_On":"$PSQPanel_Off",disabled?1:0});list.back().toggleState=on;
    };
    common("TattooTransformOnly","全身仅变身时显示",v5||tattooVisibility42::transformOnly,!skee||v5);
    common("Ink:all","同时启用身体、面部、双手和双脚",!v5 && !ube && mask==15,!skee||ube||v5);
    if(skee){
        auto& h=scarlet::inkHistory;
        if(h.area>=0 && h.area<5 && h.available(now,h.area,h.section) && !blocked(h.area,j))
            list.push_back({"Ink:history","read","","",1,h.area,0,{},-10-h.section});
    }
    list.push_back({"InkStatus","read","纹身状态","",1});
    list.push_back({"InkRepair","text","修复纹身","›",!skee});
    list.push_back({"InkRefresh","text","强制刷新纹身","›",!skee});
}
bool run(Job& j,Task t,const Row& row,double value,Dialog& d){
    using namespace psq::scarlet;
    auto cfg=scarlet::get();
    auto k=std::string_view(row.key).substr(4);
    int i=row.slot;
    bool ube=IsUBEActor(nullptr,j.actor)==1;
    if(k=="all"){if(ube)return false;i=1;}
    if(i<0 || i>=5 || !std::isfinite(value) || value<0 || value>0xffffff || (row.flags&1) ||
       !external33::HasNiOverride(nullptr)||j.flag("UninstallPrepared")||j.flag("UninstallCleanupBusy"))return false;
    if(blocked(i,j) || (t!=Task::open && t!=Task::commit))return false;
    const auto prior=capture(j,cfg);
    const bool linked=prior.active && prior.mark==inkV5;
    if(linked && k=="evolve" && !i){
        if(t!=Task::commit)return false;
        tattooVisibility42::flowOn=!tattooVisibility42::flowOn.load();
        appearance22::Invalidate(j);
        appearance22::QueueSatietyPaint(nullptr,j.quest);
        return true;
    }
    if(linked && (k=="all" || (i && (k=="active" || (k=="reset" && row.settingsCategory==0)))))return false;
    const int liveMask=linked?inkMaskV5(runtime34::Rank(j)):cfg.validMask(j.flag("HenshinTattoo"));
    const int area=k=="all"?std::clamp(row.slot,0,4):i;
    const int section=std::clamp(row.settingsCategory,0,2);
    auto& style=cfg.ink[i];
    if(!style.active && k!="active" && k!="design" && k!="evolve" && k!="all")style=defaults(j);
    int mark=prior.mark;
    if(k=="undo"){
        auto& h=scarlet::inkHistory;
        if(t!=Task::commit||!h.available(prior,i,section))return false;
        h.before.apply(cfg);
        j.field("HenshinTattoo").SetBool(h.before.legacy);
        j.field("EnableDragonbornSuccubusTattoo").SetBool(h.before.active);
        tattooVisibility42::preferBelly=h.before.mark==0 && supportsV5(j);
        j.field("SuccubusTattooSelection").SetSInt(h.before.mark);
    }else if(k=="reset"){
        if(t!=Task::commit)return false;
        // Pattern reset only changes the selected area. Other slots and global visibility are untouched.
        if(section==0){
            if(i==0){
                cfg.manualMark=0;
                tattooVisibility42::preferBelly=false;
                j.field("SuccubusTattooSelection").SetSInt(0);
                j.field("EnableDragonbornSuccubusTattoo").SetBool(false);
            }else{
                cfg.regionMask=cfg.validMask(j.flag("HenshinTattoo"))&~maskByRegion[i];
                j.field("HenshinTattoo").SetBool(cfg.regionMask!=0);
            }
        }else{
            const auto init=defaults(j);
            for(const auto& f:fields)if(f.section==section)style.*f.member=init.*f.member;
            style.active=0;
            if(style!=init)style.active=1;
        }
    }else if(k=="captureHigh"||k=="captureLow"){
        if(t!=Task::commit || section!=2)return false;
        if(i?!(liveMask&maskByRegion[i]):!prior.active)return false;
        if(k=="captureHigh"){style.high=style.tint;style.shineHigh=style.glow;}
        else{style.low=style.tint;style.shineLow=style.glow;}
        style.active=1;
    }else if(k=="all"||k=="active"){
        if(t!=Task::commit)return false;
        if(i){
            int mask=cfg.validMask(j.flag("HenshinTattoo"));
            cfg.regionMask=k=="all"?(mask==15?0:15):mask^maskByRegion[i];
            j.field("HenshinTattoo").SetBool(cfg.regionMask!=0);
        }else{
            if(!validMark(j.integer("SuccubusTattooSelection")))j.field("SuccubusTattooSelection").SetSInt(0);
            j.field("EnableDragonbornSuccubusTattoo").SetBool(!prior.active);
        }
    }else if(k=="evolve"||k=="design"){
        if(i)return false;
        if(t==Task::open){
            const bool full=supportsV5(j);
            if(full)d.options.push_back("全身进化（默认）");
            d.options.push_back("腹部进化");
            for(int l=1;l<int(std::size(scarlet::designs));++l)d.options.push_back(std::string("固定 · ")+scarlet::designs[l]);
            d.start=psq::inkChoice::menuIndex(mark,full);
            return true;
        }
        if(k=="evolve"){
            if(mark==inkV5)return false;
            if(mark){cfg.manualMark=mark;mark=supportsV5(j)?inkV5:0;}
            else mark=cfg.manualMark && validMark(cfg.manualMark)?cfg.manualMark:8+std::clamp(runtime34::Rank(j),1,10);
            if(!prior.active && (mark==inkV5||mark==0))j.field("EnableDragonbornSuccubusTattoo").SetBool(true);
        }else{
            mark=int(value);
            if(value!=double(mark))return false;
            mark=psq::inkChoice::fromMenu(mark,supportsV5(j));
            if(!validMark(mark))return false;
            if(mark && mark!=inkV5)cfg.manualMark=mark;
            else if(prior.mark && prior.mark!=inkV5)cfg.manualMark=prior.mark;
            j.field("EnableDragonbornSuccubusTattoo").SetBool(true);
        }
        tattooVisibility42::preferBelly=mark==0 && k=="design";
        j.field("SuccubusTattooSelection").SetSInt(mark);
    }else{
        if(i?!(liveMask&maskByRegion[i]):!prior.active)return false;
        auto* f=std::find_if(std::begin(fields),std::end(fields),[&](auto& field){return k==field.key;});
        if(f==std::end(fields)||!allowed(style,k))return false;
        int& v=style.*f->member;
        std::string_view type=f->type;
        if(t==Task::open){
            d.start=v;
            if(type=="menu")for(auto name:glowNames)d.options.push_back(name);
            if(type=="slider"){d.step=5;d.low=0;d.high=k=="opacity"?100:300;d.def=k=="opacity"?100:150;}
            if(type=="color")d.def=Ink{}.*f->member;
            return true;
        }
        if(t!=Task::commit)return false;
        v=type=="toggle"?!v:int(std::round(value));
        style.active=1;
        if(!style.valid())return false;
    }
    if(t!=Task::commit||!cfg.valid())return false;
    const auto next=capture(j,cfg);
    scarlet::update([&](auto& state){
        next.apply(state);
        if(k=="undo")scarlet::inkHistory={};
        else scarlet::inkHistory.remember(prior,next,area,section);
    });
    appearance22::Invalidate(j);appearance22::QueueSatietyPaint(nullptr,j.quest);
    return true;
}
void handle(int id,Task t,const Row& row,double value){
    bool ok=false;Dialog d;std::vector<Row> rowsOut;
    try{
        Job j;
        if(t==Task::info)ok=true;
        else if(start(j)){
            if(t==Task::draw){rows(j,rowsOut);ok=!rowsOut.empty();}
            else ok=run(j,t,row,value,d);
        }
    }catch(const std::exception& e){SKSE::log::warn("[PSQ-UI] Tattoo controls: {}",e.what());}
    edit(id,[&](Result& r){r.done=true;r.error=!ok;
        if(!ok)r.message="当前身形或纹身接口不可用。";
        if(t==Task::open)r.dialog=std::move(d);
        if(t==Task::draw)r.rows=std::move(rowsOut);
        if(t==Task::info)r.message="全身进化会覆盖其他所有 PSQ 纹身。关闭后恢复各部位的设置。腹部进化只改变腹纹，固定图案不随等级变化。";
    });
}
}
