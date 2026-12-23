auto check=[&](const char* key){p.toggle(key,("$PSQ_"+std::string(key)).c_str(),j.flag(key));};
auto scalar=[&](const char* key,bool percent=false){p.slider(key,("$PSQ_"+std::string(key)).c_str(),j.field(key).GetFloat(),percent);};
p.header("$PSQ_DrainSettings");
check("AllowKill");
p.toggle("ProtectLovedFromDrainKill",psq::drain::protectLovedLabel(psq::localization::LanguageIndex()),psq::drain::protectLoved.load(std::memory_order_relaxed));
p.slider("DrainValueMultipliers",psq::drain::multiplierLabel(psq::localization::LanguageIndex()),psq::drain::syncCachedMultiplier(j.field("DrainValueMultipliers").GetFloat()));
p.toggle("PSQPartnerRoles042",sceneRoles42::Label(),j.flag("PSQPartnerRoles042"));
const auto level=std::clamp(runtime34::Rank(j),1,10);
p.add("SkillDrainMode","技能吸取",psq::paneltext::Format("最高技能 · 至多 {} 级",level),1,"read");
p.add("AttributeDrainMode","属性吸取",level<5?std::string("5 级解锁"):psq::paneltext::Format(level>=8?"三项各 {} 点":"最高一项 {} 点",psq::rules::DrainAmount(level)),1,"read");
p.add("RacialTraitDrainMode","$PSQ_RacialTraitDrainMode",j.integer("RacialTraitDrainMode")==1?"$PSQ_RacialTraitDrainRank":"$PSQ_AttributeDrainOff",0,"menu");
for(auto key:{"AllowDrainFromFemale","AllowDrainFromBeast","AllowDrainFromUndead"})check(key);
scalar("AutoExtractSemenPotionThreshold",true);check("FastMode");scalar("FastModeTime");
p.header("$PSQ_NPCEnergySettings");
scalar("CalcMaxEnergyHealth");check("AdjustMinEnergyOfHuman");scalar("MinEnergyOfHuman");scalar("LoversRestoreMult");

p.add("ConditionToKill","$PSQ_DeathCondition",runtime34::GetConditionalString(nullptr,j.integer("ConditionToKill")).c_str(),0,"menu");

p.add("ConditionToSoulTrap","$PSQ_SoulTrapCondition",runtime34::GetConditionalString(nullptr,j.integer("ConditionToSoulTrap")).c_str(),0,"menu");
check("EnableCaptive");check("UseArousalAtDrain");
p.header("$PSQ_FeedSettings");
for(auto key:{"AllowSneakFeed","AllowSleepFeed","AllowForceFeed","AllowTeamMateFeed"})
    p.toggle(key,("$PSQ_"+std::string(key)).c_str(),int(runtime34::Global(j,key))!=0);
p.toggle("EnableStarvation","$PSQ_EnableStarvationDeath",j.flag("EnableStarvation"));
p.header("$PSQ_InternalReserveHeader");
check("EnableCumInflation");
p.toggle("AllowCumInflationAnal","$PSQ_AllowCumInflationAnal",j.flag("CumInflationAnal"));
p.toggle("AllowCumInflationOral","$PSQ_AllowCumInflationOral",j.flag("CumInflationOral"));
p.add("DigestionMode","$PSQ_DigestionMode",runtime34::GetDigestionModeName(nullptr,runtime34::DigestionMode(j)).c_str(),0,"menu");
scalar("CumInflationIncrement");
p.header("$PSQ_PanelAlchemy");
check("FluidNeedArousal");
scalar("RequiredToFluid");
