// Classify controls by their stable VM keys before translating section titles.
static bool isPlayerTattoo(const std::string& key){
    static constexpr std::array keys{"TattooTransformOnly", "DragonbornSuccubusTattoo", "SuccubusTattooSelection", "CustomTattooGlowColor", "TattooGlowMode", "HenshinTattoo", "EnableBodyPaintTintChangeSatiation", "EnableBodyPaintAlphaChangeSatiation", "EnableBodyPaintGlowTintChangeSatiation", "EnableBodyPaintGlowAlphaChangeSatiation", "GetCurrentColorAsMax", "GetCurrentColorAsMin"};
    return std::any_of(keys.begin(),keys.end(),[&](auto name){return _stricmp(name,key.c_str())==0;});
}
struct OptionGroup {const char* title;int category;std::vector<const char*> keys;};
static void groupOther(std::vector<Row>& rows){
    static const std::vector<OptionGroup> groups{
    {"$PSQ_EnergyBarHeader",0,{"EnergyBarDisplay","EnergyBarFillDirection","EnergyBarX","EnergyBarY","ColorChangeThreshould01","ColorChangeThreshould02","ColorChangeThreshould03","EnergyBarColor1A","EnergyBarColor1B","EnergyBarColor2A","EnergyBarColor2B","EnergyBarColor3A","EnergyBarColor3B","EnergyBarColor4A","EnergyBarColor4B"}},
    {"$PSQ_PSQSuccubusEye",1,{"SuccubusNightEyeStrength","HotkeyNightEye"}},
    {"$PSQ_PSQRape",2,{"EnablePSQRape","RapeHealthThreshold","RapeArousalThreshold","RapeChance"}},
    {"$PSQ_Lure",2,{"PSQ_LureEffectOnFemale","PSQ_LureEffectOnMale","PSQ_LureEffectOnBeast","PSQ_LureEffectOnUndead"}},
    {"$PSQ_PSQFlying",2,{"EnableAutoAddFlying","CanFlyingLevel","WingMaxJumpHeight","DefaultJumpHeight"}},
    {"$PSQ_Familiar",2,{"ChargeFull","ChargeValueAuto"}},
    };
    std::vector<Row> result;result.reserve(rows.size()+1);
    std::vector<bool> used(rows.size());
    for(const auto& group:groups){
        bool titled=false;
        for(size_t i=0;i<rows.size();++i){
            if(used[i])continue;
            auto it=std::find_if(group.keys.begin(),group.keys.end(),[&](auto key){return _stricmp(key,rows[i].key.c_str())==0;});
            if(it==group.keys.end())continue;
            if(group.title == std::string_view("$PSQ_PSQFlying") && !titled){
                const auto info=psq::flight::installed.load();
                auto q=GameplayQuest(weilong::form<RE::TESQuest>(0xD62));
                auto* awu=q ? AutoField(q,"AWUWingID") : nullptr;
                result.push_back({"Header","read",transform47::translate(group.title),"",1,-1,0,{},group.category});
                auto line=[&](const char* text){result.push_back({"FlightInfo","read",text,"",1,-1,0,{},group.category});};
                line(psq::flight::title(info.backend));
                if(info.backend!=psq::flight::FlightBackend::None){
                    const bool graphReady=external33::FlightReady33(nullptr);
                    const bool selectedAWU=awu && awu->IsInt() && awu->GetSInt()>0;
                    line(psq::flight::status(info.backend,graphReady,selectedAWU));
                    if(!graphReady && !selectedAWU && info.backend==psq::flight::FlightBackend::OSYRN)
                        line(psq::flight::status(info.backend,true,false));
                    line(psq::flight::controls());
                }
                if(info.mixed)line(psq::flight::warning());
                titled=true;
            }
            if(group.title == std::string_view("$PSQ_PSQFlying") && (rows[i].flags & 1)){used[i]=true;continue;}
            if(!titled){result.push_back({"Header","read",transform47::translate(group.title),"",1,-1,0,{},group.category});titled=true;}
            rows[i].settingsCategory=group.category;rows[i].key=*it;result.push_back(std::move(rows[i]));used[i]=true;
        }
    }
    for(size_t i=0;i<rows.size();++i)if(!used[i] && !isPlayerTattoo(rows[i].key) &&
        _stricmp("AllowHybrid",rows[i].key.c_str())!=0 &&
        _stricmp("FluidNeedArousal",rows[i].key.c_str())!=0 && _stricmp("RequiredToFluid",rows[i].key.c_str())!=0 &&
        _stricmp("Header",rows[i].key.c_str())!=0){
        rows[i].settingsCategory=2;result.push_back(std::move(rows[i]));
    }
#if defined(PSQ_TARGET_OSTIM)
    // No framework gender override in OStim. Keep the independent partner-role setting.
    std::erase_if(result,[](const Row& r){return _stricmp(r.key.c_str(),"AutoGenderSwitch")==0;});
#else // PSQ_TARGET_OSTIM
    // This switch is delivered by Panel57_Shape. Keep it separate from the retired passive.
    if(std::none_of(result.begin(),result.end(),[](const Row& r){return r.key=="AutoGenderSwitch";})){
        auto* quest=weilong::form<RE::TESQuest>(0xd62);
        if(auto q=quest?GameplayQuest(quest):nullptr){
            if(auto* field=AutoField(q,"AutoGenderSwitch");field && field->IsBool()){
                bool on=field->GetBool();
                result.push_back({"AutoGenderSwitch","toggle","在 SexLab 中将扶她视为男性",on?"$PSQPanel_On":"$PSQPanel_Off",0,-1,0,{},2});
                result.back().toggleState=on;
            }
        }
    }
#endif // PSQ_TARGET_OSTIM
    rows=std::move(result);
}
