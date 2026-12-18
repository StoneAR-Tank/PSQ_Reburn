// These are selected settings. Enumerating compatible choices belongs to the
// corresponding button's open/commit handlers, never the tab's draw path.
namespace transform51 {
using Job=snapshot50::Job;
using Armor=RE::TESObjectARMO;
using Clock=std::chrono::steady_clock;

String savedText(Job& j,const char* key) {
    auto& v=j.field(key);
    return v.IsString()?String(v.GetString()):String{};
}

String body(Job& j) {
    if(!j.flag("HenshinBody"))return String("$PSQ_BodyNoChange");
    auto name=savedText(j,"TransformPresetName");
    if(!name.empty())return name;
    auto id=savedText(j,"BCNGSelectedPresetId");
    if(!id.empty())return id;
    if(j.integer("TransformPresetCatalogVersion")<1) {
        constexpr std::array old{"GT+++","性感骚鸡CBBE 3BA身形","MouseBell V2","Demonic Body"};
        int i=j.integer("SuccubusBodySelection");
        if(i>=1 && i<=int(old.size()))return String(old[i-1]);
    }
    return String("$PSQ_BCNGPresetMissing");
}

String eyes(Job& j,String localized) {
    int index=j.integer("SuccubusEyeMaterialSelection");
    if(!j.flag("HenshinEyes")||index<1)return String("$PSQ_EyeNoChange");
    if(!localized.empty())return localized;
    auto names=outfitPlanner28::ArrayField(j.q,"TransformEyeNames");
    if(names && unsigned(index)<=names->size() && (*names)[index-1].IsString())
        return String((*names)[index-1].GetString());
    return String(std::format("眼睛材质 {}",index));
}

String wings(Job& j,RE::TESDataHandler& data,String awu) {
    if(!j.flag("HenshinWings"))return String("$PSQ_WingsSwitchOff");
    if(j.integer("AWUWingID")>0)return awu.empty()?String("$PSQ_WingsSwitchOff"):awu;
    auto* item=j.prop<Armor>("PSQSuccubusWings");
    if(!item)return String("$PSQ_WingsSwitchOff");
    auto slot=outfitPlanner28::Identify(data,item);
    if(slot.part==5 && slot.selection>=1 && slot.selection<=8)
        return String(std::format("$PSQ_OutfitWing{}",slot.selection));
    auto* name=item->GetName();
    return String(name && *name?name:"$PSQ_OutfitUnavailable");
}

String outfit(Job& j,RE::TESDataHandler& data,const RE::BSTSmartPointer<RE::BSScript::Array>& sources,int part) {
    if(!runtime34::PartSelected(j,part))return String("$PSQ_PartSwitchOff");
    int source=0;
    auto* item=j.prop<Armor>(outfitPlanner28::pieceFields[part]);
    const bool hasSource=sources && sources->size()==5 && (*sources)[part].IsInt();
    if(hasSource)
        source=(*sources)[part].GetSInt();
    else if(item) { // A legacy save may still have only the actual selected armor.
        auto slot=outfitPlanner28::Identify(data,item);
        if(slot.part==part)source=slot.selection;
        if(!source && item->GetName() && *item->GetName())return String(item->GetName());
    }
    if(source==101){if(part==3 && weilong::legacyCrown())return String("$PSQ_PartSwitchOff");int b=wlSelection(part);return b<0?String("為龍之奥秘石 · 自选"):String(std::string("為龍之奥秘石 · ")+wlBundles[part][b].name);}
    if(part==3 && !outfitPlanner28::ResolveHornSource(j.q,source) && item && item->GetName() && *item->GetName())
        return String(item->GetName());
    if(!source && hasSource)return String("$PSQ_PartSwitchOff");
    if(!source)source=j.integer("SuccubusOutfitSelection");
    if(outfitPlanner28::MissingPart42(source,part))return String("$PSQ_PartSwitchOff");
    if(part==3 && source>8 && source!=100 && !j.flag("OptionalHornCatalogReady") && item && item->GetName() && *item->GetName())
        return String(item->GetName());
    return catalog38::PartName(nullptr,j.quest,part,source);
}

String hair(Job& j) {
    constexpr std::array names{"BDOR Sharvis","BDOR Rosally","BDOR Paramella","BDOR Tumerlin A"};
    const int choice=j.integer("SuccubusHairSelection");
    if(choice<1||choice>int(names.size()))return String("$PSQ_TransformHairOff");
    const char* name=names[choice-1];
    if(ResolveHairChoice(nullptr,choice))return String(name);
    return String(std::format("{}（缺少BDOR插件或对应发型）",name));
}

bool Transform(Tag*,int id,RE::TESQuest* quest,String skin,bool skinAPI,bool hide,String awu,String eyeLabel) {
    const auto start=Clock::now();
    Job j;
    if(!snapshot50::job(j,quest,id))return false;
    auto requested=start;
    edit(id,[&](Result& r){requested=r.drawRequested;});
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!data)return false;
    try{
        std::array<String,10> labels;
        snapshot50::Page p;
        const auto key=Key(nullptr,id);
        if(key=="WingRow"){
            p.add("SwitchWings","$PSQ_SwitchWings",wings(j,*data,awu).c_str(),0,"menu");
        }else if(key=="Gear"){
            labels[3]=wings(j,*data,awu);
            auto sources=outfitPlanner28::ArrayField(j.q,"TransformPartSources");
            for(int part=0;part<5;++part)labels[4+part]=outfit(j,*data,sources,part);
            p.toggle("HideOriginalAccessories","隐藏原有附加装备",hide,!IsReady(nullptr));
for(int part:{0,1,2,3,4}){
    auto key="TransformPart"+std::to_string(part);p.add(key,"$PSQ_"+key,labels[4+part].c_str(),0,"menu");
    if(part==3 && weilong::ready() && weilong::form<RE::TESGlobal>(0xcc30) && IsUBEActor(nullptr,RE::PlayerCharacter::GetSingleton())==0){
        int c=weilong::crownChoice();
        if(!c)c=menu40::SavedLegacyCrown(j);
        p.add("WLCrown","头冠",c?wlBundles[3][weilong::crownBundles[c-1]].name:"$PSQ_PartSwitchOff",0,"menu");
    }
}
p.add("SwitchWings","$PSQ_SwitchWings",labels[3].c_str(),0,"menu");
        }else if(key=="Look"){
            labels[0]=body(j);labels[1]=skin;labels[2]=eyes(j,eyeLabel);labels[9]=hair(j);
p.add("HenshinCaution","$PSQ_HenshinCaution","",0,"text");
p.add("BodySelection","$PSQ_TransformBodySelection",labels[0].c_str(),0,"menu");
p.add("BCNGTransformSkin","变身皮肤",labels[1].c_str(),!skinAPI,"menu");
p.toggle("HenshinSkin","$PSQ_EnableHenshinSkin",j.flag("HenshinSkin"));
p.color("PSQSkinColor","$PSQ_HenshinSkinColor",j.integer("PSQSkinColor"));
p.slider("HenshinSkinColorfulness","$PSQ_HenshinSkinAlpha",float(j.integer("PSQSkinColorAlpha")));
p.add("SetSkinColor","","$PSQ_SetSkinColor",0,"text");
p.add("SuccubusEyeMaterial","$PSQ_SelectEyeMaterial",labels[2].c_str(),0,"menu");
p.toggle("HenshinPenis","$PSQ_EnableHenshinPenis",j.flag("HenshinPenis"));
p.add("TransformHairMenu","$PSQ_TransformHairSelect",labels[9].c_str(),0,"menu");
p.toggle("HenshinHairColor","$PSQ_EnableHenshinHairColor",j.flag("HenshinHairColor"));
p.color("PSQSuccubusHairColorInt","$PSQ_HairColor",j.integer("PSQSuccubusHairColorInt"));
p.add("SetHairColor","","$PSQ_SetHairColor",0,"text");
        }else if(key=="Buff"){
        const int continuous=runtime34::StoredMode(j,"ContinuousAbilityMode",false);
        int buff=j.integer("HenshinBuffMode");
        if(buff<0||buff>2)buff=j.flag("HenshinBuff")?2:0;
        const std::array<int,6> modes{skinAPI,IsReady(nullptr),hide,
            continuous==1||(continuous==2 && j.flag("EnableSuccubusSpellBooster")),continuous!=2,buff};
        const int rank=runtime34::Rank(j);
        constexpr std::array keys{"HenshinBuffRateHealth","HenshinBuffRateMagicka","HenshinBuffRateStamina","HenshinBuffRateCarry"};
        std::array<float,6> amounts{};
        for(size_t i=0;i<keys.size();++i)
            amounts[i]=buff==1?float(std::clamp(rank,1,10)*10):buff==2?(std::max)(0.f,j.field(keys[i]).GetFloat()):0.f;
        amounts[4]=buff==1?50.f:buff==2?j.field("SuccubusArmorMagnitude").GetFloat():0.f;
        amounts[5]=float(std::clamp(rank,0,10))*(std::max)(0.f,amounts[4]);
p.toggle("EnableSuccubusSpellBooster","$PSQ_EnableSuccubusSpellBooster",modes[3]!=0,modes[4]);
for(auto key:{"CanWalkOnTheWater","HenshinIsCrime","HenshinFear"})
    p.toggle(key,("$PSQ_"+std::string(key)).c_str(),j.flag(key));
p.add("TransformBuffMode","$PSQ_HenshinBuff",modes[5]==1?"$PSQ_TransformBuffRank":modes[5]==2?"$PSQ_TransformBuffManual":"$PSQ_TransformBuffOff",0,"menu");
constexpr std::array rates{"HenshinBuffRateHealth","HenshinBuffRateMagicka","HenshinBuffRateStamina","HenshinBuffRateCarry"};
for(size_t n=0;n<rates.size();++n)p.slider(rates[n],("$PSQ_"+std::string(rates[n])).c_str(),amounts[n],true,modes[5]!=2);
p.slider("SuccubusArmorMagnitude","$PSQ_TransformArmorPerRank",amounts[4],false,modes[5]!=2);
p.add("ArmorCurrent","$PSQ_TransformArmorCurrent",std::to_string(int(amounts[5]))+" 点",1,"read");
        }else if(key=="Triggers"){
p.toggle("AllowHenshinAddExposure","$AllowHenshinAddExposure",j.flag("AllowHenshinAddExposure"));
p.toggle("AllowHenshinConsumeEnergy","$AllowHenshinConsumeEnergy",j.flag("AllowHenshinConsumeEnergy"));
p.slider("HenshinConsumeEnergy","$HenshinConsumeEnergy",j.field("HenshinConsumeEnergy").GetFloat());
        }else return false;
        bool published=p.publish(id);
        if(published)SKSE::log::info("[PSQ-PERF] panel51 ticket={} tab=1 route=saved-settings dispatchAndProviderMs={:.2f} nativeRowsMs={:.2f}",
            id,std::chrono::duration<double,std::milli>(start-requested).count(),
            std::chrono::duration<double,std::milli>(Clock::now()-start).count());
        return published;
    }catch(const std::exception& e){
        SKSE::log::warn("PSQ panel51 transformation read fallback ticket={} cause={}",id,e.what());
        return false;
    }
}
}
