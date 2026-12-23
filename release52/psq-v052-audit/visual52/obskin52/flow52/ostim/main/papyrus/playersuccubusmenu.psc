ScriptName playersuccubusmenu Extends SKI_ConfigBase
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------
Int BodySelectionOption = -1
Int BodyChangeMenuPage = 0
Int BodyChangeMenuOffset = 0
String[] BodyMenuIDs
Race BodyMenuRace
Int BodyMenuEpoch = -1
Int BodyChangeMenuCount = 0
Int DigestionModeOption = -1
Bool DragonSoulExchangeBusy = False
Int DragonSoulExchangeMode = 2
Int DragonSoulModeOption = -1
Int EyeMaterialMenuPage = 0
Bool GrowthRacialListOpen = False
Int MCMRegistrationAttempts = 0
Bool MCMRegistrationConfirmed = False
Bool MCMReloadPending = False
Int SatiationModeOption = -1
Actor SuccubusNPC
Bool TestToolsOpen = False
Int ThrallSkillDetailSlot = -1
Int TransformBuffModeOption = -1

;-- Properties --------------------------------------
playersuccubusquestscript Property PSQ Auto
GlobalVariable Property PlayerIsSuccubus Auto
succubusenergybarupdate Property SEBU Auto
psqsoulgemincubatequestscript Property SGI Auto
GlobalVariable Property SuccubusEXP Auto
GlobalVariable Property SuccubusEnergy Auto
GlobalVariable Property SuccubusRank Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Function OnVersionUpdate(Int NewVersion)
  Self.OnConfigInit()
EndFunction

Int Function GetVersion()
  Return 156
EndFunction

Function OnConfigInit()
  ; Retire saved fertility-display subscriptions and rebuild the page list.
  Self.UnregisterForModEvent("PSQ_FertilityDisplayChanged")
  Pages = new String[4]
  Pages[0] = "$PSQ_Page9"
  Pages[1] = "$PSQ_Page4"
  Pages[2] = "$PSQ_CompatibilityPage"
  Pages[3] = "$PSQ_Page10"
EndFunction

Function OnConfigOpen()
  TestToolsOpen = False
  GrowthRacialListOpen = False
  ; Keep resolved appearance resources warm when only viewing MCM pages.
  ; Use CompatibilityRefresh after changing external resource catalogs.
EndFunction

Function OnPageReset(String Page)
  ; An old save can still request the removed page once while MCM rebuilds.
  If Page == "$PSQ_Page7"
    Page = "$PSQ_Page1"
  EndIf
  DigestionModeOption = -1
  If PSQ.UninstallPrepared || PSQ.UninstallCleanupBusy
    Self.AddHeaderOption("$PSQ_UninstallHeader", 0)
    If PSQ.UninstallPrepared
      Self.AddTextOption("$PSQ_UninstallStatus", "$PSQ_UninstallReady", 1)
      Self.AddTextOptionST("UninstallInstructions", "$PSQ_UninstallInstructions", "$PSQ_Execute", 0)
    Else
      Self.AddTextOption("$PSQ_UninstallStatus", "$PSQ_UninstallBusy", 1)
    EndIf
    Return 
  EndIf
  If Page != "$PSQ_Page10"
    TestToolsOpen = False
  ElseIf TestToolsOpen
    Self.DrawTestTools()
    Return 
  EndIf
  If Page == "$PSQ_ThrallPage"
    GrowthRacialListOpen = False
    Self.DrawSuccubusThrallPage()
    Return 
  EndIf
  TransformBuffModeOption = -1
  If Page != "$PSQ_GrowthPage"
    GrowthRacialListOpen = False
  EndIf
  If Page == "$PSQ_GrowthPage"
    If GrowthRacialListOpen
      Self.DrawRacialTraitCollection()
    Else
      Self.DrawGrowthOverview()
    EndIf
    Return 
  EndIf
  If Page == "$PSQ_CompatibilityPage"
    Self.DrawCompatibilityPage()
    Return 
  EndIf
  If PSQ.SexLab.Config.TargetRef != None
    SuccubusNPC = PSQ.SexLab.Config.TargetRef
  EndIf
  If Page == "$PSQ_Page1"
    Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
    Self.AddHeaderOption("$PSQ_DrainSettings", 0)
    Self.AddToggleOptionST("EnableDrain", "$PSQ_EnableDrain", PSQ.EnableDrain, 0)
    Self.AddMenuOptionST("SkillDrainMode", "$PSQ_SkillDrainMode", Self.GetSkillDrainModeName(PSQ.SkillDrainMode), 0)
    Self.AddMenuOptionST("AttributeDrainMode", "$PSQ_AttributeDrainMode", Self.GetAttributeDrainModeName(), 0)
    Self.AddMenuOptionST("RacialTraitDrainMode", "$PSQ_RacialTraitDrainMode", Self.GetRacialTraitDrainModeName(), 0)
    Self.AddToggleOptionST("AllowDrainFromFemale", "$PSQ_AllowDrainFromFemale", PSQ.AllowDrainFromFemale, 0)
    Self.AddToggleOptionST("AllowDrainFromBeast", "$PSQ_AllowDrainFromBeast", PSQ.AllowDrainFromBeast, 0)
    Self.AddToggleOptionST("AllowDrainFromUndead", "$PSQ_AllowDrainFromUndead", PSQ.AllowDrainFromUndead, 0)
    Self.AddToggleOptionST("ExtractSemenPotion", "$PSQ_ExtractSemenPotion", PSQ.ExtractSemenPotion, 0)
    Self.AddToggleOptionST("AutoExtractSemenPotion", "$PSQ_AutoExtractSemenPotion", PSQ.AutoExtractSemenPotion, 0)
    Self.AddSliderOptionST("AutoExtractSemenPotionThreshold", "$PSQ_AutoExtractSemenPotionThreshold", PSQ.AutoExtractSemenPotionThreshold, "{0}%", 0)
    Self.AddToggleOptionST("FastMode", "$PSQ_FastMode", PSQ.FastMode, 0)
    Self.AddSliderOptionST("FastModeTime", "$PSQ_FastModeTime", PSQ.FastModeTime, "{0}", 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_NPCEnergySettings", 0)
    Self.AddSliderOptionST("CalcMaxEnergyHealth", "$PSQ_CalcMaxEnergyHealth", PSQ.CalcMaxEnergyHealth, "{1}", 0)
    Self.AddToggleOptionST("AdjustMinEnergyOfHuman", "$PSQ_AdjustMinEnergyOfHuman", PSQ.AdjustMinEnergyOfHuman, 0)
    Self.AddSliderOptionST("MinEnergyOfHuman", "$PSQ_MinEnergyOfHuman", PSQ.MinEnergyOfHuman, "{0}", 0)
    Self.AddSliderOptionST("LoversRestoreMult", "$PSQ_LoversRestoreMult", PSQ.LoversRestoreMult, "{1}", 0)
    Self.SetCursorPosition(3)
    Self.AddToggleOptionST("AllowKill", "$PSQ_AllowKill", PSQ.AllowKill, 0)
    Self.AddMenuOptionST("ConditionToKill", "$PSQ_DeathCondition", Self.GetConditionalString(PSQ.ConditionToKill), 0)
    Self.AddToggleOptionST("EnableSoulTrap", "$PSQ_EnableSoulTrap", PSQ.EnableSoulTrap, 0)
    Self.AddMenuOptionST("ConditionToSoulTrap", "$PSQ_SoulTrapCondition", Self.GetConditionalString(PSQ.ConditionToSoulTrap), 0)
    Self.AddToggleOptionST("EnableCaptive", "$PSQ_EnableCaptive", PSQ.EnableCaptive, 0)
    Self.AddToggleOptionST("UseArousalAtDrain", "$PSQ_UseArousalAtDrain", PSQ.UseArousalAtDrain, 0)
    Self.AddSliderOptionST("DrainValueMultipliers", "$PSQ_DrainValueMultipliers", PSQ.DrainValueMultipliers, "{2}", 0)
    Self.AddSliderOptionST("EXPGainedMultipliers", "$PSQ_EXPGainedMultipliers", PSQ.EXPGainedMultipliers, "{2}", 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_FeedSettings", 0)
    Self.AddToggleOptionST("AllowSneakFeed", "$PSQ_AllowSneakFeed", PSQ.AllowSneakFeed.GetValueInt() as Bool, 0)
    Self.AddToggleOptionST("AllowSleepFeed", "$PSQ_AllowSleepFeed", PSQ.AllowSleepFeed.GetValueInt() as Bool, 0)
    Self.AddToggleOptionST("AllowForceFeed", "$PSQ_AllowForceFeed", PSQ.AllowForceFeed.GetValueInt() as Bool, 0)
    Self.AddToggleOptionST("AllowTeamMateFeed", "$PSQ_AllowTeamMateFeed", PSQ.AllowTeamMateFeed.GetValueInt() as Bool, 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_InternalReserveHeader", 0)
    Self.AddToggleOptionST("EnableCumInflation", "$PSQ_EnableCumInflation", PSQ.EnableCumInflation, 0)
    Self.AddToggleOptionST("AllowCumInflationAnal", "$PSQ_AllowCumInflationAnal", PSQ.CumInflationAnal, 0)
    Self.AddToggleOptionST("AllowCumInflationOral", "$PSQ_AllowCumInflationOral", PSQ.CumInflationOral, 0)
    DigestionModeOption = Self.AddMenuOption("$PSQ_DigestionMode", Self.GetDigestionModeName(PSQ.GetDigestionMode()), 0)
    Self.AddKeyMapOptionST("HotkeyDigestion", "$PSQ_HotkeyDigestion", PSQ.HotkeyDigestion, 0)
    Self.AddSliderOptionST("CumInflationIncrement", "$PSQ_CumInflationIncrement", PSQ.CumInflationIncrement, "{0}", 0)
  EndIf
  If Page == "$PSQ_Page2"
    Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
    Self.AddHeaderOption("$PSQ_SatiationSettings", 0)
    SatiationModeOption = Self.AddMenuOption("$PSQ_SatiationMode", Self.GetSatiationModeName(PSQ.GetSatiationEffectMode()), 0)
    Self.AddTextOption("$PSQ_SatiationXPCurrent", ((PSQ.GetSatiationExperienceMultiplier() - 1.0) * 100.0) as Int + "%", 1)
    Self.AddTextOption("$PSQ_SatiationXPHungry", "+10%", 1)
    Self.AddTextOption("$PSQ_SatiationXPNormal", "0%", 1)
    Self.AddTextOption("$PSQ_SatiationXPFull", "-10%", 1)
    Float DrainModifier = PSQ.GetSatiationExperienceMultiplier()
    String PracticeBonus = "0%"
    If DrainModifier > 1.0
      PracticeBonus = "-10%"
    ElseIf DrainModifier < 1.0
      PracticeBonus = "+10%"
    EndIf
    Self.AddTextOption("$PSQ_SatiationSkillPractice", PracticeBonus, 1)
    Self.AddTextOption("$PSQ_SatiationXPRefresh", "$PSQ_SatiationXPRefreshValue", 1)
    Self.SetCursorPosition(1)
    Self.AddToggleOptionST("EnableSatiationNotification", "$PSQ_EnableNotification", PSQ.EnableSatiationNotification, 0)
    Self.AddSliderOptionST("EnergyConsumptionPerMax", "$PSQ_ConsumptionRate", PSQ.EnergyConsumptionPerMax, "{0} %", 0)
    Self.AddToggleOptionST("EnableStarvation", "$PSQ_EnableStarvationDeath", PSQ.EnableStarvation, 0)
  EndIf
  If Page == "$PSQ_Page3"
    Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
    Self.SetCursorPosition(0)
    Self.AddHeaderOption("$PSQ_DragonbornTattooSettings", 0)
    Self.AddToggleOptionST("DragonbornSuccubusTattoo", "$PSQ_DragonbornSuccubusTattoo", PSQ.EnableDragonbornSuccubusTattoo, 0)
    Self.AddMenuOptionST("SuccubusTattooSelection", "$PSQ_SelectSuccubusTattoo", Self.GetSelectedSuccubusTattooName(), 0)
    Self.AddColorOptionST("CustomTattooGlowColor", "$PSQ_CustomTattooGlowColor", PSQ.CustomTattooGlowColor, (PSQ.GetTattooGlowMode() != 2) as Int)
    Self.AddMenuOptionST("TattooGlowMode", "$PSQ_TattooGlowMode", Self.GetTattooGlowModeName(PSQ.GetTattooGlowMode()), 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_SchlongSettings", 0)
    Self.AddMenuOptionST("PlayerHumanSchlong", "$PSQ_PlayerHumanSchlong", PSQ.GetTRXFutaLabel(False), 0)
    Self.AddMenuOptionST("PlayerSuccubusSchlong", "$PSQ_PlayerSuccubusSchlong", PSQ.GetTRXFutaLabel(True), 0)
    Self.AddToggleOptionST("AutoGenderSwitch", "$PSQ_AutoGenderSwitch", PSQ.AutoGenderSwitch, 0)
    Self.AddToggleOptionST("EnableFutanariPower", "$PSQ_EnableFutanariPower", PSQ.EnableFutanariPower, 0)
    Self.AddKeyMapOptionST("HotkeyCreatePenisSelf", "$PSQ_HotkeyCreatePenisSelf", PSQ.HotkeyCreatePenisSelf, 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_PSQSuccubusEye", 0)
    Self.AddSliderOptionST("SuccubusNightEyeStrength", "$PSQ_SuccubusNightEyeStrength", PSQ.SuccubusNightEyeStrength, "{2}", 0)
    Self.AddKeyMapOptionST("HotkeyDetectArousal", "$PSQ_HotkeyDetectArousal", PSQ.HotkeyDetectArousal, 0)
    Self.AddKeyMapOptionST("HotkeyNightEye", "$PSQ_HotkeyNightEye", PSQ.HotkeyNightEye, 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_PSQRape", 0)
    Self.AddToggleOptionST("EnablePSQRape", "$PSQ_EnablePSQRape", PSQ.EnablePSQRape, 0)
    Self.AddSliderOptionST("RapeHealthThreshold", "$PSQ_RapeHealthThreshold", PSQ.RapeHealthThreshold, "{0} %", 0)
    Self.AddSliderOptionST("RapeArousalThreshold", "$PSQ_RapeArousalThreshold", PSQ.RapeArousalThreshold as Float, "{0} %", 0)
    Self.AddSliderOptionST("RapeChance", "$PSQ_RapeChance", PSQ.RapeChance, "{0} %", 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_PSQFlying", 0)
    Self.AddToggleOptionST("EnableAutoAddFlying", "自动启用 Wingflight 飞行能力", PSQ.EnableAutoAddFlying, (!PSQ.CanControlWingflightPolicy()) as Int)
    Self.AddSliderOptionST("CanFlyingLevel", "$PSQ_CanFlyingLevel", PSQ.CanFlyingLevel as Float, "{0}", (!PSQ.CanControlWingflightPolicy()) as Int)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_Lure", 0)
    Self.AddToggleOptionST("PSQ_LureEffectOnFemale", "$PSQ_LureEffectOnFemale", storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnFemale", 0) == 0, 0)
    Self.AddToggleOptionST("PSQ_LureEffectOnMale", "$PSQ_LureEffectOnMale", storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnMale", 0) == 0, 0)
    Self.AddToggleOptionST("PSQ_LureEffectOnBeast", "$PSQ_LureEffectOnBeast", storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnBeast", 0) == 0, 0)
    Self.AddToggleOptionST("PSQ_LureEffectOnUndead", "$PSQ_LureEffectOnUndead", storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnUndead", 0) == 1, 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_OtherSettings", 0)
    Self.AddToggleOptionST("FluidNeedArousal", "$PSQ_FluidNeedArousal", PSQ.FluidNeedArousal, 0)
    Self.AddSliderOptionST("RequiredToFluid", "$PSQ_RequiredToFluid", PSQ.RequiredToFluid, "{0}", 0)
    Self.AddToggleOptionST("AllowHybrid", "$PSQ_AllowHybrid", PSQ.AllowHybrid, 0)
    Self.SetCursorPosition(1)
    Self.AddHeaderOption("$PSQ_TattooSettings", 0)
    Self.AddToggleOptionST("HenshinTattoo", "$PSQ_HenshinTattoo", PSQ.HenshinTattoo, 0)
    Self.AddToggleOptionST("EnableBodyPaintTintChangeSatiation", "$PSQ_EnableBodyPaintTintChangeSatiation", PSQ.EnableBodyPaintTintChangeSatiation, (PSQ.GetTattooGlowMode() == 1) as Int)
    Self.AddToggleOptionST("EnableBodyPaintAlphaChangeSatiation", "$PSQ_EnableBodyPaintAlphaChangeSatiation", PSQ.EnableBodyPaintAlphaChangeSatiation, 0)
    Self.AddToggleOptionST("EnableBodyPaintGlowTintChangeSatiation", "$PSQ_EnableBodyPaintGlowTintChangeSatiation", PSQ.EnableBodyPaintGlowTintChangeSatiation, (PSQ.GetTattooGlowMode() != 2) as Int)
    Self.AddToggleOptionST("EnableBodyPaintGlowAlphaChangeSatiation", "$PSQ_EnableBodyPaintGlowAlphaChangeSatiation", PSQ.EnableBodyPaintGlowAlphaChangeSatiation, (PSQ.GetTattooGlowMode() == 0) as Int)
    Self.AddTextOptionST("GetCurrentColorAsMax", "", "$PSQ_GetCurrentColorAsMax", 0)
    Self.AddTextOptionST("GetCurrentColorAsMin", "", "$PSQ_GetCurrentColorAsMin", 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_Familiar", 0)
    Self.AddToggleOptionST("ChargeFull", "$PSQ_ChargeFull", PSQ.ChargeFull, 0)
    Self.AddSliderOptionST("ChargeValueAuto", "$PSQ_ChargeValueAuto", PSQ.ChargeValueAuto, "{0}", 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_EnergyBarHeader", 0)
    Self.AddKeyMapOptionST("HotkeyEnergyBar", "$PSQ_HotkeyEnergyBar", PSQ.HotkeyEnergyBar, 0)
    Self.AddMenuOptionST("EnergyBarDisplay", "$PSQ_EnergyBarDisplay", Self.GetEnergyBarDisplayName(SEBU.GetEnergyBarDisplayMode()), 0)
    Self.AddTextOptionST("EnergyBarFillDirection", "$PSQ_EnergyBarFillDirection", Self.GetEnergyBarFillDirectionName(), 0)
    Self.AddSliderOptionST("EnergyBarX", "$PSQ_EnergyBarX", SEBU.EnergyBarX, "{0}", 0)
    Self.AddSliderOptionST("EnergyBarY", "$PSQ_EnergyBarY", SEBU.EnergyBarY, "{0}", 0)
    Self.AddSliderOptionST("ColorChangeThreshould01", "$PSQ_ColorChangeThreshould01", SEBU.ColorChangeThreshould01 * 100.0, "{0} %", 0)
    Self.AddSliderOptionST("ColorChangeThreshould02", "$PSQ_ColorChangeThreshould02", SEBU.ColorChangeThreshould02 * 100.0, "{0} %", 0)
    Self.AddSliderOptionST("ColorChangeThreshould03", "$PSQ_ColorChangeThreshould03", SEBU.ColorChangeThreshould03 * 100.0, "{0} %", 0)
    Self.AddColorOptionST("EnergyBarColor1A", "$PSQ_EnergyBarColor1A", SEBU.EnergyBarColor1A, 0)
    Self.AddColorOptionST("EnergyBarColor1B", "$PSQ_EnergyBarColor1B", SEBU.EnergyBarColor1B, 0)
    Self.AddColorOptionST("EnergyBarColor2A", "$PSQ_EnergyBarColor2A", SEBU.EnergyBarColor2A, 0)
    Self.AddColorOptionST("EnergyBarColor2B", "$PSQ_EnergyBarColor2B", SEBU.EnergyBarColor2B, 0)
    Self.AddColorOptionST("EnergyBarColor3A", "$PSQ_EnergyBarColor3A", SEBU.EnergyBarColor3A, 0)
    Self.AddColorOptionST("EnergyBarColor3B", "$PSQ_EnergyBarColor3B", SEBU.EnergyBarColor3B, 0)
    Self.AddColorOptionST("EnergyBarColor4A", "$PSQ_EnergyBarColor4A", SEBU.EnergyBarColor4A, 0)
    Self.AddColorOptionST("EnergyBarColor4B", "$PSQ_EnergyBarColor4B", SEBU.EnergyBarColor4B, 0)
  EndIf
  If Page == "$PSQ_Page4"
    Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
    Self.AddHeaderOption("$PSQ_Hotkeys", 0)
    Self.AddKeyMapOptionST("HotkeyEnableDrain", "$PSQ_HotkeyEnableDrain", PSQ.HotkeyEnableDrain, 0)
    Self.AddKeyMapOptionST("HotkeyAllowKill", "$PSQ_HotkeyAllowKill", PSQ.HotkeyAllowKill, 0)
    Self.AddKeyMapOptionST("HotkeyExtractSemenPotion", "$PSQ_HotkeyExtractSemenPotion", PSQ.HotkeyExtractSemenPotion, 0)
    Self.AddKeyMapOptionST("HotkeyEnableSoulTrap", "$PSQ_HotkeyEnableSoulTrap", PSQ.HotkeyEnableSoulTrap, 0)
    Self.AddKeyMapOptionST("HotkeySuccubusStats", "$PSQ_HotkeySuccubusStats", PSQ.HotkeySuccubusStats, 0)
    Self.AddKeyMapOptionST("HotkeyHenshin", "$PSQ_HotkeyHenshin", PSQ.HotkeyHenshin, 0)
    Self.AddKeyMapOptionST("HotkeySuccubusCharmSpell", "$PSQ_HotkeySuccubusCharmSpell", PSQ.HotkeySuccubusCharmSpell, 0)
    Self.AddKeyMapOptionST("HotkeyMasturbation", "$PSQ_HotkeyMasturbation", PSQ.HotkeyMasturbation, 0)
    Self.AddKeyMapOptionST("HotkeyCreatePenisSelf", "$PSQ_HotkeyCreatePenisSelf", PSQ.HotkeyCreatePenisSelf, 0)
    Self.AddKeyMapOptionST("HotkeyRestoreMagicka", "$PSQ_HotkeyRestoreMagicka", PSQ.HotkeyRestoreMagicka, 0)
    Self.AddKeyMapOptionST("HotkeyDigestion", "$PSQ_HotkeyDigestion", PSQ.HotkeyDigestion, 0)
    Self.SetCursorPosition(1)
    Self.AddTextOptionST("HotkeyDLTInfo", "$PSQ_HotkeyDLTInfo", "", 0)
    Self.AddKeyMapOptionST("HotkeyEnergyBar", "$PSQ_HotkeyEnergyBar", PSQ.HotkeyEnergyBar, 0)
    Self.AddKeyMapOptionST("HotkeyNightEye", "$PSQ_HotkeyNightEye", PSQ.HotkeyNightEye, 0)
    Self.AddKeyMapOptionST("HotkeyDetectArousal", "$PSQ_HotkeyDetectArousal", PSQ.HotkeyDetectArousal, 0)
    Self.AddKeyMapOptionST("HotkeyIncreaseNode", "$PSQ_HotkeyIncreaseNode", PSQ.HotkeyIncreaseNode, 0)
    Self.AddKeyMapOptionST("HotkeyDecreaseNode", "$PSQ_HotkeyDecreaseNode", PSQ.HotkeyDecreaseNode, 0)
    Self.AddKeyMapOptionST("HotkeyHeight", "$PSQ_HotkeyHeight", PSQ.HotkeyHeight, 0)
    Self.AddKeyMapOptionST("HotkeyButtNode", "$PSQ_HotkeyButtNode", PSQ.HotkeyButtNode, 0)
    Self.AddKeyMapOptionST("HotkeyGenitalsNode", "$PSQ_HotkeyGenitalsNode", PSQ.HotkeyGenitalsNode, 0)
    Self.AddKeyMapOptionST("HotkeyScrotumNode", "$PSQ_HotkeyScrotumNode", PSQ.HotkeyScrotumNode, 0)
  EndIf
  If Page == "$PSQ_Page5"
    Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
    Self.AddTextOptionST("HenshinCaution", "$PSQ_HenshinCaution", "", 0)
    BodySelectionOption = Self.AddMenuOption("$PSQ_TransformBodySelection", Self.GetTransformBodySelectionName(), 0)
    Self.AddToggleOptionST("HenshinSkin", "$PSQ_EnableHenshinSkin", PSQ.HenshinSkin, 0)
    Self.AddColorOptionST("PSQSkinColor", "$PSQ_HenshinSkinColor", PSQ.PSQSkinColor, 0)
    Self.AddSliderOptionST("HenshinSkinColorfulness", "$PSQ_HenshinSkinAlpha", PSQ.PSQSkinColorAlpha as Float, "{0}", 0)
    Self.AddTextOptionST("SetSkinColor", "", "$PSQ_SetSkinColor", 0)
    Self.AddMenuOptionST("SuccubusEyeMaterial", "$PSQ_SelectEyeMaterial", Self.GetSelectedEyeMaterialMenuName(), 0)
    Self.AddMenuOptionST("SwitchWings", "$PSQ_SwitchWings", Self.GetPlayerWingSelectionLabel(), 0)
    Self.AddMenuOptionST("TransformPart3", "$PSQ_TransformPart3", Self.GetIndependentPartLabel(3), 0)
    Self.AddMenuOptionST("TransformPart4", "$PSQ_TransformPart4", Self.GetIndependentPartLabel(4), 0)
    Self.AddMenuOptionST("TransformPart0", "$PSQ_TransformPart0", Self.GetIndependentPartLabel(0), 0)
    Self.AddMenuOptionST("TransformPart1", "$PSQ_TransformPart1", Self.GetIndependentPartLabel(1), 0)
    Self.AddMenuOptionST("TransformPart2", "$PSQ_TransformPart2", Self.GetIndependentPartLabel(2), 0)
    Self.AddToggleOptionST("HenshinPenis", "$PSQ_EnableHenshinPenis", PSQ.HenshinPenis, 0)
    Self.AddMenuOptionST("TransformHairMenu", "$PSQ_TransformHairSelect", Self.GetTransformHairLabel(PSQ.SuccubusHairSelection), 0)
    Self.AddToggleOptionST("HenshinHairColor", "$PSQ_EnableHenshinHairColor", PSQ.HenshinHairColor, 0)
    Self.AddColorOptionST("PSQSuccubusHairColorInt", "$PSQ_HairColor", PSQ.PSQSuccubusHairColorInt, 0)
    Self.AddTextOptionST("SetHairColor", "", "$PSQ_SetHairColor", 0)
    Self.SetCursorPosition(3)
    Self.AddToggleOptionST("EnableSuccubusSpellBooster", "$PSQ_EnableSuccubusSpellBooster", PSQ.GetContinuousOptionEnabled(10), Self.GetContinuousOptionsFlags())
    Self.AddToggleOptionST("CanWalkOnTheWater", "$PSQ_CanWalkOnTheWater", PSQ.CanWalkOnTheWater, 0)
    Self.AddToggleOptionST("HenshinIsCrime", "$PSQ_HenshinIsCrime", PSQ.HenshinIsCrime, 0)
    Self.AddToggleOptionST("HenshinFear", "$PSQ_HenshinFear", PSQ.HenshinFear, 0)
    TransformBuffModeOption = Self.AddMenuOption("$PSQ_HenshinBuff", Self.GetTransformBuffModeName(), 0)
    Int TransformBuffFlags = 1
    If PSQ.GetTransformBuffMode() == 2
      TransformBuffFlags = 0
    EndIf
    Self.AddSliderOptionST("HenshinBuffRateHealth", "$PSQ_HenshinBuffRateHealth", PSQ.GetTransformBuffRate(0), "{0} %", TransformBuffFlags)
    Self.AddSliderOptionST("HenshinBuffRateMagicka", "$PSQ_HenshinBuffRateMagicka", PSQ.GetTransformBuffRate(1), "{0} %", TransformBuffFlags)
    Self.AddSliderOptionST("HenshinBuffRateStamina", "$PSQ_HenshinBuffRateStamina", PSQ.GetTransformBuffRate(2), "{0} %", TransformBuffFlags)
    Self.AddSliderOptionST("HenshinBuffRateCarry", "$PSQ_HenshinBuffRateCarry", PSQ.GetTransformBuffRate(3), "{0} %", TransformBuffFlags)
    Self.AddSliderOptionST("SuccubusArmorMagnitude", "$PSQ_TransformArmorPerRank", PSQ.GetTransformArmorPerRank(), "{0}", TransformBuffFlags)
    Self.AddTextOption("$PSQ_TransformArmorCurrent", (PSQ.GetTransformArmorBonus() as Int) as String + "点", 1)
    Self.AddEmptyOption()
    Self.AddToggleOptionST("ArousedForceTransform", "$PSQ_ArousedForceTransform", PSQ.ArousedForceTransform, 0)
    Self.AddSliderOptionST("TransformThreshold", "$PSQ_TransformThreshold", PSQ.TransformThreshold, "{0}", 0)
    Self.AddToggleOptionST("ArousedForceDeTransform", "$PSQ_ArousedForceDeTransform", PSQ.ArousedForceDeTransform, 0)
    Self.AddSliderOptionST("DeTransformThreshold", "$PSQ_DeTransformThreshold", PSQ.DeTransformThreshold, "{0}", 0)
    Self.AddToggleOptionST("AllowHenshinAddExposure", "$AllowHenshinAddExposure", PSQ.AllowHenshinAddExposure, 0)
    Self.AddToggleOptionST("AllowHenshinConsumeEnergy", "$AllowHenshinConsumeEnergy", PSQ.AllowHenshinConsumeEnergy, 0)
    Self.AddSliderOptionST("HenshinConsumeEnergy", "$HenshinConsumeEnergy", PSQ.HenshinConsumeEnergy, "{1}", 0)
  EndIf
  If Page == "$PSQ_Page6"
    Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
    Self.AddHeaderOption("$PSQ_BodyShapeChange", 0)
    Self.AddToggleOptionST("EnableHeightChangeSuccubus", "$PSQ_EnableHeightChangeSuccubus", PSQ.EnableHeightChangeSuccubus, 0)
    Self.AddSliderOptionST("SuccubusHeight", "$PSQ_SuccubusHeight", PSQ.SuccubusHeight, "{2}", 0)
    Self.AddToggleOptionST("EnableButtChangeSuccubus", "$PSQ_EnableButtChangeSuccubus", PSQ.EnableButtChangeSuccubus, 0)
    Self.AddSliderOptionST("SuccubusButt", "$PSQ_SuccubusButt", PSQ.SuccubusButt, "{2}", 0)
    Self.SetCursorPosition(3)
    Self.AddToggleOptionST("EnableGenitalsChangeSuccubus", "$EnableGenitalsChangeSuccubus", PSQ.EnableGenitalsChangeSuccubus, 0)
    Self.AddSliderOptionST("SuccubusGenitals", "$PSQ_SuccubusGenitals", PSQ.SuccubusGenitals, "{2}", 0)
    Self.AddToggleOptionST("EnableScrotumChangeSuccubus", "$PSQ_EnableScrotumChangeSuccubus", PSQ.EnableScrotumChangeSuccubus, 0)
    Self.AddSliderOptionST("SuccubusScrotum", "$PSQ_SuccubusScrotum", PSQ.SuccubusScrotum, "{2}", 0)
  EndIf
  If Page == "$PSQ_Page8"
    PSQ.SyncManagedAbilities()
    Int AbilityFlags = 1
    If PSQ.GetAbilityManagementMode() == 2
      AbilityFlags = 0
    EndIf
    Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
    Self.AddMenuOptionST("AbilityManagementMode", "$PSQ_AbilityManagementMode", Self.GetAbilityManagementModeName(), 0)
    Self.AddTextOptionST("SpellSwichNotice", "$PSQ_SpellSwichNotice", "", 0)
    Int SenseFlags = AbilityFlags
    If PSQ.SuccubusRank.GetValueInt() < 4
      SenseFlags = 1
    EndIf
    Self.AddToggleOptionST("EnergySenseSpell", "$PSQ_EnergySenseName", PSQ.PlayerRef.HasSpell(PSQ.GetEnergySenseSpell() as Form), SenseFlags)
    If PSQ.IsAproposRepairPatchInstalled()
      Int RepairFlags = AbilityFlags
      If !PSQ.HasAproposRepairIntegration()
        RepairFlags = 1
      EndIf
      Self.AddToggleOptionST("AproposRepairSpell", "$PSQ_AproposRepairName", PSQ.PlayerRef.HasSpell(PSQ.GetAproposRepairSpell() as Form), RepairFlags)
    EndIf
    Self.AddToggleOptionST("EnableSuccubusDrainHealthSpell", "$PSQ_EnableSuccubusDrainHealthSpell", PSQ.EnableSuccubusDrainHealthSpell, AbilityFlags)
    Self.AddToggleOptionST("EnableSuccubusDrainStaminaSpell", "$PSQ_EnableSuccubusDrainStaminaSpell", PSQ.EnableSuccubusDrainStaminaSpell, AbilityFlags)
    Self.AddToggleOptionST("EnableSuccubusDrainFF", "$PSQ_EnableSuccubusDrainFF", PSQ.EnableSuccubusDrainFF, AbilityFlags)
    Self.AddToggleOptionST("CreatePenisSpellSelf", PSQ.CreatePenisSpellSelf.GetName(), PSQ.PlayerRef.HasSpell(PSQ.CreatePenisSpellSelf as Form), AbilityFlags)
    Self.AddToggleOptionST("CreatePenisSpellOther", PSQ.CreatePenisSpellOther.GetName(), PSQ.PlayerRef.HasSpell(PSQ.CreatePenisSpellOther as Form), AbilityFlags)
    Self.AddToggleOptionST("StarkRealitySpell", PSQ.StarkRealitySpell.GetName(), PSQ.PlayerRef.HasSpell(PSQ.StarkRealitySpell as Form), AbilityFlags)
    Self.AddToggleOptionST("SuccuKanashibari", PSQ.SuccuKanashibari.GetName(), PSQ.PlayerRef.HasSpell(PSQ.SuccuKanashibari as Form), AbilityFlags)
    Self.SetCursorPosition(5)
    Self.AddToggleOptionST("SuccubusRaiseArousalSpell", PSQ.SuccubusRaiseArousalSpell.GetName(), PSQ.PlayerRef.HasSpell(PSQ.SuccubusRaiseArousalSpell as Form), AbilityFlags)
    Self.AddToggleOptionST("FortifyMSGBoxSpell", PSQ.FortifyMSGBoxSpell.GetName(), PSQ.PlayerRef.HasSpell(PSQ.FortifyMSGBoxSpell as Form), AbilityFlags)
    Self.AddToggleOptionST("SuccubusSpellLearningMSGBoxSpell", PSQ.SuccubusSpellLearningMSGBoxSpell.GetName(), PSQ.PlayerRef.HasSpell(PSQ.SuccubusSpellLearningMSGBoxSpell as Form), AbilityFlags)
    Self.AddToggleOptionST("SuccubusSummonMerchantSpell", PSQ.SuccubusSummonMerchantSpell.GetName(), PSQ.PlayerRef.HasSpell(PSQ.SuccubusSummonMerchantSpell as Form), AbilityFlags)
    Self.AddToggleOptionST("RestoreMagickaSpell", PSQ.RestoreMagickaSpell.GetName(), PSQ.PlayerRef.HasSpell(PSQ.RestoreMagickaSpell as Form), AbilityFlags)
    Self.AddToggleOptionST("MasturbationSpell", PSQ.MasturbationSpell.GetName(), PSQ.PlayerRef.HasSpell(PSQ.MasturbationSpell as Form), AbilityFlags)
    Self.AddToggleOptionST("ImmunityToSTD", PSQ.ImmunityToSTD.GetName(), PSQ.PlayerRef.HasSpell(PSQ.ImmunityToSTD as Form), 0)
    Self.AddToggleOptionST("SuccubusStorageSpell", PSQ.SuccubusStorageSpell.GetName(), PSQ.GetContinuousOptionEnabled(5), Self.GetStorageOptionFlags())
  EndIf
  If Page == "$PSQ_Page9"
    PSQ.SyncContinuousAbilities(False)
    Int ContinuousFlags = Self.GetContinuousOptionsFlags()
    Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
    Self.AddHeaderOption("$PSQ_SpellEnergySettings", 0)
    Self.AddToggleOptionST("EnableEnergyConsumingBySuccubusSpell", "$PSQ_EnableEnergyConsumingBySuccubusSpell", PSQ.EnableEnergyConsumingBySuccubusSpell, 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_ContinuousAbilitySettings", 0)
    Self.AddMenuOptionST("ContinuousAbilityMode", "$PSQ_ContinuousMode", Self.GetContinuousModeName(), 0)
    If PSQ.GetContinuousAbilityMode() == 1
      Self.AddTextOption("$PSQ_ContinuousStats", ("+" + (PSQ.GetContinuousRank() * 10) as String) + "%", 1)
      Self.AddTextOption("$PSQ_ContinuousPower", ("+" + (PSQ.GetContinuousRank() * 5) as String) + "%", 1)
      Self.AddTextOption("$PSQ_ContinuousResistance", ("+" + (PSQ.GetContinuousRank() * 3) as String) + "%", 1)
    EndIf
    Self.AddToggleOptionST("EnableSpellCastingNotification", "$PSQ_EnableSpellCastingNotification", PSQ.GetContinuousOptionEnabled(13), ContinuousFlags)
    Self.AddToggleOptionST("FortifyMagickaSpell", PSQ.FortifyMagickaSpell.GetName(), PSQ.GetContinuousOptionEnabled(0), ContinuousFlags)
    Self.AddToggleOptionST("FortifyStaminaSpell", PSQ.FortifyStaminaSpell.GetName(), PSQ.GetContinuousOptionEnabled(1), ContinuousFlags)
    Self.AddToggleOptionST("FortifyHealthSpell", PSQ.FortifyHealthSpell.GetName(), PSQ.GetContinuousOptionEnabled(2), ContinuousFlags)
    Self.AddToggleOptionST("FortifyCarrySpell", PSQ.FortifyCarrySpell.GetName(), PSQ.GetContinuousOptionEnabled(3), ContinuousFlags)
    Self.AddToggleOptionST("FortifyUnarmedSpell", PSQ.FortifyUnarmedSpell.GetName(), PSQ.GetContinuousOptionEnabled(4), ContinuousFlags)
    Self.AddToggleOptionST("EnableFortifyDestruction", "$PSQ_EnableFortifyDestruction", PSQ.GetContinuousOptionEnabled(7), ContinuousFlags)
    Self.AddSliderOptionST("FortifyDestructionMult", "$PSQ_FortifyDestructionMult", PSQ.FortifyDestructionMult * 100.0, "{0} %", ContinuousFlags)
    Self.AddToggleOptionST("EnableFortifyIllusion", "$PSQ_EnableFortifyIllusion", PSQ.GetContinuousOptionEnabled(8), ContinuousFlags)
    Self.AddSliderOptionST("FortifyIllusionMult", "$PSQ_FortifyIllusionMult", PSQ.FortifyIllusionMult * 100.0, "{0} %", ContinuousFlags)
    Self.AddToggleOptionST("EnableMagicResistance", "$PSQ_EnableMagicResistance", PSQ.GetContinuousOptionEnabled(9), ContinuousFlags)
    Self.AddSliderOptionST("MagicResistanceMult", "$PSQ_MagicResistanceMult", PSQ.MagicResistanceMult * 100.0, "{0} %", ContinuousFlags)
    Self.AddToggleOptionST("EnableSuccubusSpellBooster", "$PSQ_EnableSuccubusSpellBooster", PSQ.GetContinuousOptionEnabled(10), ContinuousFlags)
    Self.AddToggleOptionST("FortifySneakSpell", "$PSQ_EnableFortifySneak", PSQ.GetContinuousOptionEnabled(6), ContinuousFlags)
    Self.AddToggleOptionST("EnableFortifyBartar", "$PSQ_EnableFortifyBartar", PSQ.GetContinuousOptionEnabled(11), ContinuousFlags)
    Self.SetCursorPosition(1)
    Self.AddHeaderOption("$PSQ_OtherAbilitySettings", 0)
    Self.AddSliderOptionST("WingMaxJumpHeight", "Wingflight 翼装跳跃高度", PSQ.WingMaxJumpHeight, "{0}", (!PSQ.CanControlWingflightPolicy()) as Int)
    Self.AddSliderOptionST("DefaultJumpHeight", "$PSQ_DefaultJumpHeight", PSQ.DefaultJumpHeight, "{0}", 0)
    Self.AddHeaderOption("$PSQ_EnergyConversionMAX", 0)
    Self.AddSliderOptionST("RestoreMagickaMAX", "$PSQ_EnergyConversionMagicka", PSQ.RestoreMagickaMAX, "{0}", 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_RankMagicCostHeader", 0)
    Self.AddToggleOptionST("RankMagicCostReduction", "$PSQ_RankMagicCostEnabled", PSQ.EnableRankMagicCostReduction, 0)
    Self.AddTextOption("$PSQ_RankMagicCostCurrent", PSQ.GetRankMagicCostReduction() as String + "%", 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_RankSpeedHeader", 0)
    Self.AddToggleOptionST("RankSpeedBonusEnabled", "$PSQ_RankSpeedEnabled", PSQ.EnableRankSpeedBonus, 0)
    Self.AddTextOption("$PSQ_RankSpeedHuman", ("+" + (PSQ.GetRankSpeedBonus(False) as Int) as String) + " %", 0)
    Self.AddTextOption("$PSQ_RankSpeedTransformed", ("+" + (PSQ.GetRankSpeedBonus(True) as Int) as String) + " %", 0)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_DragonAbilitiesHeader", 0)
    DragonSoulModeOption = Self.AddMenuOption("$PSQ_DragonSoulMode", Self.GetDragonSoulModeName(DragonSoulExchangeMode), 0)
    Self.AddTextOptionST("DragonSoulExchange", "$PSQ_DragonSoulExchange", "$PSQ_Execute", (DragonSoulExchangeMode == 0) as Int)
    Self.AddToggleOptionST("RankShoutBonusEnabled", "$PSQ_ShoutBonusEnabled", PSQ.EnableRankShoutCooldownBonus, 0)
    Self.AddTextOption("$PSQ_ShoutBonusCurrent", ((PSQ.GetRankShoutCooldownReduction() * 100.0) as Int) as String + "%", 0)
    Self.AddTextOptionST("ResetRankShoutBonus", "$PSQ_ResetShoutBonus", "$PSQ_Execute", 0)
  EndIf
  If Page == "$PSQ_Page10"
    Self.AddToggleOptionST("StopEnergyConsuming", "$PSQ_PauseEnergyConsuming", PSQ.StopEnergyConsuming, 0)
    Self.AddTextOptionST("InitFaction", "", "$PSQ_InitFaction", 0)
    Self.AddTextOptionST("BecomeSuccubus", "", Self.GetBecomeSuccubusStrings(), 0)
    Self.AddTextOptionST("RegisteriNeed", "$PSQ_RegisteriNeed", "$PSQ_Execute", Self.IntegrationOptionFlags("iNeed.esp"))
    Self.AddTextOptionST("RegisterEFF", "$PSQ_RegisterEFF", "$PSQ_Execute", Self.IntegrationOptionFlags("EFFCore.esm"))
    Self.AddTextOptionST("OpenTestTools", "$PSQ_TestTools", "$PSQ_TestToolsOpen", 0)
    Self.AddTextOptionST("StopEnergySenseNow", "$PSQ_EnergySenseForceOff", "$PSQ_Execute", 0)
    Self.AddTextOptionST("RecoverAppearance", "$PSQ_AppearanceRecovery", "$PSQ_Execute", (!PSQ.CanRequestAppearanceRecovery()) as Int)
    Self.AddEmptyOption()
    Self.AddHeaderOption("$PSQ_UninstallHeader", 0)
    Self.AddTextOptionST("PreparePSQUninstall", "$PSQ_UninstallButton", "$PSQ_Execute", 0)
  EndIf
  If Page == "$PSQ_Page11"
    Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
    Self.AddTextOptionST("NPCTransform", "NPC 变身", "", 0)
    Self.AddTextOptionST("NPCName", SuccubusNPC.GetLeveledActorBase().GetName(), "", 0)
    Self.AddToggleOptionST("NPCBecomeSuccubus", "注册为魅魔", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformRegistered", 0) as Bool, 0)
    Self.AddToggleOptionST("NPCHenshinBody", "$PSQ_EnableHenshinBody", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBody", 0) as Bool, 0)
    Self.AddToggleOptionST("NPCHenshinSkin", "$PSQ_EnableHenshinSkin", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkin", 0) as Bool, 0)
    Self.AddColorOptionST("NPCPSQSkinColor", "$PSQ_HenshinSkinColor", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkinColor", 0), 0)
    Self.AddTextOptionST("NPCSetSkinColor", "", "$PSQ_SetSkinColor", 0)
    Self.AddToggleOptionST("NPCHenshinEyes", "$PSQ_EnableHenshinEyes", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformEye", 0) as Bool, 0)
    Self.AddToggleOptionST("NPCHenshinWings", "$PSQ_EnableHenshinWings", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformWings", 0) as Bool, 0)
    Self.AddMenuOptionST("NPCSwitchWings", "$PSQ_SwitchWings", storageutil.GetFormValue(SuccubusNPC as Form, "PSQ_NPCWings", None) as String, 0)
    Self.AddToggleOptionST("NPCHenshinHorn", "$PSQ_EnableHenshinHorn", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformHorns", 0) as Bool, 0)
    Self.AddToggleOptionST("NPCHenshinTail", "$PSQ_EnableHenshinTail", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformTail", 0) as Bool, 0)
    Self.AddToggleOptionST("NPCHenshinCuirass", "$PSQ_EnableHenshinCuirass", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformCuirass", 0) as Bool, 0)
    Self.AddToggleOptionST("NPCHenshinBoots", "$PSQ_EnableHenshinBoots", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBoots", 0) as Bool, 0)
    Self.AddToggleOptionST("NPCHenshinGloves", "$PSQ_EnableHenshinGloves", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformGauntlets", 0) as Bool, 0)
    Self.AddToggleOptionST("NPCHenshinPenis", "$PSQ_EnableHenshinPenis", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformPenis", 0) as Bool, 0)
    Self.SetCursorPosition(1)
    Self.AddToggleOptionST("NPCHenshinScale", "变身时调整体型", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformScale", 0) as Bool, 0)
    Self.AddSliderOptionST("NPCSuccubusHeight", "$PSQ_SuccubusHeight", storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformHeight", 0.0), "{2}", 0)
    Self.AddSliderOptionST("NPCSuccubusButt", "$PSQ_SuccubusButt", storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformButt", 0.0), "{2}", 0)
    Self.AddSliderOptionST("NPCSuccubusGenitals", "$PSQ_SuccubusGenitals", storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformGenitals", 0.0), "{2}", 0)
    Self.AddSliderOptionST("NPCSuccubusScrotum", "$PSQ_SuccubusScrotum", storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformScrotum", 0.0), "{2}", 0)
  EndIf
EndFunction

Function HandleAppearanceOnSelectST(Int Owner, Bool RequireBusy)
    PSQ44_HandleAppearanceOnSelectST(Owner, RequireBusy)
EndFunction

Function PSQ44_HandleAppearanceOnSelectST(Int Owner, Bool RequireBusy)
  If Owner < 0
    Owner = PSQ.AppearanceOperationId
    RequireBusy = PSQ.AppearanceEditBusy
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  String ThrallOption = Self.GetState()
  Int ThrallSlot = Self.GetThrallActionSlot(ThrallOption)
  If ThrallSlot >= 0
    If ThrallOption == "ThrallRelease0" || ThrallOption == "ThrallRelease1" || ThrallOption == "ThrallRelease2" || ThrallOption == "ThrallRelease3"
      If Self.ShowMessage("$PSQ_ThrallReleaseConfirm", True, "$Yes", "$No")
        PSQ.ReleaseSuccubusThrall(ThrallSlot)
      EndIf
    Else
      PSQ.RecallSuccubusThrall(ThrallSlot)
    EndIf
    Self.ForcePageReset()
    Return 
  ElseIf ThrallOption == "ThrallRefresh"
    Self.ForcePageReset()
    Return 
  EndIf
  Bool PSQVisualRuntime = skse.GetPluginVersion("skee") >= 0 || skse.GetPluginVersion("NiOverride") >= 0
  String Option = Self.GetState()
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Int Epoch = PSQ.GetPSQLoadEpoch()
    Int[] Edit = PSQAppearance.MenuToggleAppearance(PSQ, Option, Owner, Epoch, RequireBusy)
    If Edit && Edit.Length == 2
      If Edit[0] < 0 || !PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
        Return
      EndIf
      If Edit[0] == 1
        PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
      ElseIf Edit[0] == 2
        PSQ.ChangeBodyPaint(0.0, True)
      ElseIf Edit[0] == 3
        PSQ.Satiety(0.0)
      ElseIf Edit[0] == 4
        PSQ.SyncTransformSkinColor(Owner, RequireBusy)
      ElseIf Edit[0] == 5
        PSQ.SyncAWUWing()
      ElseIf Edit[0] == 6
        PSQ.SyncTransformHairColor(Owner, RequireBusy)
      ElseIf Edit[0] == 7
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusCurseCloakSpell)
        Return
      EndIf
      If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
        Self.SetToggleOptionValueST(Edit[1] != 0, False, "")
      EndIf
      Return
    EndIf
  EndIf
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    String NPCKey = PSQAppearance.MenuNPCKey(Option)
    If NPCKey != ""
      Int NPCEpoch = PSQ.GetPSQLoadEpoch()
      Actor SelectedNPC = SuccubusNPC
      Bool HasWing = True
      If NPCKey == "PSQ_NPCTransformWings"
        HasWing = StorageUtil.GetFormValue(SelectedNPC, "PSQ_NPCWings") != None
      EndIf
      Int NPCPlan = PSQAppearance.MenuNPCAction(PSQ, SelectedNPC, NPCKey, StorageUtil.GetIntValue(SelectedNPC, NPCKey, 0), HasWing, PSQVisualRuntime, Owner, NPCEpoch, RequireBusy)
      If NPCPlan != 0
        If NPCPlan < 0 || !PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, NPCEpoch)
          Return
        EndIf
        Bool Enabled = Math.LogicalAnd(NPCPlan, 2) != 0
        StorageUtil.SetIntValue(SelectedNPC, NPCKey, Enabled as Int)
        If Math.LogicalAnd(NPCPlan, 8)
          StorageUtil.SetFormValue(SelectedNPC, "PSQ_NPCWings", PSQ.SuccubusStaticWings)
        EndIf
        If Math.LogicalAnd(NPCPlan, 4)
          String[] Nodes = new String[4]
          Nodes[0] = "Face [Ovl0]"
          Nodes[1] = "Body [Ovl0]"
          Nodes[2] = "Feet [Ovl0]"
          Nodes[3] = "Hands [Ovl0]"
          String[] Textures = new String[4]
          Textures[0] = "Textures\\PSQ\\Overlays\\FollowerSuccubusFace_0.dds"
          Textures[1] = "Textures\\PSQ\\Overlays\\FollowerSuccubusBody_0.dds"
          Textures[2] = Textures[1]
          Textures[3] = "Textures\\PSQ\\Overlays\\FollowerSuccubusHands_0.dds"
          Int NodeIndex = 0
          While NodeIndex < 4 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, NPCEpoch)
            NiOverride.AddNodeOverrideString(SelectedNPC, True, Nodes[NodeIndex], 9, 0, Textures[NodeIndex], True)
            NiOverride.AddNodeOverrideFloat(SelectedNPC, True, Nodes[NodeIndex], 8, -1, 0.0, True)
            NodeIndex += 1
          EndWhile
        EndIf
        Self.SetToggleOptionValueST(Enabled, False, "")
        Return
      EndIf
    EndIf
  EndIf
  Int ManagedIndex = Self.GetManagedAbilityIndex(Option)
  If ManagedIndex >= 0
    If PSQ.GetAbilityManagementMode() == 2
      PSQ.ToggleManualManagedAbility(ManagedIndex)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      Self.SetToggleOptionValueST(PSQ.GetManagedAbilityEnabled(ManagedIndex), False, "")
    EndIf
    Return 
  EndIf
  If Option == "EnableDrain"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 0, 0, 0.0, False, True)
      PSQ.EnableDrain = !PSQ.EnableDrain
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableDrain, False, "")
  ElseIf Option == "AllowDrainFromFemale"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 1, 0, 0.0, False, True)
      PSQ.AllowDrainFromFemale = !PSQ.AllowDrainFromFemale
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowDrainFromFemale, False, "")
  ElseIf Option == "AllowDrainFromBeast"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 2, 0, 0.0, False, True)
      PSQ.AllowDrainFromBeast = !PSQ.AllowDrainFromBeast
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowDrainFromBeast, False, "")
  ElseIf Option == "AllowDrainFromUndead"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 3, 0, 0.0, False, True)
      PSQ.AllowDrainFromUndead = !PSQ.AllowDrainFromUndead
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowDrainFromUndead, False, "")
  ElseIf Option == "ExtractSemenPotion"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 4, 0, 0.0, False, True)
      PSQ.ExtractSemenPotion = !PSQ.ExtractSemenPotion
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.ExtractSemenPotion, False, "")
  ElseIf Option == "AutoExtractSemenPotion"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 5, 0, 0.0, False, True)
      PSQ.AutoExtractSemenPotion = !PSQ.AutoExtractSemenPotion
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AutoExtractSemenPotion, False, "")
  ElseIf Option == "FastMode"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 6, 0, 0.0, False, True)
      PSQ.FastMode = !PSQ.FastMode
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.FastMode, False, "")
  ElseIf Option == "AdjustMinEnergyOfHuman"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 7, 0, 0.0, False, True)
      PSQ.AdjustMinEnergyOfHuman = !PSQ.AdjustMinEnergyOfHuman
    EndIf
    PSQ.PublishEnergySenseConfig()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AdjustMinEnergyOfHuman, False, "")
  ElseIf Option == "EnableSoulTrap"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 8, 0, 0.0, False, True)
      PSQ.EnableSoulTrap = !PSQ.EnableSoulTrap
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableSoulTrap, False, "")
  ElseIf Option == "AllowKill"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 9, 0, 0.0, False, True)
      PSQ.AllowKill = !PSQ.AllowKill
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowKill, False, "")
  ElseIf Option == "EnableCaptive"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 10, 0, 0.0, False, True)
      PSQ.EnableCaptive = !PSQ.EnableCaptive
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableCaptive, False, "")
  ElseIf Option == "UseArousalAtDrain"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 11, 0, 0.0, False, True)
      PSQ.UseArousalAtDrain = !PSQ.UseArousalAtDrain
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.UseArousalAtDrain, False, "")
  ElseIf Option == "AllowSneakFeed"
    If PSQ.AllowSneakFeed.GetValueInt() == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.AllowSneakFeed.SetValue(1.0)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.AllowSneakFeed.SetValue(0.0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowSneakFeed.GetValueInt() as Bool, False, "")
  ElseIf Option == "AllowSleepFeed"
    If PSQ.AllowSleepFeed.GetValueInt() == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.AllowSleepFeed.SetValue(1.0)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.AllowSleepFeed.SetValue(0.0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowSleepFeed.GetValueInt() as Bool, False, "")
  ElseIf Option == "AllowForceFeed"
    If PSQ.AllowForceFeed.GetValueInt() == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.AllowForceFeed.SetValue(1.0)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.AllowForceFeed.SetValue(0.0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowForceFeed.GetValueInt() as Bool, False, "")
  ElseIf Option == "AllowTeamMateFeed"
    If PSQ.AllowTeamMateFeed.GetValueInt() == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.AllowTeamMateFeed.SetValue(1.0)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.AllowTeamMateFeed.SetValue(0.0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowTeamMateFeed.GetValueInt() as Bool, False, "")
  ElseIf Option == "EnableSatiationEffect"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 12, 0, 0.0, False, True)
      PSQ.EnableSatiationEffect = !PSQ.EnableSatiationEffect
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableSatiationEffect, False, "")
  ElseIf Option == "EnableSatiationNotification"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 13, 0, 0.0, False, True)
      PSQ.EnableSatiationNotification = !PSQ.EnableSatiationNotification
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableSatiationNotification, False, "")
  ElseIf Option == "EnableStarvation"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 14, 0, 0.0, False, True)
      PSQ.EnableStarvation = !PSQ.EnableStarvation
    EndIf
    If SuccubusEnergy.GetValue() == 0.0
      If PSQ.EnableStarvation
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusStarvation, False)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusStarvation)
      EndIf
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableStarvation, False, "")
  ElseIf Option == "AutoGenderSwitch"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 15, 0, 0.0, False, True)
      PSQ.AutoGenderSwitch = !PSQ.AutoGenderSwitch
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AutoGenderSwitch, False, "")
  ElseIf Option == "EnableFutanariPower"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 16, 0, 0.0, False, True)
      PSQ.EnableFutanariPower = !PSQ.EnableFutanariPower
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableFutanariPower, False, "")
  ElseIf Option == "EnableAutoAddFlying"
    if !PSQ.CanControlWingflightPolicy()
      Self.SetInfoText("独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
      return
    endif
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 17, 0, 0.0, False, True)
      PSQ.EnableAutoAddFlying = !PSQ.EnableAutoAddFlying
    EndIf
    PSQ.SyncWingflightPolicy()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableAutoAddFlying, False, "")
  ElseIf Option == "ChargeFull"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 18, 0, 0.0, False, True)
      PSQ.ChargeFull = !PSQ.ChargeFull
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.ChargeFull, False, "")
  ElseIf Option == "EnablePSQRape"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 19, 0, 0.0, False, True)
      PSQ.EnablePSQRape = !PSQ.EnablePSQRape
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnablePSQRape, False, "")
  ElseIf Option == "EnableCumInflation"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 20, 0, 0.0, False, True)
      PSQ.EnableCumInflation = !PSQ.EnableCumInflation
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableCumInflation, False, "")
  ElseIf Option == "AllowCumInflationAnal"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 21, 0, 0.0, False, True)
      PSQ.CumInflationAnal = !PSQ.CumInflationAnal
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.CumInflationAnal, False, "")
  ElseIf Option == "AllowCumInflationOral"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 22, 0, 0.0, False, True)
      PSQ.CumInflationOral = !PSQ.CumInflationOral
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.CumInflationOral, False, "")
  ElseIf Option == "FluidNeedArousal"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 23, 0, 0.0, False, True)
      PSQ.FluidNeedArousal = !PSQ.FluidNeedArousal
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.FluidNeedArousal, False, "")
  ElseIf Option == "AllowHybrid"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 24, 0, 0.0, False, True)
      PSQ.AllowHybrid = !PSQ.AllowHybrid
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowHybrid, False, "")
  ElseIf Option == "DragonbornSuccubusTattoo"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 25, 0, 0.0, False, True)
      PSQ.EnableDragonbornSuccubusTattoo = !PSQ.EnableDragonbornSuccubusTattoo
    EndIf
    If PlayerIsSuccubus.GetValueInt() == 1 && PSQ.MaxEnergy > 0.0
      PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
    Else
      PSQ.ChangeBodyPaint(0.0, True)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableDragonbornSuccubusTattoo, False, "")
  ElseIf Option == "HenshinTattoo"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 26, 0, 0.0, False, True)
      PSQ.HenshinTattoo = !PSQ.HenshinTattoo
    EndIf
    If PlayerIsSuccubus.GetValueInt() == 1
      PSQ.Satiety(0.0)
    Else
      PSQ.ChangeBodyPaint(0.0, True)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinTattoo, False, "")
  ElseIf Option == "EnableBodyPaintTintChangeSatiation"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 27, 0, 0.0, False, True)
      PSQ.EnableBodyPaintTintChangeSatiation = !PSQ.EnableBodyPaintTintChangeSatiation
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableBodyPaintTintChangeSatiation, False, "")
  ElseIf Option == "EnableBodyPaintAlphaChangeSatiation"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 28, 0, 0.0, False, True)
      PSQ.EnableBodyPaintAlphaChangeSatiation = !PSQ.EnableBodyPaintAlphaChangeSatiation
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableBodyPaintAlphaChangeSatiation, False, "")
  ElseIf Option == "EnableBodyPaintGlowTintChangeSatiation"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 29, 0, 0.0, False, True)
      PSQ.EnableBodyPaintGlowTintChangeSatiation = !PSQ.EnableBodyPaintGlowTintChangeSatiation
    EndIf
    PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableBodyPaintGlowTintChangeSatiation, False, "")
  ElseIf Option == "EnableBodyPaintGlowAlphaChangeSatiation"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 30, 0, 0.0, False, True)
      PSQ.EnableBodyPaintGlowAlphaChangeSatiation = !PSQ.EnableBodyPaintGlowAlphaChangeSatiation
    EndIf
    PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableBodyPaintGlowAlphaChangeSatiation, False, "")
  ElseIf Option == "EnableCursePaintGradient"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 31, 0, 0.0, False, False)
      PSQ.EnableCursePaintGradient = False
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusCurseCloakSpell)
  ElseIf Option == "EnableCursePaintTint"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 32, 0, 0.0, False, True)
      PSQ.EnableCursePaintTint = !PSQ.EnableCursePaintTint
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableCursePaintTint, False, "")
  ElseIf Option == "EnableCursePaintAlpha"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 33, 0, 0.0, False, True)
      PSQ.EnableCursePaintAlpha = !PSQ.EnableCursePaintAlpha
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableCursePaintAlpha, False, "")
  ElseIf Option == "EnableCursePaintGlowTint"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 34, 0, 0.0, False, True)
      PSQ.EnableCursePaintGlowTint = !PSQ.EnableCursePaintGlowTint
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableCursePaintGlowTint, False, "")
  ElseIf Option == "EnableCursePaintGlowAlpha"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 35, 0, 0.0, False, True)
      PSQ.EnableCursePaintGlowAlpha = !PSQ.EnableCursePaintGlowAlpha
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableCursePaintGlowAlpha, False, "")
  ElseIf Option == "HenshinSkin"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 36, 0, 0.0, False, True)
      PSQ.HenshinSkin = !PSQ.HenshinSkin
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.SyncTransformSkinColor(Owner, RequireBusy)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinSkin, False, "")
  ElseIf Option == "HenshinWings"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 37, 0, 0.0, False, True)
      PSQ.HenshinWings = !PSQ.HenshinWings
    EndIf
    PSQ.SyncAWUWing()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinWings, False, "")
  ElseIf Option == "HenshinHorn"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 38, 0, 0.0, False, True)
      PSQ.HenshinHorn = !PSQ.HenshinHorn
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinHorn, False, "")
  ElseIf Option == "HenshinTail"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 39, 0, 0.0, False, True)
      PSQ.HenshinTail = !PSQ.HenshinTail
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinTail, False, "")
  ElseIf Option == "HenshinCuirass"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 40, 0, 0.0, False, True)
      PSQ.HenshinCuirass = !PSQ.HenshinCuirass
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinCuirass, False, "")
  ElseIf Option == "HenshinBoots"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 41, 0, 0.0, False, True)
      PSQ.HenshinBoots = !PSQ.HenshinBoots
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinBoots, False, "")
  ElseIf Option == "HenshinGloves"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 42, 0, 0.0, False, True)
      PSQ.HenshinGloves = !PSQ.HenshinGloves
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinGloves, False, "")
  ElseIf Option == "HenshinPenis"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 43, 0, 0.0, False, True)
      PSQ.HenshinPenis = !PSQ.HenshinPenis
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinPenis, False, "")
  ElseIf Option == "HenshinHairColor"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.SetTransformHairColorEnabled(!PSQ.HenshinHairColor, Owner, RequireBusy)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinHairColor, False, "")
  ElseIf Option == "EnableSuccubusSpellBooster"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 44, 0, 0.0, False, True)
      PSQ.EnableSuccubusSpellBooster = !PSQ.EnableSuccubusSpellBooster
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableSuccubusSpellBooster, False, "")
  ElseIf Option == "CanWalkOnTheWater"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 45, 0, 0.0, False, True)
      PSQ.CanWalkOnTheWater = !PSQ.CanWalkOnTheWater
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.CanWalkOnTheWater, False, "")
  ElseIf Option == "HenshinIsCrime"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 46, 0, 0.0, False, True)
      PSQ.HenshinIsCrime = !PSQ.HenshinIsCrime
    EndIf
    If PSQ.IsHenshined
      If PSQ.HenshinIsCrime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddToFaction(PSQ.SuccubusFoeFaction)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.RemoveFromFaction(PSQ.SuccubusFoeFaction)
      EndIf
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinIsCrime, False, "")
  ElseIf Option == "HenshinFear"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 47, 0, 0.0, False, True)
      PSQ.HenshinFear = !PSQ.HenshinFear
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.HenshinFear, False, "")
  ElseIf Option == "ArousedForceTransform"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 48, 0, 0.0, False, True)
      PSQ.ArousedForceTransform = !PSQ.ArousedForceTransform
    EndIf
    If PSQ.ArousedForceTransform
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.AddSpell(PSQ.SuccubusForceTransform, True)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusForceTransform)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.ArousedForceTransform, False, "")
  ElseIf Option == "ArousedForceDeTransform"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 49, 0, 0.0, False, True)
      PSQ.ArousedForceDeTransform = !PSQ.ArousedForceDeTransform
    EndIf
    If PSQ.ArousedForceDeTransform
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.AddSpell(PSQ.SuccubusForceTransform, True)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusForceTransform)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.ArousedForceDeTransform, False, "")
  ElseIf Option == "AllowHenshinAddExposure"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 50, 0, 0.0, False, True)
      PSQ.AllowHenshinAddExposure = !PSQ.AllowHenshinAddExposure
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowHenshinAddExposure, False, "")
  ElseIf Option == "AllowHenshinConsumeEnergy"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.SettleTransformEnergy()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 51, 0, 0.0, False, True)
      PSQ.AllowHenshinConsumeEnergy = !PSQ.AllowHenshinConsumeEnergy
    EndIf
    PSQ.ResetTransformEnergyClock()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.AllowHenshinConsumeEnergy, False, "")
  ElseIf Option == "EnableHeightChangeSuccubus"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 52, 0, 0.0, False, True)
      PSQ.EnableHeightChangeSuccubus = !PSQ.EnableHeightChangeSuccubus
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableHeightChangeSuccubus, False, "")
  ElseIf Option == "EnableButtChangeSuccubus"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 53, 0, 0.0, False, True)
      PSQ.EnableButtChangeSuccubus = !PSQ.EnableButtChangeSuccubus
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableButtChangeSuccubus, False, "")
  ElseIf Option == "EnableGenitalsChangeSuccubus"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 54, 0, 0.0, False, True)
      PSQ.EnableGenitalsChangeSuccubus = !PSQ.EnableGenitalsChangeSuccubus
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableGenitalsChangeSuccubus, False, "")
  ElseIf Option == "EnableScrotumChangeSuccubus"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 55, 0, 0.0, False, True)
      PSQ.EnableScrotumChangeSuccubus = !PSQ.EnableScrotumChangeSuccubus
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableScrotumChangeSuccubus, False, "")
  ElseIf Option == "EnableSuccubusDrainHealthSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 56, 0, 0.0, False, True)
      PSQ.EnableSuccubusDrainHealthSpell = !PSQ.EnableSuccubusDrainHealthSpell
    EndIf
    If PSQ.EnableSuccubusDrainHealthSpell
      If SuccubusRank.GetValue() == 1.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell01, False)
      ElseIf SuccubusRank.GetValue() == 2.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell02, False)
      ElseIf SuccubusRank.GetValue() == 3.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell03, False)
      ElseIf SuccubusRank.GetValue() == 4.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell04, False)
      ElseIf SuccubusRank.GetValue() == 5.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell05, False)
      ElseIf SuccubusRank.GetValue() == 6.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell06, False)
      ElseIf SuccubusRank.GetValue() == 7.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell07, False)
      ElseIf SuccubusRank.GetValue() >= 8.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell08, False)
      EndIf
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell01)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell02)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell03)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell04)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell05)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell06)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell07)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell08)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableSuccubusDrainHealthSpell, False, "")
  ElseIf Option == "EnableSuccubusDrainStaminaSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 57, 0, 0.0, False, True)
      PSQ.EnableSuccubusDrainStaminaSpell = !PSQ.EnableSuccubusDrainStaminaSpell
    EndIf
    If PSQ.EnableSuccubusDrainStaminaSpell
      If SuccubusRank.GetValue() == 1.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell01, False)
      ElseIf SuccubusRank.GetValue() == 2.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell02, False)
      ElseIf SuccubusRank.GetValue() == 3.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell03, False)
      ElseIf SuccubusRank.GetValue() == 4.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell04, False)
      ElseIf SuccubusRank.GetValue() == 5.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell05, False)
      ElseIf SuccubusRank.GetValue() == 6.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell06, False)
      ElseIf SuccubusRank.GetValue() == 7.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell07, False)
      ElseIf SuccubusRank.GetValue() >= 8.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell08, False)
      EndIf
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell01)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell02)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell03)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell04)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell05)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell06)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell07)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell08)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableSuccubusDrainStaminaSpell, False, "")
  ElseIf Option == "EnableSuccubusDrainFF"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 58, 0, 0.0, False, True)
      PSQ.EnableSuccubusDrainFF = !PSQ.EnableSuccubusDrainFF
    EndIf
    If PSQ.EnableSuccubusDrainFF
      If SuccubusRank.GetValue() == 1.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF01, False)
      ElseIf SuccubusRank.GetValue() == 2.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF02, False)
      ElseIf SuccubusRank.GetValue() == 3.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF03, False)
      ElseIf SuccubusRank.GetValue() == 4.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF04, False)
      ElseIf SuccubusRank.GetValue() == 5.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF05, False)
      ElseIf SuccubusRank.GetValue() == 6.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF06, False)
      ElseIf SuccubusRank.GetValue() == 7.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF07, False)
      ElseIf SuccubusRank.GetValue() >= 8.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF08, False)
      EndIf
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF01)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF02)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF03)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF04)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF05)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF06)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF07)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF08)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableSuccubusDrainFF, False, "")
  ElseIf Option == "CreatePenisSpellSelf"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.CreatePenisSpellSelf, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.CreatePenisSpellSelf as Form), False, "")
  ElseIf Option == "CreatePenisSpellOther"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.CreatePenisSpellOther, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.CreatePenisSpellOther as Form), False, "")
  ElseIf Option == "SuccubusCurseSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.SuccubusCurseSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.SuccubusCurseSpell as Form), False, "")
  ElseIf Option == "SuccubusSummonMerchantSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.SuccubusSummonMerchantSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.SuccubusSummonMerchantSpell as Form), False, "")
  ElseIf Option == "SuccubusRaiseArousalSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.SuccubusRaiseArousalSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.SuccubusRaiseArousalSpell as Form), False, "")
  ElseIf Option == "SuccubusArousalCloakSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.SuccubusArousalCloakSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.SuccubusArousalCloakSpell as Form), False, "")
  ElseIf Option == "StarkRealitySpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.StarkRealitySpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.StarkRealitySpell as Form), False, "")
  ElseIf Option == "SuccuKanashibari"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.SuccuKanashibari, 2)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.SuccuKanashibari as Form), False, "")
  ElseIf Option == "FortifyMSGBoxSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.FortifyMSGBoxSpell, 3)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.FortifyMSGBoxSpell as Form), False, "")
  ElseIf Option == "RestoreMagickaSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.RestoreMagickaSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.RestoreMagickaSpell as Form), False, "")
  ElseIf Option == "MasturbationSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.MasturbationSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.MasturbationSpell as Form), False, "")
  ElseIf Option == "ImmunityToSTD"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.ImmunityToSTD, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.ImmunityToSTD as Form), False, "")
  ElseIf Option == "FortifyMagickaSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.FortifyMagickaSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.FortifyMagickaSpell as Form), False, "")
  ElseIf Option == "FortifyStaminaSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.FortifyStaminaSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.FortifyStaminaSpell as Form), False, "")
  ElseIf Option == "FortifyHealthSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.FortifyHealthSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.FortifyHealthSpell as Form), False, "")
  ElseIf Option == "FortifyCarrySpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.FortifyCarrySpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.FortifyCarrySpell as Form), False, "")
  ElseIf Option == "FortifyUnarmedSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.FortifyUnarmedSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.FortifyUnarmedSpell as Form), False, "")
  ElseIf Option == "SuccubusStorageSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.SuccubusStorageSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.SuccubusStorageSpell as Form), False, "")
  ElseIf Option == "SuccubusSpellLearningMSGBoxSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.SuccubusSpellLearningMSGBoxSpell, 1)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.SuccubusSpellLearningMSGBoxSpell as Form), False, "")
  ElseIf Option == "FortifySneakSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSpell(PSQ.FortifySneakSpell, 1)
    If PSQ.PlayerRef.HasSpell(PSQ.FortifySneakSpell as Form)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.AddPerk(PSQ.FortifySneakPerk)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemovePerk(PSQ.FortifySneakPerk)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.FortifySneakSpell as Form), False, "")
  ElseIf False
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 59, 0, 0.0, False, True)
      PSQ.PhysicalWeakness = !PSQ.PhysicalWeakness
    EndIf
    If PlayerIsSuccubus.GetValueInt() == 1
      If PSQ.PhysicalWeakness
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.SetActorValue("Health", PSQ.PlayerRef.GetBaseActorValue("Health") * 0.5)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.SetActorValue("Stamina", PSQ.PlayerRef.GetBaseActorValue("Stamina") * 0.5)
      EndIf
      PSQ.Satiety(0.0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.PhysicalWeakness, False, "")
  ElseIf Option == "EnableEnergyConsumingBySuccubusSpell"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 60, 0, 0.0, False, True)
      PSQ.EnableEnergyConsumingBySuccubusSpell = !PSQ.EnableEnergyConsumingBySuccubusSpell
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableEnergyConsumingBySuccubusSpell, False, "")
  ElseIf Option == "EnableSpellCastingNotification"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 61, 0, 0.0, False, True)
      PSQ.EnableSpellCastingNotification = !PSQ.EnableSpellCastingNotification
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableSpellCastingNotification, False, "")
  ElseIf Option == "StopEnergyConsuming"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.SettleTransformEnergy()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 62, 0, 0.0, False, True)
      PSQ.StopEnergyConsuming = !PSQ.StopEnergyConsuming
    EndIf
    PSQ.ResetTransformEnergyClock()
    If PlayerIsSuccubus.GetValue() == 1.0
      If PSQ.StopEnergyConsuming
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        Float PendingAppearanceValue3 = PSQ.GameDaysPassed.GetValue() - PSQ.LastConsumeTime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 63, 0, PendingAppearanceValue3, False, False)
          PSQ.ConsumeTimer = PendingAppearanceValue3
        EndIf
        PSQ.Satiety(-1.0 * PSQ.EnergyConsumption * PSQ.ConsumeTimer)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        Float PendingAppearanceValue4 = PSQ.GameDaysPassed.GetValue()
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 64, 0, PendingAppearanceValue4, False, False)
          PSQ.LastConsumeTime = PendingAppearanceValue4
        EndIf
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        Float PendingAppearanceValue5 = PSQ.GameDaysPassed.GetValue()
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 64, 0, PendingAppearanceValue5, False, False)
          PSQ.LastConsumeTime = PendingAppearanceValue5
        EndIf
      EndIf
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.StopEnergyConsuming, False, "")
  ElseIf Option == "EnableFortifyDestruction"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 65, 0, 0.0, False, True)
      PSQ.EnableFortifyDestruction = !PSQ.EnableFortifyDestruction
    EndIf
    If PSQ.EnableFortifyDestruction
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.FortifyDestructionSpell.SetNthEffectMagnitude(0, 3.0 * SuccubusRank.GetValue() + Math.Sqrt(SuccubusEXP.GetValue()))
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.AddSpell(PSQ.FortifyDestructionSpell, False)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.FortifyDestructionSpell)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableFortifyDestruction, False, "")
  ElseIf Option == "EnableFortifyIllusion"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 66, 0, 0.0, False, True)
      PSQ.EnableFortifyIllusion = !PSQ.EnableFortifyIllusion
    EndIf
    If PSQ.EnableFortifyIllusion
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.AddPerk(PSQ.FortifyIllusionPerk)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.FortifyIllusionSpell.SetNthEffectMagnitude(0, 3.0 * SuccubusRank.GetValue() + Math.Sqrt(SuccubusEXP.GetValue()))
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.AddSpell(PSQ.FortifyIllusionSpell, False)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.FortifyIllusionSpell)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemovePerk(PSQ.FortifyIllusionPerk)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableFortifyIllusion, False, "")
  ElseIf Option == "EnableMagicResistance"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 67, 0, 0.0, False, True)
      PSQ.EnableMagicResistance = !PSQ.EnableMagicResistance
    EndIf
    If PSQ.EnableMagicResistance
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.MagicResistanceSpell.SetNthEffectMagnitude(0, 2.0 * SuccubusRank.GetValue() + 0.5 * Math.Sqrt(SuccubusEXP.GetValue()) + 7.0)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.AddSpell(PSQ.MagicResistanceSpell, False)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.MagicResistanceSpell)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableMagicResistance, False, "")
  ElseIf Option == "EnableFortifyBartar"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 68, 0, 0.0, False, True)
      PSQ.EnableFortifyBartar = !PSQ.EnableFortifyBartar
    EndIf
    If PSQ.EnableFortifyBartar
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.AddPerk(PSQ.FortifyBartarPerk)
      If SuccubusRank.GetValue() == 1.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell1, False)
      ElseIf SuccubusRank.GetValue() == 2.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell2, False)
      ElseIf SuccubusRank.GetValue() == 3.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell3, False)
      ElseIf SuccubusRank.GetValue() == 4.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell4, False)
      ElseIf SuccubusRank.GetValue() == 5.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell5, False)
      ElseIf SuccubusRank.GetValue() == 6.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell6, False)
      ElseIf SuccubusRank.GetValue() == 7.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell7, False)
      ElseIf SuccubusRank.GetValue() >= 8.0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell8, False)
      EndIf
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemovePerk(PSQ.FortifyBartarPerk)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell2)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell3)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell4)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell5)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell6)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell7)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell8)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableFortifyBartar, False, "")
  ElseIf Option == "NPCBecomeSuccubus"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformRegistered", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformRegistered", 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      SuccubusNPC.AddToFaction(PSQ.SuccubusNPCFaction)
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        NiOverride.AddNodeOverrideString(SuccubusNPC as ObjectReference, True, "Face [Ovl0]", 9, 0, "Textures\\PSQ\\Overlays\\FollowerSuccubusFace_0.dds", True)
      EndIf
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        NiOverride.AddNodeOverrideString(SuccubusNPC as ObjectReference, True, "Body [Ovl0]", 9, 0, "Textures\\PSQ\\Overlays\\FollowerSuccubusBody_0.dds", True)
      EndIf
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        NiOverride.AddNodeOverrideString(SuccubusNPC as ObjectReference, True, "Feet [Ovl0]", 9, 0, "Textures\\PSQ\\Overlays\\FollowerSuccubusBody_0.dds", True)
      EndIf
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        NiOverride.AddNodeOverrideString(SuccubusNPC as ObjectReference, True, "Hands [Ovl0]", 9, 0, "Textures\\PSQ\\Overlays\\FollowerSuccubusHands_0.dds", True)
      EndIf
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        NiOverride.AddNodeOverrideFloat(SuccubusNPC as ObjectReference, True, "Face [Ovl0]", 8, -1, 0.0, True)
      EndIf
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        NiOverride.AddNodeOverrideFloat(SuccubusNPC as ObjectReference, True, "Body [Ovl0]", 8, -1, 0.0, True)
      EndIf
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        NiOverride.AddNodeOverrideFloat(SuccubusNPC as ObjectReference, True, "Feet [Ovl0]", 8, -1, 0.0, True)
      EndIf
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        NiOverride.AddNodeOverrideFloat(SuccubusNPC as ObjectReference, True, "Hands [Ovl0]", 8, -1, 0.0, True)
      EndIf
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformRegistered", 0)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      SuccubusNPC.RemoveFromFaction(PSQ.SuccubusNPCFaction)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformRegistered", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinBody"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBody", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBody", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBody", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBody", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinSkin"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkin", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkin", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkin", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkin", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinEyes"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformEye", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformEye", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformEye", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformEye", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinWings"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformWings", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformWings", 1)
      If storageutil.GetFormValue(SuccubusNPC as Form, "PSQ_NPCWings", None) == None
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        storageutil.SetFormValue(SuccubusNPC as Form, "PSQ_NPCWings", PSQ.SuccubusStaticWings as Form)
      EndIf
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformWings", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformWings", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinHorn"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformHorns", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformHorns", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformHorns", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformHorns", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinTail"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformTail", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformTail", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformTail", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformTail", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinCuirass"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformCuirass", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformCuirass", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformCuirass", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformCuirass", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinBoots"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBoots", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBoots", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBoots", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBoots", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinGloves"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformGauntlets", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformGauntlets", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformGauntlets", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformGauntlets", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinPenis"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformPenis", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformPenis", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformPenis", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformPenis", 0) as Bool, False, "")
  ElseIf Option == "NPCHenshinScale"
    If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformScale", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformScale", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformScale", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformScale", 0) as Bool, False, "")
  ElseIf Option == "PSQ_LureEffectOnFemale"
    If storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnFemale", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnFemale", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnFemale", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnFemale", 0) == 0, False, "")
  ElseIf Option == "PSQ_LureEffectOnMale"
    If storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnMale", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnMale", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnMale", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnMale", 0) == 0, False, "")
  ElseIf Option == "PSQ_LureEffectOnBeast"
    If storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnBeast", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnBeast", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnBeast", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnBeast", 0) == 0, False, "")
  ElseIf Option == "PSQ_LureEffectOnUndead"
    If storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnUndead", 0) == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnUndead", 1)
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnUndead", 0)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetToggleOptionValueST(storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnUndead", 0) == 1, False, "")
  EndIf
EndFunction

Function HandleAppearanceOnSliderAcceptST(Float value, Int Owner, Bool RequireBusy)
    PSQ44_HandleAppearanceOnSliderAcceptST(value, Owner, RequireBusy)
EndFunction

Function PSQ44_HandleAppearanceOnSliderAcceptST(Float value, Int Owner, Bool RequireBusy)
  If Owner < 0
    Owner = PSQ.AppearanceOperationId
    RequireBusy = PSQ.AppearanceEditBusy
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  String Option = Self.GetState()
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Int Epoch = PSQ.GetPSQLoadEpoch()
    Int Action = PSQAppearance.MenuShapeSlider(PSQ, Option, Value, Owner, Epoch, RequireBusy)
    If Action != 0
      If Action < 0 || !PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
        Return
      EndIf
      If Action == 3
        PSQ.SyncTransformSkinColor(Owner, RequireBusy)
        Self.SetSliderOptionValueST(PSQ.PSQSkinColorAlpha as Float, "{0}", False, "")
      Else
        If Action == 2
          PSQ.SetScaleSuccubus(Owner, RequireBusy)
        EndIf
        Self.SetSliderOptionValueST(Value, "{2}", False, "")
      EndIf
      Return
    EndIf
  EndIf
  If Option == "RapeArousalThreshold"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 69, value as Int, 0.0, False, False)
      PSQ.RapeArousalThreshold = value as Int
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "RapeHealthThreshold"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 70, 0, value, False, False)
      PSQ.RapeHealthThreshold = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "RapeChance"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 71, 0, value, False, False)
      PSQ.RapeChance = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "RestoreMagickaMAX"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 72, 0, value, False, False)
      PSQ.RestoreMagickaMAX = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "WingMaxJumpHeight"
    if !PSQ.CanControlWingflightPolicy()
      Self.SetInfoText("独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
      return
    endif
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 73, 0, value, False, False)
      PSQ.WingMaxJumpHeight = value
    EndIf
    PSQ.UpdatePSQWingJumpHeight(True)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "DefaultJumpHeight"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 74, 0, value, False, False)
      PSQ.DefaultJumpHeight = value
    EndIf
    PSQ.ApplyPSQDefaultJumpPreference()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "CanFlyingLevel"
    if !PSQ.CanControlWingflightPolicy()
      Self.SetInfoText("独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
      return
    endif
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 75, value as Int, 0.0, False, False)
      PSQ.CanFlyingLevel = value as Int
    EndIf
    PSQ.SyncWingflightPolicy()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "EnergyConsumptionPerMax"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 76, 0, value, False, False)
      PSQ.EnergyConsumptionPerMax = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 77, 0, PSQ.MaxEnergy * PSQ.EnergyConsumptionPerMax / 100.0, False, False)
      PSQ.EnergyConsumption = PSQ.MaxEnergy * PSQ.EnergyConsumptionPerMax / 100.0
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "HenshinBuffRateHealth"
    If PSQ.GetTransformBuffMode() != 2
      Return 
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 78, 0, value, False, False)
      PSQ.HenshinBuffRateHealth = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
    PSQ.UpdateTransformBuff(False, -1)
  ElseIf Option == "HenshinBuffRateMagicka"
    If PSQ.GetTransformBuffMode() != 2
      Return 
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 79, 0, value, False, False)
      PSQ.HenshinBuffRateMagicka = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
    PSQ.UpdateTransformBuff(False, -1)
  ElseIf Option == "HenshinBuffRateStamina"
    If PSQ.GetTransformBuffMode() != 2
      Return 
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 80, 0, value, False, False)
      PSQ.HenshinBuffRateStamina = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
    PSQ.UpdateTransformBuff(False, -1)
  ElseIf Option == "HenshinBuffRateCarry"
    If PSQ.GetTransformBuffMode() != 2
      Return 
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 81, 0, value, False, False)
      PSQ.HenshinBuffRateCarry = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
    PSQ.UpdateTransformBuff(False, -1)
  ElseIf Option == "SuccubusArmorMagnitude"
    If PSQ.GetTransformBuffMode() != 2
      Return 
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 82, 0, value, False, False)
      PSQ.SuccubusArmorMagnitude = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
    PSQ.UpdateTransformBuff(False, -1)
    Self.ForcePageReset()
  ElseIf Option == "TransformThreshold"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 83, 0, value, False, False)
      PSQ.TransformThreshold = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "DeTransformThreshold"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 84, 0, value, False, False)
      PSQ.DeTransformThreshold = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "HenshinConsumeEnergy"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.SettleTransformEnergy()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 85, 0, value, False, False)
      PSQ.HenshinConsumeEnergy = value
    EndIf
    PSQ.ResetTransformEnergyClock()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "ChargeValueAuto"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 86, 0, value, False, False)
      PSQ.ChargeValueAuto = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "CumInflationIncrement"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 87, 0, value, False, False)
      PSQ.CumInflationIncrement = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "RequiredToFluid"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 88, 0, value, False, False)
      PSQ.RequiredToFluid = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "EnergyBarX"
    SEBU.EnergyBarX = value
    SEBU.UpdateEnergyBarPosition()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "EnergyBarY"
    SEBU.EnergyBarY = value
    SEBU.UpdateEnergyBarPosition()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "ColorChangeThreshould01"
    SEBU.ColorChangeThreshould01 = value / 100.0
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "ColorChangeThreshould02"
    SEBU.ColorChangeThreshould02 = value / 100.0
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "ColorChangeThreshould03"
    SEBU.ColorChangeThreshould03 = value / 100.0
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "SuccubusNightEyeStrength"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 89, 0, value, False, False)
      PSQ.SuccubusNightEyeStrength = value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{2}", False, "")
  ElseIf Option == "SuccubusHeight"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 90, 0, value, False, False)
      PSQ.SuccubusHeight = value
    EndIf
    If PSQ.IsHenshined
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.SetScaleSuccubus(Owner, RequireBusy)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{2}", False, "")
  ElseIf Option == "SuccubusButt"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 91, 0, value, False, False)
      PSQ.SuccubusButt = value
    EndIf
    If PSQ.IsHenshined
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.SetScaleSuccubus(Owner, RequireBusy)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{2}", False, "")
  ElseIf Option == "SuccubusGenitals"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 92, 0, value, False, False)
      PSQ.SuccubusGenitals = value
    EndIf
    If PSQ.IsHenshined
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.SetScaleSuccubus(Owner, RequireBusy)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{2}", False, "")
  ElseIf Option == "SuccubusScrotum"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 93, 0, value, False, False)
      PSQ.SuccubusScrotum = value
    EndIf
    If PSQ.IsHenshined
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.SetScaleSuccubus(Owner, RequireBusy)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{2}", False, "")
  ElseIf Option == "HenshinSkinColorfulness"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 94, value as Int, 0.0, False, False)
      PSQ.PSQSkinColorAlpha = value as Int
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Int PendingAppearanceValue1 = PSQ.ComposeTransformSkinColor(PSQ.PSQSkinColor, PSQ.PSQSkinColorAlpha)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 95, PendingAppearanceValue1, 0.0, False, False)
      PSQ.PSQSkinColor = PendingAppearanceValue1
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.SyncTransformSkinColor(Owner, RequireBusy)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  ElseIf Option == "HealthBuffInc"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 96, 0, value / 100.0 + PSQ.HealthBuffDec, False, False)
      PSQ.HealthBuffInc = value / 100.0 + PSQ.HealthBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "HealthBuffDec"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 96, 0, PSQ.HealthBuffInc - value / 100.0 - PSQ.HealthBuffDec, False, False)
      PSQ.HealthBuffInc = PSQ.HealthBuffInc - value / 100.0 - PSQ.HealthBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 97, 0, -value / 100.0, False, False)
      PSQ.HealthBuffDec = -value / 100.0
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "MagickaBuffInc"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 98, 0, value / 100.0 + PSQ.MagickaBuffDec, False, False)
      PSQ.MagickaBuffInc = value / 100.0 + PSQ.MagickaBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "MagickaBuffDec"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 98, 0, PSQ.MagickaBuffInc - value / 100.0 - PSQ.MagickaBuffDec, False, False)
      PSQ.MagickaBuffInc = PSQ.MagickaBuffInc - value / 100.0 - PSQ.MagickaBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 99, 0, -value / 100.0, False, False)
      PSQ.MagickaBuffDec = -value / 100.0
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "StaminaBuffInc"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 100, 0, value / 100.0 + PSQ.StaminaBuffDec, False, False)
      PSQ.StaminaBuffInc = value / 100.0 + PSQ.StaminaBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "StaminaBuffDec"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 100, 0, PSQ.StaminaBuffInc - value / 100.0 - PSQ.StaminaBuffDec, False, False)
      PSQ.StaminaBuffInc = PSQ.StaminaBuffInc - value / 100.0 - PSQ.StaminaBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 101, 0, -value / 100.0, False, False)
      PSQ.StaminaBuffDec = -value / 100.0
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "CarryBuffInc"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 102, 0, value / 100.0 + PSQ.CarryBuffDec, False, False)
      PSQ.CarryBuffInc = value / 100.0 + PSQ.CarryBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "CarryBuffDec"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 102, 0, PSQ.CarryBuffInc - value / 100.0 - PSQ.CarryBuffDec, False, False)
      PSQ.CarryBuffInc = PSQ.CarryBuffInc - value / 100.0 - PSQ.CarryBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 103, 0, -value / 100.0, False, False)
      PSQ.CarryBuffDec = -value / 100.0
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "HealthRateBuffInc"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 104, 0, value + PSQ.HealthRateBuffDec, False, False)
      PSQ.HealthRateBuffInc = value + PSQ.HealthRateBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "HealthRateBuffDec"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 104, 0, PSQ.HealthRateBuffInc - value - PSQ.HealthRateBuffDec, False, False)
      PSQ.HealthRateBuffInc = PSQ.HealthRateBuffInc - value - PSQ.HealthRateBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 105, 0, -value, False, False)
      PSQ.HealthRateBuffDec = -value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "MagickaRateBuffInc"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 106, 0, value + PSQ.MagickaRateBuffDec, False, False)
      PSQ.MagickaRateBuffInc = value + PSQ.MagickaRateBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "MagickaRateBuffDec"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 106, 0, PSQ.MagickaRateBuffInc - value - PSQ.MagickaRateBuffDec, False, False)
      PSQ.MagickaRateBuffInc = PSQ.MagickaRateBuffInc - value - PSQ.MagickaRateBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 107, 0, -value, False, False)
      PSQ.MagickaRateBuffDec = -value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "StaminaRateBuffInc"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 108, 0, value + PSQ.StaminaRateBuffDec, False, False)
      PSQ.StaminaRateBuffInc = value + PSQ.StaminaRateBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "StaminaRateBuffDec"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 108, 0, PSQ.StaminaRateBuffInc - value - PSQ.StaminaRateBuffDec, False, False)
      PSQ.StaminaRateBuffInc = PSQ.StaminaRateBuffInc - value - PSQ.StaminaRateBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 109, 0, -value, False, False)
      PSQ.StaminaRateBuffDec = -value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "SpeedBuffInc"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 110, 0, value + PSQ.SpeedBuffDec, False, False)
      PSQ.SpeedBuffInc = value + PSQ.SpeedBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "SpeedBuffDec"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 110, 0, PSQ.SpeedBuffInc - value - PSQ.SpeedBuffDec, False, False)
      PSQ.SpeedBuffInc = PSQ.SpeedBuffInc - value - PSQ.SpeedBuffDec
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 111, 0, -value, False, False)
      PSQ.SpeedBuffDec = -value
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "FortifyDestructionMult"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 112, 0, value / 100.0, False, False)
      PSQ.FortifyDestructionMult = value / 100.0
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "FortifyIllusionMult"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 113, 0, value / 100.0, False, False)
      PSQ.FortifyIllusionMult = value / 100.0
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "MagicResistanceMult"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 114, 0, value / 100.0, False, False)
      PSQ.MagicResistanceMult = value / 100.0
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{0} %", False, "")
  ElseIf Option == "NPCSuccubusHeight"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    storageutil.SetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformHeight", value)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{2}", False, "")
  ElseIf Option == "NPCSuccubusButt"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    storageutil.SetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformButt", value)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{2}", False, "")
  ElseIf Option == "NPCSuccubusGenitals"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    storageutil.SetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformGenitals", value)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{2}", False, "")
  ElseIf Option == "NPCSuccubusScrotum"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    storageutil.SetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformScrotum", value)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetSliderOptionValueST(value, "{2}", False, "")
  EndIf
EndFunction

Function OnColorOpenST()
  String Option = Self.GetState()
  If Option == "PSQSkinColor"
    Self.SetColorDialogStartColor(PSQ.PSQSkinColor)
    Self.SetColorDialogDefaultColor(PSQ.PSQSkinColor)
  ElseIf Option == "PSQSuccubusHairColorInt"
    Self.SetColorDialogStartColor(PSQ.PSQSuccubusHairColorInt)
    Self.SetColorDialogDefaultColor(PSQ.PSQSuccubusHairColorInt)
  ElseIf Option == "EnergyBarColor1A"
    Self.SetColorDialogStartColor(SEBU.EnergyBarColor1A)
    Self.SetColorDialogDefaultColor(SEBU.EnergyBarColor1A)
  ElseIf Option == "EnergyBarColor1B"
    Self.SetColorDialogStartColor(SEBU.EnergyBarColor1B)
    Self.SetColorDialogDefaultColor(SEBU.EnergyBarColor1B)
  ElseIf Option == "EnergyBarColor2A"
    Self.SetColorDialogStartColor(SEBU.EnergyBarColor2A)
    Self.SetColorDialogDefaultColor(SEBU.EnergyBarColor2A)
  ElseIf Option == "EnergyBarColor2B"
    Self.SetColorDialogStartColor(SEBU.EnergyBarColor2B)
    Self.SetColorDialogDefaultColor(SEBU.EnergyBarColor2B)
  ElseIf Option == "EnergyBarColor3A"
    Self.SetColorDialogStartColor(SEBU.EnergyBarColor3A)
    Self.SetColorDialogDefaultColor(SEBU.EnergyBarColor3A)
  ElseIf Option == "EnergyBarColor3B"
    Self.SetColorDialogStartColor(SEBU.EnergyBarColor3B)
    Self.SetColorDialogDefaultColor(SEBU.EnergyBarColor3B)
  ElseIf Option == "EnergyBarColor4A"
    Self.SetColorDialogStartColor(SEBU.EnergyBarColor4A)
    Self.SetColorDialogDefaultColor(SEBU.EnergyBarColor4A)
  ElseIf Option == "EnergyBarColor4B"
    Self.SetColorDialogStartColor(SEBU.EnergyBarColor4B)
    Self.SetColorDialogDefaultColor(SEBU.EnergyBarColor4B)
  ElseIf Option == "NPCPSQSkinColor"
    Self.SetColorDialogStartColor(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkinColor", 0))
    Self.SetColorDialogDefaultColor(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkinColor", 0))
  EndIf
EndFunction

Function HandleAppearanceOnColorAcceptST(Int Color, Int Owner, Bool RequireBusy)
    PSQ44_HandleAppearanceOnColorAcceptST(Color, Owner, RequireBusy)
EndFunction

Function PSQ44_HandleAppearanceOnColorAcceptST(Int Color, Int Owner, Bool RequireBusy)
  If Owner < 0
    Owner = PSQ.AppearanceOperationId
    RequireBusy = PSQ.AppearanceEditBusy
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  Bool PSQVisualRuntime = skse.GetPluginVersion("skee") >= 0 || skse.GetPluginVersion("NiOverride") >= 0
  String Option = Self.GetState()
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236 && (Option == "PSQSkinColor" || Option == "PSQSuccubusHairColorInt")
    Int Epoch = PSQ.GetPSQLoadEpoch()
    Int Kind = (Option == "PSQSuccubusHairColorInt") as Int
    Int Result = PSQAppearance.MenuColorCommit(PSQ, Kind, Color, Owner, Epoch, RequireBusy)
    If Result != 0
      If Result > 0 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
        If Kind == 0
          PSQ.SyncTransformSkinColor(Owner, RequireBusy)
        Else
          PSQ.SyncTransformHairColor(Owner, RequireBusy)
        EndIf
        Self.SetColorOptionValueST(Color, False, "")
      EndIf
      Return
    EndIf
  EndIf
  If Option == "PSQSkinColor"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Int PendingAppearanceValue1 = PSQ.ComposeTransformSkinColor(Color, PSQ.PSQSkinColorAlpha)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 95, PendingAppearanceValue1, 0.0, False, False)
      PSQ.PSQSkinColor = PendingAppearanceValue1
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.SyncTransformSkinColor(Owner, RequireBusy)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  ElseIf Option == "PSQSuccubusHairColorInt"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 115, Color, 0.0, False, False)
      PSQ.PSQSuccubusHairColorInt = Color
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.SyncTransformHairColor(Owner, RequireBusy)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  ElseIf Option == "EnergyBarColor1A"
    SEBU.EnergyBarColor1A = Color
    SEBU.UpdateEnergyBarPosition()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  ElseIf Option == "EnergyBarColor1B"
    SEBU.EnergyBarColor1B = Color
    SEBU.UpdateEnergyBarPosition()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  ElseIf Option == "EnergyBarColor2A"
    SEBU.EnergyBarColor2A = Color
    SEBU.UpdateEnergyBarPosition()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  ElseIf Option == "EnergyBarColor2B"
    SEBU.EnergyBarColor2B = Color
    SEBU.UpdateEnergyBarPosition()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  ElseIf Option == "EnergyBarColor3A"
    SEBU.EnergyBarColor3A = Color
    SEBU.UpdateEnergyBarPosition()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  ElseIf Option == "EnergyBarColor3B"
    SEBU.EnergyBarColor3B = Color
    SEBU.UpdateEnergyBarPosition()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  ElseIf Option == "EnergyBarColor4A"
    SEBU.EnergyBarColor4A = Color
    SEBU.UpdateEnergyBarPosition()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  ElseIf Option == "EnergyBarColor4B"
    SEBU.EnergyBarColor4B = Color
    SEBU.UpdateEnergyBarPosition()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  ElseIf Option == "NPCPSQSkinColor"
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkinColor", Color)
    If PSQVisualRuntime
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Face [Ovl0]", 7, -1, Color, True)
    EndIf
    If PSQVisualRuntime
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Body [Ovl0]", 7, -1, Color, True)
    EndIf
    If PSQVisualRuntime
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Feet [Ovl0]", 7, -1, Color, True)
    EndIf
    If PSQVisualRuntime
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Hands [Ovl0]", 7, -1, Color, True)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetColorOptionValueST(Color, False, "")
  EndIf
EndFunction

Function OnKeyMapChangeST(Int KeyCode, String ConflictControl, String ConflictName)
  String Option = Self.GetState()
  If Option == "HotkeyEnableDrain"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 116, KeyCode, 0.0, False, False)
        PSQ.HotkeyEnableDrain = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyEnableDrain, False, "")
    EndIf
  ElseIf Option == "HotkeyAllowKill"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 117, KeyCode, 0.0, False, False)
        PSQ.HotkeyAllowKill = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyAllowKill, False, "")
    EndIf
  ElseIf Option == "HotkeyHenshin"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 118, KeyCode, 0.0, False, False)
        PSQ.HotkeyHenshin = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyHenshin, False, "")
    EndIf
  ElseIf Option == "HotkeySuccubusStats"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 119, KeyCode, 0.0, False, False)
        PSQ.HotkeySuccubusStats = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeySuccubusStats, False, "")
    EndIf
  ElseIf Option == "HotkeySuccubusCharmSpell"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 120, KeyCode, 0.0, False, False)
        PSQ.HotkeySuccubusCharmSpell = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeySuccubusCharmSpell, False, "")
    EndIf
  ElseIf Option == "HotkeyMasturbation"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 121, KeyCode, 0.0, False, False)
        PSQ.HotkeyMasturbation = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyMasturbation, False, "")
    EndIf
  ElseIf Option == "HotkeyRestoreMagicka"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 122, KeyCode, 0.0, False, False)
        PSQ.HotkeyRestoreMagicka = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyRestoreMagicka, False, "")
    EndIf
  ElseIf Option == "HotkeyExtractSemenPotion"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 123, KeyCode, 0.0, False, False)
        PSQ.HotkeyExtractSemenPotion = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyExtractSemenPotion, False, "")
    EndIf
  ElseIf Option == "HotkeyEnableSoulTrap"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 124, KeyCode, 0.0, False, False)
        PSQ.HotkeyEnableSoulTrap = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyEnableSoulTrap, False, "")
    EndIf
  ElseIf Option == "HotkeyCreatePenisSelf"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 125, KeyCode, 0.0, False, False)
        PSQ.HotkeyCreatePenisSelf = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyCreatePenisSelf, False, "")
    EndIf
  ElseIf Option == "HotkeyEnergyBar"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 126, KeyCode, 0.0, False, False)
        PSQ.HotkeyEnergyBar = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyEnergyBar, False, "")
    EndIf
  ElseIf Option == "HotkeyNightEye"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 127, KeyCode, 0.0, False, False)
        PSQ.HotkeyNightEye = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyNightEye, False, "")
    EndIf
  ElseIf Option == "HotkeyDetectArousal"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 128, KeyCode, 0.0, False, False)
        PSQ.HotkeyDetectArousal = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyDetectArousal, False, "")
    EndIf
  ElseIf Option == "HotkeyIncreaseNode"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 129, KeyCode, 0.0, False, False)
        PSQ.HotkeyIncreaseNode = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyIncreaseNode, False, "")
    EndIf
  ElseIf Option == "HotkeyDecreaseNode"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 130, KeyCode, 0.0, False, False)
        PSQ.HotkeyDecreaseNode = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyDecreaseNode, False, "")
    EndIf
  ElseIf Option == "HotkeyHeight"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 131, KeyCode, 0.0, False, False)
        PSQ.HotkeyHeight = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyHeight, False, "")
    EndIf
  ElseIf Option == "HotkeyButtNode"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 132, KeyCode, 0.0, False, False)
        PSQ.HotkeyButtNode = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyButtNode, False, "")
    EndIf
  ElseIf Option == "HotkeyGenitalsNode"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 133, KeyCode, 0.0, False, False)
        PSQ.HotkeyGenitalsNode = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyGenitalsNode, False, "")
    EndIf
  ElseIf Option == "HotkeyScrotumNode"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 134, KeyCode, 0.0, False, False)
        PSQ.HotkeyScrotumNode = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyScrotumNode, False, "")
    EndIf
  ElseIf Option == "HotkeyDigestion"
    If !Self.KeyConflict(KeyCode, ConflictControl, ConflictName)
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 135, KeyCode, 0.0, False, False)
        PSQ.HotkeyDigestion = KeyCode
      EndIf
      Self.SetKeyMapOptionValueST(PSQ.HotkeyDigestion, False, "")
    EndIf
  EndIf
  PSQ.ReloadHotkeys()
EndFunction

Function OnGameReload()
  Parent.OnGameReload()
  MCMReloadPending = True
  MCMRegistrationAttempts = 0
  Self.RegisterForSingleUpdate(2.0)
EndFunction

Function OnConfigRegister()
  MCMRegistrationConfirmed = True
  Debug.Trace("[PSQ-MCM] registration confirmed", 0)
EndFunction

Event OnUpdate()
  MCMRegistrationAttempts += 1
  Form Manager = Game.GetFormFromFile(2050, "SkyUI_SE.esp")
  If Manager != None
    Parent.OnConfigManagerReady("SKICP_configManagerReady", "", 0.0, Manager)
  EndIf
  If !MCMRegistrationConfirmed && MCMRegistrationAttempts < 6
    Self.RegisterForSingleUpdate(5.0)
  ElseIf !MCMRegistrationConfirmed
    Debug.Trace("[PSQ-MCM] registration not confirmed after 6 attempts; awaiting normal SkyUI ready event", 1)
  EndIf
  If MCMReloadPending
    MCMReloadPending = False
    If PSQ != None
      PSQ.PSQReload()
    EndIf
  EndIf
EndEvent

Function SetSpell(Spell akSpell, Int ReqRank)
  If PlayerIsSuccubus.GetValueInt() == 1
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777230 && PSQ.PlayerRef != None && akSpell != None
      PSQAppearance.ToggleRankSpell(PSQ.PlayerRef, akSpell, SuccubusRank.GetValueInt(), ReqRank)
      Return
    EndIf
    If PSQ.PlayerRef.HasSpell(akSpell as Form)
      PSQ.PlayerRef.RemoveSpell(akSpell)
    ElseIf SuccubusRank.GetValueInt() >= ReqRank
      PSQ.PlayerRef.AddSpell(akSpell, False)
    EndIf
  EndIf
EndFunction

String Function GetTitle()
  If SuccubusRank.GetValue() == 1.0
    Return "$PSQ_RankAndTitle1"
  ElseIf SuccubusRank.GetValue() == 2.0
    Return "$PSQ_RankAndTitle2"
  ElseIf SuccubusRank.GetValue() == 3.0
    Return "$PSQ_RankAndTitle3"
  ElseIf SuccubusRank.GetValue() == 4.0
    Return "$PSQ_RankAndTitle4"
  ElseIf SuccubusRank.GetValue() == 5.0
    Return "$PSQ_RankAndTitle5"
  ElseIf SuccubusRank.GetValue() == 6.0
    Return "$PSQ_RankAndTitle6"
  ElseIf SuccubusRank.GetValue() == 7.0
    Return "$PSQ_RankAndTitle7"
  ElseIf SuccubusRank.GetValue() == 8.0
    Return "$PSQ_RankAndTitle8"
  ElseIf SuccubusRank.GetValue() == 9.0
    Return "$PSQ_RankAndTitle9"
  ElseIf SuccubusRank.GetValue() >= 10.0
    Return "$PSQ_RankAndTitle10"
  EndIf
  Return ""
EndFunction

String Function GetConditionalString(Int Cond)
  If Cond == 0
    Return "$PSQ_Unconditional"
  ElseIf Cond == 1
    Return "$PSQ_WhenAggressor"
  ElseIf Cond == 2
    Return "$PSQ_WhenVictim"
  ElseIf Cond == 3
    Return "$PSQ_WhenBoth"
  EndIf
  Return ""
EndFunction

Float Function GetNextExp()
  If SuccubusRank.GetValue() == 1.0
    Return 1000.0
  ElseIf SuccubusRank.GetValue() == 2.0
    Return 5000.0
  ElseIf SuccubusRank.GetValue() == 3.0
    Return 10000.0
  ElseIf SuccubusRank.GetValue() == 4.0
    Return 25000.0
  ElseIf SuccubusRank.GetValue() == 5.0
    Return 50000.0
  ElseIf SuccubusRank.GetValue() == 6.0
    Return 100000.0
  ElseIf SuccubusRank.GetValue() == 7.0
    Return 200000.0
  ElseIf SuccubusRank.GetValue() == 8.0
    Return 400000.0
  ElseIf SuccubusRank.GetValue() == 9.0
    Return 800000.0
  ElseIf SuccubusRank.GetValue() >= 10.0
    Return 0.0
  EndIf
  Return 0.0
EndFunction

String Function GetBecomeSuccubusStrings()
  If PSQ.AlternateStartBecomePending
    Return "$PSQ_LALActivationPending"
  EndIf
  If PlayerIsSuccubus.GetValue() == 0.0
    Return "$PSQ_BecomeSuccubus"
  ElseIf PlayerIsSuccubus.GetValue() == 1.0
    Return "$PSQ_QuitSuccubus"
  EndIf
  Return ""
EndFunction

Bool Function KeyConflict(Int KeyCode, String ConflictControl, String ConflictName)
  Bool Continue = True
  If ConflictControl != ""
    String Msg
    If ConflictName != ""
      Msg = "This key is already mapped to: \n'" + ConflictControl + "'\n(" + ConflictName + ")\n\nAre you sure you want to continue?"
    Else
      Msg = "This key is already mapped to: \n'" + ConflictControl + "'\n\nAre you sure you want to continue?"
    EndIf
    Continue = Self.ShowMessage(Msg, True, "$Yes", "$No")
  EndIf
  Return !Continue
EndFunction

Function OnSliderAcceptST(Float value)
  Bool Guard = Self.IsPlayerAppearanceSetting(Self.GetState())
  If Guard && !PSQ.BeginAppearanceEdit()
    Return 
  EndIf
  Int MenuAppearanceOwner = PSQ.AppearanceOperationId
  If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, Guard)
    Return 
  EndIf
  Self.HandleAppearanceOnSliderAcceptST(value, MenuAppearanceOwner, Guard)
  String ContinuousSlider = Self.GetState()
  If PSQ.GetContinuousAbilityMode() == 2 && (ContinuousSlider == "FortifyDestructionMult" || ContinuousSlider == "FortifyIllusionMult" || ContinuousSlider == "MagicResistanceMult")
    PSQ.SyncContinuousAbilities(True)
  EndIf
  If Guard
    PSQ.EndAppearanceEdit(MenuAppearanceOwner)
  EndIf
EndFunction

Function OnSliderOpenST()
  String Option = Self.GetState()
  If Option == "RapeArousalThreshold"
    Self.SetSliderDialogStartValue(PSQ.RapeArousalThreshold as Float)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "RapeHealthThreshold"
    Self.SetSliderDialogStartValue(PSQ.RapeHealthThreshold)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "RapeChance"
    Self.SetSliderDialogStartValue(PSQ.RapeChance)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "RestoreMagickaMAX"
    Self.SetSliderDialogStartValue(PSQ.RestoreMagickaMAX)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(0.0, 3000.0)
    Self.SetSliderDialogInterval(10.0)
  ElseIf Option == "WingMaxJumpHeight"
    if !PSQ.CanControlWingflightPolicy()
      Self.SetInfoText("独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
      return
    endif
    Self.SetSliderDialogStartValue(PSQ.WingMaxJumpHeight)
    Self.SetSliderDialogDefaultValue(300.0)
    Self.SetSliderDialogRange(80.0, 2000.0)
    Self.SetSliderDialogInterval(20.0)
  ElseIf Option == "DefaultJumpHeight"
    Self.SetSliderDialogStartValue(PSQ.DefaultJumpHeight)
    Self.SetSliderDialogDefaultValue(76.0)
    Self.SetSliderDialogRange(0.0, 200.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "EnergyConsumptionPerMax"
    Self.SetSliderDialogStartValue(PSQ.EnergyConsumptionPerMax)
    Self.SetSliderDialogDefaultValue(14.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "CanFlyingLevel"
    if !PSQ.CanControlWingflightPolicy()
      Self.SetInfoText("独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
      return
    endif
    Self.SetSliderDialogStartValue(PSQ.CanFlyingLevel as Float)
    Self.SetSliderDialogDefaultValue(4.0)
    Self.SetSliderDialogRange(1.0, 8.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "HenshinBuffRateHealth"
    If PSQ.GetTransformBuffMode() != 2
      Return 
    EndIf
    Self.SetSliderDialogStartValue(PSQ.HenshinBuffRateHealth)
    Self.SetSliderDialogDefaultValue(50.0)
    Self.SetSliderDialogRange(0.0, 200.0)
    Self.SetSliderDialogInterval(5.0)
  ElseIf Option == "HenshinBuffRateMagicka"
    If PSQ.GetTransformBuffMode() != 2
      Return 
    EndIf
    Self.SetSliderDialogStartValue(PSQ.HenshinBuffRateMagicka)
    Self.SetSliderDialogDefaultValue(50.0)
    Self.SetSliderDialogRange(0.0, 200.0)
    Self.SetSliderDialogInterval(5.0)
  ElseIf Option == "HenshinBuffRateStamina"
    If PSQ.GetTransformBuffMode() != 2
      Return 
    EndIf
    Self.SetSliderDialogStartValue(PSQ.HenshinBuffRateStamina)
    Self.SetSliderDialogDefaultValue(50.0)
    Self.SetSliderDialogRange(0.0, 200.0)
    Self.SetSliderDialogInterval(5.0)
  ElseIf Option == "HenshinBuffRateCarry"
    If PSQ.GetTransformBuffMode() != 2
      Return 
    EndIf
    Self.SetSliderDialogStartValue(PSQ.HenshinBuffRateCarry)
    Self.SetSliderDialogDefaultValue(50.0)
    Self.SetSliderDialogRange(0.0, 200.0)
    Self.SetSliderDialogInterval(5.0)
  ElseIf Option == "SuccubusArmorMagnitude"
    If PSQ.GetTransformBuffMode() != 2
      Return 
    EndIf
    Self.SetSliderDialogStartValue(PSQ.SuccubusArmorMagnitude)
    Self.SetSliderDialogDefaultValue(50.0)
    Self.SetSliderDialogRange(0.0, 500.0)
    Self.SetSliderDialogInterval(5.0)
  ElseIf Option == "CumInflationIncrement"
    Self.SetSliderDialogStartValue(PSQ.CumInflationIncrement)
    Self.SetSliderDialogDefaultValue(15.0)
    Self.SetSliderDialogRange(1.0, 200.0)
    Self.SetSliderDialogInterval(5.0)
  ElseIf Option == "RequiredToFluid"
    Self.SetSliderDialogStartValue(PSQ.RequiredToFluid)
    Self.SetSliderDialogDefaultValue(30.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "TransformThreshold"
    Self.SetSliderDialogStartValue(PSQ.TransformThreshold)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "DeTransformThreshold"
    Self.SetSliderDialogStartValue(PSQ.DeTransformThreshold)
    Self.SetSliderDialogDefaultValue(20.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "HenshinConsumeEnergy"
    Self.SetSliderDialogStartValue(PSQ.HenshinConsumeEnergy)
    Self.SetSliderDialogDefaultValue(1.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "ChargeValueAuto"
    Self.SetSliderDialogStartValue(PSQ.ChargeValueAuto)
    Self.SetSliderDialogDefaultValue(1000.0)
    Self.SetSliderDialogRange(0.0, 10000.0)
    Self.SetSliderDialogInterval(500.0)
  ElseIf Option == "EnergyBarX"
    Self.SetSliderDialogStartValue(SEBU.EnergyBarX)
    Self.SetSliderDialogDefaultValue(495.0)
    Self.SetSliderDialogRange(0.0, 1280.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "EnergyBarY"
    Self.SetSliderDialogStartValue(SEBU.EnergyBarY)
    Self.SetSliderDialogDefaultValue(700.0)
    Self.SetSliderDialogRange(0.0, 720.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "ColorChangeThreshould01"
    Self.SetSliderDialogStartValue(SEBU.ColorChangeThreshould01 * 100.0)
    Self.SetSliderDialogDefaultValue(85.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "ColorChangeThreshould02"
    Self.SetSliderDialogStartValue(SEBU.ColorChangeThreshould02 * 100.0)
    Self.SetSliderDialogDefaultValue(85.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "ColorChangeThreshould03"
    Self.SetSliderDialogStartValue(SEBU.ColorChangeThreshould03 * 100.0)
    Self.SetSliderDialogDefaultValue(85.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "SuccubusNightEyeStrength"
    Self.SetSliderDialogStartValue(PSQ.SuccubusNightEyeStrength)
    Self.SetSliderDialogDefaultValue(0.5)
    Self.SetSliderDialogRange(0.0, 1.0)
    Self.SetSliderDialogInterval(0.01)
  ElseIf Option == "SuccubusHeight"
    Self.SetSliderDialogStartValue(PSQ.SuccubusHeight)
    Self.SetSliderDialogDefaultValue(1.0)
    Self.SetSliderDialogRange(0.01, 6.0)
    Self.SetSliderDialogInterval(0.01)
  ElseIf Option == "SuccubusButt"
    Self.SetSliderDialogStartValue(PSQ.SuccubusButt)
    Self.SetSliderDialogDefaultValue(2.0)
    Self.SetSliderDialogRange(0.01, 4.0)
    Self.SetSliderDialogInterval(0.01)
  ElseIf Option == "SuccubusGenitals"
    Self.SetSliderDialogStartValue(PSQ.SuccubusGenitals)
    Self.SetSliderDialogDefaultValue(2.0)
    Self.SetSliderDialogRange(0.01, 6.0)
    Self.SetSliderDialogInterval(0.01)
  ElseIf Option == "SuccubusScrotum"
    Self.SetSliderDialogStartValue(PSQ.SuccubusScrotum)
    Self.SetSliderDialogDefaultValue(2.0)
    Self.SetSliderDialogRange(0.01, 6.0)
    Self.SetSliderDialogInterval(0.01)
  ElseIf Option == "HenshinSkinColorfulness"
    Self.SetSliderDialogStartValue(PSQ.PSQSkinColorAlpha as Float)
    Self.SetSliderDialogDefaultValue(255.0)
    Self.SetSliderDialogRange(0.0, 255.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "HealthBuffInc"
    Self.SetSliderDialogStartValue((PSQ.HealthBuffInc - PSQ.HealthBuffDec) * 100.0)
    Self.SetSliderDialogDefaultValue(40.0)
    Self.SetSliderDialogRange(-100.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "HealthBuffDec"
    Self.SetSliderDialogStartValue(-PSQ.HealthBuffDec * 100.0)
    Self.SetSliderDialogDefaultValue(-20.0)
    Self.SetSliderDialogRange(-100.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "MagickaBuffInc"
    Self.SetSliderDialogStartValue((PSQ.MagickaBuffInc - PSQ.MagickaBuffDec) * 100.0)
    Self.SetSliderDialogDefaultValue(40.0)
    Self.SetSliderDialogRange(-100.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "MagickaBuffDec"
    Self.SetSliderDialogStartValue(-PSQ.MagickaBuffDec * 100.0)
    Self.SetSliderDialogDefaultValue(-20.0)
    Self.SetSliderDialogRange(-100.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "StaminaBuffInc"
    Self.SetSliderDialogStartValue((PSQ.StaminaBuffInc - PSQ.StaminaBuffDec) * 100.0)
    Self.SetSliderDialogDefaultValue(40.0)
    Self.SetSliderDialogRange(-100.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "StaminaBuffDec"
    Self.SetSliderDialogStartValue(-PSQ.StaminaBuffDec * 100.0)
    Self.SetSliderDialogDefaultValue(-20.0)
    Self.SetSliderDialogRange(-100.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "CarryBuffInc"
    Self.SetSliderDialogStartValue((PSQ.CarryBuffInc - PSQ.CarryBuffDec) * 100.0)
    Self.SetSliderDialogDefaultValue(40.0)
    Self.SetSliderDialogRange(-100.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "CarryBuffDec"
    Self.SetSliderDialogStartValue(-PSQ.CarryBuffDec * 100.0)
    Self.SetSliderDialogDefaultValue(-20.0)
    Self.SetSliderDialogRange(-100.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "HealthRateBuffInc"
    Self.SetSliderDialogStartValue(PSQ.HealthRateBuffInc - PSQ.HealthRateBuffDec)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(-200.0, 200.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "HealthRateBuffDec"
    Self.SetSliderDialogStartValue(-PSQ.HealthRateBuffDec)
    Self.SetSliderDialogDefaultValue(-100.0)
    Self.SetSliderDialogRange(-200.0, 200.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "MagickaRateBuffInc"
    Self.SetSliderDialogStartValue(PSQ.MagickaRateBuffInc - PSQ.MagickaRateBuffDec)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(-200.0, 200.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "MagickaRateBuffDec"
    Self.SetSliderDialogStartValue(-PSQ.MagickaRateBuffDec)
    Self.SetSliderDialogDefaultValue(-100.0)
    Self.SetSliderDialogRange(-200.0, 200.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "StaminaRateBuffInc"
    Self.SetSliderDialogStartValue(PSQ.StaminaRateBuffInc - PSQ.StaminaRateBuffDec)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(-200.0, 200.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "StaminaRateBuffDec"
    Self.SetSliderDialogStartValue(-PSQ.StaminaRateBuffDec)
    Self.SetSliderDialogDefaultValue(-100.0)
    Self.SetSliderDialogRange(-200.0, 200.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "SpeedBuffInc"
    Self.SetSliderDialogStartValue(PSQ.SpeedBuffInc - PSQ.SpeedBuffDec)
    Self.SetSliderDialogDefaultValue(40.0)
    Self.SetSliderDialogRange(-100.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "SpeedBuffDec"
    Self.SetSliderDialogStartValue(-PSQ.SpeedBuffDec)
    Self.SetSliderDialogDefaultValue(-20.0)
    Self.SetSliderDialogRange(-100.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "FortifyDestructionMult"
    Self.SetSliderDialogStartValue(PSQ.FortifyDestructionMult * 100.0)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(0.0, 200.0)
  ElseIf Option == "FortifyIllusionMult"
    Self.SetSliderDialogStartValue(PSQ.FortifyIllusionMult * 100.0)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(0.0, 200.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "MagicResistanceMult"
    Self.SetSliderDialogStartValue(PSQ.MagicResistanceMult * 100.0)
    Self.SetSliderDialogDefaultValue(100.0)
    Self.SetSliderDialogRange(0.0, 200.0)
    Self.SetSliderDialogInterval(1.0)
  ElseIf Option == "NPCSuccubusHeight"
    Self.SetSliderDialogStartValue(storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformHeight", 0.0))
    Self.SetSliderDialogDefaultValue(2.0)
    Self.SetSliderDialogRange(0.01, 5.0)
    Self.SetSliderDialogInterval(0.01)
  ElseIf Option == "NPCSuccubusButt"
    Self.SetSliderDialogStartValue(storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformButt", 0.0))
    Self.SetSliderDialogDefaultValue(2.0)
    Self.SetSliderDialogRange(0.01, 5.0)
    Self.SetSliderDialogInterval(0.01)
  ElseIf Option == "NPCSuccubusGenitals"
    Self.SetSliderDialogStartValue(storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformGenitals", 0.0))
    Self.SetSliderDialogDefaultValue(2.0)
    Self.SetSliderDialogRange(0.01, 5.0)
    Self.SetSliderDialogInterval(0.01)
  ElseIf Option == "NPCSuccubusScrotum"
    Self.SetSliderDialogStartValue(storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformScrotum", 0.0))
    Self.SetSliderDialogDefaultValue(2.0)
    Self.SetSliderDialogRange(0.01, 5.0)
    Self.SetSliderDialogInterval(0.01)
  EndIf
EndFunction

Function OnSelectST()
  Int ContinuousIndex = Self.GetContinuousOptionIndex(Self.GetState())
  If ContinuousIndex >= 0
    If PSQ.GetContinuousAbilityMode() == 2
      PSQ.ToggleManualContinuousOption(ContinuousIndex)
      Self.ForcePageReset()
    EndIf
    Return 
  EndIf
  Bool Guard = Self.IsPlayerAppearanceSetting(Self.GetState())
  If Guard && !PSQ.BeginAppearanceEdit()
    Return 
  EndIf
  Int MenuAppearanceOwner = PSQ.AppearanceOperationId
  If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, Guard)
    Return 
  EndIf
  Self.HandleAppearanceOnSelectST(MenuAppearanceOwner, Guard)
  If Guard
    PSQ.EndAppearanceEdit(MenuAppearanceOwner)
  EndIf
EndFunction

Function ExchangeDragonSoul()
  ; Retired in B06. Preserve old return offsets.
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
EndFunction

String[] Function GetSuccubusTattooNames()
  String[] Options = new String[19]
  Options[0] = "$PSQ_EvolvingTattoo"
  Options[1] = "淫纹01_肉壶"
  Options[2] = "淫纹02_恶魔"
  Options[3] = "淫纹03_便器"
  Options[4] = "淫纹04_欲望"
  Options[5] = "淫纹05_公主"
  Options[6] = "淫纹06_榨取"
  Options[7] = "淫纹07_雌豚"
  Options[8] = "淫纹08_恶堕"
  Options[9] = "$PSQ_RankTattoo1"
  Options[10] = "$PSQ_RankTattoo2"
  Options[11] = "$PSQ_RankTattoo3"
  Options[12] = "$PSQ_RankTattoo4"
  Options[13] = "$PSQ_RankTattoo5"
  Options[14] = "$PSQ_RankTattoo6"
  Options[15] = "$PSQ_RankTattoo7"
  Options[16] = "$PSQ_RankTattoo8"
  Options[17] = "$PSQ_RankTattoo9"
  Options[18] = "$PSQ_RankTattoo10"
  Return Options
EndFunction

Int Function GetSuccubusTattooSelection()
  If PSQ.SuccubusTattooSelection < 0 || PSQ.SuccubusTattooSelection > 18
    Return 0
  EndIf
  Return PSQ.SuccubusTattooSelection
EndFunction

String Function GetSelectedSuccubusTattooName()
  String[] Options = Self.GetSuccubusTattooNames()
  Return Options[Self.GetSuccubusTattooSelection()]
EndFunction

String Function GetSelectedEyeMaterialMenuName()
  Int Count = PSQ.GetSuccubusEyeMaterialCount()
  If !PSQ.HenshinEyes
    Return "$PSQ_EyeNoChange"
  EndIf
  Return PSQ.GetSuccubusEyeMaterialName(PSQ.SuccubusEyeMaterialSelection)
EndFunction

Bool Function CompatibilityPluginLoaded(String Plugin)
  Return PSQ.IsIntegrationPluginLoaded(Plugin)
EndFunction

Function CompatibilityRow(String Label, Bool Present)
  String Status = "$PSQ_CompatMissing"
  If Present
    Status = "$PSQ_CompatPresent"
  EndIf
  Self.AddTextOption(Label, Status, 1)
EndFunction

Function DrawCompatibilityPage()
  Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
  Self.SetCursorPosition(0)
  Self.AddHeaderOption("$PSQ_CompatCore", 0)
  Self.CompatibilityRow("SexLab Framework", Self.CompatibilityPluginLoaded("SexLab.esm"))
  Self.AddTextOption("当前互动框架", PSQ.GetSexLabFrameworkStatus(), 1)
  Self.AddTextOptionST("FrameworkSwitchInfo", "框架切换说明", "查看", 0)
  Self.AddMenuOptionST("ArousalBackend", "欲望框架选择", Self.GetArousalModeLabel(), 0)
  Self.AddTextOption("当前欲望框架", psqarousalruntime.GetBackendName(), 1)
  Self.AddTextOptionST("ArousalCapabilities", "欲望接入能力", psqarousalruntime.GetCapabilityText(), 0)
  Self.CompatibilityRow("Heels Sound", Self.CompatibilityPluginLoaded("Heels Sound.esm"))
  Self.CompatibilityRow("SKSE64", skse.GetVersion() > 0)
  Self.CompatibilityRow("眷属眼睛材质：Papyrus Extender", PSQ.CanUseSuccubusThrallEyes())
  Self.CompatibilityRow("SkyUI", Self.CompatibilityPluginLoaded("SkyUI_SE.esp"))
  Self.CompatibilityRow("PapyrusUtil", skse.GetPluginVersion("papyrusutil plugin") >= 0 || skse.GetPluginVersion("PapyrusUtil") >= 0)
  Self.CompatibilityRow("RaceMenu", Self.CompatibilityPluginLoaded("RaceMenu.esp"))
  Self.CompatibilityRow("MFG Fix", skse.GetPluginVersion("mfgfix") >= 0)
  Self.CompatibilityRow("SKEE / NiOverride", skse.GetPluginVersion("skee") >= 0 || skse.GetPluginVersion("NiOverride") >= 0)
  Self.CompatibilityRow("Open Animation Replacer", skse.GetPluginVersion("OpenAnimationReplacer") >= 0)
  Self.DrawTransformCompatibility()
  Self.AddTextOptionST("CompatibilityRefresh", "刷新兼容与外观资源", "$PSQ_Execute", 0)
  Self.SetCursorPosition(1)
  Self.AddHeaderOption("$PSQ_CompatOptional", 0)
  Self.CompatibilityRow("Alternate Start - Live Another Life", PSQ.HasAlternateStart())
  Self.AddTextOptionST("AlternateStartProtectionInfo", "$PSQ_LALProtection", PSQ.GetAlternateStartProtectionStatus(), 0)
  Self.CompatibilityRow("RaceCompatibility（独立种族）", psqracecompatibility.IsAvailable())
  Self.AddTextOption("当前玩家种族", Self.GetPlayerRaceName(), 1)
  Self.AddTextOption("RC 普通／吸血鬼配对", psqracecompatibility.GetRegistrationStatus(PSQ.PlayerRef.GetRace()), 1)
  Self.AddMenuOptionST("RaceAppearancePolicy", "种族外观策略", Self.GetRaceAppearanceModeLabel(), 0)
  Self.AddTextOptionST("RaceAppearanceInfo", "当前外观处理", psqracecompatibility.GetAppearanceStatus(PSQ.PlayerRef), 0)
  Self.CompatibilityRow("UBE 种族身形", psqracecompatibility.HasUBE())
  Self.CompatibilityRow("DX魅魔 UBE 服装适配", PSQDXUBE.GetRawPart(0) != None)
  If psqracecompatibility.IsUBEActor(PSQ.PlayerRef)
    Self.AddTextOption("UBE 变身身形", "Body Change 专用预设", 1)
    Self.AddTextOption("UBE 身体与皮肤", "保留当前模型、贴图和附件", 1)
    Self.AddTextOption("UBE 变身服装", "需在安装器中选择 UBE 服装", 1)
    Self.AddTextOption("UBE 自选与进化淫纹", "使用 PSQ 内置的 UBE 腹部贴图", 1)
  EndIf
  Self.CompatibilityRow("SLSO", Self.CompatibilityPluginLoaded("SLSO.esp"))
  If PSQ.IsAproposRepairPatchInstalled()
    Self.CompatibilityRow("Apropos 2（撕裂损伤修复）", PSQ.HasAproposRepairIntegration())
  EndIf
  Self.CompatibilityRow("TDF", Self.CompatibilityPluginLoaded("SexLab TDF Aggressive Prostitution.esp"))
  Self.CompatibilityRow("TDF Enhanced", Self.CompatibilityPluginLoaded("TDF Enhanced Prostitution.esp"))
  Self.CompatibilityRow("Fill Her Up", Self.CompatibilityPluginLoaded("sr_FillHerUp.esp"))
  Self.CompatibilityRow("UIExtensions", Self.CompatibilityPluginLoaded("UIExtensions.esp"))
  Self.CompatibilityRow("EFF", Self.CompatibilityPluginLoaded("EFFCore.esm"))
  Self.CompatibilityRow("NFF（Nether随从框架）", Self.CompatibilityPluginLoaded("nwsFollowerFramework.esp"))
  If Self.CompatibilityPluginLoaded("nwsFollowerFramework.esp")
    Self.AddTextOptionST("NFFCompatibilityInfo", "$PSQ_NFFScope", "$PSQ_NFFScopeValue", 0)
  EndIf
  Self.CompatibilityRow("iNeed", Self.CompatibilityPluginLoaded("iNeed.esp"))
  Self.CompatibilityRow("Mannaz（种族特性吸取）", Self.CompatibilityPluginLoaded("Mannaz - Integrated Races of Skyrim.esp"))
  If Self.CompatibilityPluginLoaded("Mannaz - Integrated Races of Skyrim.esp")
    Self.AddTextOption("$PSQ_RacialTraitSource", "Mannaz · 30项", 1)
  Else
    Self.AddTextOption("$PSQ_RacialTraitSource", "原版十种族 · 20项", 1)
  EndIf
  Self.AddHeaderOption("$PSQ_CompatBundled", 0)
  Self.CompatibilityRow("$PSQ_CompatIntegratedTransform", Game.GetFormFromFile(42240, "PSQ PlayerSuccubusQuest.esm") != None && Game.GetFormFromFile(42243, "PSQ PlayerSuccubusQuest.esm") != None)
  Self.CompatibilityRow("GT Softbody", PSQ.CanUseGTSoftbody())
  If PSQ.CanUseGTSoftbody()
    Self.AddTextOptionST("GTSoftbodyCompatInfo", "$PSQ_GTProtection", "$PSQ_GTProtectionEnabled", 0)
    If PSQ.GTSoftbodyOwnsAppearance()
      Self.AddTextOption("$PSQ_GTBodyOwner", "$PSQ_GTBodyOwnerBusy", 1)
    Else
      Self.AddTextOption("$PSQ_GTBodyOwner", "$PSQ_GTBodyOwnerFree", 1)
    EndIf
  EndIf
  Self.CompatibilityRow("Wingflight／OSYRN（飞行控制）", PSQ.HasWingflight())
  Self.AddTextOption("飞行接口状态", PSQ.GetWingflightStatus(), 1)
  Self.AddTextOptionST("OSYRNFlightInfo", "OSYRN 飞行适配", PSQ.GetOSYRNFlightCompatibilityInfo(), 0)
  Self.CompatibilityRow("Animated Wings Ultimate", Self.CompatibilityPluginLoaded("Animated Wings Ultimate.esp"))
  Self.CompatibilityRow("Animated Fairy Wings", PSQ.CanUseAnimatedFairyWings())
  Self.CompatibilityRow("Animated Dragon Wings 资源", PSQ.CanUseAnimatedDragonWings())
  Self.AddTextOption("DX魅魔原作适配", PSQ.GetExternalOutfitSourceStatus(1), 1)
  Self.AddTextOption("海伦娜原作适配", PSQ.GetExternalOutfitSourceStatus(2), 1)
  Self.AddTextOptionST("ShinanoOutfitInfo", "信浓魅魔原作适配", PSQ.GetShinanoOutfitSourceStatus(), 0)
  Self.AddTextOption("凤蝶深渊适配", PSQ.GetExternalOutfitSourceStatus(4), 1)
  Self.AddTextOption("SW吸血鬼适配", PSQ.GetExternalOutfitSourceStatus(7), 1)
  Self.AddTextOption("TERA魅魔适配", PSQ.GetExternalOutfitSourceStatus(100), 1)
  Self.AddTextOption("龙之公主适配", PSQ.GetExternalOutfitSourceStatus(3), 1)
  Self.AddTextOption("TERA魅魔2适配", PSQ.GetExternalOutfitSourceStatus(5), 1)
  Self.AddHeaderOption("$PSQ_CompatScope", 0)
  Self.AddTextOption("$PSQ_CompatUnverified", "$PSQ_CompatManual", 1)
EndFunction

String Function GetPlayerRaceName()
  Race Current = PSQ.PlayerRef.GetRace()
  If Current == None
    Return "未知／正在切换"
  EndIf
  String Name = Current.GetName()
  If Name == ""
    Return Current.GetFormID() as String
  EndIf
  Return Name
EndFunction

String[] Function GetRaceAppearanceModeOptions()
  String[] Options = new String[3]
  Options[0] = "自动：保护独立种族外观"
  Options[1] = "始终保留当前种族外观"
  Options[2] = "使用 PSQ 外观（需资源适配）"
  Return Options
EndFunction

String Function GetRaceAppearanceModeLabel()
  String[] Options = Self.GetRaceAppearanceModeOptions()
  Return Options[psqracecompatibility.GetMode(PSQ.PlayerRef)]
EndFunction

String[] Function GetArousalModeOptions()
  String[] Options = new String[6]
  Options[0] = "自动选择"
  Options[1] = "SLA / Redux / SLAX 兼容接口"
  Options[2] = "SLO / SLA Aroused NG"
  Options[3] = "OSL Aroused"
  Options[4] = "外部适配器"
  Options[5] = "禁用欲望接入"
  Return Options
EndFunction

String Function GetArousalModeLabel()
  String[] Options = Self.GetArousalModeOptions()
  Int Mode = psqarousalruntime.GetMode()
  If Mode < 0 || Mode >= Options.Length
    Mode = 0
  EndIf
  Return Options[Mode]
EndFunction

String Function GetSkillDrainModeName(Int Mode)
  If Mode == 1
    Return "$PSQ_SkillDrainFixed"
  ElseIf Mode == 2
    Return "$PSQ_SkillDrainRank"
  EndIf
  Return "$PSQ_SkillDrainOff"
EndFunction

Function OnOptionMenuOpen(Int Option)
  If Option == TransformBuffModeOption
    String[] Modes = new String[3]
    Modes[0] = "$PSQ_TransformBuffOff"
    Modes[1] = "$PSQ_TransformBuffRank"
    Modes[2] = "$PSQ_TransformBuffManual"
    Self.SetMenuDialogOptions(Modes)
    Self.SetMenuDialogStartIndex(PSQ.GetTransformBuffMode())
    Self.SetMenuDialogDefaultIndex(1)
  ElseIf Option == BodySelectionOption
    PSQ.MigrateTransformPresetCatalog(-1, False)
    Int Count = PSQ.GetTransformBodyPresetCount(-1, False)
    If !PSQ.HasBodyChangeNGAPI()
      Self.ShowMessage("$PSQ_BCNGRequirementInfo", False, "$OK", "$Cancel")
    EndIf
    If Count < 0
      Count = 0
    EndIf
    Int BodyPageCount = (Count + 119) / 120
    If BodyPageCount < 1
      BodyPageCount = 1
    EndIf
    If BodyChangeMenuPage < 0 || BodyChangeMenuPage >= BodyPageCount
      BodyChangeMenuPage = 0
    EndIf
    BodyChangeMenuOffset = BodyChangeMenuPage * 120
    BodyChangeMenuCount = Count - BodyChangeMenuOffset
    If BodyChangeMenuCount > 120
      BodyChangeMenuCount = 120
    EndIf
    String[] BodyOptions = Utility.CreateStringArray(BodyChangeMenuCount + 3, "")
    BodyOptions[0] = "$PSQ_BodyNoChange"
    BodyOptions[1] = "$PSQ_BCNGPreviousPage"
    BodyOptions[2] = "$PSQ_BCNGNextPage"
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      BodyMenuEpoch = PSQ.GetPSQLoadEpoch()
      BodyMenuRace = PSQ.PlayerRef.GetRace()
      BodyMenuIDs = PSQAppearance.MenuBodyPageIDs(PSQ, BodyChangeMenuOffset, BodyChangeMenuCount)
    EndIf
    Int i = 0
    While i < BodyChangeMenuCount
      BodyOptions[i + 3] = PSQ.GetTransformBodyPresetName(BodyChangeMenuOffset + i + 1, -1, False)
      i += 1
    EndWhile
    Int Start = PSQ.SuccubusBodySelection - BodyChangeMenuOffset + 2
    If Start < 3 || Start >= BodyOptions.Length
      Start = 0
    EndIf
    Self.SetMenuDialogOptions(BodyOptions)
    Self.SetMenuDialogStartIndex(Start)
    Self.SetMenuDialogDefaultIndex(0)
  ElseIf Option == DigestionModeOption
    String[] DigestionModes = new String[3]
    DigestionModes[0] = "$PSQ_DigestionAuto"
    DigestionModes[1] = "$PSQ_DigestionBoth"
    DigestionModes[2] = "$PSQ_DigestionActive"
    Self.SetMenuDialogOptions(DigestionModes)
    Self.SetMenuDialogStartIndex(PSQ.GetDigestionMode())
    Self.SetMenuDialogDefaultIndex(1)
  ElseIf Option == SatiationModeOption
    String[] SatiationModes = new String[2]
    SatiationModes[0] = "$PSQ_SatiationOff"
    SatiationModes[1] = "$PSQ_SatiationXPMode"
    Self.SetMenuDialogOptions(SatiationModes)
    Self.SetMenuDialogStartIndex(PSQ.GetSatiationEffectMode())
    Self.SetMenuDialogDefaultIndex(0)
  ElseIf Option == DragonSoulModeOption
    String[] modes = new String[3]
    modes[0] = "$PSQ_DragonSoulModeOff"
    modes[1] = "$PSQ_DragonSoulModeEnergy"
    modes[2] = "$PSQ_DragonSoulModeEnergyPerk"
    Self.SetMenuDialogOptions(modes)
    Self.SetMenuDialogStartIndex(DragonSoulExchangeMode)
    Self.SetMenuDialogDefaultIndex(2)
  Else
    Parent.OnOptionMenuOpen(Option)
  EndIf
EndFunction

Function OnOptionMenuAccept(Int Option, Int Selection)
  If Option == TransformBuffModeOption
    If Selection >= 0 && Selection <= 2
      PSQ.SetTransformBuffMode(Selection)
      Self.ForcePageReset()
    EndIf
  ElseIf Option == BodySelectionOption
    Int Count = PSQ.GetTransformBodyPresetCount(-1, False)
    Int BodyPageCount = (Count + 119) / 120
    If BodyPageCount < 1
      BodyPageCount = 1
    EndIf
    If Selection == 1
      BodyChangeMenuPage -= 1
      If BodyChangeMenuPage < 0
        BodyChangeMenuPage = BodyPageCount - 1
      EndIf
      Self.ForcePageReset()
    ElseIf Selection == 2
      BodyChangeMenuPage = (BodyChangeMenuPage + 1) % BodyPageCount
      Self.ForcePageReset()
    ElseIf Selection == 0
      If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236 && (!BodyMenuRace || PSQAppearance.MenuListChoice(PSQ.PlayerRef, BodyMenuRace, 0, 0, BodyMenuEpoch, PSQ.GetPSQLoadEpoch(), 0, 1) < 0)
        Self.ShowMessage("身形列表已变化，请重新打开菜单。", False, "$OK", "$Cancel")
        Return
      EndIf
      If PSQ.SetSuccubusBodySelection(0)
        Self.ForcePageReset()
      EndIf
    ElseIf Selection >= 3 && Selection < BodyChangeMenuCount + 3
      If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
        Int LocalIndex = Selection - 3
        String[] ActiveID = PSQAppearance.MenuBodyPageIDs(PSQ, BodyChangeMenuOffset + LocalIndex, 1)
        If !BodyMenuRace || PSQAppearance.MenuListChoice(PSQ.PlayerRef, BodyMenuRace, 0, 0, BodyMenuEpoch, PSQ.GetPSQLoadEpoch(), LocalIndex, BodyChangeMenuCount) < 0 || !BodyMenuIDs || LocalIndex >= BodyMenuIDs.Length || !ActiveID || ActiveID.Length != 1 || ActiveID[0] != BodyMenuIDs[LocalIndex]
          Self.ShowMessage("身形列表已变化，请重新打开菜单。", False, "$OK", "$Cancel")
          Return
        EndIf
      EndIf
      If PSQ.SetSuccubusBodySelection(BodyChangeMenuOffset + Selection - 2)
        Self.ForcePageReset()
      EndIf
    EndIf
  ElseIf Option == DigestionModeOption
    If Selection >= 0 && Selection <= 2
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 136, Selection, 0.0, False, False)
        PSQ.DigestionMode = Selection
      EndIf
      Self.ForcePageReset()
    EndIf
  ElseIf Option == SatiationModeOption
    If Selection >= 0 && Selection <= 2
      PSQ.SetSatiationEffectMode(Selection)
      Self.ForcePageReset()
    EndIf
  ElseIf Option == DragonSoulModeOption
    If Selection >= 0 && Selection <= 2
      DragonSoulExchangeMode = Selection
      Self.SetMenuOptionValue(DragonSoulModeOption, Self.GetDragonSoulModeName(Selection), False)
      Self.ForcePageReset()
    EndIf
  Else
    Parent.OnOptionMenuAccept(Option, Selection)
  EndIf
EndFunction

String Function GetDragonSoulModeName(Int Mode)
  If Mode == 1
    Return "$PSQ_DragonSoulModeEnergy"
  ElseIf Mode == 2
    Return "$PSQ_DragonSoulModeEnergyPerk"
  EndIf
  Return "$PSQ_DragonSoulModeOff"
EndFunction

Function OnOptionHighlight(Int Option)
  If Option == TransformBuffModeOption
    Self.SetInfoText("$PSQ_TransformBuffInfo")
  ElseIf Option == BodySelectionOption
    Self.SetInfoText("$PSQ_TransformBodyInfo")
  ElseIf Option == DigestionModeOption
    Self.SetInfoText("$PSQ_DigestionModeInfo")
  ElseIf Option == SatiationModeOption
    Self.SetInfoText("$PSQ_SatiationModeInfo")
  ElseIf Option == DragonSoulModeOption
    Self.SetInfoText("$PSQ_DragonSoulInfo")
  Else
    Parent.OnOptionHighlight(Option)
  EndIf
EndFunction

Function OnOptionDefault(Int Option)
  If Option == TransformBuffModeOption
    PSQ.SetTransformBuffMode(1)
    Self.ForcePageReset()
  ElseIf Option == BodySelectionOption
    If PSQ.SetSuccubusBodySelection(0)
      Self.ForcePageReset()
    EndIf
  ElseIf Option == DigestionModeOption
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 136, 1, 0.0, False, False)
      PSQ.DigestionMode = 1
    EndIf
    Self.ForcePageReset()
  ElseIf Option == SatiationModeOption
    PSQ.SetSatiationEffectMode(0)
    Self.ForcePageReset()
  ElseIf Option == DragonSoulModeOption
    DragonSoulExchangeMode = 2
    Self.ForcePageReset()
  Else
    Parent.OnOptionDefault(Option)
  EndIf
EndFunction

String Function GetSatiationModeName(Int Mode)
  If Mode != 0
    Return "$PSQ_SatiationXPMode"
  EndIf
  Return "$PSQ_SatiationOff"
EndFunction

String Function GetDigestionModeName(Int Mode)
  If Mode == 0
    Return "$PSQ_DigestionAuto"
  ElseIf Mode == 2
    Return "$PSQ_DigestionActive"
  EndIf
  Return "$PSQ_DigestionBoth"
EndFunction

String Function GetTransformBodySelectionName()
  PSQ.MigrateTransformPresetCatalog(-1, False)
  If !PSQ.HenshinBody
    Return "$PSQ_BodyNoChange"
  EndIf
  String SelectedName = PSQ.GetTransformBodyPresetName(PSQ.SuccubusBodySelection, -1, False)
  If SelectedName == ""
    Return PSQ.GetSelectedTransformBodyName()
  EndIf
  Return SelectedName
EndFunction

String Function GetTransformBuffModeName()
  Int Mode = PSQ.GetTransformBuffMode()
  If Mode == 1
    Return "$PSQ_TransformBuffRank"
  ElseIf Mode == 2
    Return "$PSQ_TransformBuffManual"
  EndIf
  Return "$PSQ_TransformBuffOff"
EndFunction

Int Function IntegrationOptionFlags(String Plugin)
  If PSQ.IsIntegrationPluginLoaded(Plugin)
    Return 0
  EndIf
  Return 1
EndFunction

Armor[] Function GetPlayerWingChoices(Bool FollowOutfit)
  Armor[] Wing
  Int Offset = 0
  If FollowOutfit
    Wing = new Armor[19]
    Int i = 0
    While i < 8
      Wing[i] = PSQ.GetOutfitWings(i + 1)
      i += 1
    EndWhile
    Offset = 7
  Else
    Wing = new Armor[12]
    Wing[0] = PSQ.SuccubusStaticWings
  EndIf
  If PSQ.CanUseAnimatedDragonWings()
    Wing[1 + Offset] = PSQ.SuccubusDragonWingsCommon
    Wing[2 + Offset] = PSQ.SuccubusDragonWingsBoss
    Wing[3 + Offset] = PSQ.SuccubusDragonWingsForest
    Wing[4 + Offset] = PSQ.SuccubusDragonWingOdaviing
    Wing[5 + Offset] = PSQ.SuccubusDragonWingsParthurnax
    Wing[6 + Offset] = PSQ.SuccubusDragonWingsSnow
    Wing[7 + Offset] = PSQ.SuccubusDragonWingsTundra
    Wing[8 + Offset] = PSQ.SuccubusDragonWingsUnderskin
    Wing[9 + Offset] = PSQ.SuccubusDragonWingsAlduin
    Wing[10 + Offset] = PSQ.SuccubusDragonWingsBloody
  EndIf
  If PSQ.CanUseAnimatedFairyWings()
    Wing[11 + Offset] = PSQ.SuccubusFairyWings
  EndIf
  Return Wing
EndFunction

String Function GetOutfitWingLabel(Int Selection)
  If Selection == 1
    Return "$PSQ_OutfitWing1"
  ElseIf Selection == 2
    Return "$PSQ_OutfitWing2"
  ElseIf Selection == 3
    Return "$PSQ_OutfitWing3"
  ElseIf Selection == 4
    Return "$PSQ_OutfitWing4"
  ElseIf Selection == 5
    Return "$PSQ_OutfitWing5"
  ElseIf Selection == 6
    Return "$PSQ_OutfitWing6"
  ElseIf Selection == 7
    Return "$PSQ_OutfitWing7"
  ElseIf Selection == 8
    Return "$PSQ_OutfitWing8"
  EndIf
  Return "$PSQ_WingsSwitchOff"
EndFunction

String Function GetPlayerWingSelectionLabel()
  If PSQ.HenshinWings && PSQ.AWUWingID > 0
    Return PSQ.GetAWUWingName(PSQ.AWUWingID)
  EndIf
  If !PSQ.HenshinWings || !PSQ.PSQSuccubusWings
    Return "$PSQ_WingsSwitchOff"
  EndIf
  Int i = 1
  While i <= 8
    If PSQ.PSQSuccubusWings == PSQ.GetOutfitWings(i)
      Return Self.GetOutfitWingLabel(i)
    EndIf
    i += 1
  EndWhile
  Return PSQ.PSQSuccubusWings.GetName()
EndFunction

Int Function GetManagedAbilityIndex(String Option)
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777231
    Return PSQAppearance.SettingIndex(Option, False)
  EndIf
  If Option == "EnableSuccubusDrainHealthSpell"
    Return 0
  ElseIf Option == "EnableSuccubusDrainStaminaSpell"
    Return 1
  ElseIf Option == "EnableSuccubusDrainFF"
    Return 2
  ElseIf Option == "CreatePenisSpellSelf"
    Return 3
  ElseIf Option == "CreatePenisSpellOther"
    Return 4
  ElseIf Option == "SuccubusCurseSpell"
    Return 5
  ElseIf Option == "StarkRealitySpell"
    Return 6
  ElseIf Option == "SuccuKanashibari"
    Return 7
  ElseIf Option == "SuccubusRaiseArousalSpell"
    Return 8
  ElseIf Option == "SuccubusArousalCloakSpell"
    Return 9
  ElseIf Option == "FortifyMSGBoxSpell"
    Return 10
  ElseIf Option == "SuccubusSpellLearningMSGBoxSpell"
    Return 11
  ElseIf Option == "SuccubusSummonMerchantSpell"
    Return 12
  ElseIf Option == "RestoreMagickaSpell"
    Return 13
  ElseIf Option == "MasturbationSpell"
    Return 14
  EndIf
  Return -1
EndFunction

String Function GetAbilityManagementModeName()
  Int Mode = PSQ.GetAbilityManagementMode()
  If Mode == 0
    Return "$PSQ_ManagedAbilitiesOff"
  ElseIf Mode == 2
    Return "$PSQ_ManagedAbilitiesManual"
  EndIf
  Return "$PSQ_ManagedAbilitiesRank"
EndFunction

String Function GetTransformHairLabel(Int Choice)
  If Choice == 1
    If PSQ.GetTransformHairChoice(Choice, -1, False) == None
      Return "BDOR Sharvis（缺少BDOR插件或对应发型）"
    EndIf
    Return "BDOR Sharvis"
  ElseIf Choice == 2
    If PSQ.GetTransformHairChoice(Choice, -1, False) == None
      Return "BDOR Rosally（缺少BDOR插件或对应发型）"
    EndIf
    Return "BDOR Rosally"
  ElseIf Choice == 3
    If PSQ.GetTransformHairChoice(Choice, -1, False) == None
      Return "BDOR Paramella（缺少BDOR插件或对应发型）"
    EndIf
    Return "BDOR Paramella"
  ElseIf Choice == 4
    If PSQ.GetTransformHairChoice(Choice, -1, False) == None
      Return "BDOR Tumerlin A（缺少BDOR插件或对应发型）"
    EndIf
    Return "BDOR Tumerlin A"
  EndIf
  Return "$PSQ_TransformHairOff"
EndFunction

Function DrawTransformCompatibility()
  Self.AddHeaderOption("$PSQ_CompatTransform", 0)
  Self.CompatibilityRow("$PSQ_CompatHairBDOR", Self.CompatibilityPluginLoaded("[Dint999] BDOr_Hairstyles.esp"))
  Int HairCount = 0
  Int i = 1
  While i <= 4
    If PSQ.GetTransformHairChoice(i, -1, False) != None
      HairCount += 1
    EndIf
    i += 1
  EndWhile
  Self.AddTextOption("$PSQ_CompatHairCount", HairCount as String + "/4", 1)
  Self.CompatibilityRow("$PSQ_CompatEyesTullius", Self.CompatibilityPluginLoaded("Tullius Eyes.esp"))
  Bool PapyrusReady = skse.GetPluginVersion("papyrusutil plugin") >= 0 || skse.GetPluginVersion("PapyrusUtil") >= 0
  Int BodyCount = 0
  String BuildBase = "$PSQ_CompatMissing"
  Bool BodyTRI = False
  Bool BodySlidePresent = False
  If PapyrusReady
    BodyCount = PSQ.GetTransformBodyPresetCount(-1, False)
    BuildBase = PSQ.GetBodyChangeStatusName()
    BodyTRI = PSQAppearance.HasGameResource("Data/meshes/actors/character/character assets/femalebody.tri")
    BodySlidePresent = miscutil.FileExists("Data/CalienteTools/BodySlide/BodySlide.exe") || miscutil.FileExists("Data/CalienteTools/BodySlide/BodySlide x64.exe")
  EndIf
  Self.AddTextOptionST("TulliusEyeMaterialsCheck", "$PSQ_CompatEyeCount", "$PSQ_CompatEyeCheck", (!PapyrusReady) as Int)
  Self.CompatibilityRow("$PSQ_CompatBodyRuntime", PSQ.HasBodyChangeNGAPI())
  Self.CompatibilityRow("$PSQ_CompatBodySlide", BodySlidePresent)
  Self.CompatibilityRow("$PSQ_CompatPresetIndex", PSQ.HasBodyChangeNGAPI() && BodyCount > 0)
  Self.AddTextOption("$PSQ_CompatBodyCount", BodyCount as String, 1)
  Self.AddTextOption("$PSQ_CompatBuildBase", BuildBase, 1)
  Self.CompatibilityRow("$PSQ_CompatBodyTRI", BodyTRI)
  Self.AddTextOptionST("SelectedOutfitTRI", "$PSQ_CompatOutfitTRI", "$PSQ_CompatCheckTRI", (!PapyrusReady) as Int)
  Self.CompatibilityRow("$PSQ_CompatTattooRuntime", PSQ.HasNiOverrideRuntime())
  Self.AddTextOptionST("TransformCompatibilityInfo", "$PSQ_CompatTransformNotes", "$PSQ_CompatManual", 0)
EndFunction

Function OnHighlightST()
  If Self.GetState() == "SuccubusStorageSpell"
    Self.SetInfoText("$PSQ_StorageRankInfo")
    Return 
  EndIf
  String ThrallOption = Self.GetState()
  If ThrallOption == "SuccubusCurseSpell" || ThrallOption == "ThrallRefresh"
    Self.SetInfoText("$PSQ_ThrallInfo")
    Return 
  ElseIf Self.GetThrallActionSlot(ThrallOption) >= 0
    Self.SetInfoText("$PSQ_ThrallActionsInfo")
    Return 
  ElseIf ThrallOption == "SuccubusArousalCloakSpell"
    Self.SetInfoText("$PSQ_ThrallPoisonInfo")
    Return 
  EndIf
  String Option = Self.GetState()
  Int ManagedIndex = Self.GetManagedAbilityIndex(Option)
  If ManagedIndex >= 0
    Self.SetInfoText(("等级解锁要求：魅魔 " + PSQ.GetManagedAbilityUnlockRank(ManagedIndex) as String) + " 级。只有自主设置模式可以修改单项开关。")
    Return 
  EndIf
  If Option == "EnableDrain"
    If PSQ.EnableDrain
      Self.SetInfoText("$PSQ_EnableDrainInfo1")
    Else
      Self.SetInfoText("$PSQ_EnableDrainInfo2")
    EndIf
  ElseIf Option == "AllowHybrid"
    Self.SetInfoText("$PSQ_AllowHybridInfo")
  ElseIf Option == "AllowDrainFromFemale"
    If !PSQ.AllowDrainFromFemale
      Self.SetInfoText("$PSQ_EnableDrainFemaleInfo1")
    Else
      Self.SetInfoText("$PSQ_EnableDrainFemaleInfo2")
    EndIf
  ElseIf Option == "AllowDrainFromBeast"
    If !PSQ.AllowDrainFromBeast
      Self.SetInfoText("$PSQ_EnableDrainBeastInfo1")
    Else
      Self.SetInfoText("$PSQ_EnableDrainBeastInfo2")
    EndIf
  ElseIf Option == "AllowDrainFromUndead"
    If !PSQ.AllowDrainFromUndead
      Self.SetInfoText("$PSQ_EnableDrainUndeadInfo1")
    Else
      Self.SetInfoText("$PSQ_EnableDrainUndeadInfo2")
    EndIf
  ElseIf Option == "ExtractSemenPotion"
    If !PSQ.ExtractSemenPotion
      Self.SetInfoText("$PSQ_EnableSemenPotionInfo1")
    Else
      Self.SetInfoText("$PSQ_EnableSemenPotionInfo2")
    EndIf
  ElseIf Option == "AutoExtractSemenPotion"
    Self.SetInfoText("$PSQ_SuccubusExtractPotionAutoCheckInfo")
  ElseIf Option == "EnableSoulTrap"
    If !PSQ.EnableSoulTrap
      Self.SetInfoText("$PSQ_EnableDrainSoulTrapInfo1")
    Else
      Self.SetInfoText("$PSQ_EnableDrainSoulTrapInfo2")
    EndIf
  ElseIf Option == "AllowKill"
    If PSQ.AllowKill
      Self.SetInfoText("$PSQ_EnableDrainDeathInfo1")
    Else
      Self.SetInfoText("$PSQ_EnableDrainDeathInfo2")
    EndIf
  ElseIf Option == "EnableCaptive"
    Self.SetInfoText("$PSQ_EnableCaptiveInfo")
  ElseIf Option == "UseArousalAtDrain"
    Self.SetInfoText("$PSQ_UseArousalAtDrainInfo")
  ElseIf Option == "EnableSatiationNotification"
    If PSQ.EnableSatiationNotification
      Self.SetInfoText("$PSQ_EnableNotificationInfo1")
    Else
      Self.SetInfoText("$PSQ_EnableNotificationInfo2")
    EndIf
  ElseIf Option == "EnableStarvation"
    If PSQ.EnableStarvation
      Self.SetInfoText("$PSQ_EnableStarvationDeathInfo1")
    Else
      Self.SetInfoText("$PSQ_EnableStarvationDeathInfo2")
    EndIf
  ElseIf Option == "FluidNeedArousal"
    Self.SetInfoText("$PSQ_FluidNeedArousalInfo")
  ElseIf Option == "HenshinIsCrime"
    Self.SetInfoText("$PSQ_HenshinIsCrimeInfo")
  ElseIf Option == "HenshinFear"
    Self.SetInfoText("$PSQ_HenshinFearInfo")
  ElseIf Option == "ArousedForceTransform"
    Self.SetInfoText("$PSQ_ArousedForceTransformInfo")
  ElseIf Option == "ArousedForceDeTransform"
    Self.SetInfoText("$PSQ_ArousedForceDeTransformInfo")
  ElseIf False
    Self.SetInfoText("$PSQ_PhysicalWeaknessInfo")
  ElseIf Option == "StopEnergyConsuming"
    If !PSQ.StopEnergyConsuming
      Self.SetInfoText("$PSQ_PauseEnergyConsumingInfo1")
    Else
      Self.SetInfoText("$PSQ_PauseEnergyConsumingInfo2")
    EndIf
  ElseIf Option == "EnergyConsumptionPerMax"
    Self.SetInfoText("$PSQ_ConsumptionRateInfo")
  ElseIf Option == "WingMaxJumpHeight"
    if !PSQ.CanControlWingflightPolicy()
      Self.SetInfoText("独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
      return
    endif
    Self.SetInfoText("通过 Wingflight 的翼装跳跃倍率实现，不再用 PSQ 全局跳高叠加。飞行升力、速度和体力在 Wingflight 菜单中调整。")
  ElseIf Option == "RestoreMagickaMAX"
    Self.SetInfoText("$PSQ_ConversionEnergyMagickaInfo")
  EndIf
EndFunction

String Function GetAttributeDrainModeName()
  If PSQ.AttributeDrainMode == 1
    Return "$PSQ_AttributeDrainRank"
  EndIf
  Return "$PSQ_AttributeDrainOff"
EndFunction

String Function GrowthNumber(Float value)
  If value == (value as Int) as Float
    Return (value as Int) as String
  EndIf
  Return value as String
EndFunction

Function DrawGrowthOverview()
  Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
  Self.SetCursorPosition(0)
  Self.AddHeaderOption("$PSQ_GrowthCurrent", 0)
  Self.AddTextOption("$PSQ_PlayerSuccubusFlag", PlayerIsSuccubus.GetValueInt() as String, 1)
  Self.AddTextOption("$PSQ_EnergyConsumptionPerDay", Self.GrowthNumber(PSQ.EnergyConsumption), 1)
  Int Rank = SuccubusRank.GetValueInt()
  Float Experience = SuccubusEXP.GetValue() * 100.0
  If PlayerIsSuccubus.GetValueInt() == 1 && Rank > 0
    Self.AddTextOption("$PSQ_GrowthRank", Self.GetTitle(), 0)
    If Rank >= 10
      Self.AddTextOption("$PSQ_GrowthExperience", Self.GrowthNumber(Experience), 0)
      Self.AddTextOption("$PSQ_GrowthRemaining", "$PSQ_GrowthMaxRank", 0)
    Else
      Float Next = Self.GetNextExp()
      Float Remaining = Next - Experience
      If Remaining < 0.0
        Remaining = 0.0
      EndIf
      Self.AddTextOption("$PSQ_GrowthExperience", Self.GrowthNumber(Experience) + " / " + Self.GrowthNumber(Next), 0)
      Self.AddTextOption("$PSQ_GrowthRemaining", Self.GrowthNumber(Remaining), 0)
    EndIf
    Self.AddTextOption("$PSQ_GrowthEnergy", Self.GrowthNumber(SuccubusEnergy.GetValue()) + " / " + Self.GrowthNumber(PSQ.MaxEnergy), 0)
    Self.AddTextOption("$PSQ_ShoutBonusCurrent", Self.GrowthNumber(PSQ.GetRankShoutCooldownReduction() * 100.0) + "%", 0)
    Self.AddTextOption("$PSQ_RankMagicCostCurrent", PSQ.GetRankMagicCostReduction() as String + "%", 0)
    Self.AddTextOption("$PSQ_RankSpeedHuman", "+" + Self.GrowthNumber(PSQ.GetRankSpeedBonus(False)) + "%", 0)
    Self.AddTextOption("$PSQ_RankSpeedTransformed", "+" + Self.GrowthNumber(PSQ.GetRankSpeedBonus(True)) + "%", 0)
  Else
    Self.AddTextOption("$PSQ_GrowthRank", "$PSQ_GrowthNotSuccubus", 0)
  EndIf
  Self.AddEmptyOption()
  Self.AddHeaderOption("$PSQ_GrowthAttributeHeader", 0)
  Self.AddTextOption("$PSQ_GrowthAttributeHealth", Self.GrowthNumber(PSQ.GetGrowthAbsorbed("Attribute", "Health")), 0)
  Self.AddTextOption("$PSQ_GrowthAttributeMagicka", Self.GrowthNumber(PSQ.GetGrowthAbsorbed("Attribute", "Magicka")), 0)
  Self.AddTextOption("$PSQ_GrowthAttributeStamina", Self.GrowthNumber(PSQ.GetGrowthAbsorbed("Attribute", "Stamina")), 0)
  Self.AddTextOption("$PSQ_GrowthAttributeTotal", Self.GrowthNumber(PSQ.GetGrowthAbsorbed("Attribute", "Total")), 0)
  Self.AddTextOptionST("GrowthRacialTraits", "$PSQ_GrowthRacialTraits", storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_Growth_RacialTraits", 0) as String + "项", 0)
  Self.SetCursorPosition(1)
  Self.AddHeaderOption("$PSQ_GrowthNextUnlock", 0)
  If PlayerIsSuccubus.GetValueInt() != 1 || Rank < 1
    Self.AddTextOption("", "$PSQ_GrowthNotSuccubus", 0)
  ElseIf Rank >= 10
    Self.AddTextOption("", "$PSQ_GrowthMaxRank", 0)
  Else
    String[] Abilities = new String[15]
    Abilities[0] = "魅魔吸取生命"
    Abilities[1] = "魅魔吸取体力"
    Abilities[2] = "魅魔远程吸取"
    Abilities[3] = "肉棒"
    Abilities[4] = "附棒"
    Abilities[5] = "眷属化"
    Abilities[6] = "赤裸"
    Abilities[7] = "束缚"
    Abilities[8] = "欲望"
    Abilities[9] = "欲毒"
    Abilities[10] = "强体"
    Abilities[11] = "学习"
    Abilities[12] = "召唤商人"
    Abilities[13] = "法转"
    Abilities[14] = "自慰"
    Int Count = 0
    Int i = 0
    While i < Abilities.Length
      If PSQ.GetManagedAbilityUnlockRank(i) == Rank + 1
        Self.AddTextOption(Abilities[i], (Rank + 1) as String + "级", 0)
        Count += 1
      EndIf
      i += 1
    EndWhile
    If Rank + 1 == 3
      Self.AddTextOption(PSQ.SuccubusStorageSpell.GetName(), "$PSQ_StorageRankUnlock", 0)
      Count += 1
    EndIf
    If Count == 0
      Self.AddTextOption("", "$PSQ_GrowthNoNewAbility", 0)
    EndIf
    If Rank + 1 == 4
      Self.AddTextOption("$PSQ_EnergySenseName", "4级解锁", 0)
    EndIf
    If PSQ.RacialTraitDrainMode == 1 && Rank + 1 == 4
      Self.AddTextOption("$PSQ_RacialTraitDrainMode", "4级解锁", 0)
    EndIf
    If PSQ.AttributeDrainMode == 1 && Rank + 1 >= 5
      String Scope = "最高一项"
      If Rank + 1 >= 8
        Scope = "三项各"
      EndIf
      Self.AddTextOption("$PSQ_AttributeDrainMode", (Scope + " " + PSQ.GetAttributeDrainAmount(Rank + 1) as String) + "点", 0)
    EndIf
  EndIf
  Self.AddEmptyOption()
  Self.AddHeaderOption("$PSQ_GrowthSkillHeader", 0)
  Self.AddTextOption("$PSQ_GrowthSkillTotal", Self.GrowthNumber(PSQ.GetGrowthAbsorbed("Skill", "Total")), 0)
  Self.AddTextOptionST("GrowthStatsInfo", "$PSQ_GrowthStatsInfo", "$PSQ_GrowthView", 0)
  Self.AddEmptyOption()
  Self.AddHeaderOption("$PSQ_GrowthStrongBodyHeader", 0)
  Self.AddTextOption("$PSQ_GrowthStrongBodyMagicka", StorageUtil.GetIntValue(PSQ.PlayerRef, "PSQ_Growth_StrongBody_Magicka", 0) as String, 0)
  Self.AddTextOption("$PSQ_GrowthStrongBodyCarryWeight", StorageUtil.GetIntValue(PSQ.PlayerRef, "PSQ_Growth_StrongBody_CarryWeight", 0) as String, 0)
  Self.AddTextOption("$PSQ_GrowthStrongBodyPerkPoints", StorageUtil.GetIntValue(PSQ.PlayerRef, "PSQ_Growth_StrongBody_PerkPoints", 0) as String, 0)
  Self.SetCursorPosition(40)
  Self.AddHeaderOption("$PSQ_GrowthSkillDetail", 0)
  String[] Skills = new String[18]
  Skills[0] = "OneHanded"
  Skills[1] = "TwoHanded"
  Skills[2] = "Marksman"
  Skills[3] = "Block"
  Skills[4] = "Smithing"
  Skills[5] = "HeavyArmor"
  Skills[6] = "LightArmor"
  Skills[7] = "Pickpocket"
  Skills[8] = "Lockpicking"
  Skills[9] = "Sneak"
  Skills[10] = "Alchemy"
  Skills[11] = "Speechcraft"
  Skills[12] = "Alteration"
  Skills[13] = "Conjuration"
  Skills[14] = "Destruction"
  Skills[15] = "Illusion"
  Skills[16] = "Restoration"
  Skills[17] = "Enchanting"
  Int j = 0
  While j < 9
    Self.AddTextOption(PSQ.GetDrainedSkillName(Skills[j]), Self.GrowthNumber(PSQ.GetGrowthAbsorbed("Skill", Skills[j])), 0)
    j += 1
  EndWhile
  Self.SetCursorPosition(41)
  Self.AddHeaderOption("$PSQ_GrowthSkillDetail", 0)
  While j < 18
    Self.AddTextOption(PSQ.GetDrainedSkillName(Skills[j]), Self.GrowthNumber(PSQ.GetGrowthAbsorbed("Skill", Skills[j])), 0)
    j += 1
  EndWhile
EndFunction

String Function GetRacialTraitDrainModeName()
  If PSQ.RacialTraitDrainMode == 1
    Return "$PSQ_RacialTraitDrainRank"
  EndIf
  Return "$PSQ_AttributeDrainOff"
EndFunction

Function DrawFertilityBridgeStatus()
  ; Retired compatibility callback: no pregnancy UI or external status reads.
  Self.UnregisterForModEvent("PSQ_FertilityDisplayChanged")
EndFunction

Function OnFertilityDisplayChanged(String EventName, String ArgString, Float ArgNum, Form Sender)
  ; Retired compatibility callback: no pregnancy UI or external status reads.
  Self.UnregisterForModEvent("PSQ_FertilityDisplayChanged")
EndFunction

Int Function GetThrallActionSlot(String Option)
  If Option == "ThrallRecall0" || Option == "ThrallRelease0"
    Return 0
  ElseIf Option == "ThrallRecall1" || Option == "ThrallRelease1"
    Return 1
  ElseIf Option == "ThrallRecall2" || Option == "ThrallRelease2"
    Return 2
  ElseIf Option == "ThrallRecall3" || Option == "ThrallRelease3"
    Return 3
  EndIf
  Return -1
EndFunction

Function DrawSuccubusThrallPage()
  If ThrallSkillDetailSlot >= 0
    Actor Selected = PSQ.GetSuccubusThrall(ThrallSkillDetailSlot)
    If Selected != None
      Self.DrawThrallSkillDetails(Selected)
      Return 
    EndIf
    ThrallSkillDetailSlot = -1
  EndIf
  PSQ.SyncManagedAbilities()
  Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
  Self.AddHeaderOption("$PSQ_ThrallMagic", 0)
  Int AbilityFlags = 1
  If PSQ.GetAbilityManagementMode() == 2
    AbilityFlags = 0
  EndIf
  Int CurseFlags = AbilityFlags
  If PSQ.SuccubusRank.GetValueInt() < 7
    CurseFlags = 1
  EndIf
  Self.AddToggleOptionST("SuccubusCurseSpell", "$PSQ_ThrallSpell", PSQ.PlayerRef.HasSpell(PSQ.SuccubusCurseSpell as Form), CurseFlags)
  Self.AddToggleOptionST("SuccubusArousalCloakSpell", PSQ.SuccubusArousalCloakSpell.GetName(), PSQ.PlayerRef.HasSpell(PSQ.SuccubusArousalCloakSpell as Form), AbilityFlags)
  Self.AddTextOption("$PSQ_ThrallCapacity", (PSQ.GetSuccubusThrallCount() as String + " / ") + PSQ.GetSuccubusThrallCapacity() as String, 1)
  Self.AddTextOption("$PSQ_ThrallUnlock", "7级1名，8级2名，9级3名，10级4名", 1)
  Self.AddTextOptionST("ThrallRefresh", "$PSQ_ThrallRefresh", "$PSQ_Execute", 0)
  Self.AddTextOption("$PSQ_ThrallRule", "$PSQ_ThrallRuleValue", 1)
  Self.SetCursorPosition(1)
  Self.AddHeaderOption("$PSQ_ThrallRoster", 0)
  Int i = 0
  While i < 4
    Actor Member = PSQ.GetSuccubusThrall(i)
    If Member != None
      Self.AddHeaderOption(Member.GetDisplayName(), 0)
      String Status = "$PSQ_ThrallAlive"
      If Member.IsDead()
        Status = "$PSQ_ThrallDead"
      EndIf
      Self.AddTextOption("$PSQ_ThrallStatus", Status, 1)
      Self.AddTextOption("$PSQ_ThrallLevel", Member.GetLevel() as String, 1)
      Self.AddTextOptionST("ThrallSkillDetails" + i as String, "$PSQ_ThrallSkills", "$PSQ_ThrallSkillsView", 0)
      Self.AddTextOption("$PSQ_ThrallSkillRate", "+50%", 1)
      Self.AddTextOption("$PSQ_ThrallRace", Member.GetRace().GetName(), 1)
      Int TattooChoice = PSQ.GetSuccubusThrallTattooSelection(Member)
      String[] TattooNames = Self.GetSuccubusTattooNames()
      Int TattooFlags = 1
      If PSQ.HasNiOverrideRuntime()
        TattooFlags = 0
      EndIf
      If TattooChoice >= 1 && TattooChoice < TattooNames.Length
        Self.AddMenuOptionST("ThrallTattoo" + i as String, "$PSQ_ThrallTattoo", TattooNames[TattooChoice], TattooFlags)
      Else
        Self.AddMenuOptionST("ThrallTattoo" + i as String, "$PSQ_ThrallTattoo", "$PSQ_ThrallTattooChoose", TattooFlags)
      EndIf
      Self.AddTextOption("$PSQ_ThrallHealth", ((Member.GetActorValue("Health") as Int) as String + " / ") + (Member.GetActorValueMax("Health") as Int) as String, 1)
      Self.AddTextOption("$PSQ_ThrallMagicka", ((Member.GetActorValue("Magicka") as Int) as String + " / ") + (Member.GetActorValueMax("Magicka") as Int) as String, 1)
      Self.AddTextOption("$PSQ_ThrallStamina", ((Member.GetActorValue("Stamina") as Int) as String + " / ") + (Member.GetActorValueMax("Stamina") as Int) as String, 1)
      Self.AddTextOption("$PSQ_ThrallJoined", ((PSQ.GameDaysPassed.GetValue() - storageutil.GetFloatValue(Member as Form, "PSQ_ThrallJoinedDay", 0.0)) as Int) as String + " 天", 1)
      Int EyeFlags = 1
      If PSQ.CanUseSuccubusThrallEyes()
        EyeFlags = 0
      EndIf
      Self.AddMenuOptionST("ThrallEyes" + i as String, "$PSQ_ThrallEyes", PSQ.GetSuccubusEyeMaterialName(PSQ.GetSuccubusThrallEyeSelection(Member)), EyeFlags)
      Self.AddTextOptionST("ThrallRecall" + i as String, "$PSQ_ThrallRecall", "$PSQ_Execute", 0)
      Self.AddTextOptionST("ThrallRelease" + i as String, "$PSQ_ThrallRelease", "$PSQ_Execute", 0)
    EndIf
    i += 1
  EndWhile
EndFunction

Function OpenSuccubusThrallEyesMenu(Int Slot)
  Actor Target = PSQ.GetSuccubusThrall(Slot)
  If Target == None || !PSQ.CanUseSuccubusThrallEyes()
    Return 
  EndIf
  Int Count = PSQ.GetSuccubusEyeMaterialCount()
  If Count < 0 || Count > 127
    Return 
  EndIf
  String[] Options = Utility.CreateStringArray(Count + 1, "")
  Options[0] = "$PSQ_EyeNoChange"
  Int i = 1
  While i <= Count
    Options[i] = PSQ.GetSuccubusEyeMaterialName(i)
    If PSQ.GetExternalEyeTexture(i, -1, False) == None
      Options[i] = Options[i] + "（缺少对应眼睛模组）"
    EndIf
    i += 1
  EndWhile
  Int Selected = PSQ.GetSuccubusThrallEyeSelection(Target)
  If Selected < 0 || Selected > Count
    Selected = 0
  EndIf
  Self.SetMenuDialogOptions(Options)
  Self.SetMenuDialogStartIndex(Selected)
  Self.SetMenuDialogDefaultIndex(0)
EndFunction

Function AcceptSuccubusThrallEyesMenu(Int Slot, Int Choice)
  If !PSQ.SetSuccubusThrallEyes(Slot, Choice)
    Self.ShowMessage("$PSQ_ThrallEyeUnavailable", False, "$OK", "$Cancel")
  EndIf
  Self.ForcePageReset()
EndFunction

Function ApplyPlayerWingChoiceCompat39(Int i, Int Owner, Bool RequireBusy)
  If Owner < 0
    Owner = PSQ.AppearanceOperationId
    RequireBusy = PSQ.AppearanceEditBusy
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  If i >= 1 && i <= 8 && !PSQ.CanUseTransformOutfitChoice(5, i)
    Self.ShowMessage("$PSQ_OutfitUnavailable", False, "$OK", "$Cancel")
    Return
  EndIf
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Int Epoch = PSQ.GetPSQLoadEpoch()
    Armor Next
    Spell AWU
    If i < 0
      AWU = PSQ.GetAWUWing(-i)
    ElseIf i > 0 && i <= 19
      Armor[] Choices = Self.GetPlayerWingChoices(True)
      If Choices && i <= Choices.Length
        Next = Choices[i - 1]
      EndIf
    EndIf
    Armor Previous = PSQ.PSQSuccubusWings
    Armor Original = PSQ.OrgWings
    Int Actions = PSQAppearance.MenuWingCommit(PSQ, Owner, Epoch, RequireBusy, i, Next, AWU, Previous, Original)
    If Actions != 0
      If Actions == -2
        Self.ShowMessage("$PSQ_AppearanceWingMissing", False, "$OK", "$Cancel")
      ElseIf Actions > 0
        If Math.LogicalAnd(Actions, 2) && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          PSQ.RemoveTransformEquipmentItem(Previous, Owner, RequireBusy)
        EndIf
        If Math.LogicalAnd(Actions, 4) && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          PSQ.SyncAWUWing()
        EndIf
        If Math.LogicalAnd(Actions, 16) && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch) && PSQ.PlayerRef.GetItemCount(Original) > 0 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          PSQ.PlayerRef.EquipItem(Original, False, True)
        EndIf
        If Math.LogicalAnd(Actions, 8) && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          PSQ.EnsurePlayerTransformEquipment(Next, Owner, RequireBusy)
        EndIf
        If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          Self.SetMenuOptionValueST(Self.GetPlayerWingSelectionLabel(), False, "")
        EndIf
      EndIf
      Return
    EndIf
  EndIf
  If i < 0 && !PSQ.IsHenshinchu
    If PSQ.GetAWUWing(-i) == None
      Self.ShowMessage("$PSQ_AppearanceWingMissing", False, "$OK", "$Cancel")
      Return
    EndIf
    If PSQ.IsHenshined && PSQ.HenshinWings && PSQ.PSQSuccubusWings != None
      PSQ.RemoveTransformEquipmentItem(PSQ.PSQSuccubusWings, Owner, RequireBusy)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    PSQ.PSQSuccubusWings = None
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 137, -i, 0.0, False, False)
      PSQ.AWUWingID = -i
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 37, 0, 0.0, True, False)
      PSQ.HenshinWings = True
    EndIf
    PSQ.SyncAWUWing()
    Self.SetMenuOptionValueST(Self.GetPlayerWingSelectionLabel(), False, "")
    Return
  EndIf
  If i < 0 || i > 19 || PSQ.IsHenshinchu
    Return 
  EndIf
  Bool WasEnabled = PSQ.HenshinWings
  Armor OldWing = PSQ.PSQSuccubusWings
  Armor[] Wing = Self.GetPlayerWingChoices(True)
  If i > 0 && !Wing[i - 1]
    Self.ShowMessage("$PSQ_AppearanceWingMissing", False, "$OK", "$Cancel")
    Return 
  EndIf
  If PSQ.AWUWingID > 0
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 137, 0, 0.0, False, False)
      PSQ.AWUWingID = 0
    EndIf
    PSQ.SyncAWUWing()
  EndIf
  If i == 0 && !WasEnabled || i > 0 && WasEnabled && OldWing == Wing[i - 1]
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetMenuOptionValueST(Self.GetPlayerWingSelectionLabel(), False, "")
    Return 
  EndIf
  If PSQ.IsHenshined && WasEnabled && OldWing as Bool
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.RemoveTransformEquipmentItem(OldWing, Owner, RequireBusy)
  EndIf
  If i == 0
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 37, 0, 0.0, False, False)
      PSQ.HenshinWings = False
    EndIf
    If PSQ.IsHenshined && WasEnabled
      If PSQ.OrgWings as Bool && PSQ.PlayerRef.GetItemCount(PSQ.OrgWings as Form) > 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.PlayerRef.EquipItem(PSQ.OrgWings as Form, False, True)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.OrgWings = None
    EndIf
  Else
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    PSQ.PSQSuccubusWings = Wing[i - 1]
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 37, 0, 0.0, True, False)
      PSQ.HenshinWings = True
    EndIf
    If PSQ.IsHenshined
      If !WasEnabled
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        Armor PendingAppearanceValue1 = PSQ.PlayerRef.GetWornForm(32768) as Armor
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return 
        EndIf
        PSQ.OrgWings = PendingAppearanceValue1
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return 
      EndIf
      PSQ.EnsurePlayerTransformEquipment(PSQ.PSQSuccubusWings, Owner, RequireBusy)
    EndIf
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  Self.SetMenuOptionValueST(Self.GetPlayerWingSelectionLabel(), False, "")
EndFunction
Function ApplyPlayerWingChoice40(Int i, Int Owner, Bool RequireBusy)
  If SKSE.GetPluginVersion("PSQ Appearance") < 16777256
    Self.ApplyPlayerWingChoiceCompat39(i, Owner, RequireBusy)
    Return
  EndIf
  If Owner < 0
    Owner = PSQ.AppearanceOperationId
    RequireBusy = PSQ.AppearanceEditBusy
  EndIf
  Int epoch = PSQ.GetPSQLoadEpoch()
  Int job = PSQAppearance.StartWardrobe40(PSQ.PlayerRef, PSQ, Owner, epoch, RequireBusy, 5, i)
  Int result = PSQ.WaitAppearanceReceipt27(job, Owner, epoch)
  If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, epoch)
    If result == -2
      Self.ShowMessage("$PSQ_AppearanceWingMissing", False, "$OK", "$Cancel")
    ElseIf result == -3
      Self.ShowMessage("$PSQ_OutfitUnavailable", False, "$OK", "$Cancel")
    ElseIf result == 1
      Self.SetMenuOptionValueST(Self.GetPlayerWingSelectionLabel(), False, "")
    EndIf
  EndIf
EndFunction

Function ApplyPlayerWingChoice(Int i, Int Owner, Bool RequireBusy)
  Self.ApplyPlayerWingChoice40(i, Owner, RequireBusy)
EndFunction

Function ApplyPlayerEyeChoice(Int i, Int Owner, Bool RequireBusy)
    PSQ44_ApplyPlayerEyeChoice(i, Owner, RequireBusy)
EndFunction

Function PSQ44_ApplyPlayerEyeChoice(Int i, Int Owner, Bool RequireBusy)
  If Owner < 0
    Owner = PSQ.AppearanceOperationId
    RequireBusy = PSQ.AppearanceEditBusy
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Int Epoch = PSQ.GetPSQLoadEpoch()
    Int Count = PSQ.GetSuccubusEyeMaterialCount()
    TextureSet Resource
    Bool Applied = False
    If i > 0 && i <= Count
      Resource = PSQ.GetExternalEyeTexture(i, Owner, RequireBusy)
      If Resource && PSQ.SuccubusEyeMaterialSelection == i
        Applied = PSQ.IsSelectedEyeMaterialApplied()
      EndIf
    EndIf
    Int Result = PSQAppearance.MenuChoiceCommit(PSQ, Owner, Epoch, RequireBusy, 0, i, Count, Resource, Applied)
    If Result != 0
      If Result == -2
        Self.ShowMessage(PSQ.GetExternalEyeReadFailure(i), False, "$OK", "$Cancel")
      ElseIf Result > 0
        If Result == 2 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          PSQ.RefreshSuccubusEyeToggle(Owner, RequireBusy)
        EndIf
        If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          Self.SetMenuOptionValueST(Self.GetSelectedEyeMaterialMenuName(), False, "")
        EndIf
      EndIf
      Return
    EndIf
  EndIf
  If i < 0 || i > PSQ.GetSuccubusEyeMaterialCount()
    Return 
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  If i > 0 && PSQ.GetExternalEyeTexture(i, Owner, RequireBusy) == None
    Self.ShowMessage(PSQ.GetExternalEyeReadFailure(i), False, "$OK", "$Cancel")
    Return 
  EndIf
  If i == 0 && !PSQ.HenshinEyes && PSQ.OrgEyes == None || i > 0 && PSQ.SuccubusEyeMaterialSelection == i && PSQ.IsSelectedEyeMaterialApplied()
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    Self.SetMenuOptionValueST(Self.GetSelectedEyeMaterialMenuName(), False, "")
    Return 
  EndIf
  If i == 0
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 138, 0, 0.0, False, False)
      PSQ.HenshinEyes = False
    EndIf
  Else
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 139, i, 0.0, False, False)
      PSQ.SuccubusEyeMaterialSelection = i
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 138, 0, 0.0, True, False)
      PSQ.HenshinEyes = True
    EndIf
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  PSQ.RefreshSuccubusEyeToggle(Owner, RequireBusy)
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  Self.SetMenuOptionValueST(Self.GetSelectedEyeMaterialMenuName(), False, "")
EndFunction

Function ApplyPlayerHairChoice(Int Choice, Int Owner, Bool RequireBusy)
  If Owner < 0
    Owner = PSQ.AppearanceOperationId
    RequireBusy = PSQ.AppearanceEditBusy
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Int Epoch = PSQ.GetPSQLoadEpoch()
    HeadPart Resource
    If Choice > 0 && Choice <= 4
      Resource = PSQ.GetTransformHairChoice(Choice, Owner, RequireBusy)
    EndIf
    Int Result = PSQAppearance.MenuChoiceCommit(PSQ, Owner, Epoch, RequireBusy, 1, Choice, 4, Resource, False)
    If Result != 0
      If Result == -2
        Self.ShowMessage("$PSQ_TransformHairMissing", False, "$OK", "$Cancel")
      ElseIf Result > 0 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
        PSQ.ApplySelectedTransformHair(Owner, RequireBusy)
        If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          PSQ.ApplySelectedSuccubusEyes(Owner, RequireBusy)
        EndIf
        If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          Self.SetMenuOptionValueST(Self.GetTransformHairLabel(Choice), False, "")
        EndIf
      EndIf
      Return
    EndIf
  EndIf
  If Choice < 0 || Choice > 4 || PSQ.IsHenshinchu
    Return 
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  If Choice > 0 && PSQ.GetTransformHairChoice(Choice, Owner, RequireBusy) == None
    Self.ShowMessage("$PSQ_TransformHairMissing", False, "$OK", "$Cancel")
    Return 
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 140, Choice, 0.0, False, False)
    PSQ.SuccubusHairSelection = Choice
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  PSQ.ApplySelectedTransformHair(Owner, RequireBusy)
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  PSQ.ApplySelectedSuccubusEyes(Owner, RequireBusy)
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  Self.SetMenuOptionValueST(Self.GetTransformHairLabel(Choice), False, "")
EndFunction

Function ApplyPlayerTattooChoice(Int i, Int Owner, Bool RequireBusy)
  If Owner < 0
    Owner = PSQ.AppearanceOperationId
    RequireBusy = PSQ.AppearanceEditBusy
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Int Epoch = PSQ.GetPSQLoadEpoch()
    Int Result = PSQAppearance.MenuChoiceCommit(PSQ, Owner, Epoch, RequireBusy, 2, i, 18, None, False)
    If Result != 0
      If Result > 0 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
        Float Ratio = 0.0
        If PlayerIsSuccubus.GetValueInt() == 1
          Ratio = PSQ.GetEnergyRatio()
        EndIf
        PSQ.ChangeBodyPaint(Ratio, True)
        Self.SetMenuOptionValueST(Self.GetSelectedSuccubusTattooName(), False, "")
      EndIf
      Return
    EndIf
  EndIf
  If i < 0 || i > 18
    Return 
  EndIf
  If i == 0
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 141, 19, 0.0, False, False)
      PSQ.SuccubusTattooSelection = 19
    EndIf
  Else
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 141, i, 0.0, False, False)
      PSQ.SuccubusTattooSelection = i
    EndIf
  EndIf
  If PlayerIsSuccubus.GetValueInt() == 1 && PSQ.MaxEnergy > 0.0
    PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
  Else
    PSQ.ChangeBodyPaint(0.0, True)
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return 
  EndIf
  Self.SetMenuOptionValueST(Self.GetSelectedSuccubusTattooName(), False, "")
EndFunction

Function ApplyPlayerHumanSchlongChoice(Int i, Int Owner, Bool RequireBusy)
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return
  EndIf
  ; B06 Off/UBE handled by the source backend before this selection.
  Armor Choice = PSQ.GetTRXFutaChoice(i)
  If Choice == None
    Self.ShowMessage("未检测到对应 TRX 装备或模型，请启用 TRX 并完成 BodySlide 构建。", False, "$OK", "$Cancel")
    Return
  EndIf
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Int Result = PSQAppearance.MenuChoiceCommit(PSQ, Owner, PSQ.GetPSQLoadEpoch(), RequireBusy, 3, i, 2, Choice, False)
    If Result != 0
      If Result > 0
        Self.SetMenuOptionValueST(PSQ.GetTRXFutaLabel(False), False, "")
      EndIf
      Return
    EndIf
  EndIf
  PSQ.PlayerHumanSchlong = Choice
  Self.SetMenuOptionValueST(PSQ.GetTRXFutaLabel(False), False, "")
EndFunction

Function ApplyPlayerSuccubusSchlongChoice(Int i, Int Owner, Bool RequireBusy)
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return
  EndIf
  ; B06 Off/UBE handled by the source backend before this selection.
  Armor Choice = PSQ.GetTRXFutaChoice(i)
  If Choice == None
    Self.ShowMessage("未检测到对应 TRX 装备或模型，请启用 TRX 并完成 BodySlide 构建。", False, "$OK", "$Cancel")
    Return
  EndIf
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Int Result = PSQAppearance.MenuChoiceCommit(PSQ, Owner, PSQ.GetPSQLoadEpoch(), RequireBusy, 4, i, 2, Choice, False)
    If Result != 0
      If Result > 0
        Self.SetMenuOptionValueST(PSQ.GetTRXFutaLabel(True), False, "")
      EndIf
      Return
    EndIf
  EndIf
  PSQ.PlayerSuccubusSchlong = Choice
  Self.SetMenuOptionValueST(PSQ.GetTRXFutaLabel(True), False, "")
EndFunction

Bool Function IsPlayerAppearanceSetting(String Option)
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Return PSQAppearance.MenuAppearanceLock(Option)
  EndIf
  Return Option == "HenshinTattoo" || Option == "HenshinSkin" || Option == "HenshinWings" || Option == "HenshinHorn" || Option == "HenshinTail" || Option == "HenshinCuirass" || Option == "HenshinBoots" || Option == "HenshinGloves" || Option == "HenshinPenis" || Option == "HenshinHairColor" || Option == "PSQSkinColor" || Option == "PSQSuccubusHairColorInt" || Option == "HenshinSkinColorfulness" || Option == "SuccubusHeight" || Option == "SuccubusButt" || Option == "SuccubusGenitals" || Option == "SuccubusScrotum" || Option == "EnableHeightChangeSuccubus" || Option == "EnableButtChangeSuccubus" || Option == "EnableGenitalsChangeSuccubus" || Option == "EnableScrotumChangeSuccubus" || Option == "PlayerHumanSchlong"
EndFunction

Int Function GetContinuousOptionsFlags()
  If PSQ.GetContinuousAbilityMode() == 2
    Return 0
  EndIf
  Return 1
EndFunction

Int Function GetContinuousOptionIndex(String Option)
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777231
    Return PSQAppearance.SettingIndex(Option, True)
  EndIf
  If Option == "FortifyMagickaSpell"
    Return 0
  ElseIf Option == "FortifyStaminaSpell"
    Return 1
  ElseIf Option == "FortifyHealthSpell"
    Return 2
  ElseIf Option == "FortifyCarrySpell"
    Return 3
  ElseIf Option == "FortifyUnarmedSpell"
    Return 4
  ElseIf Option == "SuccubusStorageSpell"
    Return 5
  ElseIf Option == "FortifySneakSpell"
    Return 6
  ElseIf Option == "EnableFortifyDestruction"
    Return 7
  ElseIf Option == "EnableFortifyIllusion"
    Return 8
  ElseIf Option == "EnableMagicResistance"
    Return 9
  ElseIf Option == "EnableSuccubusSpellBooster"
    Return 10
  ElseIf Option == "EnableFortifyBartar"
    Return 11
  ElseIf Option == "EnableSpellCastingNotification"
    Return 13
  EndIf
  Return -1
EndFunction

String Function GetContinuousModeName()
  Int Mode = PSQ.GetContinuousAbilityMode()
  If Mode == 0
    Return "$PSQ_ContinuousOff"
  ElseIf Mode == 2
    Return "$PSQ_ContinuousManual"
  EndIf
  Return "$PSQ_ContinuousRank"
EndFunction

Int Function GetStorageOptionFlags()
  If !PSQ.IsStorageRankUnlocked()
    Return 1
  EndIf
  Return Self.GetContinuousOptionsFlags()
EndFunction

String Function GetIndependentPartLabel(Int Part)
  Int Choice = PSQ.GetTransformPartSelection(Part)
  If Choice == 0
    Return "$PSQ_PartSwitchOff"
  EndIf
  Return PSQ.GetIndependentTransformPartName(Part, Choice)
EndFunction

Function OpenIndependentPartMenu(Int Part)
  String Key = "PSQ_PartChoice" + Part
  storageutil.IntListClear(Self, Key)
  storageutil.IntListAdd(Self, Key, 0, True)
  Self.SaveOutfitMenuIdentity(Key)
  Int Limit = 8
  If Part == 3 && !psqracecompatibility.IsUBEActor(PSQ.PlayerRef)
    Limit += PSQ.GetOptionalHornCount()
  EndIf
  Int i = 1
  While i <= Limit
    If PSQ.CanUseTransformOutfitChoice(Part, i)
      storageutil.IntListAdd(Self, Key, i, True)
    EndIf
    i += 1
  EndWhile
  If Part != 3 && PSQ.CanUseTransformOutfitChoice(Part, 100)
    storageutil.IntListAdd(Self, Key, 100, True)
  EndIf
  Int Count = storageutil.IntListCount(Self, Key)
  String[] Options = PapyrusUtil.StringArray(Count, "")
  Options[0] = "$PSQ_PartSwitchOff"
  Int Selected = PSQ.GetTransformPartSelection(Part)
  Int Start = 0
  i = 1
  While i < Count
    Int Source = storageutil.IntListGet(Self, Key, i)
    Options[i] = PSQ.GetIndependentTransformPartName(Part, Source)
    If Source == Selected
      Start = i
    EndIf
    i += 1
  EndWhile
  Self.SetMenuDialogOptions(Options)
  Self.SetMenuDialogStartIndex(Start)
  Self.SetMenuDialogDefaultIndex(0)
EndFunction

Function AcceptIndependentPartMenu(Int Part, Int Choice)
  If Choice > 0
    String Key = "PSQ_PartChoice" + Part
    If !Self.IsOutfitMenuIdentityCurrent(Key) || Choice >= storageutil.IntListCount(Self, Key)
      Self.ShowMessage("服装列表已变化，请重新打开菜单。", False, "$OK", "$Cancel")
      Return
    EndIf
    Choice = storageutil.IntListGet(Self, Key, Choice)
  EndIf
  If Choice < 0 || !PSQ.SetIndependentTransformPart(Part, Choice)
    Self.ShowMessage("$PSQ_OutfitUnavailable", False, "$OK", "$Cancel")
    Return
  EndIf
  Self.SetMenuOptionValueST(Self.GetIndependentPartLabel(Part), False, "")
EndFunction

Function DrawThrallSkillDetails(Actor Target)
  Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
  Self.AddTextOptionST("ThrallSkillsBack", "$PSQ_ThrallSkillsBack", "", 0)
  Self.AddHeaderOption(Target.GetDisplayName(), 0)
  Self.AddTextOption("$PSQ_ThrallSkillRate", "+50%", 1)
  Self.AddHeaderOption("$PSQ_ThrallSkillsBase", 0)
  String[] Skills = PSQ.GetThrallSkillNames()
  Int i = 0
  While i < Skills.Length
    Self.AddTextOption(PSQ.GetDrainedSkillName(Skills[i]), Self.GrowthNumber(Target.GetBaseActorValue(Skills[i])), 1)
    i += 1
  EndWhile
EndFunction

Function OpenSuccubusThrallTattooMenu(Int Slot)
  Actor Target = PSQ.GetSuccubusThrall(Slot)
  If Target == None || !PSQ.HasNiOverrideRuntime()
    Return 
  EndIf
  String[] Names = Self.GetSuccubusTattooNames()
  String[] Options = new String[18]
  Int i = 0
  While i < 18
    Options[i] = Names[i + 1]
    i += 1
  EndWhile
  Int Selected = PSQ.GetSuccubusThrallTattooSelection(Target) - 1
  If Selected < 0 || Selected >= 18
    Selected = 0
  EndIf
  Self.SetMenuDialogOptions(Options)
  Self.SetMenuDialogStartIndex(Selected)
  Self.SetMenuDialogDefaultIndex(Selected)
EndFunction

Function AcceptSuccubusThrallTattooMenu(Int Slot, Int Choice)
  If Choice < 0 || Choice >= 18
    Return 
  EndIf
  If !PSQ.SetSuccubusThrallTattoo(Slot, Choice + 1)
    Self.ShowMessage("$PSQ_ThrallTattooUnavailable", False, "$OK", "$Cancel")
  EndIf
  Self.ForcePageReset()
EndFunction

Function OnColorAcceptST(Int Color)
  String ColorOption = Self.GetState()
  Bool Guard = Self.IsPlayerAppearanceSetting(ColorOption)
  If Guard && !PSQ.BeginAppearanceEdit()
    Return
  EndIf
  Int MenuAppearanceOwner = PSQ.AppearanceOperationId
  If PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, Guard) && Self.GetState() == ColorOption
    Self.HandleAppearanceOnColorAcceptST(Color, MenuAppearanceOwner, Guard)
  EndIf
  If Guard
    PSQ.EndAppearanceEdit(MenuAppearanceOwner)
  EndIf
EndFunction

String Function GetTattooGlowModeName(Int Mode)
  If Mode == 1
    Return "$PSQ_GlowOriginal"
  ElseIf Mode == 2
    Return "$PSQ_GlowCustom"
  EndIf
  Return "$PSQ_GlowOff"
EndFunction

Int Function AddRacialCollectionRows(String Catalog, Bool AcquiredOnly, Spell[] Sources, String[] Names, String[] Races, Int[] Statuses, Int Filled, Race OwnRace)
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777232
    String[] Owners = JsonUtil.StringListToArray(Catalog,"Owner")
    Int[] Primary = JsonUtil.IntListToArray(Catalog,"primary")
    Int[] Rows = PSQAppearance.RacialCollectionRows(PSQ.PlayerRef,OwnRace,Owners,Primary,JsonUtil.IntListToArray(Catalog,"Grant"),StorageUtil.FormListToArray(PSQ.PlayerRef,"PSQ_RacialDrainAcquiredTraits"),Sources,AcquiredOnly,Sources.Length-Filled)
    If Rows && Rows.Length > 0 && Rows[0] == -1
      String[] Labels = JsonUtil.StringListToArray(Catalog,"Name")
      String[] RaceLabels = JsonUtil.StringListToArray(Catalog,"Race")
      Int Row = 1
      While Row + 1 < Rows.Length && Filled < Sources.Length
        Int CatalogIndex = Rows[Row]
        Sources[Filled] = Game.GetFormFromFile(Primary[CatalogIndex],Owners[CatalogIndex]) as Spell
        If CatalogIndex < Labels.Length
          Names[Filled] = Labels[CatalogIndex]
        EndIf
        If CatalogIndex < RaceLabels.Length
          Races[Filled] = RaceLabels[CatalogIndex]
        EndIf
        Statuses[Filled] = Rows[Row+1]
        Filled += 1
        Row += 2
      EndWhile
      Return Filled
    EndIf
  EndIf
  Int i = 0
  Int Count = jsonutil.StringListCount(Catalog, "Owner")
  While i < Count && Filled < Sources.Length
    String Owner = jsonutil.StringListGet(Catalog, "Owner", i)
    If PSQ.IsIntegrationPluginLoaded(Owner)
      Spell Source = Game.GetFormFromFile(jsonutil.IntListGet(Catalog, "primary", i), Owner) as Spell
      If Source != None && Sources.find(Source, 0) < 0
        Bool Acquired = storageutil.FormListHas(PSQ.PlayerRef as Form, "PSQ_RacialDrainAcquiredTraits", Source as Form)
        If !AcquiredOnly || Acquired
          Sources[Filled] = Source
          Names[Filled] = jsonutil.StringListGet(Catalog, "Name", i)
          Races[Filled] = jsonutil.StringListGet(Catalog, "race", i)
          Int Status = 0
          If Acquired
            Status = 1
          ElseIf PSQ.PlayerRef.HasSpell(Source as Form) || PSQ.RaceContainsTrait(OwnRace, Source)
            Status = 2
          Else
            Int GrantID = jsonutil.IntListGet(Catalog, "Grant", i)
            If GrantID != 0
              Spell Grant = Game.GetFormFromFile(GrantID, "PSQ PlayerSuccubusQuest.esm") as Spell
              If Grant != None && PSQ.PlayerRef.HasSpell(Grant as Form)
                Status = 2
              EndIf
            EndIf
          EndIf
          Statuses[Filled] = Status
          Filled += 1
        EndIf
      EndIf
    EndIf
    i += 1
  EndWhile
  Return Filled
EndFunction

Function DrawRacialCollectionGroup(Int Wanted, String Header, String[] Names, String[] Races, Int[] Statuses, Int Filled)
  Int Count = 0
  Int i = 0
  While i < Filled
    If Statuses[i] == Wanted
      Count += 1
    EndIf
    i += 1
  EndWhile
  Self.AddHeaderOption(Header, 0)
  Self.AddTextOption("$PSQ_RacialCollectionCount", Count as String, 1)
  If Count == 0
    Self.AddTextOption("$PSQ_RacialCollectionNone", "", 1)
    Return 
  EndIf
  i = 0
  While i < Filled
    If Statuses[i] == Wanted
      Self.AddTextOption(Names[i], Races[i], 0)
    EndIf
    i += 1
  EndWhile
EndFunction

Function DrawRacialTraitCollection()
  Spell[] Sources = new Spell[64]
  String[] Names = new String[64]
  String[] Races = new String[64]
  Int[] Statuses = new Int[64]
  String ActiveCatalog = PSQ.GetRacialTraitCatalog()
  Race OwnRace = PSQ.PlayerRef.GetRace()
  Int Filled = Self.AddRacialCollectionRows(ActiveCatalog, False, Sources, Names, Races, Statuses, 0, OwnRace)
  If ActiveCatalog != "PSQ/RacialTraitsVanilla"
    Filled = Self.AddRacialCollectionRows("PSQ/RacialTraitsVanilla", True, Sources, Names, Races, Statuses, Filled, OwnRace)
  EndIf
  If ActiveCatalog != "PSQ/RacialTraitsMannaz"
    Filled = Self.AddRacialCollectionRows("PSQ/RacialTraitsMannaz", True, Sources, Names, Races, Statuses, Filled, OwnRace)
  EndIf
  Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
  Self.SetCursorPosition(0)
  Self.AddHeaderOption("$PSQ_RacialCollectionTitle", 0)
  Self.AddTextOptionST("GrowthRacialBack", "$PSQ_RacialCollectionBack", "", 0)
  Self.AddEmptyOption()
  Self.DrawRacialCollectionGroup(1, "$PSQ_RacialCollectionAcquired", Names, Races, Statuses, Filled)
  Self.SetCursorPosition(1)
  String SourceLabel = "$PSQ_RacialCollectionVanilla"
  If ActiveCatalog == "PSQ/RacialTraitsMannaz"
    SourceLabel = "$PSQ_RacialCollectionMannaz"
  EndIf
  Self.AddTextOption("$PSQ_RacialCollectionSource", SourceLabel, 1)
  Self.AddEmptyOption()
  Self.AddEmptyOption()
  Self.DrawRacialCollectionGroup(0, "$PSQ_RacialCollectionMissing", Names, Races, Statuses, Filled)
  Self.AddEmptyOption()
  Self.DrawRacialCollectionGroup(2, "$PSQ_RacialCollectionOtherOwned", Names, Races, Statuses, Filled)
EndFunction

Function DrawTestTools()
  Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
  Self.SetCursorPosition(0)
  Self.AddHeaderOption("$PSQ_TestTools", 0)
  Self.AddTextOptionST("CloseTestTools", "$PSQ_TestToolsBack", "", 0)
  Self.AddEmptyOption()
  Self.AddHeaderOption("$PSQ_TransformDiagnostics", 0)
  Self.AddToggleOptionST("EquipmentDiagnostics", "$PSQ_EquipmentDiagnostics", PSQ.EnableEquipmentDiagnostics, 0)
  Self.AddEmptyOption()
  Self.AddHeaderOption("$PSQ_TestVisualHeader", 0)
  Self.AddTextOptionST("RankAnimationPreview", "$PSQ_RankAnimationPreview", "$PSQ_RankAnimationSuspended", 1)
  Self.SetCursorPosition(1)
  Self.AddHeaderOption("$PSQ_EnergySenseDiagnostics", 0)
  Actor player = Game.GetPlayer()
  String Status = "$PSQ_SenseStateOff"
  If storageutil.GetIntValue(player as Form, "PSQ_EnergySenseStartPending", 0) == 1
    Status = "$PSQ_SenseStateStarting"
  ElseIf storageutil.GetIntValue(player as Form, "PSQ_EnergySenseRuntimeActive", 0) == 1
    Status = "$PSQ_SenseStateOn"
  EndIf
  Self.AddTextOption("$PSQ_SenseStatus", Status, 1)
  Self.AddTextOption("$PSQ_SenseTargetCount", storageutil.GetIntValue(player as Form, "PSQ_SenseTracked", 0) as String + " / 24", 1)
  Self.AddTextOption("$PSQ_SenseCandidateCount", storageutil.GetIntValue(player as Form, "PSQ_SenseCandidateCount", 0) as String + " / 64", 1)
  Self.AddTextOption("$PSQ_SenseBatchPolicy", "$PSQ_SenseBatchValue", 1)
  Self.AddTextOption("$PSQ_SenseScanPolicy", "$PSQ_SenseScanValue", 1)
  Self.AddTextOption("$PSQ_SenseSliceTime", Self.GrowthNumber(storageutil.GetFloatValue(player as Form, "PSQ_SenseLastSliceSeconds", 0.0)) + " 秒", 1)
  Self.AddTextOptionST("RefreshSenseDiagnostics", "$PSQ_SenseRefresh", "$PSQ_Execute", 0)
EndFunction

;-- State -------------------------------------------
State AbilityManagementMode

  Function OnDefaultST()
    PSQ.SetAbilityManagementMode(1)
    Self.ForcePageReset()
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ManagedAbilitiesInfo")
  EndFunction

  Function OnMenuAcceptST(Int Mode)
    If Mode >= 0 && Mode <= 2
      PSQ.SetAbilityManagementMode(Mode)
      Self.ForcePageReset()
    EndIf
  EndFunction

  Function OnMenuOpenST()
    String[] Options = new String[3]
    Options[0] = "$PSQ_ManagedAbilitiesOff"
    Options[1] = "$PSQ_ManagedAbilitiesRank"
    Options[2] = "$PSQ_ManagedAbilitiesManual"
    Self.SetMenuDialogOptions(Options)
    Self.SetMenuDialogStartIndex(PSQ.GetAbilityManagementMode())
    Self.SetMenuDialogDefaultIndex(1)
  EndFunction
EndState

;-- State -------------------------------------------
State AllowHybrid

  Function OnDefaultST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 24, 0, 0.0, True, False)
      PSQ.AllowHybrid = True
    EndIf
    Self.SetToggleOptionValueST(True, False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State AlternateStartProtectionInfo

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_LALProtectionInfo")
  EndFunction
EndState

;-- State -------------------------------------------
State AproposRepairSpell

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_AproposRepairInfo")
  EndFunction

  Function OnSelectST()
    If PSQ.GetAbilityManagementMode() != 2 || !PSQ.HasAproposRepairIntegration()
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 142, 0, 0.0, False, True)
      PSQ.EnableAproposRepairSpell = !PSQ.EnableAproposRepairSpell
    EndIf
    PSQ.SyncAproposRepairSpell()
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.GetAproposRepairSpell() as Form), False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State ArousalBackend

  Function OnDefaultST()
    psqarousalruntime.SetMode(0)
    Self.ForcePageReset()
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("自动优先 SLO/SLA NG、OSL、SLA 兼容接口，再使用已注册的外部适配器。手动选择未安装的框架不会自动换用其他框架；未知欲望值不会触发强制变身。")
  EndFunction

  Function OnMenuAcceptST(Int Index)
    psqarousalruntime.SetMode(Index)
    Self.ForcePageReset()
  EndFunction

  Function OnMenuOpenST()
    Self.SetMenuDialogOptions(Self.GetArousalModeOptions())
    Self.SetMenuDialogStartIndex(psqarousalruntime.GetMode())
    Self.SetMenuDialogDefaultIndex(0)
  EndFunction
EndState

;-- State -------------------------------------------
State ArousalCapabilities

  Function OnHighlightST()
    Self.SetInfoText("读取和即时增减使用当前框架的接口。旧药剂的时间率、暴露率只在框架提供对应机制时生效；SLO NG 不支持这两个旧速率，OSL 原生模式不支持旧时间率。")
  EndFunction

  Function OnSelectST()
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State AttributeDrainMode

  Function OnDefaultST()
    Self.OnMenuAcceptST(1)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_AttributeDrainInfo")
  EndFunction

  Function OnMenuAcceptST(Int Mode)
    If Mode < 0 || Mode > 1
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 143, Mode, 0.0, False, False)
      PSQ.AttributeDrainMode = Mode
    EndIf
    Self.SetMenuOptionValueST(Self.GetAttributeDrainModeName(), False, "")
  EndFunction

  Function OnMenuOpenST()
    String[] Modes = new String[2]
    Modes[0] = "$PSQ_AttributeDrainOff"
    Modes[1] = "$PSQ_AttributeDrainRank"
    Self.SetMenuDialogOptions(Modes)
    Int Selected = 0
    If PSQ.AttributeDrainMode == 1
      Selected = 1
    EndIf
    Self.SetMenuDialogStartIndex(Selected)
    Self.SetMenuDialogDefaultIndex(1)
  EndFunction
EndState

;-- State -------------------------------------------
State AutoExtractSemenPotionThreshold

  Function OnSliderAcceptST(Float value)
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 144, 0, value, False, False)
      PSQ.AutoExtractSemenPotionThreshold = value
    EndIf
    Self.SetSliderOptionValueST(value, "{0}%", False, "")
  EndFunction

  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.AutoExtractSemenPotionThreshold)
    Self.SetSliderDialogDefaultValue(80.0)
    Self.SetSliderDialogRange(0.0, 100.0)
    Self.SetSliderDialogInterval(1.0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_SuccubusEPACThresholdInfo")
  EndFunction
EndState

;-- State -------------------------------------------
State BecomeSuccubus

  Function OnSelectST()
    If PSQ.AlternateStartBecomePending
      PSQ.CancelAlternateStartActivation()
    ElseIf PSQ.PlayerIsSuccubus.GetValueInt() == 0
      PSQ.BecomeSuccubus()
    Else
      PSQ.QuitSuccubus()
    EndIf
    Self.SetTextOptionValueST(Self.GetBecomeSuccubusStrings(), False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State CalcMaxEnergyHealth

  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.CalcMaxEnergyHealth)
    Self.SetSliderDialogDefaultValue(4.0)
    Self.SetSliderDialogRange(0.0, 6.0)
    Self.SetSliderDialogInterval(0.100000001)
  EndFunction

  Function OnSliderAcceptST(Float value)
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 145, 0, value, False, False)
      PSQ.CalcMaxEnergyHealth = value
    EndIf
    PSQ.PublishEnergySenseConfig()
    Self.SetSliderOptionValueST(value, "{1}", False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State CloseTestTools

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_TestToolsBackInfo")
  EndFunction

  Function OnSelectST()
    TestToolsOpen = False
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State CompatibilityRefresh

  Function OnHighlightST()
    Self.SetInfoText("重新检测兼容及飞行接口状态，并清除PSQ保存的服装、身形、发型、眼睛和外部角资源缓存。新增身形XML后，请先在Body Change NG的身体页面刷新预设，再点击本项。新增插件或替换模型、贴图后仍需重启游戏；本项不会重新应用当前外观。")
  EndFunction

  Function OnSelectST()
    If !PSQ.RequestTransformAppearanceCacheRefresh()
      Self.ShowMessage("正在载入、变身、更换外观或恢复中断状态，暂时无法刷新。请等待当前流程结束后重试。", False, "$OK", "$Cancel")
      Return
    EndIf
    PSQ.ResetWingflightProbe()
    PSQ.RefreshWingflightState()
    BodyChangeMenuPage = 0
    BodyChangeMenuCount = 0
    BodyChangeMenuOffset = 0
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State ConditionToKill

  Function OnMenuAcceptST(Int i)
    String[] Option = new String[4]
    Option[0] = "$PSQ_Unconditional"
    Option[1] = "$PSQ_WhenAggressor"
    Option[2] = "$PSQ_WhenVictim"
    Option[3] = "$PSQ_WhenBoth"
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 146, i, 0.0, False, False)
      PSQ.ConditionToKill = i
    EndIf
    Self.SetMenuOptionValueST(Option[i], False, "")
  EndFunction

  Function OnMenuOpenST()
    String[] Option = new String[4]
    Option[0] = "$PSQ_Unconditional"
    Option[1] = "$PSQ_WhenAggressor"
    Option[2] = "$PSQ_WhenVictim"
    Option[3] = "$PSQ_WhenBoth"
    Self.SetMenuDialogStartIndex(PSQ.ConditionToKill)
    Self.SetMenuDialogDefaultIndex(0)
    Self.SetMenuDialogOptions(Option)
  EndFunction

  Function OnHighlightST()
    If PSQ.ConditionToKill == 0
      Self.SetInfoText("$PSQ_DeathConditionInfo1")
    ElseIf PSQ.ConditionToKill == 1
      Self.SetInfoText("$PSQ_DeathConditionInfo2")
    ElseIf PSQ.ConditionToKill == 2
      Self.SetInfoText("$PSQ_DeathConditionInfo3")
    ElseIf PSQ.ConditionToKill == 3
      Self.SetInfoText("$PSQ_DeathConditionInfo4")
    EndIf
  EndFunction
EndState

;-- State -------------------------------------------
State ConditionToSoulTrap

  Function OnMenuAcceptST(Int i)
    String[] Option = new String[4]
    Option[0] = "$PSQ_Unconditional"
    Option[1] = "$PSQ_WhenAggressor"
    Option[2] = "$PSQ_WhenVictim"
    Option[3] = "$PSQ_WhenBoth"
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 147, i, 0.0, False, False)
      PSQ.ConditionToSoulTrap = i
    EndIf
    Self.SetMenuOptionValueST(Option[i], False, "")
  EndFunction

  Function OnMenuOpenST()
    String[] Option = new String[4]
    Option[0] = "$PSQ_Unconditional"
    Option[1] = "$PSQ_WhenAggressor"
    Option[2] = "$PSQ_WhenVictim"
    Option[3] = "$PSQ_WhenBoth"
    Self.SetMenuDialogStartIndex(PSQ.ConditionToSoulTrap)
    Self.SetMenuDialogDefaultIndex(0)
    Self.SetMenuDialogOptions(Option)
  EndFunction

  Function OnHighlightST()
    If PSQ.ConditionToSoulTrap == 0
      Self.SetInfoText("$PSQ_SoulTrapConditionInfo1")
    ElseIf PSQ.ConditionToSoulTrap == 1
      Self.SetInfoText("$PSQ_SoulTrapConditionInfo2")
    ElseIf PSQ.ConditionToSoulTrap == 2
      Self.SetInfoText("$PSQ_SoulTrapConditionInfo3")
    ElseIf PSQ.ConditionToSoulTrap == 3
      Self.SetInfoText("$PSQ_SoulTrapConditionInfo4")
    EndIf
  EndFunction
EndState

;-- State -------------------------------------------
State ContinuousAbilityMode

  Function OnDefaultST()
    Self.OnMenuAcceptST(1)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ContinuousModeInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    PSQ.SetContinuousAbilityMode(Choice)
    Self.ForcePageReset()
  EndFunction

  Function OnMenuOpenST()
    String[] Options = new String[3]
    Options[0] = "$PSQ_ContinuousOff"
    Options[1] = "$PSQ_ContinuousRank"
    Options[2] = "$PSQ_ContinuousManual"
    Self.SetMenuDialogOptions(Options)
    Self.SetMenuDialogStartIndex(PSQ.GetContinuousAbilityMode())
    Self.SetMenuDialogDefaultIndex(1)
  EndFunction
EndState

;-- State -------------------------------------------
State CustomTattooGlowColor

  Function OnColorAcceptST(Int Color)
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236 && PSQAppearance.MenuGlowCommit(PSQ, 2, Color, True) > 0
      PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
      Self.SetColorOptionValueST(Color, False, "")
      Self.SetMenuOptionValueST(Self.GetTattooGlowModeName(2), False, "TattooGlowMode")
      Return
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 148, Color, 0.0, False, False)
      PSQ.CustomTattooGlowColor = Color
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 149, 0, 0.0, False, False)
      PSQ.preservetattooglowcolor = False
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 150, 2, 0.0, False, False)
      PSQ.TattooGlowMode = 2
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 151, 0, 0.0, True, False)
      PSQ.EnableCustomTattooGlow = True
    EndIf
    PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
    Self.SetColorOptionValueST(Color, False, "")
    Self.SetMenuOptionValueST(Self.GetTattooGlowModeName(2), False, "TattooGlowMode")
  EndFunction

  Function OnDefaultST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 148, 16738740, 0.0, False, False)
      PSQ.CustomTattooGlowColor = 16738740
    EndIf
    PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
    Self.SetColorOptionValueST(16738740, False, "")
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_CustomTattooGlowInfo")
  EndFunction

  Function OnColorOpenST()
    Self.SetColorDialogStartColor(PSQ.CustomTattooGlowColor)
    Self.SetColorDialogDefaultColor(16738740)
  EndFunction
EndState

;-- State -------------------------------------------
State DragonSoulExchange

  Function OnSelectST()
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
  EndFunction

  Function OnHighlightST()
    ; Retired in B06. Preserve old return offsets.
    Return
  EndFunction
EndState

;-- State -------------------------------------------
State DrainValueMultipliers

  Function OnSliderAcceptST(Float value)
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
  EndFunction

  Function OnSliderOpenST()
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
    Return
    Return
    Return
  EndFunction

  Function OnHighlightST()
    ; Retired in B06. Preserve old return offsets.
    Return
  EndFunction
EndState

;-- State -------------------------------------------
State EXPGainedMultipliers

  Function OnSliderAcceptST(Float value)
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
  EndFunction

  Function OnSliderOpenST()
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
    Return
    Return
    Return
  EndFunction

  Function OnHighlightST()
    ; Retired in B06. Preserve old return offsets.
    Return
  EndFunction
EndState

;-- State -------------------------------------------
State EnableCustomTattooGlow

  Function OnDefaultST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 151, 0, 0.0, False, False)
      PSQ.EnableCustomTattooGlow = False
    EndIf
    PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
    Self.SetToggleOptionValueST(False, False, "")
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_CustomTattooGlowInfo")
  EndFunction

  Function OnSelectST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 151, 0, 0.0, False, True)
      PSQ.EnableCustomTattooGlow = !PSQ.EnableCustomTattooGlow
    EndIf
    PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
    Self.SetToggleOptionValueST(PSQ.EnableCustomTattooGlow, False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State EnableEnergyConsumingBySuccubusSpell

  Function OnDefaultST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 60, 0, 0.0, False, False)
      PSQ.EnableEnergyConsumingBySuccubusSpell = False
    EndIf
    Self.SetToggleOptionValueST(False, False, "")
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_SpellEnergyInfo")
  EndFunction

  Function OnSelectST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 60, 0, 0.0, False, True)
      PSQ.EnableEnergyConsumingBySuccubusSpell = !PSQ.EnableEnergyConsumingBySuccubusSpell
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableEnergyConsumingBySuccubusSpell, False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State EnergyBarFillDirection

  Function OnSelectST()
    If SEBU.EnergyBarFillDirection == "Right"
      SEBU.EnergyBarFillDirection = "Left"
      SEBU.UpdateEnergyBarPosition()
      Self.SetTextOptionValueST(Self.GetEnergyBarFillDirectionName(), False, "")
    ElseIf SEBU.EnergyBarFillDirection == "Left"
      SEBU.EnergyBarFillDirection = "Both"
      SEBU.UpdateEnergyBarPosition()
      Self.SetTextOptionValueST(Self.GetEnergyBarFillDirectionName(), False, "")
    ElseIf SEBU.EnergyBarFillDirection == "Both"
      SEBU.EnergyBarFillDirection = "Right"
      SEBU.UpdateEnergyBarPosition()
      Self.SetTextOptionValueST(Self.GetEnergyBarFillDirectionName(), False, "")
    EndIf
  EndFunction
EndState

;-- State -------------------------------------------
State EnergySenseSpell

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_EnergySenseInfo")
  EndFunction

  Function OnSelectST()
    If PSQ.GetAbilityManagementMode() != 2 || PSQ.SuccubusRank.GetValueInt() < 4
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 154, 0, 0.0, False, True)
      PSQ.EnableEnergySenseSpell = !PSQ.EnableEnergySenseSpell
    EndIf
    PSQ.SyncEnergySenseSpell()
    Self.SetToggleOptionValueST(PSQ.PlayerRef.HasSpell(PSQ.GetEnergySenseSpell() as Form), False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State EquipmentDiagnostics

  Function OnDefaultST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 155, 0, 0.0, False, False)
      PSQ.EnableEquipmentDiagnostics = False
    EndIf
    Self.SetToggleOptionValueST(False, False, "")
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_EquipmentDiagnosticsInfo")
  EndFunction

  Function OnSelectST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 155, 0, 0.0, False, True)
      PSQ.EnableEquipmentDiagnostics = !PSQ.EnableEquipmentDiagnostics
    EndIf
    Self.SetToggleOptionValueST(PSQ.EnableEquipmentDiagnostics, False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State FastModeTime

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_FastModeTimeInfo")
  EndFunction

  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.FastModeTime)
    Self.SetSliderDialogDefaultValue(60.0)
    Self.SetSliderDialogRange(0.0, 300.0)
    Self.SetSliderDialogInterval(1.0)
  EndFunction

  Function OnSliderAcceptST(Float value)
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 156, 0, value, False, False)
      PSQ.FastModeTime = value
    EndIf
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State GTSoftbodyCompatInfo

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_GTCompatInfo")
  EndFunction
EndState

;-- State -------------------------------------------
State GetCurrentColorAsMax

  Function OnSelectST()
    PSQ.GetBodyPaintData(True)
    Self.SetTextOptionValueST("$PSQ_Done", False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State GetCurrentColorAsMin

  Function OnSelectST()
    PSQ.GetBodyPaintData(False)
    Self.SetTextOptionValueST("$PSQ_Done", False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State GrowthRacialBack

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_RacialCollectionInfo")
  EndFunction

  Function OnSelectST()
    GrowthRacialListOpen = False
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State GrowthRacialTraits

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_RacialCollectionOpenInfo")
  EndFunction

  Function OnSelectST()
    GrowthRacialListOpen = True
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State GrowthStatsInfo

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_GrowthStatsInfoText")
  EndFunction

  Function OnSelectST()
    Self.ShowMessage("$PSQ_GrowthStatsInfoText", False, "$OK", "$Cancel")
  EndFunction
EndState

;-- State -------------------------------------------
State HenshinCaution

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_HenshinCautionInfo")
  EndFunction
EndState

;-- State -------------------------------------------
State InitFaction

  Function OnSelectST()
    Self.SetTextOptionValueST("$PSQ_Processing", False, "")
    PSQ.FactionInit()
    Self.SetTextOptionValueST("$PSQ_Completed", False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State LoversRestoreMult

  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.LoversRestoreMult)
    Self.SetSliderDialogDefaultValue(1.5)
    Self.SetSliderDialogRange(1.0, 6.0)
    Self.SetSliderDialogInterval(0.100000001)
  EndFunction

  Function OnSliderAcceptST(Float value)
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 157, 0, value, False, False)
      PSQ.LoversRestoreMult = value
    EndIf
    PSQ.PublishEnergySenseConfig()
    Self.SetSliderOptionValueST(value, "{1}", False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State MinEnergyOfHuman

  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.MinEnergyOfHuman)
    Self.SetSliderDialogDefaultValue(500.0)
    Self.SetSliderDialogRange(50.0, 2000.0)
    Self.SetSliderDialogInterval(10.0)
  EndFunction

  Function OnSliderAcceptST(Float value)
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 158, 0, value, False, False)
      PSQ.MinEnergyOfHuman = value
    EndIf
    PSQ.PublishEnergySenseConfig()
    Self.SetSliderOptionValueST(value, "{0}", False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State NFFCompatibilityInfo

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_NFFScopeInfo")
  EndFunction

  Function OnSelectST()
    Self.ShowMessage("$PSQ_NFFScopeInfo", False, "$OK", "$Cancel")
  EndFunction
EndState

;-- State -------------------------------------------
State NPCSetSkinColor

  Function OnSelectST()
    Int Color = Game.GetTintMaskColor(6, 0)
    storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkinColor", Color)
    NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Face [Ovl0]", 7, -1, Color, True)
    NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Body [Ovl0]", 7, -1, Color, True)
    NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Feet [Ovl0]", 7, -1, Color, True)
    NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Hands [Ovl0]", 7, -1, Color, True)
    Self.SetColorOptionValueST(storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkinColor", 0), False, "NPCPSQSkinColor")
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_SetSkinColorInfo")
  EndFunction
EndState

;-- State -------------------------------------------
State NPCSwitchWings

  Function OnMenuOpenST()
    String[] Options = new String[12]
    Armor[] Wings = Self.GetPlayerWingChoices(False)
    Int i = 0
    While i < Wings.Length
      If Wings[i] != None
        Options[i] = Wings[i].GetName()
      Else
        Options[i] = "未安装可选翅膀资源"
      EndIf
      i += 1
    EndWhile
    Options[0] = "$PSQ_OutfitWings"
    Self.SetMenuDialogOptions(Options)
    Self.SetMenuDialogStartIndex(0)
    Self.SetMenuDialogDefaultIndex(0)
  EndFunction

  Function OnMenuAcceptST(Int i)
    Armor[] Wing = Self.GetPlayerWingChoices(False)
    If SuccubusNPC == None || i < 0 || i >= Wing.Length || Wing[i] == None
      Self.ShowMessage("$PSQ_AppearanceWingMissing", False, "$OK", "$Cancel")
      Return 
    EndIf
    Armor NPCWings = storageutil.GetFormValue(SuccubusNPC as Form, "PSQ_NPCWings", None) as Armor
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      Int Result = PSQAppearance.MenuNPCWing(SuccubusNPC, NPCWings, Wing[i])
      If Result != 0
        If Result > 0
          storageutil.SetFormValue(SuccubusNPC, "PSQ_NPCWings", Wing[i])
          If i == 0
            Self.SetMenuOptionValueST("$PSQ_OutfitWings", False, "")
          Else
            Self.SetMenuOptionValueST(Wing[i].GetName(), False, "")
          EndIf
        EndIf
        Return
      EndIf
    EndIf
    Bool HasWings = False
    If NPCWings != None && SuccubusNPC.GetItemCount(NPCWings as Form) > 0
      SuccubusNPC.RemoveItem(NPCWings as Form, SuccubusNPC.GetItemCount(NPCWings as Form), True, None)
      HasWings = True
    EndIf
    NPCWings = Wing[i]
    If HasWings
      SuccubusNPC.AddItem(NPCWings as Form, 1, True)
      SuccubusNPC.EquipItem(NPCWings as Form, False, True)
    EndIf
    storageutil.SetFormValue(SuccubusNPC as Form, "PSQ_NPCWings", NPCWings as Form)
    If i == 0
      Self.SetMenuOptionValueST("$PSQ_OutfitWings", False, "")
    Else
      Self.SetMenuOptionValueST(NPCWings.GetName(), False, "")
    EndIf
  EndFunction
EndState

;-- State -------------------------------------------
State NPCTransform

  Function OnHighlightST()
    Self.SetInfoText("NPC 的外观变换方式与玩家不同，部分情况下可能无法完整生效。")
  EndFunction
EndState

;-- State -------------------------------------------
State OpenTestTools

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_TestToolsInfo")
  EndFunction

  Function OnSelectST()
    TestToolsOpen = True
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State PlayerHumanSchlong
  Function OnMenuOpenST()
    ; Legacy array frame. B06 adds Off and the UBE-specific option in menu_ir.
    String[] Options = new String[3]
    Options[0] = "TRX 普通"
    Options[1] = "TRX 轻甲"
    Options[2] = "TRX 重甲"
    Self.SetMenuDialogOptions(Options)
    Self.SetMenuDialogStartIndex(0)
    Self.SetMenuDialogDefaultIndex(0)
  EndFunction
  Function OnMenuAcceptST(Int i)
    If !PSQ.BeginAppearanceEdit()
      Return
    EndIf
    Int Owner = PSQ.AppearanceOperationId
    Self.ApplyPlayerHumanSchlongChoice(i, Owner, True)
    PSQ.EndAppearanceEdit(Owner)
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("引用独立 TRX 的普通、轻甲或重甲装备及其种族贴图。不再使用 PSQ 自带模型／贴图；选择后在下次创建或变身时穿戴。")
  EndFunction
EndState

;-- State -------------------------------------------
State PlayerSuccubusSchlong
  Function OnMenuOpenST()
    ; Legacy array frame. B06 adds Off and the UBE-specific option in menu_ir.
    String[] Options = new String[3]
    Options[0] = "TRX 普通"
    Options[1] = "TRX 轻甲"
    Options[2] = "TRX 重甲"
    Self.SetMenuDialogOptions(Options)
    Self.SetMenuDialogStartIndex(0)
    Self.SetMenuDialogDefaultIndex(0)
  EndFunction
  Function OnMenuAcceptST(Int i)
    If !PSQ.BeginAppearanceEdit()
      Return
    EndIf
    Int Owner = PSQ.AppearanceOperationId
    Self.ApplyPlayerSuccubusSchlongChoice(i, Owner, True)
    PSQ.EndAppearanceEdit(Owner)
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("引用独立 TRX 的普通、轻甲或重甲装备及其种族贴图。不再使用 PSQ 自带模型／贴图；选择后在下次创建或变身时穿戴。")
  EndFunction
EndState

;-- State -------------------------------------------
State PreparePSQUninstall

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_UninstallConfirm")
  EndFunction

  Function OnSelectST()
    If !PSQ.CanPrepareUninstall()
      Self.ShowMessage("$PSQ_UninstallCannotStart", False, "$OK", "$Cancel")
      Return 
    EndIf
    If !Self.ShowMessage("$PSQ_UninstallConfirm", True, "$Yes", "$No")
      Return 
    EndIf
    If PSQ.PrepareForUninstall()
      Self.ShowMessage("$PSQ_UninstallDone", False, "$OK", "$Cancel")
    Else
      Self.ShowMessage("$PSQ_UninstallCannotStart", False, "$OK", "$Cancel")
    EndIf
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State RaceAppearanceInfo

  Function OnHighlightST()
    Self.SetInfoText("UBE 按实际种族皮肤模型识别，不因安装插件就影响普通角色。自动模式允许 Body Change 筛选的 UBE 预设；头发、眼睛仍检查种族列表。保留 UBE 身体、皮肤、原生附件和已穿服装，跳过未转换的 CBBE 服装、TRX 与淫纹。选择保留外观时也不改变身形。不切换种族、不修改 UBE 原文件。")
  EndFunction
EndState

;-- State -------------------------------------------
State RaceAppearancePolicy

  Function OnDefaultST()
    Self.OnMenuAcceptST(0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("UBE 按实际种族皮肤模型识别，不因安装插件就影响普通角色。自动模式允许 Body Change 筛选的 UBE 预设；头发、眼睛仍检查种族列表。保留 UBE 身体、皮肤、原生附件和已穿服装，跳过未转换的 CBBE 服装、TRX 与淫纹。选择保留外观时也不改变身形。不切换种族、不修改 UBE 原文件。")
  EndFunction

  Function OnMenuAcceptST(Int Index)
    If PSQ.IsHenshined || PSQ.IsHenshinchu
      Self.ShowMessage("请先退出魅魔形态，再修改种族外观策略。", False, "$Accept", "$Cancel")
      Return 
    EndIf
    If psqracecompatibility.SetMode(PSQ.PlayerRef, Index)
      PSQ.InvalidateTransformAppearanceCache()
      Self.ForcePageReset()
    EndIf
  EndFunction

  Function OnMenuOpenST()
    Self.SetMenuDialogOptions(Self.GetRaceAppearanceModeOptions())
    Self.SetMenuDialogStartIndex(psqracecompatibility.GetMode(PSQ.PlayerRef))
    Self.SetMenuDialogDefaultIndex(0)
  EndFunction
EndState

;-- State -------------------------------------------
State RacialTraitDrainMode

  Function OnDefaultST()
    Self.OnMenuAcceptST(1)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_RacialTraitDrainInfo")
  EndFunction

  Function OnMenuAcceptST(Int Mode)
    If Mode < 0 || Mode > 1
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 159, Mode, 0.0, False, False)
      PSQ.RacialTraitDrainMode = Mode
    EndIf
    Self.SetMenuOptionValueST(Self.GetRacialTraitDrainModeName(), False, "")
  EndFunction

  Function OnMenuOpenST()
    String[] Modes = new String[2]
    Modes[0] = "$PSQ_AttributeDrainOff"
    Modes[1] = "$PSQ_RacialTraitDrainRank"
    Self.SetMenuDialogOptions(Modes)
    Self.SetMenuDialogStartIndex(PSQ.RacialTraitDrainMode)
    Self.SetMenuDialogDefaultIndex(1)
  EndFunction
EndState

;-- State -------------------------------------------
State RankAnimationPreview

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_RankAnimationSuspendedInfo")
  EndFunction

  Function OnSelectST()
    Self.ShowMessage("$PSQ_RankAnimationSuspendedInfo", False, "$OK", "$Cancel")
  EndFunction
EndState

;-- State -------------------------------------------
State RankMagicCostReduction

  Function OnDefaultST()
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
  EndFunction

  Function OnHighlightST()
    ; Retired in B06. Preserve old return offsets.
    Return
  EndFunction

  Function OnSelectST()
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
  EndFunction
EndState

;-- State -------------------------------------------
State RankShoutBonusEnabled

  Function OnSelectST()
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
  EndFunction
EndState

;-- State -------------------------------------------
State RankSpeedBonusEnabled

  Function OnDefaultST()
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
  EndFunction

  Function OnHighlightST()
    ; Retired in B06. Preserve old return offsets.
    Return
  EndFunction

  Function OnSelectST()
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
    Return
  EndFunction
EndState

;-- State -------------------------------------------
State RecoverAppearance

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_AppearanceRecoveryInfo")
  EndFunction

  Function OnSelectST()
    If PSQ.RetryInterruptedAppearance()
      Self.ShowMessage("$PSQ_AppearanceRecoveryQueued", False, "$OK", "$Cancel")
    EndIf
  EndFunction
EndState

;-- State -------------------------------------------
State RefreshSenseDiagnostics

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_EnergySenseDiagnosticsInfo")
  EndFunction

  Function OnSelectST()
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State RegisterEFF

  Function OnSelectST()
    If !PSQ.IsIntegrationPluginLoaded("EFFCore.esm")
      Self.SetTextOptionValueST("$PSQ_CompatMissing", False, "")
      Return 
    EndIf
    Self.SetTextOptionValueST("$PSQ_Processing", False, "")
    PSQ.RegisterEFF()
    Self.SetTextOptionValueST("$PSQ_Completed", False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State RegisteriNeed

  Function OnSelectST()
    If !PSQ.IsIntegrationPluginLoaded("iNeed.esp")
      Self.SetTextOptionValueST("$PSQ_CompatMissing", False, "")
      Return 
    EndIf
    Self.SetTextOptionValueST("$PSQ_Processing", False, "")
    PSQ.RegisteriNeed()
    Self.SetTextOptionValueST("$PSQ_Completed", False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State ResetRankShoutBonus

  Function OnHighlightST()
    ; Retired in B06. Preserve old return offsets.
    Return
  EndFunction

  Function OnSelectST()
    ; Retired in B06. Preserve old return offsets.
    Return
    Return
  EndFunction
EndState

;-- State -------------------------------------------

;-- State -------------------------------------------
State SatiationBuffs

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_SuccubusBuffTextInfo")
  EndFunction
EndState

;-- State -------------------------------------------
State SetHairColor

  Function OnSelectST()
    If !PSQ.BeginAppearanceEdit()
      Return 
    EndIf
    Int MenuAppearanceOwner = PSQ.AppearanceOperationId
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    Int PendingAppearanceValue1 = PSQ.PlayerRef.GetLeveledActorBase().GetHairColor().GetColor()
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      Int Result = PSQAppearance.MenuColorCommit(PSQ, 1, PendingAppearanceValue1, MenuAppearanceOwner, PSQ.GetPSQLoadEpoch(), True)
      If Result != 0
        If Result > 0
        PSQ.SyncTransformHairColor(MenuAppearanceOwner, True)
        Self.SetColorOptionValueST(PSQ.PSQSuccubusHairColorInt, False, "PSQSuccubusHairColorInt")
        EndIf
        PSQ.EndAppearanceEdit(MenuAppearanceOwner)
        Return
      EndIf
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 115, PendingAppearanceValue1, 0.0, False, False)
      PSQ.PSQSuccubusHairColorInt = PendingAppearanceValue1
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    PSQ.SyncTransformHairColor(MenuAppearanceOwner, True)
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    Self.SetColorOptionValueST(PSQ.PSQSuccubusHairColorInt, False, "PSQSuccubusHairColorInt")
    PSQ.EndAppearanceEdit(MenuAppearanceOwner)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_SethairColorInfo")
  EndFunction
EndState

;-- State -------------------------------------------
State SetSkinColor

  Function OnSelectST()
    If !PSQ.BeginAppearanceEdit()
      Return 
    EndIf
    Int MenuAppearanceOwner = PSQ.AppearanceOperationId
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    Int PendingAppearanceValue1 = Game.GetTintMaskColor(6, 0)
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      Int Result = PSQAppearance.MenuColorCommit(PSQ, 5, PendingAppearanceValue1, MenuAppearanceOwner, PSQ.GetPSQLoadEpoch(), True)
      If Result != 0
        If Result > 0
        Self.SetSliderOptionValueST(PSQ.PSQSkinColorAlpha as Float, "{0}", False, "HenshinSkinColorfulness")
        Self.SetColorOptionValueST(PSQ.PSQSkinColor, False, "PSQSkinColor")
        EndIf
        PSQ.EndAppearanceEdit(MenuAppearanceOwner)
        Return
      EndIf
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 95, PendingAppearanceValue1, 0.0, False, False)
      PSQ.PSQSkinColor = PendingAppearanceValue1
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    Int PendingAppearanceValue2 = colorcomponent.GetAlpha(PSQ.PSQSkinColor)
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 94, PendingAppearanceValue2, 0.0, False, False)
      PSQ.PSQSkinColorAlpha = PendingAppearanceValue2
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    Self.SetSliderOptionValueST(PSQ.PSQSkinColorAlpha as Float, "{0}", False, "HenshinSkinColorfulness")
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    Self.SetColorOptionValueST(PSQ.PSQSkinColor, False, "PSQSkinColor")
    PSQ.EndAppearanceEdit(MenuAppearanceOwner)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_SetSkinColorInfo")
  EndFunction
EndState

;-- State -------------------------------------------
State SkillDrainMode

  Function OnDefaultST()
    Self.OnMenuAcceptST(2)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_SkillDrainModeInfo")
  EndFunction

  Function OnMenuAcceptST(Int Mode)
    If Mode >= 0 && Mode <= 2
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 163, Mode, 0.0, False, False)
        PSQ.SkillDrainMode = Mode
      EndIf
      Self.SetMenuOptionValueST(Self.GetSkillDrainModeName(Mode), False, "")
    EndIf
  EndFunction

  Function OnMenuOpenST()
    String[] Modes = new String[3]
    Modes[0] = "$PSQ_SkillDrainOff"
    Modes[1] = "$PSQ_SkillDrainFixed"
    Modes[2] = "$PSQ_SkillDrainRank"
    Self.SetMenuDialogOptions(Modes)
    Self.SetMenuDialogStartIndex(PSQ.SkillDrainMode)
    Self.SetMenuDialogDefaultIndex(2)
  EndFunction
EndState

;-- State -------------------------------------------
State SpellSwichNotice

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_SpellSwichNoticeInfo")
  EndFunction
EndState

;-- State -------------------------------------------
State StopEnergySenseNow

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_EnergySenseForceOffInfo")
  EndFunction

  Function OnSelectST()
    psqenergysenseruntime.Stop(Game.GetPlayer(), True, True)
  EndFunction
EndState

;-- State -------------------------------------------
State SuccubusEyeMaterial

  Function OnDefaultST()
    Self.OnMenuAcceptST(0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_SelectEyeMaterialInfo")
  EndFunction

  Function OnMenuAcceptST(Int i)
    If !PSQ.BeginAppearanceEdit()
      Return 
    EndIf
    Int MenuAppearanceOwner = PSQ.AppearanceOperationId
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    Self.ApplyPlayerEyeChoice(i, MenuAppearanceOwner, True)
    PSQ.EndAppearanceEdit(MenuAppearanceOwner)
  EndFunction

  Function OnMenuOpenST()
    Int Count = PSQ.GetSuccubusEyeMaterialCount()
    If Count < 0 || Count > 127
      Return 
    EndIf
    String[] Options = Utility.CreateStringArray(Count + 1, "")
    Options[0] = "$PSQ_EyeNoChange"
    Int i = 0
    While i < Count
      Options[i + 1] = PSQ.GetSuccubusEyeMaterialName(i + 1)
      If PSQ.GetExternalEyeTexture(i + 1, -1, False) == None
        Options[i + 1] = Options[i + 1] + "（缺少Tullius Eyes或对应材质）"
      EndIf
      i += 1
    EndWhile
    Int Selected = 0
    If PSQ.HenshinEyes
      Selected = PSQ.SuccubusEyeMaterialSelection
      If Selected < 1 || Selected > Count
        Selected = 1
      EndIf
    EndIf
    Self.SetMenuDialogOptions(Options)
    Self.SetMenuDialogStartIndex(Selected)
    Self.SetMenuDialogDefaultIndex(0)
  EndFunction
EndState

;-- State -------------------------------------------
State SuccubusTattooSelection

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_SelectSuccubusTattooInfo")
  EndFunction

  Function OnMenuAcceptST(Int i)
    If !PSQ.BeginAppearanceEdit()
      Return 
    EndIf
    Int MenuAppearanceOwner = PSQ.AppearanceOperationId
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    Self.ApplyPlayerTattooChoice(i, MenuAppearanceOwner, True)
    PSQ.EndAppearanceEdit(MenuAppearanceOwner)
  EndFunction

  Function OnMenuOpenST()
    Self.SetMenuDialogStartIndex(Self.GetSuccubusTattooSelection())
    Self.SetMenuDialogDefaultIndex(0)
    Self.SetMenuDialogOptions(Self.GetSuccubusTattooNames())
  EndFunction
EndState

;-- State -------------------------------------------
State SwitchWings

  Function OnDefaultST()
    Self.OnMenuAcceptST(0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_WingsSwitchInfo")
  EndFunction

  Function OnMenuOpenST()
    Self.OpenBodyMatchedWingMenu()
  EndFunction

  Function OnMenuAcceptST(Int i)
    If i > 0
      If !Self.IsOutfitMenuIdentityCurrent("PSQ_WingChoices") || i >= storageutil.IntListCount(Self, "PSQ_WingChoices")
        Self.ShowMessage("服装列表已变化，请重新打开菜单。", False, "$OK", "$Cancel")
        Return
      EndIf
      i = storageutil.IntListGet(Self, "PSQ_WingChoices", i)
    EndIf
    If !PSQ.BeginAppearanceEdit()
      Return 
    EndIf
    Int MenuAppearanceOwner = PSQ.AppearanceOperationId
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    Self.ApplyPlayerWingChoice(i, MenuAppearanceOwner, True)
    PSQ.EndAppearanceEdit(MenuAppearanceOwner)
  EndFunction
EndState

;-- State -------------------------------------------
State TattooGlowMode

  Function OnDefaultST()
    PSQ.SetTattooGlowMode(0)
    Self.ForcePageReset()
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_TattooGlowModeInfo")
  EndFunction

  Function OnMenuAcceptST(Int Index)
    If Index >= 0 && Index <= 2
      PSQ.SetTattooGlowMode(Index)
      Self.ForcePageReset()
    EndIf
  EndFunction

  Function OnMenuOpenST()
    String[] Options = new String[3]
    Options[0] = "$PSQ_GlowOff"
    Options[1] = "$PSQ_GlowOriginal"
    Options[2] = "$PSQ_GlowCustom"
    Self.SetMenuDialogOptions(Options)
    Self.SetMenuDialogStartIndex(PSQ.GetTattooGlowMode())
    Self.SetMenuDialogDefaultIndex(0)
  EndFunction
EndState

;-- State -------------------------------------------
State ThrallSkillsBack

  Function OnSelectST()
    ThrallSkillDetailSlot = -1
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State TulliusEyeMaterialsCheck
  Function OnSelectST()
    String Provider = "Tullius Eyes.esp"
    If !Self.CompatibilityPluginLoaded(Provider)
      Self.SetTextOptionValueST("$PSQ_CompatEyeProviderMissing", False, "")
      Return
    EndIf
    String Catalog = "PSQ/EyeMaterials"
    String[] Plugins = JsonUtil.StringListToArray(Catalog, "plugins")
    Int[] IDs = JsonUtil.IntListToArray(Catalog, "ids")
    Int Size = JsonUtil.StringListCount(Catalog, "names")
    If Size <= 0 || Plugins.Length != Size || IDs.Length != Size
      Self.SetTextOptionValueST("$PSQ_CompatEyeCatalogMissing", False, "")
      Return
    EndIf
    Self.SetTextOptionValueST("$PSQ_Processing", False, "")
    Int Found = 0
    Int Total = 0
    Int i = 0
    While i < Size
      If Plugins[i] == Provider
        Total += 1
        If IDs[i] > 0
          TextureSet Material = Game.GetFormFromFile(IDs[i], Provider) as TextureSet
          If Material && Material.GetNthTexturePath(0) != ""
            Found += 1
          EndIf
        EndIf
      EndIf
      i += 1
    EndWhile
    If Total > 0
      Self.SetTextOptionValueST(Found as String + "/" + Total as String, False, "")
    Else
      Self.SetTextOptionValueST("$PSQ_CompatEyeCatalogMissing", False, "")
    EndIf
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_CompatEyeCheckInfo")
  EndFunction
EndState

State SelectedOutfitTRI
  Function OnSelectST()
    Armor[] Parts = new Armor[3]
    Int Capacity = 0
    Int i = 0
    While i < Parts.Length
      If PSQ.IsTransformPartSelected(i)
        Parts[i] = PSQ.GetTransformPartArmor(i)
        If Parts[i]
          Capacity += Parts[i].GetNumArmorAddons()
        EndIf
      EndIf
      i += 1
    EndWhile
    Int Total = 0
    Int Found = 0
    If Capacity > 0
      String[] Paths = Utility.CreateStringArray(Capacity, "")
      i = 0
      While i < Parts.Length
        If Parts[i]
          Int j = Parts[i].GetNumArmorAddons()
          While j > 0
            j -= 1
            ArmorAddon Addon = Parts[i].GetNthArmorAddon(j)
            If Addon
              String Model = Addon.GetModelPath(False, True)
              Int Suffix = StringUtil.GetLength(Model) - 6
              If Suffix > 0 && (StringUtil.Substring(Model, Suffix) == "_1.nif" || StringUtil.Substring(Model, Suffix) == "_0.nif")
                String TRI = StringUtil.Substring(Model, 0, Suffix) + ".tri"
                If Paths.Find(TRI) == -1
                  Paths[Total] = TRI
                  Total += 1
                  If PSQAppearance.HasGameResource("Data/meshes/" + TRI)
                    Found += 1
                  EndIf
                EndIf
              EndIf
            EndIf
          EndWhile
        EndIf
        i += 1
      EndWhile
    EndIf
    If Total > 0
      Self.SetTextOptionValueST(Found as String + "/" + Total as String, False, "")
    Else
      Self.SetTextOptionValueST("$PSQ_CompatNoSelectedMesh", False, "")
    EndIf
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_CompatOutfitTRIInfo")
  EndFunction
EndState

State TransformCompatibilityInfo

  Function OnSelectST()
    Self.ShowMessage("$PSQ_CompatTransformNotesInfo", False, "$OK", "$Cancel")
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_CompatTransformNotesInfo")
  EndFunction
EndState

;-- State -------------------------------------------
State TransformHairMenu

  Function OnDefaultST()
    Self.OnMenuAcceptST(0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_TransformHairInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    If !PSQ.BeginAppearanceEdit()
      Return 
    EndIf
    Int MenuAppearanceOwner = PSQ.AppearanceOperationId
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
      Return 
    EndIf
    Self.ApplyPlayerHairChoice(Choice, MenuAppearanceOwner, True)
    PSQ.EndAppearanceEdit(MenuAppearanceOwner)
  EndFunction

  Function OnMenuOpenST()
    String[] Options = new String[5]
    Int i = 0
    While i < 5
      Options[i] = Self.GetTransformHairLabel(i)
      i += 1
    EndWhile
    Self.SetMenuDialogOptions(Options)
    Self.SetMenuDialogStartIndex(PSQ.SuccubusHairSelection)
    Self.SetMenuDialogDefaultIndex(0)
  EndFunction
EndState

;-- State -------------------------------------------
State TransformPart0

  Function OnDefaultST()
    Self.AcceptIndependentPartMenu(0, 0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_IndependentPartInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptIndependentPartMenu(0, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenIndependentPartMenu(0)
  EndFunction
EndState

;-- State -------------------------------------------
State TransformPart1

  Function OnDefaultST()
    Self.AcceptIndependentPartMenu(1, 0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_IndependentPartInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptIndependentPartMenu(1, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenIndependentPartMenu(1)
  EndFunction
EndState

;-- State -------------------------------------------
State TransformPart2

  Function OnDefaultST()
    Self.AcceptIndependentPartMenu(2, 0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_IndependentPartInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptIndependentPartMenu(2, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenIndependentPartMenu(2)
  EndFunction
EndState

;-- State -------------------------------------------
State TransformPart3

  Function OnDefaultST()
    Self.AcceptIndependentPartMenu(3, 0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_IndependentPartInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptIndependentPartMenu(3, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenIndependentPartMenu(3)
  EndFunction
EndState

;-- State -------------------------------------------
State TransformPart4

  Function OnDefaultST()
    Self.AcceptIndependentPartMenu(4, 0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_IndependentPartInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptIndependentPartMenu(4, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenIndependentPartMenu(4)
  EndFunction
EndState

;-- State -------------------------------------------
State UninstallInstructions

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_UninstallDone")
  EndFunction

  Function OnSelectST()
    Self.ShowMessage("$PSQ_UninstallDone", False, "$OK", "$Cancel")
  EndFunction
EndState

;-- State -------------------------------------------
State loversdrainmult

  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.loversdrainmult)
    Self.SetSliderDialogDefaultValue(2.0)
    Self.SetSliderDialogRange(1.0, 6.0)
    Self.SetSliderDialogInterval(0.100000001)
  EndFunction

  Function OnSliderAcceptST(Float value)
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 164, 0, value, False, False)
      PSQ.loversdrainmult = value
    EndIf
    Self.SetSliderOptionValueST(value, "{1}", False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State preservetattooglowcolor

  Function OnDefaultST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 149, 0, 0.0, True, False)
      PSQ.preservetattooglowcolor = True
    EndIf
    PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
    Self.SetToggleOptionValueST(True, False, "")
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_OriginalTattooGlowInfo")
  EndFunction

  Function OnSelectST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 149, 0, 0.0, False, True)
      PSQ.preservetattooglowcolor = !PSQ.preservetattooglowcolor
    EndIf
    If PSQ.preservetattooglowcolor
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 151, 0, 0.0, True, False)
        PSQ.EnableCustomTattooGlow = True
      EndIf
      Self.SetToggleOptionValueST(True, False, "EnableCustomTattooGlow")
    EndIf
    PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
    Self.SetToggleOptionValueST(PSQ.preservetattooglowcolor, False, "")
  EndFunction
EndState

;-- State -------------------------------------------
State thralleyes0

  Function OnDefaultST()
    Self.AcceptSuccubusThrallEyesMenu(0, 0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallEyesInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptSuccubusThrallEyesMenu(0, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenSuccubusThrallEyesMenu(0)
  EndFunction
EndState

;-- State -------------------------------------------
State thralleyes1

  Function OnDefaultST()
    Self.AcceptSuccubusThrallEyesMenu(1, 0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallEyesInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptSuccubusThrallEyesMenu(1, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenSuccubusThrallEyesMenu(1)
  EndFunction
EndState

;-- State -------------------------------------------
State thralleyes2

  Function OnDefaultST()
    Self.AcceptSuccubusThrallEyesMenu(2, 0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallEyesInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptSuccubusThrallEyesMenu(2, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenSuccubusThrallEyesMenu(2)
  EndFunction
EndState

;-- State -------------------------------------------
State thralleyes3

  Function OnDefaultST()
    Self.AcceptSuccubusThrallEyesMenu(3, 0)
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallEyesInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptSuccubusThrallEyesMenu(3, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenSuccubusThrallEyesMenu(3)
  EndFunction
EndState

;-- State -------------------------------------------
State thrallskilldetails0

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallSkillInfo")
  EndFunction

  Function OnSelectST()
    ThrallSkillDetailSlot = 0
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State thrallskilldetails1

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallSkillInfo")
  EndFunction

  Function OnSelectST()
    ThrallSkillDetailSlot = 1
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State thrallskilldetails2

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallSkillInfo")
  EndFunction

  Function OnSelectST()
    ThrallSkillDetailSlot = 2
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State thrallskilldetails3

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallSkillInfo")
  EndFunction

  Function OnSelectST()
    ThrallSkillDetailSlot = 3
    Self.ForcePageReset()
  EndFunction
EndState

;-- State -------------------------------------------
State thralltattoo0

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallTattooInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptSuccubusThrallTattooMenu(0, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenSuccubusThrallTattooMenu(0)
  EndFunction
EndState

;-- State -------------------------------------------
State thralltattoo1

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallTattooInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptSuccubusThrallTattooMenu(1, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenSuccubusThrallTattooMenu(1)
  EndFunction
EndState

;-- State -------------------------------------------
State thralltattoo2

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallTattooInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptSuccubusThrallTattooMenu(2, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenSuccubusThrallTattooMenu(2)
  EndFunction
EndState

;-- State -------------------------------------------
State thralltattoo3

  Function OnHighlightST()
    Self.SetInfoText("$PSQ_ThrallTattooInfo")
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    Self.AcceptSuccubusThrallTattooMenu(3, Choice)
  EndFunction

  Function OnMenuOpenST()
    Self.OpenSuccubusThrallTattooMenu(3)
  EndFunction
EndState

State FrameworkSwitchInfo
  Function OnSelectST()
    Self.ShowMessage("PSQ会在重启并读档后重新识别旧SexLab/P+与欲望接口。请先结束互动，在地面另存并备份，再更换框架。PSQ只清理自己的待结算记录；不能保证其他模组或旧存档可以任意互换框架。", False, "$PSQ_Accept", "$PSQ_Cancel")
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("更换框架需退出游戏后操作，不可同时叠加两套核心。旧存档先备份测试。")
  EndFunction
EndState



String Function GetEnergyBarFillDirectionName()
  If SEBU.EnergyBarFillDirection == "Left"
    Return "$PSQ_EnergyBarFillLeft"
  ElseIf SEBU.EnergyBarFillDirection == "Right"
    Return "$PSQ_EnergyBarFillRight"
  EndIf
  Return "$PSQ_EnergyBarFillBoth"
EndFunction

String Function GetEnergyBarDisplayName(Int Mode)
  If Mode == 2
    Return "$PSQ_EnergyBarAngular"
  ElseIf Mode == 1
    Return "$PSQ_EnergyBarClassic"
  EndIf
  Return "$PSQ_EnergyBarOff"
EndFunction

State EnergyBarDisplay
  Function OnHighlightST()
    Self.SetInfoText("$PSQ_EnergyBarDisplayInfo")
  EndFunction

  Function OnMenuOpenST()
    String[] Modes = new String[3]
    Modes[0] = "$PSQ_EnergyBarOff"
    Modes[1] = "$PSQ_EnergyBarClassic"
    Modes[2] = "$PSQ_EnergyBarAngular"
    Self.SetMenuDialogOptions(Modes)
    Self.SetMenuDialogStartIndex(SEBU.GetEnergyBarDisplayMode())
    Self.SetMenuDialogDefaultIndex(1)
  EndFunction

  Function OnMenuAcceptST(Int Mode)
    If Mode >= 0 && Mode <= 2
      SEBU.SetEnergyBarDisplayMode(Mode)
      Self.SetMenuOptionValueST(Self.GetEnergyBarDisplayName(SEBU.GetEnergyBarDisplayMode()), False, "")
    EndIf
  EndFunction

  Function OnDefaultST()
    Self.OnMenuAcceptST(1)
  EndFunction
EndState


State FastMode
  Function OnHighlightST()
    Self.SetInfoText("$PSQ_FastModeInfo")
  EndFunction
EndState


State OSYRNFlightInfo
  Function OnHighlightST()
    Self.SetInfoText("OSYRN使用自身的菜单与按键控制飞行；PSQ会让位飞行动作并保护悬浮和起降状态。OSYRN只支持Mage's Leap动画版，不支持Gravity重力版。检测到SmoothJump组件不代表能唯一判断版本，请核对安装包。更改飞行设置后可点击本页刷新，重新检测接口。")
  EndFunction
EndState

State ShinanoOutfitInfo
  Event OnHighlightST()
    SetInfoText("检测gui-SucubusSister Shinano.esp及适配资源。第六套沿用PSQ上衣组合、六部位独立选择与原槽位；原作目录不放补丁。旧PSQ第六套已移除；原作未启用或资源不完整时不可选择，旧保存配置临时使用默认服装。更新或停用原作后需重启游戏并读档。")
  EndEvent
EndState

State PSQSkinColor
  Function OnColorOpenST()
    Self.SetColorDialogStartColor(PSQ.PSQSkinColor)
    Self.SetColorDialogDefaultColor(PSQ.PSQSkinColor)
  EndFunction
  Function OnColorAcceptST(Int Color)
    PSQ.SaveAppearanceColor(0, Color)
    Self.SetColorOptionValueST(Color, False, "PSQSkinColor")
    Self.SetInfoText("肤色已保存。启用皮肤变色后，关闭菜单应用；变身进行中会等待安全时机。")
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("设置变身肤色。正常形态与变身形态均可保存；关闭菜单后刷新，不修改原肤色备份。")
  EndFunction
EndState

State PSQSuccubusHairColorInt
  Function OnColorOpenST()
    Self.SetColorDialogStartColor(PSQ.PSQSuccubusHairColorInt)
    Self.SetColorDialogDefaultColor(PSQ.PSQSuccubusHairColorInt)
  EndFunction
  Function OnColorAcceptST(Int Color)
    PSQ.SaveAppearanceColor(1, Color)
    Self.SetColorOptionValueST(Color, False, "PSQSuccubusHairColorInt")
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("设置变身发色。两种形态均可保存，启用发色变换后在关闭菜单时刷新。")
  EndFunction
EndState

State HenshinSkin
  Function OnSelectST()
    PSQ.SetAppearanceColorEnabled(0, !PSQ.HenshinSkin)
    Self.SetToggleOptionValueST(PSQ.HenshinSkin, False, "HenshinSkin")
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("启用变身肤色。关闭后在退出菜单时恢复备份的原肤色；不替换身体贴图。")
  EndFunction
EndState

State HenshinSkinColorfulness
  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.PSQSkinColorAlpha as Float)
    Self.SetSliderDialogDefaultValue(255.0)
    Self.SetSliderDialogRange(0.0, 255.0)
    Self.SetSliderDialogInterval(1.0)
  EndFunction
  Function OnSliderAcceptST(Float Value)
    PSQ.SaveAppearanceColor(2, Value as Int)
    Self.SetSliderOptionValueST(PSQ.PSQSkinColorAlpha as Float, "{0}", False, "HenshinSkinColorfulness")
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("肤色覆盖强度：0为透明，255为完整覆盖。关闭菜单后刷新。")
  EndFunction
EndState

Function AddTRXFutaSkinMenus()
  Self.AddMenuOptionST("PlayerSuccubusSchlong", "$PSQ_PlayerSuccubusSchlong", PSQ.GetTRXFutaLabel(True), 0)
  Self.AddMenuOptionST("HumanTRXFutaSkin", "普通形态扶她皮肤", PSQ.GetBCNGFutaSkinName(PSQ.GetBCNGFutaSetting(False)), 0)
  Self.AddMenuOptionST("SuccubusTRXFutaSkin", "魅魔形态扶她皮肤", PSQ.GetBCNGFutaSkinName(PSQ.GetBCNGFutaSetting(True)), 0)
  Self.AddTextOption("Body Change 扶她管理", PSQ.GetBCNGFutaStatus(), 1)
EndFunction

Function OpenTRXFutaSkinMenu()
  String Key = "PSQ_BCNGFutaMenu_" + Self.GetState()
  String[] IDs = PSQ.GetBCNGFutaSkinIDs()
  String[] Names = papyrusutil.StringArray(IDs.Length, "")
  Int Start = 0
  String Current = PSQ.GetBCNGFutaSetting(Self.GetState() == "SuccubusTRXFutaSkin")
  If Current == ""
    Current = "@follow"
  EndIf
  storageutil.StringListClear(Self, Key)
  storageutil.SetIntValue(Self, Key + "_Load", PSQ.GetBCNGFutaLoadEpoch())
  Int i = 0
  While i < IDs.Length
    storageutil.StringListAdd(Self, Key, IDs[i], True)
    Names[i] = PSQ.GetBCNGFutaSkinName(IDs[i])
    If IDs[i] == Current
      Start = i
    EndIf
    i += 1
  EndWhile
  Self.SetMenuDialogOptions(Names)
  Self.SetMenuDialogStartIndex(Start)
  Self.SetMenuDialogDefaultIndex(0)
EndFunction

Function AcceptTRXFutaSkinMenu(Int Index, Bool Transformed)
  String Key = "PSQ_BCNGFutaMenu_" + Self.GetState()
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Index = PSQAppearance.MenuListChoice(PSQ.PlayerRef, None, 0, 0, StorageUtil.GetIntValue(Self, Key + "_Load", -1), PSQ.GetBCNGFutaLoadEpoch(), Index, StorageUtil.StringListCount(Self, Key))
  EndIf
  If storageutil.GetIntValue(Self, Key + "_Load", -1) != PSQ.GetBCNGFutaLoadEpoch() || Index < 0 || Index >= storageutil.StringListCount(Self, Key)
    Self.ShowMessage("皮肤列表已失效，请重新打开列表。", False, "$OK", "$Cancel")
    Return
  EndIf
  String ID = storageutil.StringListGet(Self, Key, Index)
  PSQ.SetBCNGFutaSetting(Transformed, ID)
  Self.SetMenuOptionValueST(PSQ.GetBCNGFutaSkinName(PSQ.GetBCNGFutaSetting(Transformed)), False, "")
EndFunction

State HumanTRXFutaSkin
  Function OnMenuOpenST()
    Self.OpenTRXFutaSkinMenu()
  EndFunction
  Function OnMenuAcceptST(Int Index)
    Self.AcceptTRXFutaSkinMenu(Index, False)
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("普通形态的TRX皮肤，由Body Change应用。跟随Body Change保留其现有选择；TRX装备默认贴图使用原部件贴图。默认包仅供人类，兽族保留TRX种族贴图。")
  EndFunction
EndState

State SuccubusTRXFutaSkin
  Function OnMenuOpenST()
    Self.OpenTRXFutaSkinMenu()
  EndFunction
  Function OnMenuAcceptST(Int Index)
    Self.AcceptTRXFutaSkinMenu(Index, True)
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("魅魔形态的TRX皮肤，由Body Change应用。退出变身恢复普通形态设置；关闭扶她时恢复接管前选择。在BCNG界面主动换皮肤会优先保留，重选PSQ皮肤可重新接管。")
  EndFunction
EndState

Function DrawBodyFutaPage()
  Self.SetCursorFillMode(Self.TOP_TO_BOTTOM)
  Self.SetCursorPosition(0)
  Self.AddHeaderOption("$PSQ_BodyShapeChange", 0)
  Self.AddToggleOptionST("EnableHeightChangeSuccubus", "$PSQ_EnableHeightChangeSuccubus", PSQ.EnableHeightChangeSuccubus, 0)
  Self.AddSliderOptionST("SuccubusHeight", "$PSQ_SuccubusHeight", PSQ.SuccubusHeight, "{2}", 0)
  Self.AddToggleOptionST("EnableButtChangeSuccubus", "$PSQ_EnableButtChangeSuccubus", PSQ.EnableButtChangeSuccubus, 0)
  Self.AddSliderOptionST("SuccubusButt", "$PSQ_SuccubusButt", PSQ.SuccubusButt, "{2}", 0)
  Self.AddEmptyOption()
  Self.AddHeaderOption("FUTA：部件与皮肤", 0)
  Self.AddMenuOptionST("PlayerHumanSchlong", "$PSQ_PlayerHumanSchlong", PSQ.GetTRXFutaLabel(False), 0)
  Self.AddTRXFutaSkinMenus()
  Self.AddToggleOptionST("HenshinPenis", "变身时创建扶她部件", PSQ.HenshinPenis, 0)
  Self.AddToggleOptionST("AutoGenderSwitch", "$PSQ_AutoGenderSwitch", PSQ.AutoGenderSwitch, 0)
  Self.AddToggleOptionST("EnableFutanariPower", "$PSQ_EnableFutanariPower", PSQ.EnableFutanariPower, 0)
  Int Flags = 1
  If PSQ.GetAbilityManagementMode() == 2
    Flags = 0
  EndIf
  Self.AddHeaderOption("FUTA：法术与热键", 0)
  Self.AddToggleOptionST("CreatePenisSpellSelf", PSQ.CreatePenisSpellSelf.GetName(), PSQ.PlayerRef.HasSpell(PSQ.CreatePenisSpellSelf), Flags)
  Self.AddToggleOptionST("CreatePenisSpellOther", PSQ.CreatePenisSpellOther.GetName(), PSQ.PlayerRef.HasSpell(PSQ.CreatePenisSpellOther), Flags)
  Self.AddKeyMapOptionST("HotkeyCreatePenisSelf", "$PSQ_HotkeyCreatePenisSelf", PSQ.HotkeyCreatePenisSelf, 0)
  Self.AddKeyMapOptionST("HotkeyGenitalsNode", "$PSQ_HotkeyGenitalsNode", PSQ.HotkeyGenitalsNode, 0)
  Self.AddKeyMapOptionST("HotkeyScrotumNode", "$PSQ_HotkeyScrotumNode", PSQ.HotkeyScrotumNode, 0)
  Self.SetCursorPosition(1)
  Self.AddHeaderOption("FUTA：普通形态大小", 0)
  Self.AddSliderOptionST("TRXFutaHumanSize", "阴茎大小倍率", PSQ.GetTRXFutaSize(PSQ.PlayerRef, False, False), "{2} 倍", 0)
  Self.AddSliderOptionST("TRXFutaHumanScrotum", "阴囊大小倍率", PSQ.GetTRXFutaSize(PSQ.PlayerRef, True, False), "{2} 倍", 0)
  Self.AddHeaderOption("FUTA：魅魔形态大小", 0)
  Self.AddToggleOptionST("EnableGenitalsChangeSuccubus", "使用独立阴茎大小", PSQ.EnableGenitalsChangeSuccubus, 0)
  Self.AddSliderOptionST("SuccubusGenitals", "阴茎大小倍率", PSQ.GetTRXFutaSize(PSQ.PlayerRef, False, True), "{2} 倍", 0)
  Self.AddToggleOptionST("EnableScrotumChangeSuccubus", "使用独立阴囊大小", PSQ.EnableScrotumChangeSuccubus, 0)
  Self.AddSliderOptionST("SuccubusScrotum", "阴囊大小倍率", PSQ.GetTRXFutaSize(PSQ.PlayerRef, True, True), "{2} 倍", 0)
  Self.AddTextOption("未开启独立大小", "沿用普通形态倍率", 1)
  Self.AddHeaderOption("FUTA：当前NPC", 0)
  If SuccubusNPC != None && SuccubusNPC != PSQ.PlayerRef
    Self.AddTextOption("SexLab 当前目标", SuccubusNPC.GetLeveledActorBase().GetName(), 1)
    Self.AddToggleOptionST("NPCHenshinPenis", "NPC变身时创建扶她部件", storageutil.GetIntValue(SuccubusNPC, "PSQ_NPCTransformPenis", PSQ.HenshinPenis as Int) as Bool, 0)
    Self.AddSliderOptionST("NPCSuccubusGenitals", "NPC变身阴茎倍率", PSQ.GetTRXFutaSize(SuccubusNPC, False, True), "{2} 倍", 0)
    Self.AddSliderOptionST("NPCSuccubusScrotum", "NPC变身阴囊倍率", PSQ.GetTRXFutaSize(SuccubusNPC, True, True), "{2} 倍", 0)
  Else
    Self.AddTextOption("未选择NPC", "先在SexLab选择目标", 1)
  EndIf
EndFunction

State TRXFutaHumanSize
  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.GetTRXFutaSize(PSQ.PlayerRef, False, False))
    Self.SetSliderDialogDefaultValue(1.0)
    Self.SetSliderDialogRange(0.25, 3.0)
    Self.SetSliderDialogInterval(0.05)
  EndFunction
  Function OnSliderAcceptST(Float Value)
    PSQ.SetTRXFutaSize(False, False, Value)
    Self.SetSliderOptionValueST(PSQ.GetTRXFutaSize(PSQ.PlayerRef, False, False), "{2} 倍", False, "")
  EndFunction
  Function OnDefaultST()
    Self.OnSliderAcceptST(1.0)
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("TRX骨骼大小倍率，范围0.25～3倍。1倍不额外放大，保留SOS等模组的缩放。确认后关闭菜单刷新；调整魅魔倍率会开启对应独立大小。只修改PSQ自己的缩放层。")
  EndFunction
EndState

State TRXFutaHumanScrotum
  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.GetTRXFutaSize(PSQ.PlayerRef, True, False))
    Self.SetSliderDialogDefaultValue(1.0)
    Self.SetSliderDialogRange(0.25, 3.0)
    Self.SetSliderDialogInterval(0.05)
  EndFunction
  Function OnSliderAcceptST(Float Value)
    PSQ.SetTRXFutaSize(False, True, Value)
    Self.SetSliderOptionValueST(PSQ.GetTRXFutaSize(PSQ.PlayerRef, True, False), "{2} 倍", False, "")
  EndFunction
  Function OnDefaultST()
    Self.OnSliderAcceptST(1.0)
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("TRX骨骼大小倍率，范围0.25～3倍。1倍不额外放大，保留SOS等模组的缩放。确认后关闭菜单刷新；调整魅魔倍率会开启对应独立大小。只修改PSQ自己的缩放层。")
  EndFunction
EndState

State SuccubusGenitals
  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.GetTRXFutaSize(PSQ.PlayerRef, False, True))
    Self.SetSliderDialogDefaultValue(1.0)
    Self.SetSliderDialogRange(0.25, 3.0)
    Self.SetSliderDialogInterval(0.05)
  EndFunction
  Function OnSliderAcceptST(Float Value)
    PSQ.SetTRXFutaSize(True, False, Value)
    Self.SetSliderOptionValueST(PSQ.GetTRXFutaSize(PSQ.PlayerRef, False, True), "{2} 倍", False, "")
  EndFunction
  Function OnDefaultST()
    Self.OnSliderAcceptST(1.0)
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("TRX骨骼大小倍率，范围0.25～3倍。1倍不额外放大，保留SOS等模组的缩放。确认后关闭菜单刷新；调整魅魔倍率会开启对应独立大小。只修改PSQ自己的缩放层。")
  EndFunction
EndState

State SuccubusScrotum
  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.GetTRXFutaSize(PSQ.PlayerRef, True, True))
    Self.SetSliderDialogDefaultValue(1.0)
    Self.SetSliderDialogRange(0.25, 3.0)
    Self.SetSliderDialogInterval(0.05)
  EndFunction
  Function OnSliderAcceptST(Float Value)
    PSQ.SetTRXFutaSize(True, True, Value)
    Self.SetSliderOptionValueST(PSQ.GetTRXFutaSize(PSQ.PlayerRef, True, True), "{2} 倍", False, "")
  EndFunction
  Function OnDefaultST()
    Self.OnSliderAcceptST(1.0)
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("TRX骨骼大小倍率，范围0.25～3倍。1倍不额外放大，保留SOS等模组的缩放。确认后关闭菜单刷新；调整魅魔倍率会开启对应独立大小。只修改PSQ自己的缩放层。")
  EndFunction
EndState

State NPCSuccubusGenitals
  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.GetTRXFutaSize(SuccubusNPC, False, True))
    Self.SetSliderDialogDefaultValue(1.0)
    Self.SetSliderDialogRange(0.25, 3.0)
    Self.SetSliderDialogInterval(0.05)
  EndFunction
  Function OnSliderAcceptST(Float Value)
    PSQ.SetTRXNPCFutaSize(SuccubusNPC, False, Value)
    Self.SetSliderOptionValueST(PSQ.GetTRXFutaSize(SuccubusNPC, False, True), "{2} 倍", False, "")
  EndFunction
  Function OnDefaultST()
    Self.OnSliderAcceptST(1.0)
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("TRX骨骼大小倍率，范围0.25～3倍。1倍不额外放大，保留SOS等模组的缩放。确认后关闭菜单刷新；调整魅魔倍率会开启对应独立大小。只修改PSQ自己的缩放层。")
  EndFunction
EndState

State NPCSuccubusScrotum
  Function OnSliderOpenST()
    Self.SetSliderDialogStartValue(PSQ.GetTRXFutaSize(SuccubusNPC, True, True))
    Self.SetSliderDialogDefaultValue(1.0)
    Self.SetSliderDialogRange(0.25, 3.0)
    Self.SetSliderDialogInterval(0.05)
  EndFunction
  Function OnSliderAcceptST(Float Value)
    PSQ.SetTRXNPCFutaSize(SuccubusNPC, True, Value)
    Self.SetSliderOptionValueST(PSQ.GetTRXFutaSize(SuccubusNPC, True, True), "{2} 倍", False, "")
  EndFunction
  Function OnDefaultST()
    Self.OnSliderAcceptST(1.0)
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("TRX骨骼大小倍率，范围0.25～3倍。1倍不额外放大，保留SOS等模组的缩放。确认后关闭菜单刷新；调整魅魔倍率会开启对应独立大小。只修改PSQ自己的缩放层。")
  EndFunction
EndState

State EnableGenitalsChangeSuccubus
  Function OnSelectST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 54, 0, 0.0, False, True)
      PSQ.EnableGenitalsChangeSuccubus = !PSQ.EnableGenitalsChangeSuccubus
    EndIf
    PSQ.QueueTRXFutaSize(PSQ.PlayerRef)
    Self.ForcePageReset()
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("开启后使用魅魔形态独立大小，关闭后沿用普通形态大小。已穿戴TRX部件时，关闭菜单后立即刷新。")
  EndFunction
EndState

State EnableScrotumChangeSuccubus
  Function OnSelectST()
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 55, 0, 0.0, False, True)
      PSQ.EnableScrotumChangeSuccubus = !PSQ.EnableScrotumChangeSuccubus
    EndIf
    PSQ.QueueTRXFutaSize(PSQ.PlayerRef)
    Self.ForcePageReset()
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("开启后使用魅魔形态独立大小，关闭后沿用普通形态大小。已穿戴TRX部件时，关闭菜单后立即刷新。")
  EndFunction
EndState

Function AddTransformSkinControls()
  Int Flags = 1
  If PSQ.HasBCNGSkinAPI()
    Flags = 0
  EndIf
  Self.AddMenuOptionST("BCNGTransformSkin", "变身皮肤", PSQ.GetBCNGTransformSkinName(), Flags)
  Self.AddToggleOptionST("HenshinSkin", "$PSQ_EnableHenshinSkin", PSQ.HenshinSkin, 0)
  Int HideFlags = 1
  If PSQ.HasPSQAppearanceAPI()
    HideFlags = 0
  EndIf
  Self.AddToggleOptionST("HideOriginalAccessories", "隐藏原有附加装备", PSQ.GetOriginalEquipmentHideEnabled(), HideFlags)
EndFunction

State BCNGTransformSkin
  Function OnMenuOpenST()
    If !PSQ.HasBCNGSkinAPI()
      Return
    EndIf
    String[] IDs = BCNGPSQBridge.GetSkinIds(PSQ.PlayerRef)
    Int Count = IDs.Length
    Int SkinPageCount = (Count + 119) / 120
    If SkinPageCount < 1
      SkinPageCount = 1
    EndIf
    Int SkinPage = storageutil.GetIntValue(Self, "PSQ_SkinMenuPage", 0)
    If SkinPage < 0 || SkinPage >= SkinPageCount
      SkinPage = 0
    EndIf
    storageutil.SetIntValue(Self, "PSQ_SkinMenuPage", SkinPage)
    storageutil.SetIntValue(Self, "PSQ_SkinMenuPages", SkinPageCount)
    storageutil.SetIntValue(Self, "PSQ_SkinMenuEpoch", PSQ.GetBCNGFutaLoadEpoch())
    storageutil.SetFormValue(Self, "PSQ_SkinMenuRace", PSQ.PlayerRef.GetRace())
    storageutil.StringListClear(Self, "PSQ_SkinMenuIDs")
    Int Offset = SkinPage * 120
    Int Visible = Count - Offset
    If Visible > 120
      Visible = 120
    EndIf
    String[] Options = papyrusutil.StringArray(Visible + 3, "")
    Options[0] = "上一页"
    Options[1] = "下一页"
    Options[2] = "保留当前皮肤"
    Int i = 0
    Int Selected = 2
    String Current = storageutil.GetStringValue(PSQ, "PSQ_BCNGTransformSkin", "")
    While i < Visible
      String ID = IDs[Offset + i]
      storageutil.StringListAdd(Self, "PSQ_SkinMenuIDs", ID, True)
      Options[i + 3] = BCNGPSQBridge.GetSkinName(ID)
      If ID == Current
        Selected = i + 3
      EndIf
      i += 1
    EndWhile
    Self.SetMenuDialogOptions(Options)
    Self.SetMenuDialogStartIndex(Selected)
    Self.SetMenuDialogDefaultIndex(2)
  EndFunction

  Function OnMenuAcceptST(Int Choice)
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      Race Cached = storageutil.GetFormValue(Self, "PSQ_SkinMenuRace", None) as Race
      If !Cached || PSQAppearance.MenuListChoice(PSQ.PlayerRef, Cached, 0, 0, StorageUtil.GetIntValue(Self, "PSQ_SkinMenuEpoch", -1), PSQ.GetBCNGFutaLoadEpoch(), Choice, StorageUtil.StringListCount(Self, "PSQ_SkinMenuIDs") + 3) < 0
        Return
      EndIf
    EndIf
    If !PSQ.HasBCNGSkinAPI() || storageutil.GetIntValue(Self, "PSQ_SkinMenuEpoch", -1) != PSQ.GetBCNGFutaLoadEpoch() || storageutil.GetFormValue(Self, "PSQ_SkinMenuRace", None) != PSQ.PlayerRef.GetRace()
      Return
    EndIf
    If Choice == 0 || Choice == 1
      Int SkinPageCount = storageutil.GetIntValue(Self, "PSQ_SkinMenuPages", 1)
      Int SkinPage = storageutil.GetIntValue(Self, "PSQ_SkinMenuPage", 0)
      If Choice == 0
        SkinPage = (SkinPage + SkinPageCount - 1) % SkinPageCount
      Else
        SkinPage = (SkinPage + 1) % SkinPageCount
      EndIf
      storageutil.SetIntValue(Self, "PSQ_SkinMenuPage", SkinPage)
      Debug.Notification("皮肤列表页码已切换，再次打开选择器查看。")
      Return
    EndIf
    String ID = ""
    If Choice >= 3 && Choice < storageutil.StringListCount(Self, "PSQ_SkinMenuIDs") + 3
      ID = storageutil.StringListGet(Self, "PSQ_SkinMenuIDs", Choice - 3)
    ElseIf Choice != 2
      Return
    EndIf
    If PSQ.SetBCNGTransformSkin(ID)
      Self.SetMenuOptionValueST(PSQ.GetBCNGTransformSkinName(), False, "")
    EndIf
  EndFunction

  Function OnDefaultST()
    PSQ.SetBCNGTransformSkin("")
    Self.SetMenuOptionValueST(PSQ.GetBCNGTransformSkinName(), False, "")
  EndFunction

  Function OnHighlightST()
    Self.SetInfoText("由 Body Change NG 1.3.8 与对应PSQ接口补丁提供皮肤目录，按实际性别、种族和身体图集筛选。变身时切换，退出恢复；保留当前皮肤表示不额外切换。期间在Body Change手动选择另一皮肤时优先保留该选择。不会转换CBBE/UBE贴图。更新Body Change后需匹配的新补丁，缺少独立本体时不可用。")
  EndFunction
EndState

State HideOriginalAccessories
  Function OnSelectST()
    PSQ.SetOriginalEquipmentHideEnabled(!PSQ.GetOriginalEquipmentHideEnabled())
    Self.SetToggleOptionValueST(PSQ.GetOriginalEquipmentHideEnabled(), False, "")
  EndFunction
  Function OnDefaultST()
    PSQ.SetOriginalEquipmentHideEnabled(True)
    Self.SetToggleOptionValueST(True, False, "")
  EndFunction
  Function OnHighlightST()
    Self.SetInfoText("变身时隐藏仍穿着的原有附加装备，保留其护甲、附魔及其他装备效果；不移入储物空间。与变身衣服冲突的槽位仍正常替换，帽子和包含身体的模型保留卸装规则。退出恢复可见，读档和模型重建后重新检查。关闭会立即恢复可见，之后变身使用原卸下方式。隐藏不保证停止物理运算或提高帧率；缺少PSQ外观组件时回退原流程。")
  EndFunction
EndState


Function SaveOutfitMenuIdentity(String Key)
  storageutil.SetFormValue(Self, Key + "Race", PSQ.PlayerRef.GetRace())
  storageutil.SetIntValue(Self, Key + "UBE", psqracecompatibility.IsUBEActor(PSQ.PlayerRef) as Int)
EndFunction

Bool Function IsOutfitMenuIdentityCurrent(String Key)
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Race Cached = storageutil.GetFormValue(Self, Key + "Race", None) as Race
    If !Cached
      Return False
    EndIf
    Return PSQAppearance.MenuListChoice(PSQ.PlayerRef, Cached, StorageUtil.GetIntValue(Self, Key + "UBE", -1), psqracecompatibility.IsUBEActor(PSQ.PlayerRef) as Int, 0, 0, 0, 1) == 0
  EndIf
  Return storageutil.GetFormValue(Self, Key + "Race", None) == PSQ.PlayerRef.GetRace() && storageutil.GetIntValue(Self, Key + "UBE", -1) == (psqracecompatibility.IsUBEActor(PSQ.PlayerRef) as Int)
EndFunction

Function OpenBodyMatchedWingMenu()
  String Key = "PSQ_WingChoices"
  storageutil.IntListClear(Self, Key)
  storageutil.IntListAdd(Self, Key, 0, True)
  Self.SaveOutfitMenuIdentity(Key)
  Armor[] Wings = Self.GetPlayerWingChoices(True)
  Int i = 0
  While i < Wings.Length
    If Wings[i] != None && (i >= 8 || PSQ.CanUseTransformOutfitChoice(5, i + 1))
      storageutil.IntListAdd(Self, Key, i + 1, True)
    EndIf
    i += 1
  EndWhile
  Int[] AWUIds
  String[] AWUNames
  If PSQ.IsIntegrationPluginLoaded("Animated Wings Ultimate.esp")
    AWUIds = JsonUtil.IntListToArray("PSQ/AWUWings", "ids")
    AWUNames = JsonUtil.StringListToArray("PSQ/AWUWings", "names")
    Int Total = AWUIds.Length
    i = 0
    While i < Total
      Int ID = AWUIds[i]
      If Game.GetFormFromFile(ID, "Animated Wings Ultimate.esp") as Spell
        storageutil.IntListAdd(Self, Key, -ID, True)
      EndIf
      i += 1
    EndWhile
  EndIf
  Int Count = storageutil.IntListCount(Self, Key)
  String[] Options = PapyrusUtil.StringArray(Count, "")
  Options[0] = "$PSQ_WingsSwitchOff"
  Int Start = 0
  i = 1
  While i < Count
    Int Raw = storageutil.IntListGet(Self, Key, i)
    If Raw < 0
      Options[i] = "AWU · " + AWUNames[AWUIds.Find(-Raw)]
      If PSQ.HenshinWings && PSQ.AWUWingID == -Raw
        Start = i
      EndIf
    ElseIf Raw <= 8
      Options[i] = Self.GetOutfitWingLabel(Raw)
    Else
      Options[i] = Wings[Raw - 1].GetName()
    EndIf
    If Raw > 0 && PSQ.HenshinWings && Wings[Raw - 1] == PSQ.GetTransformPartArmor(5)
      Start = i
    EndIf
    i += 1
  EndWhile
  Self.SetMenuDialogOptions(Options)
  Self.SetMenuDialogStartIndex(Start)
  Self.SetMenuDialogDefaultIndex(0)
EndFunction

Function Panel57_ApplyPlayerHumanSchlongChoice(Int request47, Int i, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return
  EndIf
  Actor subject = Game.GetPlayer()
  If PSQRaceCompatibility.IsUBEActor(subject)
    Return
  EndIf
  If i == 3
    StorageUtil.SetIntValue(subject, "PSQ_B06_TRX_HumanOff", 1)
    If PSQ.IsHenshined == False && StorageUtil.GetIntValue(subject, "PSQ_HasPenis", 0) == 1 && StorageUtil.GetFormValue(subject, "PSQ_TRXFutaItem", None)
      PSQ.RemoveTRXFuta(subject, True)
    EndIf
    Return
  EndIf
  Armor Choice = PSQ.GetTRXFutaChoice(i)
  If Choice == None
    PSQPanel47.Message(request47, "未检测到对应 TRX 装备或模型，请启用 TRX 并完成 BodySlide 构建。")
    Return
  EndIf
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Int Result = PSQAppearance.MenuChoiceCommit(PSQ, Owner, PSQ.GetPSQLoadEpoch(), RequireBusy, 3, i, 2, Choice, False)
    If Result != 0
      If Result > 0
        StorageUtil.SetIntValue(subject, "PSQ_B06_TRX_HumanOff", 0)
      EndIf
      Return
    EndIf
  EndIf
  PSQ.PlayerHumanSchlong = Choice
  StorageUtil.SetIntValue(subject, "PSQ_B06_TRX_HumanOff", 0)
EndFunction

Function Panel57_PlayerHumanSchlong_OnMenuOpenST(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    String[] Options
    If PSQRaceCompatibility.IsUBEActor(Game.GetPlayer())
      Options = new String[1]
      Options[0] = "UBE 原生部件"
    Else
      Options = new String[4]
      Options[0] = "TRX 普通"
    Options[1] = "TRX 轻甲"
    Options[2] = "TRX 重甲"
      Options[3] = "$PSQ_WingsSwitchOff"
    EndIf
    PSQPanel47.Choices(request47, Options)
    PSQPanel47.DialogInt(request47, "start", 0)
    PSQPanel47.DialogInt(request47, "default", 0)
  EndFunction

Function Panel57_PlayerHumanSchlong_OnMenuAcceptST(Int request47, Int i)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If !PSQ.BeginAppearanceEdit()
      Return
    EndIf
    Int Owner = PSQ.AppearanceOperationId
    Self.Panel57_ApplyPlayerHumanSchlongChoice(request47, i, Owner, True)
    PSQ.EndAppearanceEdit(Owner)
  EndFunction

Function Panel57_PlayerHumanSchlong_OnHighlightST(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    PSQPanel47.Info(request47, "引用独立 TRX 的普通、轻甲或重甲装备及其种族贴图。不再使用 PSQ 自带模型／贴图；选择后在下次创建或变身时穿戴。")
  EndFunction

Function Panel57_ApplyPlayerSuccubusSchlongChoice(Int request47, Int i, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
  If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
    Return
  EndIf
  Actor subject = Game.GetPlayer()
  If PSQRaceCompatibility.IsUBEActor(subject)
    Return
  EndIf
  If i == 3
    StorageUtil.SetIntValue(subject, "PSQ_B06_TRX_SuccubusOff", 1)
    If PSQ.IsHenshined == True && StorageUtil.GetIntValue(subject, "PSQ_HasPenis", 0) == 1 && StorageUtil.GetFormValue(subject, "PSQ_TRXFutaItem", None)
      PSQ.RemoveTRXFuta(subject, True)
    EndIf
    Return
  EndIf
  Armor Choice = PSQ.GetTRXFutaChoice(i)
  If Choice == None
    PSQPanel47.Message(request47, "未检测到对应 TRX 装备或模型，请启用 TRX 并完成 BodySlide 构建。")
    Return
  EndIf
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
    Int Result = PSQAppearance.MenuChoiceCommit(PSQ, Owner, PSQ.GetPSQLoadEpoch(), RequireBusy, 4, i, 2, Choice, False)
    If Result != 0
      If Result > 0
        StorageUtil.SetIntValue(subject, "PSQ_B06_TRX_SuccubusOff", 0)
      EndIf
      Return
    EndIf
  EndIf
  PSQ.PlayerSuccubusSchlong = Choice
  StorageUtil.SetIntValue(subject, "PSQ_B06_TRX_SuccubusOff", 0)
EndFunction

Function Panel57_PlayerSuccubusSchlong_OnMenuOpenST(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    String[] Options
    If PSQRaceCompatibility.IsUBEActor(Game.GetPlayer())
      Options = new String[1]
      Options[0] = "UBE 原生部件"
    Else
      Options = new String[4]
      Options[0] = "TRX 普通"
    Options[1] = "TRX 轻甲"
    Options[2] = "TRX 重甲"
      Options[3] = "$PSQ_WingsSwitchOff"
    EndIf
    PSQPanel47.Choices(request47, Options)
    PSQPanel47.DialogInt(request47, "start", 0)
    PSQPanel47.DialogInt(request47, "default", 0)
  EndFunction

Function Panel57_PlayerSuccubusSchlong_OnMenuAcceptST(Int request47, Int i)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If !PSQ.BeginAppearanceEdit()
      Return
    EndIf
    Int Owner = PSQ.AppearanceOperationId
    Self.Panel57_ApplyPlayerSuccubusSchlongChoice(request47, i, Owner, True)
    PSQ.EndAppearanceEdit(Owner)
  EndFunction

Function Panel57_PlayerSuccubusSchlong_OnHighlightST(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    PSQPanel47.Info(request47, "引用独立 TRX 的普通、轻甲或重甲装备及其种族贴图。不再使用 PSQ 自带模型／贴图；选择后在下次创建或变身时穿戴。")
  EndFunction

; Read optional provider labels through the same menu API used by MCM.
; The native commit takes one snapshot and never exposes a partially built page.
Function Panel50_Transform(Int ticket)
    If !PSQPanel47.Valid(ticket)
        Return
    EndIf
    String[] labels = new String[10]
    labels[0] = GetTransformBodySelectionName()
    labels[1] = PSQ.GetBCNGTransformSkinName()
    labels[2] = GetSelectedEyeMaterialMenuName()
    labels[3] = GetPlayerWingSelectionLabel()
    Int i = 0
    While i < 5
        labels[4 + i] = GetIndependentPartLabel(i)
        i += 1
    EndWhile
    labels[9] = GetTransformHairLabel(PSQ.SuccubusHairSelection)
    Int[] modes = new Int[7]
    modes[0] = PSQ.HasBCNGSkinAPI() as Int
    modes[1] = PSQ.HasPSQAppearanceAPI() as Int
    modes[2] = PSQ.GetOriginalEquipmentHideEnabled() as Int
    modes[3] = PSQ.GetContinuousOptionEnabled(10) as Int
    modes[4] = GetContinuousOptionsFlags()
    modes[5] = PSQ.GetTransformBuffMode()
    Float[] amounts = new Float[6]
    i = 0
    While i < 4
        amounts[i] = PSQ.GetTransformBuffRate(i)
        i += 1
    EndWhile
    amounts[4] = PSQ.GetTransformArmorPerRank()
    amounts[5] = PSQ.GetTransformArmorBonus()
    If !PSQPanel50.Transform(ticket, PSQ, labels, amounts, modes) && PSQPanel47.Valid(ticket)
        Panel47_OnPageReset(ticket)
    EndIf
EndFunction

Function Panel50_Drain(Int ticket)
    If !PSQPanel50.Drain(ticket, PSQ) && PSQPanel47.Valid(ticket)
        Panel48_OnPageReset(ticket)
    EndIf
EndFunction

Function Panel50_Thralls(Int ticket)
    If !PSQPanel47.Valid(ticket)
        Return
    EndIf
    Int detailSlot = ThrallSkillDetailSlot
    If detailSlot >= 0
        Actor selected = PSQ.GetSuccubusThrall(detailSlot)
        If selected
            String[] skills = PSQ.GetThrallSkillNames()
            String[] names = Utility.CreateStringArray(skills.Length)
            Int k = 0
            While k < skills.Length
                names[k] = PSQ.GetDrainedSkillName(skills[k])
                k += 1
            EndWhile
            If !PSQPanel50.Detail(ticket, detailSlot, selected, skills, names) && PSQPanel47.Valid(ticket)
                Panel48_DrawSuccubusThrallPage(ticket)
            EndIf
            Return
        EndIf
        ThrallSkillDetailSlot = -1
    EndIf
    PSQ.SyncManagedAbilities()
    Actor[] members = new Actor[4]
    String[] tattoo = new String[4]
    String[] eyes = new String[4]
    Float[] joined = new Float[4]
    Int[] settings = new Int[4]
    settings[0] = PSQ.GetSuccubusThrallCount()
    settings[1] = PSQ.GetSuccubusThrallCapacity()
    If settings[0] > 0
        settings[2] = PSQ.HasNiOverrideRuntime() as Int
        settings[3] = PSQ.CanUseSuccubusThrallEyes() as Int
    EndIf
    String[] tattooNames = GetSuccubusTattooNames()
    Int i = 0
    While i < 4
        Actor subject = PSQ.GetSuccubusThrall(i)
        members[i] = subject
        If subject
            Int choice = PSQ.GetSuccubusThrallTattooSelection(subject)
            tattoo[i] = "$PSQ_ThrallTattooChoose"
            If choice >= 1 && choice < tattooNames.Length
                tattoo[i] = tattooNames[choice]
            EndIf
            eyes[i] = PSQ.GetSuccubusEyeMaterialName(PSQ.GetSuccubusThrallEyeSelection(subject))
            joined[i] = StorageUtil.GetFloatValue(subject, "PSQ_ThrallJoinedDay", 0.0)
        EndIf
        i += 1
    EndWhile
    If !PSQPanel50.Thralls(ticket, PSQ, members, tattoo, eyes, joined, settings) && PSQPanel47.Valid(ticket)
        Panel48_DrawSuccubusThrallPage(ticket)
    EndIf
EndFunction

Function Panel51_Transform(Int ticket)
    If !PSQPanel47.Valid(ticket)
        Return
    EndIf
    Bool skinAvailable = PSQ.HasBCNGSkinAPI()
    String skinID = StorageUtil.GetStringValue(PSQ, "PSQ_BCNGTransformSkin", "")
    String skinLabel = "保留当前皮肤"
    If skinID != ""
        skinLabel = ""
        If skinAvailable
            skinLabel = BCNGPSQBridge.GetSkinName(skinID)
        EndIf
        If skinLabel == ""
            skinLabel = "已选皮肤暂不可用"
        EndIf
    EndIf
    Bool hideAccessories = StorageUtil.GetIntValue(PSQ, "PSQ_HideOriginalAccessories", 1) == 1
    String awuLabel = ""
    If PSQ.HenshinWings
        Int wingID = PSQ.AWUWingID
        If wingID > 0
            awuLabel = PSQ.GetAWUWingName(wingID)
        EndIf
    EndIf
    String eyeLabel = ""
    If PSQ.HenshinEyes
        Int eyeIndex = PSQ.SuccubusEyeMaterialSelection - 1
        If eyeIndex >= 0 && eyeIndex < JsonUtil.StringListCount("PSQ/EyeMaterials", "displaynames")
            eyeLabel = JsonUtil.StringListGet("PSQ/EyeMaterials", "displaynames", eyeIndex)
        EndIf
    EndIf
    If PSQPanel47.Valid(ticket)
        If !PSQPanel51.Transform(ticket, PSQ, skinLabel, skinAvailable, hideAccessories, awuLabel, eyeLabel) && PSQPanel47.Valid(ticket)
            Panel50_Transform(ticket)
        EndIf
    EndIf
EndFunction

Function panel47_acceptindependentpartmenu(Int request47, Int Part, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Choice > 0
      String Key = "PSQ_PartChoice" + Part
      If !Self.IsOutfitMenuIdentityCurrent(Key) || Choice >= storageutil.IntListCount(Self, Key)
        PSQPanel47.Message(request47, "服装列表已变化，请重新打开菜单。")
        Return
      EndIf
      Choice = storageutil.IntListGet(Self, Key, Choice)
    EndIf
    If Choice < 0 || !PSQ.SetIndependentTransformPart(Part, Choice)
      PSQPanel47.Message(request47, "$PSQ_OutfitUnavailable")
      Return
    EndIf
EndFunction

Function panel47_addtransformskincontrols(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Int Flags = 1
    If PSQ.HasBCNGSkinAPI()
      Flags = 0
    EndIf
    PSQPanel47.TextRow(request47, "BCNGTransformSkin", "变身皮肤", PSQ.GetBCNGTransformSkinName(), Flags, "menu")
    Self.Panel47_AddTransformSkinControls(request47)
    Int HideFlags = 1
    If PSQ.HasPSQAppearanceAPI()
      HideFlags = 0
    EndIf
    PSQPanel47.ToggleRow(request47, "HideOriginalAccessories", "隐藏原有附加装备", PSQ.GetOriginalEquipmentHideEnabled(), HideFlags)
EndFunction

Function panel47_applyplayereyechoice(Int request47, Int i, Int Owner, Bool RequireBusy)
    panel47_PSQ44_applyplayereyechoice(request47, i, Owner, RequireBusy)
EndFunction

Function panel47_PSQ44_applyplayereyechoice(Int request47, Int i, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Owner < 0
      Owner = PSQ.AppearanceOperationId
      RequireBusy = PSQ.AppearanceEditBusy
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      Int Epoch = PSQ.GetPSQLoadEpoch()
      Int Count = PSQ.GetSuccubusEyeMaterialCount()
      TextureSet Resource
      Bool Applied = False
      If i > 0 && i <= Count
        Resource = PSQ.GetExternalEyeTexture(i, Owner, RequireBusy)
        If Resource && PSQ.SuccubusEyeMaterialSelection == i
          Applied = PSQ.IsSelectedEyeMaterialApplied()
        EndIf
      EndIf
      Int Result = PSQAppearance.MenuChoiceCommit(PSQ, Owner, Epoch, RequireBusy, 0, i, Count, Resource, Applied)
      If Result != 0
        If Result == -2
          PSQPanel47.Message(request47, PSQ.GetExternalEyeReadFailure(i))
        ElseIf Result > 0
          If Result == 2 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
            PSQ.RefreshSuccubusEyeToggle(Owner, RequireBusy)
          EndIf
          If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          EndIf
        EndIf
        Return
      EndIf
    EndIf
    If i < 0 || i > PSQ.GetSuccubusEyeMaterialCount()
      Return
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    If i > 0 && PSQ.GetExternalEyeTexture(i, Owner, RequireBusy) == None
      PSQPanel47.Message(request47, PSQ.GetExternalEyeReadFailure(i))
      Return
    EndIf
    If i == 0 && !PSQ.HenshinEyes && PSQ.OrgEyes == None || i > 0 && PSQ.SuccubusEyeMaterialSelection == i && PSQ.IsSelectedEyeMaterialApplied()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Return
    EndIf
    If i == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 138, 0, 0.0, False, False)
        PSQ.HenshinEyes = False
      EndIf
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 139, i, 0.0, False, False)
        PSQ.SuccubusEyeMaterialSelection = i
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 138, 0, 0.0, True, False)
        PSQ.HenshinEyes = True
      EndIf
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    PSQ.RefreshSuccubusEyeToggle(Owner, RequireBusy)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
EndFunction

Function panel47_applyplayerhairchoice(Int request47, Int Choice, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Owner < 0
      Owner = PSQ.AppearanceOperationId
      RequireBusy = PSQ.AppearanceEditBusy
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      Int Epoch = PSQ.GetPSQLoadEpoch()
      HeadPart Resource
      If Choice > 0 && Choice <= 4
        Resource = PSQ.GetTransformHairChoice(Choice, Owner, RequireBusy)
      EndIf
      Int Result = PSQAppearance.MenuChoiceCommit(PSQ, Owner, Epoch, RequireBusy, 1, Choice, 4, Resource, False)
      If Result != 0
        If Result == -2
          PSQPanel47.Message(request47, "$PSQ_TransformHairMissing")
        ElseIf Result > 0 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          PSQ.ApplySelectedTransformHair(Owner, RequireBusy)
          If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
            PSQ.ApplySelectedSuccubusEyes(Owner, RequireBusy)
          EndIf
          If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          EndIf
        EndIf
        Return
      EndIf
    EndIf
    If Choice < 0 || Choice > 4 || PSQ.IsHenshinchu
      Return
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    If Choice > 0 && PSQ.GetTransformHairChoice(Choice, Owner, RequireBusy) == None
      PSQPanel47.Message(request47, "$PSQ_TransformHairMissing")
      Return
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 140, Choice, 0.0, False, False)
      PSQ.SuccubusHairSelection = Choice
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    PSQ.ApplySelectedTransformHair(Owner, RequireBusy)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    PSQ.ApplySelectedSuccubusEyes(Owner, RequireBusy)
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
EndFunction

Function panel47_applyplayerwingchoice(Int request47, Int i, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Self.panel47_applyplayerwingchoice40(request47, i, Owner, RequireBusy)
EndFunction

Function panel47_applyplayerwingchoice40(Int request47, Int i, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If SKSE.GetPluginVersion("PSQ Appearance") < 16777256
      Self.panel47_applyplayerwingchoicecompat39(request47, i, Owner, RequireBusy)
      Return
    EndIf
    If Owner < 0
      Owner = PSQ.AppearanceOperationId
      RequireBusy = PSQ.AppearanceEditBusy
    EndIf
    Int epoch = PSQ.GetPSQLoadEpoch()
    Int job = PSQAppearance.StartWardrobe40(PSQ.PlayerRef, PSQ, Owner, epoch, RequireBusy, 5, i)
    Int result = PSQ.WaitAppearanceReceipt27(job, Owner, epoch)
    If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, epoch)
      If result == -2
        PSQPanel47.Message(request47, "$PSQ_AppearanceWingMissing")
      ElseIf result == -3
        PSQPanel47.Message(request47, "$PSQ_OutfitUnavailable")
      ElseIf result == 1
      EndIf
    EndIf
EndFunction

Function panel47_applyplayerwingchoicecompat39(Int request47, Int i, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Owner < 0
      Owner = PSQ.AppearanceOperationId
      RequireBusy = PSQ.AppearanceEditBusy
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    If i >= 1 && i <= 8 && !PSQ.CanUseTransformOutfitChoice(5, i)
      PSQPanel47.Message(request47, "$PSQ_OutfitUnavailable")
      Return
    EndIf
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      Int Epoch = PSQ.GetPSQLoadEpoch()
      Armor Next
      Spell AWU
      If i < 0
        AWU = PSQ.GetAWUWing(-i)
      ElseIf i > 0 && i <= 19
        Armor[] Choices = Self.GetPlayerWingChoices(True)
        If Choices && i <= Choices.Length
          Next = Choices[i - 1]
        EndIf
      EndIf
      Armor Previous = PSQ.PSQSuccubusWings
      Armor Original = PSQ.OrgWings
      Int Actions = PSQAppearance.MenuWingCommit(PSQ, Owner, Epoch, RequireBusy, i, Next, AWU, Previous, Original)
      If Actions != 0
        If Actions == -2
          PSQPanel47.Message(request47, "$PSQ_AppearanceWingMissing")
        ElseIf Actions > 0
          If Math.LogicalAnd(Actions, 2) && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
            PSQ.RemoveTransformEquipmentItem(Previous, Owner, RequireBusy)
          EndIf
          If Math.LogicalAnd(Actions, 4) && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
            PSQ.SyncAWUWing()
          EndIf
          If Math.LogicalAnd(Actions, 16) && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch) && PSQ.PlayerRef.GetItemCount(Original) > 0 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
            PSQ.PlayerRef.EquipItem(Original, False, True)
          EndIf
          If Math.LogicalAnd(Actions, 8) && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
            PSQ.EnsurePlayerTransformEquipment(Next, Owner, RequireBusy)
          EndIf
          If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          EndIf
        EndIf
        Return
      EndIf
    EndIf
    If i < 0 && !PSQ.IsHenshinchu
      If PSQ.GetAWUWing(-i) == None
        PSQPanel47.Message(request47, "$PSQ_AppearanceWingMissing")
        Return
      EndIf
      If PSQ.IsHenshined && PSQ.HenshinWings && PSQ.PSQSuccubusWings != None
        PSQ.RemoveTransformEquipmentItem(PSQ.PSQSuccubusWings, Owner, RequireBusy)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.PSQSuccubusWings = None
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 137, -i, 0.0, False, False)
        PSQ.AWUWingID = -i
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 37, 0, 0.0, True, False)
        PSQ.HenshinWings = True
      EndIf
      PSQ.SyncAWUWing()
      Return
    EndIf
    If i < 0 || i > 19 || PSQ.IsHenshinchu
      Return
    EndIf
    Bool WasEnabled = PSQ.HenshinWings
    Armor OldWing = PSQ.PSQSuccubusWings
    Armor[] Wing = Self.GetPlayerWingChoices(True)
    If i > 0 && !Wing[i - 1]
      PSQPanel47.Message(request47, "$PSQ_AppearanceWingMissing")
      Return
    EndIf
    If PSQ.AWUWingID > 0
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 137, 0, 0.0, False, False)
        PSQ.AWUWingID = 0
      EndIf
      PSQ.SyncAWUWing()
    EndIf
    If i == 0 && !WasEnabled || i > 0 && WasEnabled && OldWing == Wing[i - 1]
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Return
    EndIf
    If PSQ.IsHenshined && WasEnabled && OldWing as Bool
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.RemoveTransformEquipmentItem(OldWing, Owner, RequireBusy)
    EndIf
    If i == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 37, 0, 0.0, False, False)
        PSQ.HenshinWings = False
      EndIf
      If PSQ.IsHenshined && WasEnabled
        If PSQ.OrgWings as Bool && PSQ.PlayerRef.GetItemCount(PSQ.OrgWings as Form) > 0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.EquipItem(PSQ.OrgWings as Form, False, True)
        EndIf
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.OrgWings = None
      EndIf
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.PSQSuccubusWings = Wing[i - 1]
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 37, 0, 0.0, True, False)
        PSQ.HenshinWings = True
      EndIf
      If PSQ.IsHenshined
        If !WasEnabled
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          Armor PendingAppearanceValue1 = PSQ.PlayerRef.GetWornForm(32768) as Armor
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.OrgWings = PendingAppearanceValue1
        EndIf
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.EnsurePlayerTransformEquipment(PSQ.PSQSuccubusWings, Owner, RequireBusy)
      EndIf
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
EndFunction

Function panel47_bcngtransformskin_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "由 Body Change NG 1.3.8 与对应PSQ接口补丁提供皮肤目录，按实际性别、种族和身体图集筛选。变身时切换，退出恢复；保留当前皮肤表示不额外切换。期间在Body Change手动选择另一皮肤时优先保留该选择。不会转换CBBE/UBE贴图。更新Body Change后需匹配的新补丁，缺少独立本体时不可用。")
EndFunction

Function panel47_bcngtransformskin_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
        Race Cached = storageutil.GetFormValue(Self, "PSQ_SkinMenuRace", None) as Race
        If !Cached || PSQAppearance.MenuListChoice(PSQ.PlayerRef, Cached, 0, 0, StorageUtil.GetIntValue(Self, "PSQ_SkinMenuEpoch", -1), PSQ.GetBCNGFutaLoadEpoch(), Choice, StorageUtil.StringListCount(Self, "PSQ_SkinMenuIDs") + 3) < 0
          Return
        EndIf
      EndIf
      If !PSQ.HasBCNGSkinAPI() || storageutil.GetIntValue(Self, "PSQ_SkinMenuEpoch", -1) != PSQ.GetBCNGFutaLoadEpoch() || storageutil.GetFormValue(Self, "PSQ_SkinMenuRace", None) != PSQ.PlayerRef.GetRace()
        Return
      EndIf
      If Choice == 0 || Choice == 1
        Int SkinPageCount = storageutil.GetIntValue(Self, "PSQ_SkinMenuPages", 1)
        Int SkinPage = storageutil.GetIntValue(Self, "PSQ_SkinMenuPage", 0)
        If Choice == 0
          SkinPage = (SkinPage + SkinPageCount - 1) % SkinPageCount
        Else
          SkinPage = (SkinPage + 1) % SkinPageCount
        EndIf
        storageutil.SetIntValue(Self, "PSQ_SkinMenuPage", SkinPage)
        Debug.Notification("皮肤列表页码已切换，再次打开选择器查看。")
        Return
      EndIf
      String ID = ""
      If Choice >= 3 && Choice < storageutil.StringListCount(Self, "PSQ_SkinMenuIDs") + 3
        ID = storageutil.StringListGet(Self, "PSQ_SkinMenuIDs", Choice - 3)
      ElseIf Choice != 2
        Return
      EndIf
      If PSQ.SetBCNGTransformSkin(ID)
      EndIf
EndFunction

Function panel47_bcngtransformskin_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !PSQ.HasBCNGSkinAPI()
        Return
      EndIf
      String[] IDs = BCNGPSQBridge.GetSkinIds(PSQ.PlayerRef)
      Int Count = IDs.Length
      Int SkinPageCount = (Count + 119) / 120
      If SkinPageCount < 1
        SkinPageCount = 1
      EndIf
      Int SkinPage = storageutil.GetIntValue(Self, "PSQ_SkinMenuPage", 0)
      If SkinPage < 0 || SkinPage >= SkinPageCount
        SkinPage = 0
      EndIf
      storageutil.SetIntValue(Self, "PSQ_SkinMenuPage", SkinPage)
      storageutil.SetIntValue(Self, "PSQ_SkinMenuPages", SkinPageCount)
      storageutil.SetIntValue(Self, "PSQ_SkinMenuEpoch", PSQ.GetBCNGFutaLoadEpoch())
      storageutil.SetFormValue(Self, "PSQ_SkinMenuRace", PSQ.PlayerRef.GetRace())
      storageutil.StringListClear(Self, "PSQ_SkinMenuIDs")
      Int Offset = SkinPage * 120
      Int Visible = Count - Offset
      If Visible > 120
        Visible = 120
      EndIf
      String[] Options = papyrusutil.StringArray(Visible + 3, "")
      Options[0] = "上一页"
      Options[1] = "下一页"
      Options[2] = "保留当前皮肤"
      Int i = 0
      Int Selected = 2
      String Current = storageutil.GetStringValue(PSQ, "PSQ_BCNGTransformSkin", "")
      While i < Visible
        String ID = IDs[Offset + i]
        storageutil.StringListAdd(Self, "PSQ_SkinMenuIDs", ID, True)
        Options[i + 3] = BCNGPSQBridge.GetSkinName(ID)
        If ID == Current
          Selected = i + 3
        EndIf
        i += 1
      EndWhile
      PSQPanel47.Choices(request47, Options)
      PSQPanel47.DialogInt(request47, "start", Selected)
      PSQPanel47.DialogInt(request47, "default", 2)
EndFunction

Function panel47_handleappearanceonselectst(Int request47, Int Owner, Bool RequireBusy)
    panel47_PSQ44_handleappearanceonselectst(request47, Owner, RequireBusy)
EndFunction

Function panel47_PSQ44_handleappearanceonselectst(Int request47, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Owner < 0
      Owner = PSQ.AppearanceOperationId
      RequireBusy = PSQ.AppearanceEditBusy
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    String ThrallOption = PSQPanel47.Key(request47)
    Int ThrallSlot = Self.GetThrallActionSlot(ThrallOption)
    If ThrallSlot >= 0
      If ThrallOption == "ThrallRelease0" || ThrallOption == "ThrallRelease1" || ThrallOption == "ThrallRelease2" || ThrallOption == "ThrallRelease3"
        If PSQPanel47.Message(request47, "$PSQ_ThrallReleaseConfirm")
          PSQ.ReleaseSuccubusThrall(ThrallSlot)
        EndIf
      Else
        PSQ.RecallSuccubusThrall(ThrallSlot)
      EndIf
      Return
    ElseIf ThrallOption == "ThrallRefresh"
      Return
    EndIf
    Bool PSQVisualRuntime = skse.GetPluginVersion("skee") >= 0 || skse.GetPluginVersion("NiOverride") >= 0
    String Option = PSQPanel47.Key(request47)
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      Int Epoch = PSQ.GetPSQLoadEpoch()
      Int[] Edit = PSQAppearance.MenuToggleAppearance(PSQ, Option, Owner, Epoch, RequireBusy)
      If Edit && Edit.Length == 2
        If Edit[0] < 0 || !PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          Return
        EndIf
        If Edit[0] == 1
          PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
        ElseIf Edit[0] == 2
          PSQ.ChangeBodyPaint(0.0, True)
        ElseIf Edit[0] == 3
          PSQ.Satiety(0.0)
        ElseIf Edit[0] == 4
          PSQ.SyncTransformSkinColor(Owner, RequireBusy)
        ElseIf Edit[0] == 5
          PSQ.SyncAWUWing()
        ElseIf Edit[0] == 6
          PSQ.SyncTransformHairColor(Owner, RequireBusy)
        ElseIf Edit[0] == 7
          PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusCurseCloakSpell)
          Return
        EndIf
        If PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
        EndIf
        Return
      EndIf
    EndIf
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      String NPCKey = PSQAppearance.MenuNPCKey(Option)
      If NPCKey != ""
        Int NPCEpoch = PSQ.GetPSQLoadEpoch()
        Actor SelectedNPC = SuccubusNPC
        Bool HasWing = True
        If NPCKey == "PSQ_NPCTransformWings"
          HasWing = StorageUtil.GetFormValue(SelectedNPC, "PSQ_NPCWings") != None
        EndIf
        Int NPCPlan = PSQAppearance.MenuNPCAction(PSQ, SelectedNPC, NPCKey, StorageUtil.GetIntValue(SelectedNPC, NPCKey, 0), HasWing, PSQVisualRuntime, Owner, NPCEpoch, RequireBusy)
        If NPCPlan != 0
          If NPCPlan < 0 || !PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, NPCEpoch)
            Return
          EndIf
          Bool Enabled = Math.LogicalAnd(NPCPlan, 2) != 0
          StorageUtil.SetIntValue(SelectedNPC, NPCKey, Enabled as Int)
          If Math.LogicalAnd(NPCPlan, 8)
            StorageUtil.SetFormValue(SelectedNPC, "PSQ_NPCWings", PSQ.SuccubusStaticWings)
          EndIf
          If Math.LogicalAnd(NPCPlan, 4)
            String[] Nodes = new String[4]
            Nodes[0] = "Face [Ovl0]"
            Nodes[1] = "Body [Ovl0]"
            Nodes[2] = "Feet [Ovl0]"
            Nodes[3] = "Hands [Ovl0]"
            String[] Textures = new String[4]
            Textures[0] = "Textures\\PSQ\\Overlays\\FollowerSuccubusFace_0.dds"
            Textures[1] = "Textures\\PSQ\\Overlays\\FollowerSuccubusBody_0.dds"
            Textures[2] = Textures[1]
            Textures[3] = "Textures\\PSQ\\Overlays\\FollowerSuccubusHands_0.dds"
            Int NodeIndex = 0
            While NodeIndex < 4 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, NPCEpoch)
              NiOverride.AddNodeOverrideString(SelectedNPC, True, Nodes[NodeIndex], 9, 0, Textures[NodeIndex], True)
              NiOverride.AddNodeOverrideFloat(SelectedNPC, True, Nodes[NodeIndex], 8, -1, 0.0, True)
              NodeIndex += 1
            EndWhile
          EndIf
          Return
        EndIf
      EndIf
    EndIf
    Int ManagedIndex = Self.GetManagedAbilityIndex(Option)
    If ManagedIndex >= 0
      If PSQ.GetAbilityManagementMode() == 2
        PSQ.ToggleManualManagedAbility(ManagedIndex)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
      EndIf
      Return
    EndIf
    If Option == "EnableDrain"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 0, 0, 0.0, False, True)
        PSQ.EnableDrain = !PSQ.EnableDrain
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowDrainFromFemale"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 1, 0, 0.0, False, True)
        PSQ.AllowDrainFromFemale = !PSQ.AllowDrainFromFemale
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowDrainFromBeast"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 2, 0, 0.0, False, True)
        PSQ.AllowDrainFromBeast = !PSQ.AllowDrainFromBeast
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowDrainFromUndead"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 3, 0, 0.0, False, True)
        PSQ.AllowDrainFromUndead = !PSQ.AllowDrainFromUndead
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "ExtractSemenPotion"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 4, 0, 0.0, False, True)
        PSQ.ExtractSemenPotion = !PSQ.ExtractSemenPotion
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AutoExtractSemenPotion"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 5, 0, 0.0, False, True)
        PSQ.AutoExtractSemenPotion = !PSQ.AutoExtractSemenPotion
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FastMode"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 6, 0, 0.0, False, True)
        PSQ.FastMode = !PSQ.FastMode
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AdjustMinEnergyOfHuman"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 7, 0, 0.0, False, True)
        PSQ.AdjustMinEnergyOfHuman = !PSQ.AdjustMinEnergyOfHuman
      EndIf
      PSQ.PublishEnergySenseConfig()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableSoulTrap"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 8, 0, 0.0, False, True)
        PSQ.EnableSoulTrap = !PSQ.EnableSoulTrap
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowKill"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 9, 0, 0.0, False, True)
        PSQ.AllowKill = !PSQ.AllowKill
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableCaptive"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 10, 0, 0.0, False, True)
        PSQ.EnableCaptive = !PSQ.EnableCaptive
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "UseArousalAtDrain"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 11, 0, 0.0, False, True)
        PSQ.UseArousalAtDrain = !PSQ.UseArousalAtDrain
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowSneakFeed"
      If PSQ.AllowSneakFeed.GetValueInt() == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.AllowSneakFeed.SetValue(1.0)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.AllowSneakFeed.SetValue(0.0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowSleepFeed"
      If PSQ.AllowSleepFeed.GetValueInt() == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.AllowSleepFeed.SetValue(1.0)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.AllowSleepFeed.SetValue(0.0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowForceFeed"
      If PSQ.AllowForceFeed.GetValueInt() == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.AllowForceFeed.SetValue(1.0)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.AllowForceFeed.SetValue(0.0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowTeamMateFeed"
      If PSQ.AllowTeamMateFeed.GetValueInt() == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.AllowTeamMateFeed.SetValue(1.0)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.AllowTeamMateFeed.SetValue(0.0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableSatiationEffect"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 12, 0, 0.0, False, True)
        PSQ.EnableSatiationEffect = !PSQ.EnableSatiationEffect
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableSatiationNotification"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 13, 0, 0.0, False, True)
        PSQ.EnableSatiationNotification = !PSQ.EnableSatiationNotification
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableStarvation"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 14, 0, 0.0, False, True)
        PSQ.EnableStarvation = !PSQ.EnableStarvation
      EndIf
      If SuccubusEnergy.GetValue() == 0.0
        If PSQ.EnableStarvation
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusStarvation, False)
        Else
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusStarvation)
        EndIf
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AutoGenderSwitch"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 15, 0, 0.0, False, True)
        PSQ.AutoGenderSwitch = !PSQ.AutoGenderSwitch
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableFutanariPower"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 16, 0, 0.0, False, True)
        PSQ.EnableFutanariPower = !PSQ.EnableFutanariPower
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableAutoAddFlying"
      if !PSQ.CanControlWingflightPolicy()
        PSQPanel47.Info(request47, "独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
        return
      endif
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 17, 0, 0.0, False, True)
        PSQ.EnableAutoAddFlying = !PSQ.EnableAutoAddFlying
      EndIf
      PSQ.SyncWingflightPolicy()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "ChargeFull"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 18, 0, 0.0, False, True)
        PSQ.ChargeFull = !PSQ.ChargeFull
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnablePSQRape"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 19, 0, 0.0, False, True)
        PSQ.EnablePSQRape = !PSQ.EnablePSQRape
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableCumInflation"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 20, 0, 0.0, False, True)
        PSQ.EnableCumInflation = !PSQ.EnableCumInflation
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowCumInflationAnal"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 21, 0, 0.0, False, True)
        PSQ.CumInflationAnal = !PSQ.CumInflationAnal
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowCumInflationOral"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 22, 0, 0.0, False, True)
        PSQ.CumInflationOral = !PSQ.CumInflationOral
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FluidNeedArousal"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 23, 0, 0.0, False, True)
        PSQ.FluidNeedArousal = !PSQ.FluidNeedArousal
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowHybrid"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 24, 0, 0.0, False, True)
        PSQ.AllowHybrid = !PSQ.AllowHybrid
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "DragonbornSuccubusTattoo"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 25, 0, 0.0, False, True)
        PSQ.EnableDragonbornSuccubusTattoo = !PSQ.EnableDragonbornSuccubusTattoo
      EndIf
      If PlayerIsSuccubus.GetValueInt() == 1 && PSQ.MaxEnergy > 0.0
        PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
      Else
        PSQ.ChangeBodyPaint(0.0, True)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinTattoo"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 26, 0, 0.0, False, True)
        PSQ.HenshinTattoo = !PSQ.HenshinTattoo
      EndIf
      If PlayerIsSuccubus.GetValueInt() == 1
        PSQ.Satiety(0.0)
      Else
        PSQ.ChangeBodyPaint(0.0, True)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableBodyPaintTintChangeSatiation"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 27, 0, 0.0, False, True)
        PSQ.EnableBodyPaintTintChangeSatiation = !PSQ.EnableBodyPaintTintChangeSatiation
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableBodyPaintAlphaChangeSatiation"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 28, 0, 0.0, False, True)
        PSQ.EnableBodyPaintAlphaChangeSatiation = !PSQ.EnableBodyPaintAlphaChangeSatiation
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableBodyPaintGlowTintChangeSatiation"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 29, 0, 0.0, False, True)
        PSQ.EnableBodyPaintGlowTintChangeSatiation = !PSQ.EnableBodyPaintGlowTintChangeSatiation
      EndIf
      PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableBodyPaintGlowAlphaChangeSatiation"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 30, 0, 0.0, False, True)
        PSQ.EnableBodyPaintGlowAlphaChangeSatiation = !PSQ.EnableBodyPaintGlowAlphaChangeSatiation
      EndIf
      PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableCursePaintGradient"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 31, 0, 0.0, False, False)
        PSQ.EnableCursePaintGradient = False
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusCurseCloakSpell)
    ElseIf Option == "EnableCursePaintTint"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 32, 0, 0.0, False, True)
        PSQ.EnableCursePaintTint = !PSQ.EnableCursePaintTint
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableCursePaintAlpha"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 33, 0, 0.0, False, True)
        PSQ.EnableCursePaintAlpha = !PSQ.EnableCursePaintAlpha
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableCursePaintGlowTint"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 34, 0, 0.0, False, True)
        PSQ.EnableCursePaintGlowTint = !PSQ.EnableCursePaintGlowTint
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableCursePaintGlowAlpha"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 35, 0, 0.0, False, True)
        PSQ.EnableCursePaintGlowAlpha = !PSQ.EnableCursePaintGlowAlpha
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinSkin"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 36, 0, 0.0, False, True)
        PSQ.HenshinSkin = !PSQ.HenshinSkin
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.SyncTransformSkinColor(Owner, RequireBusy)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinWings"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 37, 0, 0.0, False, True)
        PSQ.HenshinWings = !PSQ.HenshinWings
      EndIf
      PSQ.SyncAWUWing()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinHorn"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 38, 0, 0.0, False, True)
        PSQ.HenshinHorn = !PSQ.HenshinHorn
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinTail"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 39, 0, 0.0, False, True)
        PSQ.HenshinTail = !PSQ.HenshinTail
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinCuirass"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 40, 0, 0.0, False, True)
        PSQ.HenshinCuirass = !PSQ.HenshinCuirass
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinBoots"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 41, 0, 0.0, False, True)
        PSQ.HenshinBoots = !PSQ.HenshinBoots
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinGloves"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 42, 0, 0.0, False, True)
        PSQ.HenshinGloves = !PSQ.HenshinGloves
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinPenis"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 43, 0, 0.0, False, True)
        PSQ.HenshinPenis = !PSQ.HenshinPenis
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinHairColor"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.SetTransformHairColorEnabled(!PSQ.HenshinHairColor, Owner, RequireBusy)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableSuccubusSpellBooster"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 44, 0, 0.0, False, True)
        PSQ.EnableSuccubusSpellBooster = !PSQ.EnableSuccubusSpellBooster
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "CanWalkOnTheWater"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 45, 0, 0.0, False, True)
        PSQ.CanWalkOnTheWater = !PSQ.CanWalkOnTheWater
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinIsCrime"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 46, 0, 0.0, False, True)
        PSQ.HenshinIsCrime = !PSQ.HenshinIsCrime
      EndIf
      If PSQ.IsHenshined
        If PSQ.HenshinIsCrime
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddToFaction(PSQ.SuccubusFoeFaction)
        Else
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.RemoveFromFaction(PSQ.SuccubusFoeFaction)
        EndIf
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinFear"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 47, 0, 0.0, False, True)
        PSQ.HenshinFear = !PSQ.HenshinFear
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "ArousedForceTransform"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 48, 0, 0.0, False, True)
        PSQ.ArousedForceTransform = !PSQ.ArousedForceTransform
      EndIf
      If PSQ.ArousedForceTransform
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusForceTransform, True)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusForceTransform)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "ArousedForceDeTransform"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 49, 0, 0.0, False, True)
        PSQ.ArousedForceDeTransform = !PSQ.ArousedForceDeTransform
      EndIf
      If PSQ.ArousedForceDeTransform
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.SuccubusForceTransform, True)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusForceTransform)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowHenshinAddExposure"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 50, 0, 0.0, False, True)
        PSQ.AllowHenshinAddExposure = !PSQ.AllowHenshinAddExposure
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "AllowHenshinConsumeEnergy"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.SettleTransformEnergy()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 51, 0, 0.0, False, True)
        PSQ.AllowHenshinConsumeEnergy = !PSQ.AllowHenshinConsumeEnergy
      EndIf
      PSQ.ResetTransformEnergyClock()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableHeightChangeSuccubus"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 52, 0, 0.0, False, True)
        PSQ.EnableHeightChangeSuccubus = !PSQ.EnableHeightChangeSuccubus
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableButtChangeSuccubus"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 53, 0, 0.0, False, True)
        PSQ.EnableButtChangeSuccubus = !PSQ.EnableButtChangeSuccubus
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableGenitalsChangeSuccubus"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 54, 0, 0.0, False, True)
        PSQ.EnableGenitalsChangeSuccubus = !PSQ.EnableGenitalsChangeSuccubus
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableScrotumChangeSuccubus"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 55, 0, 0.0, False, True)
        PSQ.EnableScrotumChangeSuccubus = !PSQ.EnableScrotumChangeSuccubus
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableSuccubusDrainHealthSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 56, 0, 0.0, False, True)
        PSQ.EnableSuccubusDrainHealthSpell = !PSQ.EnableSuccubusDrainHealthSpell
      EndIf
      If PSQ.EnableSuccubusDrainHealthSpell
        If SuccubusRank.GetValue() == 1.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell01, False)
        ElseIf SuccubusRank.GetValue() == 2.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell02, False)
        ElseIf SuccubusRank.GetValue() == 3.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell03, False)
        ElseIf SuccubusRank.GetValue() == 4.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell04, False)
        ElseIf SuccubusRank.GetValue() == 5.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell05, False)
        ElseIf SuccubusRank.GetValue() == 6.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell06, False)
        ElseIf SuccubusRank.GetValue() == 7.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell07, False)
        ElseIf SuccubusRank.GetValue() >= 8.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainHealthSpell08, False)
        EndIf
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell01)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell02)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell03)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell04)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell05)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell06)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell07)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainHealthSpell08)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableSuccubusDrainStaminaSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 57, 0, 0.0, False, True)
        PSQ.EnableSuccubusDrainStaminaSpell = !PSQ.EnableSuccubusDrainStaminaSpell
      EndIf
      If PSQ.EnableSuccubusDrainStaminaSpell
        If SuccubusRank.GetValue() == 1.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell01, False)
        ElseIf SuccubusRank.GetValue() == 2.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell02, False)
        ElseIf SuccubusRank.GetValue() == 3.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell03, False)
        ElseIf SuccubusRank.GetValue() == 4.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell04, False)
        ElseIf SuccubusRank.GetValue() == 5.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell05, False)
        ElseIf SuccubusRank.GetValue() == 6.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell06, False)
        ElseIf SuccubusRank.GetValue() == 7.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell07, False)
        ElseIf SuccubusRank.GetValue() >= 8.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainStaminaSpell08, False)
        EndIf
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell01)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell02)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell03)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell04)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell05)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell06)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell07)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainStaminaSpell08)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableSuccubusDrainFF"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 58, 0, 0.0, False, True)
        PSQ.EnableSuccubusDrainFF = !PSQ.EnableSuccubusDrainFF
      EndIf
      If PSQ.EnableSuccubusDrainFF
        If SuccubusRank.GetValue() == 1.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF01, False)
        ElseIf SuccubusRank.GetValue() == 2.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF02, False)
        ElseIf SuccubusRank.GetValue() == 3.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF03, False)
        ElseIf SuccubusRank.GetValue() == 4.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF04, False)
        ElseIf SuccubusRank.GetValue() == 5.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF05, False)
        ElseIf SuccubusRank.GetValue() == 6.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF06, False)
        ElseIf SuccubusRank.GetValue() == 7.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF07, False)
        ElseIf SuccubusRank.GetValue() >= 8.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.SuccubusDrainFF08, False)
        EndIf
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF01)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF02)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF03)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF04)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF05)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF06)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF07)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.SuccubusDrainFF08)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "CreatePenisSpellSelf"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.CreatePenisSpellSelf, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "CreatePenisSpellOther"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.CreatePenisSpellOther, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusCurseSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.SuccubusCurseSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusSummonMerchantSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.SuccubusSummonMerchantSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusRaiseArousalSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.SuccubusRaiseArousalSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusArousalCloakSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.SuccubusArousalCloakSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "StarkRealitySpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.StarkRealitySpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccuKanashibari"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.SuccuKanashibari, 2)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FortifyMSGBoxSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.FortifyMSGBoxSpell, 3)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "RestoreMagickaSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.RestoreMagickaSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "MasturbationSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.MasturbationSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "ImmunityToSTD"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.ImmunityToSTD, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FortifyMagickaSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.FortifyMagickaSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FortifyStaminaSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.FortifyStaminaSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FortifyHealthSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.FortifyHealthSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FortifyCarrySpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.FortifyCarrySpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FortifyUnarmedSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.FortifyUnarmedSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusStorageSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.SuccubusStorageSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusSpellLearningMSGBoxSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.SuccubusSpellLearningMSGBoxSpell, 1)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FortifySneakSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Self.SetSpell(PSQ.FortifySneakSpell, 1)
      If PSQ.PlayerRef.HasSpell(PSQ.FortifySneakSpell as Form)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.AddPerk(PSQ.FortifySneakPerk)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemovePerk(PSQ.FortifySneakPerk)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf False
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 59, 0, 0.0, False, True)
        PSQ.PhysicalWeakness = !PSQ.PhysicalWeakness
      EndIf
      If PlayerIsSuccubus.GetValueInt() == 1
        If PSQ.PhysicalWeakness
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.SetActorValue("Health", PSQ.PlayerRef.GetBaseActorValue("Health") * 0.5)
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.SetActorValue("Stamina", PSQ.PlayerRef.GetBaseActorValue("Stamina") * 0.5)
        EndIf
        PSQ.Satiety(0.0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableEnergyConsumingBySuccubusSpell"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 60, 0, 0.0, False, True)
        PSQ.EnableEnergyConsumingBySuccubusSpell = !PSQ.EnableEnergyConsumingBySuccubusSpell
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableSpellCastingNotification"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 61, 0, 0.0, False, True)
        PSQ.EnableSpellCastingNotification = !PSQ.EnableSpellCastingNotification
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "StopEnergyConsuming"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.SettleTransformEnergy()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 62, 0, 0.0, False, True)
        PSQ.StopEnergyConsuming = !PSQ.StopEnergyConsuming
      EndIf
      PSQ.ResetTransformEnergyClock()
      If PlayerIsSuccubus.GetValue() == 1.0
        If PSQ.StopEnergyConsuming
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          Float PendingAppearanceValue3 = PSQ.GameDaysPassed.GetValue() - PSQ.LastConsumeTime
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 63, 0, PendingAppearanceValue3, False, False)
            PSQ.ConsumeTimer = PendingAppearanceValue3
          EndIf
          PSQ.Satiety(-1.0 * PSQ.EnergyConsumption * PSQ.ConsumeTimer)
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          Float PendingAppearanceValue4 = PSQ.GameDaysPassed.GetValue()
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 64, 0, PendingAppearanceValue4, False, False)
            PSQ.LastConsumeTime = PendingAppearanceValue4
          EndIf
        Else
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          Float PendingAppearanceValue5 = PSQ.GameDaysPassed.GetValue()
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 64, 0, PendingAppearanceValue5, False, False)
            PSQ.LastConsumeTime = PendingAppearanceValue5
          EndIf
        EndIf
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableFortifyDestruction"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 65, 0, 0.0, False, True)
        PSQ.EnableFortifyDestruction = !PSQ.EnableFortifyDestruction
      EndIf
      If PSQ.EnableFortifyDestruction
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.FortifyDestructionSpell.SetNthEffectMagnitude(0, 3.0 * SuccubusRank.GetValue() + Math.Sqrt(SuccubusEXP.GetValue()))
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.FortifyDestructionSpell, False)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.FortifyDestructionSpell)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableFortifyIllusion"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 66, 0, 0.0, False, True)
        PSQ.EnableFortifyIllusion = !PSQ.EnableFortifyIllusion
      EndIf
      If PSQ.EnableFortifyIllusion
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.AddPerk(PSQ.FortifyIllusionPerk)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.FortifyIllusionSpell.SetNthEffectMagnitude(0, 3.0 * SuccubusRank.GetValue() + Math.Sqrt(SuccubusEXP.GetValue()))
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.FortifyIllusionSpell, False)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.FortifyIllusionSpell)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemovePerk(PSQ.FortifyIllusionPerk)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableMagicResistance"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 67, 0, 0.0, False, True)
        PSQ.EnableMagicResistance = !PSQ.EnableMagicResistance
      EndIf
      If PSQ.EnableMagicResistance
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.MagicResistanceSpell.SetNthEffectMagnitude(0, 2.0 * SuccubusRank.GetValue() + 0.5 * Math.Sqrt(SuccubusEXP.GetValue()) + 7.0)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.AddSpell(PSQ.MagicResistanceSpell, False)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.MagicResistanceSpell)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnableFortifyBartar"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 68, 0, 0.0, False, True)
        PSQ.EnableFortifyBartar = !PSQ.EnableFortifyBartar
      EndIf
      If PSQ.EnableFortifyBartar
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.AddPerk(PSQ.FortifyBartarPerk)
        If SuccubusRank.GetValue() == 1.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell1, False)
        ElseIf SuccubusRank.GetValue() == 2.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell2, False)
        ElseIf SuccubusRank.GetValue() == 3.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell3, False)
        ElseIf SuccubusRank.GetValue() == 4.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell4, False)
        ElseIf SuccubusRank.GetValue() == 5.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell5, False)
        ElseIf SuccubusRank.GetValue() == 6.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell6, False)
        ElseIf SuccubusRank.GetValue() == 7.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell7, False)
        ElseIf SuccubusRank.GetValue() >= 8.0
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          PSQ.PlayerRef.AddSpell(PSQ.FortifyBartarSpell8, False)
        EndIf
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemovePerk(PSQ.FortifyBartarPerk)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell1)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell2)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell3)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell4)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell5)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell6)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell7)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.PlayerRef.RemoveSpell(PSQ.FortifyBartarSpell8)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCBecomeSuccubus"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformRegistered", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformRegistered", 1)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        SuccubusNPC.AddToFaction(PSQ.SuccubusNPCFaction)
        If PSQVisualRuntime
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          NiOverride.AddNodeOverrideString(SuccubusNPC as ObjectReference, True, "Face [Ovl0]", 9, 0, "Textures\\PSQ\\Overlays\\FollowerSuccubusFace_0.dds", True)
        EndIf
        If PSQVisualRuntime
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          NiOverride.AddNodeOverrideString(SuccubusNPC as ObjectReference, True, "Body [Ovl0]", 9, 0, "Textures\\PSQ\\Overlays\\FollowerSuccubusBody_0.dds", True)
        EndIf
        If PSQVisualRuntime
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          NiOverride.AddNodeOverrideString(SuccubusNPC as ObjectReference, True, "Feet [Ovl0]", 9, 0, "Textures\\PSQ\\Overlays\\FollowerSuccubusBody_0.dds", True)
        EndIf
        If PSQVisualRuntime
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          NiOverride.AddNodeOverrideString(SuccubusNPC as ObjectReference, True, "Hands [Ovl0]", 9, 0, "Textures\\PSQ\\Overlays\\FollowerSuccubusHands_0.dds", True)
        EndIf
        If PSQVisualRuntime
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          NiOverride.AddNodeOverrideFloat(SuccubusNPC as ObjectReference, True, "Face [Ovl0]", 8, -1, 0.0, True)
        EndIf
        If PSQVisualRuntime
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          NiOverride.AddNodeOverrideFloat(SuccubusNPC as ObjectReference, True, "Body [Ovl0]", 8, -1, 0.0, True)
        EndIf
        If PSQVisualRuntime
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          NiOverride.AddNodeOverrideFloat(SuccubusNPC as ObjectReference, True, "Feet [Ovl0]", 8, -1, 0.0, True)
        EndIf
        If PSQVisualRuntime
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          NiOverride.AddNodeOverrideFloat(SuccubusNPC as ObjectReference, True, "Hands [Ovl0]", 8, -1, 0.0, True)
        EndIf
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformRegistered", 0)
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        SuccubusNPC.RemoveFromFaction(PSQ.SuccubusNPCFaction)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinBody"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBody", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBody", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBody", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinSkin"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkin", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkin", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkin", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinEyes"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformEye", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformEye", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformEye", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinWings"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformWings", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformWings", 1)
        If storageutil.GetFormValue(SuccubusNPC as Form, "PSQ_NPCWings", None) == None
          If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
            Return
          EndIf
          storageutil.SetFormValue(SuccubusNPC as Form, "PSQ_NPCWings", PSQ.SuccubusStaticWings as Form)
        EndIf
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformWings", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinHorn"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformHorns", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformHorns", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformHorns", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinTail"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformTail", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformTail", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformTail", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinCuirass"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformCuirass", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformCuirass", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformCuirass", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinBoots"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBoots", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBoots", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformBoots", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinGloves"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformGauntlets", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformGauntlets", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformGauntlets", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinPenis"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformPenis", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformPenis", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformPenis", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCHenshinScale"
      If storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformScale", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformScale", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformScale", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "PSQ_LureEffectOnFemale"
      If storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnFemale", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnFemale", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnFemale", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "PSQ_LureEffectOnMale"
      If storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnMale", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnMale", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnMale", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "PSQ_LureEffectOnBeast"
      If storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnBeast", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnBeast", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnBeast", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "PSQ_LureEffectOnUndead"
      If storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnUndead", 0) == 0
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnUndead", 1)
      Else
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        storageutil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnUndead", 0)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    EndIf
EndFunction

Function panel47_handleappearanceonslideracceptst(Int request47, Float value, Int Owner, Bool RequireBusy)
    panel47_PSQ44_handleappearanceonslideracceptst(request47, value, Owner, RequireBusy)
EndFunction

Function panel47_PSQ44_handleappearanceonslideracceptst(Int request47, Float value, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Owner < 0
      Owner = PSQ.AppearanceOperationId
      RequireBusy = PSQ.AppearanceEditBusy
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    String Option = PSQPanel47.Key(request47)
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      Int Epoch = PSQ.GetPSQLoadEpoch()
      Int Action = PSQAppearance.MenuShapeSlider(PSQ, Option, Value, Owner, Epoch, RequireBusy)
      If Action != 0
        If Action < 0 || !PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          Return
        EndIf
        If Action == 3
          PSQ.SyncTransformSkinColor(Owner, RequireBusy)
        Else
          If Action == 2
            PSQ.SetScaleSuccubus(Owner, RequireBusy)
          EndIf
        EndIf
        Return
      EndIf
    EndIf
    If Option == "RapeArousalThreshold"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 69, value as Int, 0.0, False, False)
        PSQ.RapeArousalThreshold = value as Int
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "RapeHealthThreshold"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 70, 0, value, False, False)
        PSQ.RapeHealthThreshold = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "RapeChance"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 71, 0, value, False, False)
        PSQ.RapeChance = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "RestoreMagickaMAX"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 72, 0, value, False, False)
        PSQ.RestoreMagickaMAX = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "WingMaxJumpHeight"
      if !PSQ.CanControlWingflightPolicy()
        PSQPanel47.Info(request47, "独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
        return
      endif
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 73, 0, value, False, False)
        PSQ.WingMaxJumpHeight = value
      EndIf
      PSQ.UpdatePSQWingJumpHeight(True)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "DefaultJumpHeight"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 74, 0, value, False, False)
        PSQ.DefaultJumpHeight = value
      EndIf
      PSQ.ApplyPSQDefaultJumpPreference()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "CanFlyingLevel"
      if !PSQ.CanControlWingflightPolicy()
        PSQPanel47.Info(request47, "独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
        return
      endif
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 75, value as Int, 0.0, False, False)
        PSQ.CanFlyingLevel = value as Int
      EndIf
      PSQ.SyncWingflightPolicy()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyConsumptionPerMax"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 76, 0, value, False, False)
        PSQ.EnergyConsumptionPerMax = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 77, 0, PSQ.MaxEnergy * PSQ.EnergyConsumptionPerMax / 100.0, False, False)
        PSQ.EnergyConsumption = PSQ.MaxEnergy * PSQ.EnergyConsumptionPerMax / 100.0
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinBuffRateHealth"
      If PSQ.GetTransformBuffMode() != 2
        Return
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 78, 0, value, False, False)
        PSQ.HenshinBuffRateHealth = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.UpdateTransformBuff(False, -1)
    ElseIf Option == "HenshinBuffRateMagicka"
      If PSQ.GetTransformBuffMode() != 2
        Return
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 79, 0, value, False, False)
        PSQ.HenshinBuffRateMagicka = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.UpdateTransformBuff(False, -1)
    ElseIf Option == "HenshinBuffRateStamina"
      If PSQ.GetTransformBuffMode() != 2
        Return
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 80, 0, value, False, False)
        PSQ.HenshinBuffRateStamina = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.UpdateTransformBuff(False, -1)
    ElseIf Option == "HenshinBuffRateCarry"
      If PSQ.GetTransformBuffMode() != 2
        Return
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 81, 0, value, False, False)
        PSQ.HenshinBuffRateCarry = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.UpdateTransformBuff(False, -1)
    ElseIf Option == "SuccubusArmorMagnitude"
      If PSQ.GetTransformBuffMode() != 2
        Return
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 82, 0, value, False, False)
        PSQ.SuccubusArmorMagnitude = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.UpdateTransformBuff(False, -1)
    ElseIf Option == "TransformThreshold"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 83, 0, value, False, False)
        PSQ.TransformThreshold = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "DeTransformThreshold"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 84, 0, value, False, False)
        PSQ.DeTransformThreshold = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinConsumeEnergy"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.SettleTransformEnergy()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 85, 0, value, False, False)
        PSQ.HenshinConsumeEnergy = value
      EndIf
      PSQ.ResetTransformEnergyClock()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "ChargeValueAuto"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 86, 0, value, False, False)
        PSQ.ChargeValueAuto = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "CumInflationIncrement"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 87, 0, value, False, False)
        PSQ.CumInflationIncrement = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "RequiredToFluid"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 88, 0, value, False, False)
        PSQ.RequiredToFluid = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyBarX"
      SEBU.EnergyBarX = value
      SEBU.UpdateEnergyBarPosition()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyBarY"
      SEBU.EnergyBarY = value
      SEBU.UpdateEnergyBarPosition()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "ColorChangeThreshould01"
      SEBU.ColorChangeThreshould01 = value / 100.0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "ColorChangeThreshould02"
      SEBU.ColorChangeThreshould02 = value / 100.0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "ColorChangeThreshould03"
      SEBU.ColorChangeThreshould03 = value / 100.0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusNightEyeStrength"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 89, 0, value, False, False)
        PSQ.SuccubusNightEyeStrength = value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusHeight"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 90, 0, value, False, False)
        PSQ.SuccubusHeight = value
      EndIf
      If PSQ.IsHenshined
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.SetScaleSuccubus(Owner, RequireBusy)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusButt"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 91, 0, value, False, False)
        PSQ.SuccubusButt = value
      EndIf
      If PSQ.IsHenshined
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.SetScaleSuccubus(Owner, RequireBusy)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusGenitals"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 92, 0, value, False, False)
        PSQ.SuccubusGenitals = value
      EndIf
      If PSQ.IsHenshined
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.SetScaleSuccubus(Owner, RequireBusy)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SuccubusScrotum"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 93, 0, value, False, False)
        PSQ.SuccubusScrotum = value
      EndIf
      If PSQ.IsHenshined
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        PSQ.SetScaleSuccubus(Owner, RequireBusy)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HenshinSkinColorfulness"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 94, value as Int, 0.0, False, False)
        PSQ.PSQSkinColorAlpha = value as Int
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Int PendingAppearanceValue1 = PSQ.ComposeTransformSkinColor(PSQ.PSQSkinColor, PSQ.PSQSkinColorAlpha)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 95, PendingAppearanceValue1, 0.0, False, False)
        PSQ.PSQSkinColor = PendingAppearanceValue1
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.SyncTransformSkinColor(Owner, RequireBusy)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HealthBuffInc"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 96, 0, value / 100.0 + PSQ.HealthBuffDec, False, False)
        PSQ.HealthBuffInc = value / 100.0 + PSQ.HealthBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HealthBuffDec"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 96, 0, PSQ.HealthBuffInc - value / 100.0 - PSQ.HealthBuffDec, False, False)
        PSQ.HealthBuffInc = PSQ.HealthBuffInc - value / 100.0 - PSQ.HealthBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 97, 0, -value / 100.0, False, False)
        PSQ.HealthBuffDec = -value / 100.0
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "MagickaBuffInc"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 98, 0, value / 100.0 + PSQ.MagickaBuffDec, False, False)
        PSQ.MagickaBuffInc = value / 100.0 + PSQ.MagickaBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "MagickaBuffDec"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 98, 0, PSQ.MagickaBuffInc - value / 100.0 - PSQ.MagickaBuffDec, False, False)
        PSQ.MagickaBuffInc = PSQ.MagickaBuffInc - value / 100.0 - PSQ.MagickaBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 99, 0, -value / 100.0, False, False)
        PSQ.MagickaBuffDec = -value / 100.0
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "StaminaBuffInc"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 100, 0, value / 100.0 + PSQ.StaminaBuffDec, False, False)
        PSQ.StaminaBuffInc = value / 100.0 + PSQ.StaminaBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "StaminaBuffDec"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 100, 0, PSQ.StaminaBuffInc - value / 100.0 - PSQ.StaminaBuffDec, False, False)
        PSQ.StaminaBuffInc = PSQ.StaminaBuffInc - value / 100.0 - PSQ.StaminaBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 101, 0, -value / 100.0, False, False)
        PSQ.StaminaBuffDec = -value / 100.0
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "CarryBuffInc"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 102, 0, value / 100.0 + PSQ.CarryBuffDec, False, False)
        PSQ.CarryBuffInc = value / 100.0 + PSQ.CarryBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "CarryBuffDec"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 102, 0, PSQ.CarryBuffInc - value / 100.0 - PSQ.CarryBuffDec, False, False)
        PSQ.CarryBuffInc = PSQ.CarryBuffInc - value / 100.0 - PSQ.CarryBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 103, 0, -value / 100.0, False, False)
        PSQ.CarryBuffDec = -value / 100.0
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HealthRateBuffInc"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 104, 0, value + PSQ.HealthRateBuffDec, False, False)
        PSQ.HealthRateBuffInc = value + PSQ.HealthRateBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "HealthRateBuffDec"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 104, 0, PSQ.HealthRateBuffInc - value - PSQ.HealthRateBuffDec, False, False)
        PSQ.HealthRateBuffInc = PSQ.HealthRateBuffInc - value - PSQ.HealthRateBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 105, 0, -value, False, False)
        PSQ.HealthRateBuffDec = -value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "MagickaRateBuffInc"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 106, 0, value + PSQ.MagickaRateBuffDec, False, False)
        PSQ.MagickaRateBuffInc = value + PSQ.MagickaRateBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "MagickaRateBuffDec"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 106, 0, PSQ.MagickaRateBuffInc - value - PSQ.MagickaRateBuffDec, False, False)
        PSQ.MagickaRateBuffInc = PSQ.MagickaRateBuffInc - value - PSQ.MagickaRateBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 107, 0, -value, False, False)
        PSQ.MagickaRateBuffDec = -value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "StaminaRateBuffInc"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 108, 0, value + PSQ.StaminaRateBuffDec, False, False)
        PSQ.StaminaRateBuffInc = value + PSQ.StaminaRateBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "StaminaRateBuffDec"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 108, 0, PSQ.StaminaRateBuffInc - value - PSQ.StaminaRateBuffDec, False, False)
        PSQ.StaminaRateBuffInc = PSQ.StaminaRateBuffInc - value - PSQ.StaminaRateBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 109, 0, -value, False, False)
        PSQ.StaminaRateBuffDec = -value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SpeedBuffInc"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 110, 0, value + PSQ.SpeedBuffDec, False, False)
        PSQ.SpeedBuffInc = value + PSQ.SpeedBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "SpeedBuffDec"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 110, 0, PSQ.SpeedBuffInc - value - PSQ.SpeedBuffDec, False, False)
        PSQ.SpeedBuffInc = PSQ.SpeedBuffInc - value - PSQ.SpeedBuffDec
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 111, 0, -value, False, False)
        PSQ.SpeedBuffDec = -value
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FortifyDestructionMult"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 112, 0, value / 100.0, False, False)
        PSQ.FortifyDestructionMult = value / 100.0
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "FortifyIllusionMult"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 113, 0, value / 100.0, False, False)
        PSQ.FortifyIllusionMult = value / 100.0
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "MagicResistanceMult"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 114, 0, value / 100.0, False, False)
        PSQ.MagicResistanceMult = value / 100.0
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCSuccubusHeight"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      storageutil.SetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformHeight", value)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCSuccubusButt"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      storageutil.SetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformButt", value)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCSuccubusGenitals"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      storageutil.SetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformGenitals", value)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCSuccubusScrotum"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      storageutil.SetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformScrotum", value)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    EndIf
EndFunction

Function panel47_henshincaution_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_HenshinCautionInfo")
EndFunction

Function panel47_henshinskin_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "启用变身肤色。关闭后在退出菜单时恢复备份的原肤色；不替换身体贴图。")
EndFunction

Function panel47_henshinskin_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQ.SetAppearanceColorEnabled(0, !PSQ.HenshinSkin)
EndFunction

Function panel47_henshinskincolorfulness_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "肤色覆盖强度：0为透明，255为完整覆盖。关闭菜单后刷新。")
EndFunction

Function panel47_henshinskincolorfulness_onslideracceptst(Int request47, Float Value)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQ.SaveAppearanceColor(2, Value as Int)
EndFunction

Function panel47_henshinskincolorfulness_onslideropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.PSQSkinColorAlpha as Float)
      PSQPanel47.DialogFloat(request47, "default", 255.0)
      PSQPanel47.Range(request47, 0.0, 255.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
EndFunction

Function panel47_hideoriginalaccessories_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "变身时隐藏仍穿着的原有附加装备，保留其护甲、附魔及其他装备效果；不移入储物空间。与变身衣服冲突的槽位仍正常替换，帽子和包含身体的模型保留卸装规则。退出恢复可见，读档和模型重建后重新检查。关闭会立即恢复可见，之后变身使用原卸下方式。隐藏不保证停止物理运算或提高帧率；缺少PSQ外观组件时回退原流程。")
EndFunction

Function panel47_hideoriginalaccessories_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQ.SetOriginalEquipmentHideEnabled(!PSQ.GetOriginalEquipmentHideEnabled())
EndFunction

Function panel47_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If PSQPanel47.Key(request47) == "SuccubusStorageSpell"
      PSQPanel47.Info(request47, "$PSQ_StorageRankInfo")
      Return
    EndIf
    String ThrallOption = PSQPanel47.Key(request47)
    If ThrallOption == "SuccubusCurseSpell" || ThrallOption == "ThrallRefresh"
      PSQPanel47.Info(request47, "$PSQ_ThrallInfo")
      Return
    ElseIf Self.GetThrallActionSlot(ThrallOption) >= 0
      PSQPanel47.Info(request47, "$PSQ_ThrallActionsInfo")
      Return
    ElseIf ThrallOption == "SuccubusArousalCloakSpell"
      PSQPanel47.Info(request47, "$PSQ_ThrallPoisonInfo")
      Return
    EndIf
    String Option = PSQPanel47.Key(request47)
    Int ManagedIndex = Self.GetManagedAbilityIndex(Option)
    If ManagedIndex >= 0
      PSQPanel47.Info(request47, ("等级解锁要求：魅魔 " + PSQ.GetManagedAbilityUnlockRank(ManagedIndex) as String) + " 级。只有自主设置模式可以修改单项开关。")
      Return
    EndIf
    If Option == "EnableDrain"
      If PSQ.EnableDrain
        PSQPanel47.Info(request47, "$PSQ_EnableDrainInfo1")
      Else
        PSQPanel47.Info(request47, "$PSQ_EnableDrainInfo2")
      EndIf
    ElseIf Option == "AllowHybrid"
      PSQPanel47.Info(request47, "$PSQ_AllowHybridInfo")
    ElseIf Option == "AllowDrainFromFemale"
      If !PSQ.AllowDrainFromFemale
        PSQPanel47.Info(request47, "$PSQ_EnableDrainFemaleInfo1")
      Else
        PSQPanel47.Info(request47, "$PSQ_EnableDrainFemaleInfo2")
      EndIf
    ElseIf Option == "AllowDrainFromBeast"
      If !PSQ.AllowDrainFromBeast
        PSQPanel47.Info(request47, "$PSQ_EnableDrainBeastInfo1")
      Else
        PSQPanel47.Info(request47, "$PSQ_EnableDrainBeastInfo2")
      EndIf
    ElseIf Option == "AllowDrainFromUndead"
      If !PSQ.AllowDrainFromUndead
        PSQPanel47.Info(request47, "$PSQ_EnableDrainUndeadInfo1")
      Else
        PSQPanel47.Info(request47, "$PSQ_EnableDrainUndeadInfo2")
      EndIf
    ElseIf Option == "ExtractSemenPotion"
      If !PSQ.ExtractSemenPotion
        PSQPanel47.Info(request47, "$PSQ_EnableSemenPotionInfo1")
      Else
        PSQPanel47.Info(request47, "$PSQ_EnableSemenPotionInfo2")
      EndIf
    ElseIf Option == "AutoExtractSemenPotion"
      PSQPanel47.Info(request47, "$PSQ_SuccubusExtractPotionAutoCheckInfo")
    ElseIf Option == "EnableSoulTrap"
      If !PSQ.EnableSoulTrap
        PSQPanel47.Info(request47, "$PSQ_EnableDrainSoulTrapInfo1")
      Else
        PSQPanel47.Info(request47, "$PSQ_EnableDrainSoulTrapInfo2")
      EndIf
    ElseIf Option == "AllowKill"
      If PSQ.AllowKill
        PSQPanel47.Info(request47, "$PSQ_EnableDrainDeathInfo1")
      Else
        PSQPanel47.Info(request47, "$PSQ_EnableDrainDeathInfo2")
      EndIf
    ElseIf Option == "EnableCaptive"
      PSQPanel47.Info(request47, "$PSQ_EnableCaptiveInfo")
    ElseIf Option == "UseArousalAtDrain"
      PSQPanel47.Info(request47, "$PSQ_UseArousalAtDrainInfo")
    ElseIf Option == "EnableSatiationNotification"
      If PSQ.EnableSatiationNotification
        PSQPanel47.Info(request47, "$PSQ_EnableNotificationInfo1")
      Else
        PSQPanel47.Info(request47, "$PSQ_EnableNotificationInfo2")
      EndIf
    ElseIf Option == "EnableStarvation"
      If PSQ.EnableStarvation
        PSQPanel47.Info(request47, "$PSQ_EnableStarvationDeathInfo1")
      Else
        PSQPanel47.Info(request47, "$PSQ_EnableStarvationDeathInfo2")
      EndIf
    ElseIf Option == "FluidNeedArousal"
      PSQPanel47.Info(request47, "$PSQ_FluidNeedArousalInfo")
    ElseIf Option == "HenshinIsCrime"
      PSQPanel47.Info(request47, "$PSQ_HenshinIsCrimeInfo")
    ElseIf Option == "HenshinFear"
      PSQPanel47.Info(request47, "$PSQ_HenshinFearInfo")
    ElseIf Option == "ArousedForceTransform"
      PSQPanel47.Info(request47, "$PSQ_ArousedForceTransformInfo")
    ElseIf Option == "ArousedForceDeTransform"
      PSQPanel47.Info(request47, "$PSQ_ArousedForceDeTransformInfo")
    ElseIf False
      PSQPanel47.Info(request47, "$PSQ_PhysicalWeaknessInfo")
    ElseIf Option == "StopEnergyConsuming"
      If !PSQ.StopEnergyConsuming
        PSQPanel47.Info(request47, "$PSQ_PauseEnergyConsumingInfo1")
      Else
        PSQPanel47.Info(request47, "$PSQ_PauseEnergyConsumingInfo2")
      EndIf
    ElseIf Option == "EnergyConsumptionPerMax"
      PSQPanel47.Info(request47, "$PSQ_ConsumptionRateInfo")
    ElseIf Option == "WingMaxJumpHeight"
      if !PSQ.CanControlWingflightPolicy()
        PSQPanel47.Info(request47, "独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
        return
      endif
      PSQPanel47.Info(request47, "通过 Wingflight 的翼装跳跃倍率实现，不再用 PSQ 全局跳高叠加。飞行升力、速度和体力在 Wingflight 菜单中调整。")
    ElseIf Option == "RestoreMagickaMAX"
      PSQPanel47.Info(request47, "$PSQ_ConversionEnergyMagickaInfo")
    EndIf
EndFunction

Function panel47_onoptionhighlight(Int request47, Int Option)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Option == 702
      PSQPanel47.Info(request47, "$PSQ_TransformBuffInfo")
    ElseIf Option == 701
      PSQPanel47.Info(request47, "$PSQ_TransformBodyInfo")
    ElseIf Option == 703
      PSQPanel47.Info(request47, "$PSQ_DigestionModeInfo")
    ElseIf Option == SatiationModeOption
      PSQPanel47.Info(request47, "$PSQ_SatiationModeInfo")
    ElseIf Option == DragonSoulModeOption
      PSQPanel47.Info(request47, "$PSQ_DragonSoulInfo")
    Else
    EndIf
EndFunction

Function panel47_onoptionmenuaccept(Int request47, Int Option, Int Selection)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Option == 702
      If Selection >= 0 && Selection <= 2
        PSQ.SetTransformBuffMode(Selection)
      EndIf
    ElseIf Option == 701
      Int Count = PSQ.GetTransformBodyPresetCount(-1, False)
      Int BodyPageCount = (Count + 119) / 120
      If BodyPageCount < 1
        BodyPageCount = 1
      EndIf
      If Selection == 1
        BodyChangeMenuPage -= 1
        If BodyChangeMenuPage < 0
          BodyChangeMenuPage = BodyPageCount - 1
        EndIf
      ElseIf Selection == 2
        BodyChangeMenuPage = (BodyChangeMenuPage + 1) % BodyPageCount
      ElseIf Selection == 0
        If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236 && (!BodyMenuRace || PSQAppearance.MenuListChoice(PSQ.PlayerRef, BodyMenuRace, 0, 0, BodyMenuEpoch, PSQ.GetPSQLoadEpoch(), 0, 1) < 0)
          PSQPanel47.Message(request47, "身形列表已变化，请重新打开菜单。")
          Return
        EndIf
        If PSQ.SetSuccubusBodySelection(0)
        EndIf
      ElseIf Selection >= 3 && Selection < BodyChangeMenuCount + 3
        If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
          Int LocalIndex = Selection - 3
          String[] ActiveID = PSQAppearance.MenuBodyPageIDs(PSQ, BodyChangeMenuOffset + LocalIndex, 1)
          If !BodyMenuRace || PSQAppearance.MenuListChoice(PSQ.PlayerRef, BodyMenuRace, 0, 0, BodyMenuEpoch, PSQ.GetPSQLoadEpoch(), LocalIndex, BodyChangeMenuCount) < 0 || !BodyMenuIDs || LocalIndex >= BodyMenuIDs.Length || !ActiveID || ActiveID.Length != 1 || ActiveID[0] != BodyMenuIDs[LocalIndex]
            PSQPanel47.Message(request47, "身形列表已变化，请重新打开菜单。")
            Return
          EndIf
        EndIf
        If PSQ.SetSuccubusBodySelection(BodyChangeMenuOffset + Selection - 2)
        EndIf
      EndIf
    ElseIf Option == 703
      If Selection >= 0 && Selection <= 2
        If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 136, Selection, 0.0, False, False)
          PSQ.DigestionMode = Selection
        EndIf
      EndIf
    ElseIf Option == SatiationModeOption
      If Selection >= 0 && Selection <= 2
        PSQ.SetSatiationEffectMode(Selection)
      EndIf
    ElseIf Option == DragonSoulModeOption
      If Selection >= 0 && Selection <= 2
        DragonSoulExchangeMode = Selection
      EndIf
    Else
    EndIf
EndFunction

Function panel47_onoptionmenuopen(Int request47, Int Option)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Option == 702
      String[] Modes = new String[3]
      Modes[0] = "$PSQ_TransformBuffOff"
      Modes[1] = "$PSQ_TransformBuffRank"
      Modes[2] = "$PSQ_TransformBuffManual"
      PSQPanel47.Choices(request47, Modes)
      PSQPanel47.DialogInt(request47, "start", PSQ.GetTransformBuffMode())
      PSQPanel47.DialogInt(request47, "default", 1)
    ElseIf Option == 701
      PSQ.MigrateTransformPresetCatalog(-1, False)
      Int Count = PSQ.GetTransformBodyPresetCount(-1, False)
      If !PSQ.HasBodyChangeNGAPI()
        PSQPanel47.Message(request47, "$PSQ_BCNGRequirementInfo")
      EndIf
      If Count < 0
        Count = 0
      EndIf
      Int BodyPageCount = (Count + 119) / 120
      If BodyPageCount < 1
        BodyPageCount = 1
      EndIf
      If BodyChangeMenuPage < 0 || BodyChangeMenuPage >= BodyPageCount
        BodyChangeMenuPage = 0
      EndIf
      BodyChangeMenuOffset = BodyChangeMenuPage * 120
      BodyChangeMenuCount = Count - BodyChangeMenuOffset
      If BodyChangeMenuCount > 120
        BodyChangeMenuCount = 120
      EndIf
      String[] BodyOptions = Utility.CreateStringArray(BodyChangeMenuCount + 3, "")
      BodyOptions[0] = "$PSQ_BodyNoChange"
      BodyOptions[1] = "$PSQ_BCNGPreviousPage"
      BodyOptions[2] = "$PSQ_BCNGNextPage"
      If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
        BodyMenuEpoch = PSQ.GetPSQLoadEpoch()
        BodyMenuRace = PSQ.PlayerRef.GetRace()
        BodyMenuIDs = PSQAppearance.MenuBodyPageIDs(PSQ, BodyChangeMenuOffset, BodyChangeMenuCount)
      EndIf
      Int i = 0
      While i < BodyChangeMenuCount
        BodyOptions[i + 3] = PSQ.GetTransformBodyPresetName(BodyChangeMenuOffset + i + 1, -1, False)
        i += 1
      EndWhile
      Int Start = PSQ.SuccubusBodySelection - BodyChangeMenuOffset + 2
      If Start < 3 || Start >= BodyOptions.Length
        Start = 0
      EndIf
      PSQPanel47.Choices(request47, BodyOptions)
      PSQPanel47.DialogInt(request47, "start", Start)
      PSQPanel47.DialogInt(request47, "default", 0)
    ElseIf Option == 703
      String[] DigestionModes = new String[3]
      DigestionModes[0] = "$PSQ_DigestionAuto"
      DigestionModes[1] = "$PSQ_DigestionBoth"
      DigestionModes[2] = "$PSQ_DigestionActive"
      PSQPanel47.Choices(request47, DigestionModes)
      PSQPanel47.DialogInt(request47, "start", PSQ.GetDigestionMode())
      PSQPanel47.DialogInt(request47, "default", 1)
    ElseIf Option == SatiationModeOption
      String[] SatiationModes = new String[2]
      SatiationModes[0] = "$PSQ_SatiationOff"
      SatiationModes[1] = "$PSQ_SatiationXPMode"
      PSQPanel47.Choices(request47, SatiationModes)
      PSQPanel47.DialogInt(request47, "start", PSQ.GetSatiationEffectMode())
      PSQPanel47.DialogInt(request47, "default", 0)
    ElseIf Option == DragonSoulModeOption
      String[] modes = new String[3]
      modes[0] = "$PSQ_DragonSoulModeOff"
      modes[1] = "$PSQ_DragonSoulModeEnergy"
      modes[2] = "$PSQ_DragonSoulModeEnergyPerk"
      PSQPanel47.Choices(request47, modes)
      PSQPanel47.DialogInt(request47, "start", DragonSoulExchangeMode)
      PSQPanel47.DialogInt(request47, "default", 2)
    Else
    EndIf
EndFunction

Function panel47_onpagereset(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.TextRow(request47, "HenshinCaution", "$PSQ_HenshinCaution", "", 0, "text")
      PSQPanel47.TextRow(request47, "BodySelection", "$PSQ_TransformBodySelection", Self.GetTransformBodySelectionName(), 0, "menu")
      Self.Panel47_AddTransformSkinControls(request47)
      PSQPanel47.ColorRow(request47, "PSQSkinColor", "$PSQ_HenshinSkinColor", PSQ.PSQSkinColor, 0)
      PSQPanel47.SliderRow(request47, "HenshinSkinColorfulness", "$PSQ_HenshinSkinAlpha", PSQ.PSQSkinColorAlpha as Float, "{0}", 0)
      PSQPanel47.TextRow(request47, "SetSkinColor", "", "$PSQ_SetSkinColor", 0, "text")
      PSQPanel47.TextRow(request47, "SuccubusEyeMaterial", "$PSQ_SelectEyeMaterial", Self.GetSelectedEyeMaterialMenuName(), 0, "menu")
      PSQPanel47.TextRow(request47, "SwitchWings", "$PSQ_SwitchWings", Self.GetPlayerWingSelectionLabel(), 0, "menu")
      PSQPanel47.TextRow(request47, "TransformPart3", "$PSQ_TransformPart3", Self.GetIndependentPartLabel(3), 0, "menu")
      PSQPanel47.TextRow(request47, "TransformPart4", "$PSQ_TransformPart4", Self.GetIndependentPartLabel(4), 0, "menu")
      PSQPanel47.TextRow(request47, "TransformPart0", "$PSQ_TransformPart0", Self.GetIndependentPartLabel(0), 0, "menu")
      PSQPanel47.TextRow(request47, "TransformPart1", "$PSQ_TransformPart1", Self.GetIndependentPartLabel(1), 0, "menu")
      PSQPanel47.TextRow(request47, "TransformPart2", "$PSQ_TransformPart2", Self.GetIndependentPartLabel(2), 0, "menu")
      PSQPanel47.ToggleRow(request47, "HenshinPenis", "$PSQ_EnableHenshinPenis", PSQ.HenshinPenis, 0)
      PSQPanel47.TextRow(request47, "TransformHairMenu", "$PSQ_TransformHairSelect", Self.GetTransformHairLabel(PSQ.SuccubusHairSelection), 0, "menu")
      PSQPanel47.ToggleRow(request47, "HenshinHairColor", "$PSQ_EnableHenshinHairColor", PSQ.HenshinHairColor, 0)
      PSQPanel47.ColorRow(request47, "PSQSuccubusHairColorInt", "$PSQ_HairColor", PSQ.PSQSuccubusHairColorInt, 0)
      PSQPanel47.TextRow(request47, "SetHairColor", "", "$PSQ_SetHairColor", 0, "text")
      PSQPanel47.ToggleRow(request47, "EnableSuccubusSpellBooster", "$PSQ_EnableSuccubusSpellBooster", PSQ.GetContinuousOptionEnabled(10), Self.GetContinuousOptionsFlags())
      PSQPanel47.ToggleRow(request47, "CanWalkOnTheWater", "$PSQ_CanWalkOnTheWater", PSQ.CanWalkOnTheWater, 0)
      PSQPanel47.ToggleRow(request47, "HenshinIsCrime", "$PSQ_HenshinIsCrime", PSQ.HenshinIsCrime, 0)
      PSQPanel47.ToggleRow(request47, "HenshinFear", "$PSQ_HenshinFear", PSQ.HenshinFear, 0)
      PSQPanel47.TextRow(request47, "TransformBuffMode", "$PSQ_HenshinBuff", Self.GetTransformBuffModeName(), 0, "menu")
      Int TransformBuffFlags = 1
      If PSQ.GetTransformBuffMode() == 2
        TransformBuffFlags = 0
      EndIf
      PSQPanel47.SliderRow(request47, "HenshinBuffRateHealth", "$PSQ_HenshinBuffRateHealth", PSQ.GetTransformBuffRate(0), "{0} %", TransformBuffFlags)
      PSQPanel47.SliderRow(request47, "HenshinBuffRateMagicka", "$PSQ_HenshinBuffRateMagicka", PSQ.GetTransformBuffRate(1), "{0} %", TransformBuffFlags)
      PSQPanel47.SliderRow(request47, "HenshinBuffRateStamina", "$PSQ_HenshinBuffRateStamina", PSQ.GetTransformBuffRate(2), "{0} %", TransformBuffFlags)
      PSQPanel47.SliderRow(request47, "HenshinBuffRateCarry", "$PSQ_HenshinBuffRateCarry", PSQ.GetTransformBuffRate(3), "{0} %", TransformBuffFlags)
      PSQPanel47.SliderRow(request47, "SuccubusArmorMagnitude", "$PSQ_TransformArmorPerRank", PSQ.GetTransformArmorPerRank(), "{0}", TransformBuffFlags)
      PSQPanel47.TextRow(request47, "ArmorCurrent", "$PSQ_TransformArmorCurrent", (PSQ.GetTransformArmorBonus() as Int) as String + "点", 1, "read")
      PSQPanel47.ToggleRow(request47, "ArousedForceTransform", "$PSQ_ArousedForceTransform", PSQ.ArousedForceTransform, 0)
      PSQPanel47.SliderRow(request47, "TransformThreshold", "$PSQ_TransformThreshold", PSQ.TransformThreshold, "{0}", 0)
      PSQPanel47.ToggleRow(request47, "ArousedForceDeTransform", "$PSQ_ArousedForceDeTransform", PSQ.ArousedForceDeTransform, 0)
      PSQPanel47.SliderRow(request47, "DeTransformThreshold", "$PSQ_DeTransformThreshold", PSQ.DeTransformThreshold, "{0}", 0)
      PSQPanel47.ToggleRow(request47, "AllowHenshinAddExposure", "$AllowHenshinAddExposure", PSQ.AllowHenshinAddExposure, 0)
      PSQPanel47.ToggleRow(request47, "AllowHenshinConsumeEnergy", "$AllowHenshinConsumeEnergy", PSQ.AllowHenshinConsumeEnergy, 0)
      PSQPanel47.SliderRow(request47, "HenshinConsumeEnergy", "$HenshinConsumeEnergy", PSQ.HenshinConsumeEnergy, "{1}", 0)
EndFunction

Function panel47_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Int ContinuousIndex = Self.GetContinuousOptionIndex(PSQPanel47.Key(request47))
    If ContinuousIndex >= 0
      If PSQ.GetContinuousAbilityMode() == 2
        PSQ.ToggleManualContinuousOption(ContinuousIndex)
      EndIf
      Return
    EndIf
    Bool Guard = Self.IsPlayerAppearanceSetting(PSQPanel47.Key(request47))
    If Guard && !PSQ.BeginAppearanceEdit()
      Return
    EndIf
    Int MenuAppearanceOwner = PSQ.AppearanceOperationId
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, Guard)
      Return
    EndIf
    Self.panel47_handleappearanceonselectst(request47, MenuAppearanceOwner, Guard)
    If Guard
      PSQ.EndAppearanceEdit(MenuAppearanceOwner)
    EndIf
EndFunction

Function panel47_onslideracceptst(Int request47, Float value)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Bool Guard = Self.IsPlayerAppearanceSetting(PSQPanel47.Key(request47))
    If Guard && !PSQ.BeginAppearanceEdit()
      Return
    EndIf
    Int MenuAppearanceOwner = PSQ.AppearanceOperationId
    If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, Guard)
      Return
    EndIf
    Self.panel47_handleappearanceonslideracceptst(request47, value, MenuAppearanceOwner, Guard)
    String ContinuousSlider = PSQPanel47.Key(request47)
    If PSQ.GetContinuousAbilityMode() == 2 && (ContinuousSlider == "FortifyDestructionMult" || ContinuousSlider == "FortifyIllusionMult" || ContinuousSlider == "MagicResistanceMult")
      PSQ.SyncContinuousAbilities(True)
    EndIf
    If Guard
      PSQ.EndAppearanceEdit(MenuAppearanceOwner)
    EndIf
EndFunction

Function panel47_onslideropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    String Option = PSQPanel47.Key(request47)
    If Option == "RapeArousalThreshold"
      PSQPanel47.DialogFloat(request47, "start", PSQ.RapeArousalThreshold as Float)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "RapeHealthThreshold"
      PSQPanel47.DialogFloat(request47, "start", PSQ.RapeHealthThreshold)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "RapeChance"
      PSQPanel47.DialogFloat(request47, "start", PSQ.RapeChance)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "RestoreMagickaMAX"
      PSQPanel47.DialogFloat(request47, "start", PSQ.RestoreMagickaMAX)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, 0.0, 3000.0)
      PSQPanel47.DialogFloat(request47, "step", 10.0)
    ElseIf Option == "WingMaxJumpHeight"
      if !PSQ.CanControlWingflightPolicy()
        PSQPanel47.Info(request47, "独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
        return
      endif
      PSQPanel47.DialogFloat(request47, "start", PSQ.WingMaxJumpHeight)
      PSQPanel47.DialogFloat(request47, "default", 300.0)
      PSQPanel47.Range(request47, 80.0, 2000.0)
      PSQPanel47.DialogFloat(request47, "step", 20.0)
    ElseIf Option == "DefaultJumpHeight"
      PSQPanel47.DialogFloat(request47, "start", PSQ.DefaultJumpHeight)
      PSQPanel47.DialogFloat(request47, "default", 76.0)
      PSQPanel47.Range(request47, 0.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "EnergyConsumptionPerMax"
      PSQPanel47.DialogFloat(request47, "start", PSQ.EnergyConsumptionPerMax)
      PSQPanel47.DialogFloat(request47, "default", 14.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "CanFlyingLevel"
      if !PSQ.CanControlWingflightPolicy()
        PSQPanel47.Info(request47, "独立飞行模式：Wingflight／OSYRN 自身设置生效；PSQ 专有等级、自动启用和翼装跳高控制不可用。")
        return
      endif
      PSQPanel47.DialogFloat(request47, "start", PSQ.CanFlyingLevel as Float)
      PSQPanel47.DialogFloat(request47, "default", 4.0)
      PSQPanel47.Range(request47, 1.0, 8.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "HenshinBuffRateHealth"
      If PSQ.GetTransformBuffMode() != 2
        Return
      EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.HenshinBuffRateHealth)
      PSQPanel47.DialogFloat(request47, "default", 50.0)
      PSQPanel47.Range(request47, 0.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 5.0)
    ElseIf Option == "HenshinBuffRateMagicka"
      If PSQ.GetTransformBuffMode() != 2
        Return
      EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.HenshinBuffRateMagicka)
      PSQPanel47.DialogFloat(request47, "default", 50.0)
      PSQPanel47.Range(request47, 0.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 5.0)
    ElseIf Option == "HenshinBuffRateStamina"
      If PSQ.GetTransformBuffMode() != 2
        Return
      EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.HenshinBuffRateStamina)
      PSQPanel47.DialogFloat(request47, "default", 50.0)
      PSQPanel47.Range(request47, 0.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 5.0)
    ElseIf Option == "HenshinBuffRateCarry"
      If PSQ.GetTransformBuffMode() != 2
        Return
      EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.HenshinBuffRateCarry)
      PSQPanel47.DialogFloat(request47, "default", 50.0)
      PSQPanel47.Range(request47, 0.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 5.0)
    ElseIf Option == "SuccubusArmorMagnitude"
      If PSQ.GetTransformBuffMode() != 2
        Return
      EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.SuccubusArmorMagnitude)
      PSQPanel47.DialogFloat(request47, "default", 50.0)
      PSQPanel47.Range(request47, 0.0, 500.0)
      PSQPanel47.DialogFloat(request47, "step", 5.0)
    ElseIf Option == "CumInflationIncrement"
      PSQPanel47.DialogFloat(request47, "start", PSQ.CumInflationIncrement)
      PSQPanel47.DialogFloat(request47, "default", 15.0)
      PSQPanel47.Range(request47, 1.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 5.0)
    ElseIf Option == "RequiredToFluid"
      PSQPanel47.DialogFloat(request47, "start", PSQ.RequiredToFluid)
      PSQPanel47.DialogFloat(request47, "default", 30.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "TransformThreshold"
      PSQPanel47.DialogFloat(request47, "start", PSQ.TransformThreshold)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "DeTransformThreshold"
      PSQPanel47.DialogFloat(request47, "start", PSQ.DeTransformThreshold)
      PSQPanel47.DialogFloat(request47, "default", 20.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "HenshinConsumeEnergy"
      PSQPanel47.DialogFloat(request47, "start", PSQ.HenshinConsumeEnergy)
      PSQPanel47.DialogFloat(request47, "default", 1.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "ChargeValueAuto"
      PSQPanel47.DialogFloat(request47, "start", PSQ.ChargeValueAuto)
      PSQPanel47.DialogFloat(request47, "default", 1000.0)
      PSQPanel47.Range(request47, 0.0, 10000.0)
      PSQPanel47.DialogFloat(request47, "step", 500.0)
    ElseIf Option == "EnergyBarX"
      PSQPanel47.DialogFloat(request47, "start", SEBU.EnergyBarX)
      PSQPanel47.DialogFloat(request47, "default", 495.0)
      PSQPanel47.Range(request47, 0.0, 1280.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "EnergyBarY"
      PSQPanel47.DialogFloat(request47, "start", SEBU.EnergyBarY)
      PSQPanel47.DialogFloat(request47, "default", 700.0)
      PSQPanel47.Range(request47, 0.0, 720.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "ColorChangeThreshould01"
      PSQPanel47.DialogFloat(request47, "start", SEBU.ColorChangeThreshould01 * 100.0)
      PSQPanel47.DialogFloat(request47, "default", 85.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "ColorChangeThreshould02"
      PSQPanel47.DialogFloat(request47, "start", SEBU.ColorChangeThreshould02 * 100.0)
      PSQPanel47.DialogFloat(request47, "default", 85.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "ColorChangeThreshould03"
      PSQPanel47.DialogFloat(request47, "start", SEBU.ColorChangeThreshould03 * 100.0)
      PSQPanel47.DialogFloat(request47, "default", 85.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "SuccubusNightEyeStrength"
      PSQPanel47.DialogFloat(request47, "start", PSQ.SuccubusNightEyeStrength)
      PSQPanel47.DialogFloat(request47, "default", 0.5)
      PSQPanel47.Range(request47, 0.0, 1.0)
      PSQPanel47.DialogFloat(request47, "step", 0.01)
    ElseIf Option == "SuccubusHeight"
      PSQPanel47.DialogFloat(request47, "start", PSQ.SuccubusHeight)
      PSQPanel47.DialogFloat(request47, "default", 1.0)
      PSQPanel47.Range(request47, 0.01, 6.0)
      PSQPanel47.DialogFloat(request47, "step", 0.01)
    ElseIf Option == "SuccubusButt"
      PSQPanel47.DialogFloat(request47, "start", PSQ.SuccubusButt)
      PSQPanel47.DialogFloat(request47, "default", 2.0)
      PSQPanel47.Range(request47, 0.01, 4.0)
      PSQPanel47.DialogFloat(request47, "step", 0.01)
    ElseIf Option == "SuccubusGenitals"
      PSQPanel47.DialogFloat(request47, "start", PSQ.SuccubusGenitals)
      PSQPanel47.DialogFloat(request47, "default", 2.0)
      PSQPanel47.Range(request47, 0.01, 6.0)
      PSQPanel47.DialogFloat(request47, "step", 0.01)
    ElseIf Option == "SuccubusScrotum"
      PSQPanel47.DialogFloat(request47, "start", PSQ.SuccubusScrotum)
      PSQPanel47.DialogFloat(request47, "default", 2.0)
      PSQPanel47.Range(request47, 0.01, 6.0)
      PSQPanel47.DialogFloat(request47, "step", 0.01)
    ElseIf Option == "HenshinSkinColorfulness"
      PSQPanel47.DialogFloat(request47, "start", PSQ.PSQSkinColorAlpha as Float)
      PSQPanel47.DialogFloat(request47, "default", 255.0)
      PSQPanel47.Range(request47, 0.0, 255.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "HealthBuffInc"
      PSQPanel47.DialogFloat(request47, "start", (PSQ.HealthBuffInc - PSQ.HealthBuffDec) * 100.0)
      PSQPanel47.DialogFloat(request47, "default", 40.0)
      PSQPanel47.Range(request47, -100.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "HealthBuffDec"
      PSQPanel47.DialogFloat(request47, "start", -PSQ.HealthBuffDec * 100.0)
      PSQPanel47.DialogFloat(request47, "default", -20.0)
      PSQPanel47.Range(request47, -100.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "MagickaBuffInc"
      PSQPanel47.DialogFloat(request47, "start", (PSQ.MagickaBuffInc - PSQ.MagickaBuffDec) * 100.0)
      PSQPanel47.DialogFloat(request47, "default", 40.0)
      PSQPanel47.Range(request47, -100.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "MagickaBuffDec"
      PSQPanel47.DialogFloat(request47, "start", -PSQ.MagickaBuffDec * 100.0)
      PSQPanel47.DialogFloat(request47, "default", -20.0)
      PSQPanel47.Range(request47, -100.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "StaminaBuffInc"
      PSQPanel47.DialogFloat(request47, "start", (PSQ.StaminaBuffInc - PSQ.StaminaBuffDec) * 100.0)
      PSQPanel47.DialogFloat(request47, "default", 40.0)
      PSQPanel47.Range(request47, -100.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "StaminaBuffDec"
      PSQPanel47.DialogFloat(request47, "start", -PSQ.StaminaBuffDec * 100.0)
      PSQPanel47.DialogFloat(request47, "default", -20.0)
      PSQPanel47.Range(request47, -100.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "CarryBuffInc"
      PSQPanel47.DialogFloat(request47, "start", (PSQ.CarryBuffInc - PSQ.CarryBuffDec) * 100.0)
      PSQPanel47.DialogFloat(request47, "default", 40.0)
      PSQPanel47.Range(request47, -100.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "CarryBuffDec"
      PSQPanel47.DialogFloat(request47, "start", -PSQ.CarryBuffDec * 100.0)
      PSQPanel47.DialogFloat(request47, "default", -20.0)
      PSQPanel47.Range(request47, -100.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "HealthRateBuffInc"
      PSQPanel47.DialogFloat(request47, "start", PSQ.HealthRateBuffInc - PSQ.HealthRateBuffDec)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, -200.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "HealthRateBuffDec"
      PSQPanel47.DialogFloat(request47, "start", -PSQ.HealthRateBuffDec)
      PSQPanel47.DialogFloat(request47, "default", -100.0)
      PSQPanel47.Range(request47, -200.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "MagickaRateBuffInc"
      PSQPanel47.DialogFloat(request47, "start", PSQ.MagickaRateBuffInc - PSQ.MagickaRateBuffDec)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, -200.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "MagickaRateBuffDec"
      PSQPanel47.DialogFloat(request47, "start", -PSQ.MagickaRateBuffDec)
      PSQPanel47.DialogFloat(request47, "default", -100.0)
      PSQPanel47.Range(request47, -200.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "StaminaRateBuffInc"
      PSQPanel47.DialogFloat(request47, "start", PSQ.StaminaRateBuffInc - PSQ.StaminaRateBuffDec)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, -200.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "StaminaRateBuffDec"
      PSQPanel47.DialogFloat(request47, "start", -PSQ.StaminaRateBuffDec)
      PSQPanel47.DialogFloat(request47, "default", -100.0)
      PSQPanel47.Range(request47, -200.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "SpeedBuffInc"
      PSQPanel47.DialogFloat(request47, "start", PSQ.SpeedBuffInc - PSQ.SpeedBuffDec)
      PSQPanel47.DialogFloat(request47, "default", 40.0)
      PSQPanel47.Range(request47, -100.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "SpeedBuffDec"
      PSQPanel47.DialogFloat(request47, "start", -PSQ.SpeedBuffDec)
      PSQPanel47.DialogFloat(request47, "default", -20.0)
      PSQPanel47.Range(request47, -100.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "FortifyDestructionMult"
      PSQPanel47.DialogFloat(request47, "start", PSQ.FortifyDestructionMult * 100.0)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, 0.0, 200.0)
    ElseIf Option == "FortifyIllusionMult"
      PSQPanel47.DialogFloat(request47, "start", PSQ.FortifyIllusionMult * 100.0)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, 0.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "MagicResistanceMult"
      PSQPanel47.DialogFloat(request47, "start", PSQ.MagicResistanceMult * 100.0)
      PSQPanel47.DialogFloat(request47, "default", 100.0)
      PSQPanel47.Range(request47, 0.0, 200.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
    ElseIf Option == "NPCSuccubusHeight"
      PSQPanel47.DialogFloat(request47, "start", storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformHeight", 0.0))
      PSQPanel47.DialogFloat(request47, "default", 2.0)
      PSQPanel47.Range(request47, 0.01, 5.0)
      PSQPanel47.DialogFloat(request47, "step", 0.01)
    ElseIf Option == "NPCSuccubusButt"
      PSQPanel47.DialogFloat(request47, "start", storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformButt", 0.0))
      PSQPanel47.DialogFloat(request47, "default", 2.0)
      PSQPanel47.Range(request47, 0.01, 5.0)
      PSQPanel47.DialogFloat(request47, "step", 0.01)
    ElseIf Option == "NPCSuccubusGenitals"
      PSQPanel47.DialogFloat(request47, "start", storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformGenitals", 0.0))
      PSQPanel47.DialogFloat(request47, "default", 2.0)
      PSQPanel47.Range(request47, 0.01, 5.0)
      PSQPanel47.DialogFloat(request47, "step", 0.01)
    ElseIf Option == "NPCSuccubusScrotum"
      PSQPanel47.DialogFloat(request47, "start", storageutil.GetFloatValue(SuccubusNPC as Form, "PSQ_NPCTransformScrotum", 0.0))
      PSQPanel47.DialogFloat(request47, "default", 2.0)
      PSQPanel47.Range(request47, 0.01, 5.0)
      PSQPanel47.DialogFloat(request47, "step", 0.01)
    EndIf
EndFunction

Function panel47_openbodymatchedwingmenu(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    String Key = "PSQ_WingChoices"
    storageutil.IntListClear(Self, Key)
    storageutil.IntListAdd(Self, Key, 0, True)
    Self.SaveOutfitMenuIdentity(Key)
    Armor[] Wings = Self.GetPlayerWingChoices(True)
    Int i = 0
    While i < Wings.Length
      If Wings[i] != None && (i >= 8 || PSQ.CanUseTransformOutfitChoice(5, i + 1))
        storageutil.IntListAdd(Self, Key, i + 1, True)
      EndIf
      i += 1
    EndWhile
    Int[] AWUIds
    String[] AWUNames
    If PSQ.IsIntegrationPluginLoaded("Animated Wings Ultimate.esp")
      AWUIds = JsonUtil.IntListToArray("PSQ/AWUWings", "ids")
      AWUNames = JsonUtil.StringListToArray("PSQ/AWUWings", "names")
      Int Total = AWUIds.Length
      i = 0
      While i < Total
        Int ID = AWUIds[i]
        If Game.GetFormFromFile(ID, "Animated Wings Ultimate.esp") as Spell
          storageutil.IntListAdd(Self, Key, -ID, True)
        EndIf
        i += 1
      EndWhile
    EndIf
    Int Count = storageutil.IntListCount(Self, Key)
    String[] Options = PapyrusUtil.StringArray(Count, "")
    Options[0] = "$PSQ_WingsSwitchOff"
    Int Start = 0
    i = 1
    While i < Count
      Int Raw = storageutil.IntListGet(Self, Key, i)
      If Raw < 0
        Options[i] = "AWU · " + AWUNames[AWUIds.Find(-Raw)]
        If PSQ.HenshinWings && PSQ.AWUWingID == -Raw
          Start = i
        EndIf
      ElseIf Raw <= 8
        Options[i] = Self.GetOutfitWingLabel(Raw)
      Else
        Options[i] = Wings[Raw - 1].GetName()
      EndIf
      If Raw > 0 && PSQ.HenshinWings && Wings[Raw - 1] == PSQ.GetTransformPartArmor(5)
        Start = i
      EndIf
      i += 1
    EndWhile
    PSQPanel47.Choices(request47, Options)
    PSQPanel47.DialogInt(request47, "start", Start)
    PSQPanel47.DialogInt(request47, "default", 0)
EndFunction

Function panel47_openindependentpartmenu(Int request47, Int Part)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    String Key = "PSQ_PartChoice" + Part
    storageutil.IntListClear(Self, Key)
    storageutil.IntListAdd(Self, Key, 0, True)
    Self.SaveOutfitMenuIdentity(Key)
    Int Limit = 8
    If Part == 3 && !psqracecompatibility.IsUBEActor(PSQ.PlayerRef)
      Limit += PSQ.GetOptionalHornCount()
    EndIf
    Int i = 1
    While i <= Limit
      If PSQ.CanUseTransformOutfitChoice(Part, i)
        storageutil.IntListAdd(Self, Key, i, True)
      EndIf
      i += 1
    EndWhile
    If Part != 3 && PSQ.CanUseTransformOutfitChoice(Part, 100)
      storageutil.IntListAdd(Self, Key, 100, True)
    EndIf
    Int Count = storageutil.IntListCount(Self, Key)
    String[] Options = PapyrusUtil.StringArray(Count, "")
    Options[0] = "$PSQ_PartSwitchOff"
    Int Selected = PSQ.GetTransformPartSelection(Part)
    Int Start = 0
    i = 1
    While i < Count
      Int Source = storageutil.IntListGet(Self, Key, i)
      Options[i] = PSQ.GetIndependentTransformPartName(Part, Source)
      If Source == Selected
        Start = i
      EndIf
      i += 1
    EndWhile
    PSQPanel47.Choices(request47, Options)
    PSQPanel47.DialogInt(request47, "start", Start)
    PSQPanel47.DialogInt(request47, "default", 0)
EndFunction

Function panel47_psqskincolor_oncoloracceptst(Int request47, Int Color)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQ.SaveAppearanceColor(0, Color)
      PSQPanel47.Info(request47, "肤色已保存。启用皮肤变色后，关闭菜单应用；变身进行中会等待安全时机。")
EndFunction

Function panel47_psqskincolor_oncoloropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogInt(request47, "start", PSQ.PSQSkinColor)
      PSQPanel47.DialogInt(request47, "default", PSQ.PSQSkinColor)
EndFunction

Function panel47_psqskincolor_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "设置变身肤色。正常形态与变身形态均可保存；关闭菜单后刷新，不修改原肤色备份。")
EndFunction

Function panel47_psqsuccubushaircolorint_oncoloracceptst(Int request47, Int Color)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQ.SaveAppearanceColor(1, Color)
EndFunction

Function panel47_psqsuccubushaircolorint_oncoloropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogInt(request47, "start", PSQ.PSQSuccubusHairColorInt)
      PSQPanel47.DialogInt(request47, "default", PSQ.PSQSuccubusHairColorInt)
EndFunction

Function panel47_psqsuccubushaircolorint_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "设置变身发色。两种形态均可保存，启用发色变换后在关闭菜单时刷新。")
EndFunction

Function panel47_sethaircolor_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_SethairColorInfo")
EndFunction

Function panel47_sethaircolor_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !PSQ.BeginAppearanceEdit()
        Return
      EndIf
      Int MenuAppearanceOwner = PSQ.AppearanceOperationId
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      Int PendingAppearanceValue1 = PSQ.PlayerRef.GetLeveledActorBase().GetHairColor().GetColor()
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
        Int Result = PSQAppearance.MenuColorCommit(PSQ, 1, PendingAppearanceValue1, MenuAppearanceOwner, PSQ.GetPSQLoadEpoch(), True)
        If Result != 0
          If Result > 0
          PSQ.SyncTransformHairColor(MenuAppearanceOwner, True)
          EndIf
          PSQ.EndAppearanceEdit(MenuAppearanceOwner)
          Return
        EndIf
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 115, PendingAppearanceValue1, 0.0, False, False)
        PSQ.PSQSuccubusHairColorInt = PendingAppearanceValue1
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      PSQ.SyncTransformHairColor(MenuAppearanceOwner, True)
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      PSQ.EndAppearanceEdit(MenuAppearanceOwner)
EndFunction

Function panel47_setskincolor_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_SetSkinColorInfo")
EndFunction

Function panel47_setskincolor_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !PSQ.BeginAppearanceEdit()
        Return
      EndIf
      Int MenuAppearanceOwner = PSQ.AppearanceOperationId
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      Int PendingAppearanceValue1 = Game.GetTintMaskColor(6, 0)
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
        Int Result = PSQAppearance.MenuColorCommit(PSQ, 5, PendingAppearanceValue1, MenuAppearanceOwner, PSQ.GetPSQLoadEpoch(), True)
        If Result != 0
          If Result > 0
          EndIf
          PSQ.EndAppearanceEdit(MenuAppearanceOwner)
          Return
        EndIf
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 95, PendingAppearanceValue1, 0.0, False, False)
        PSQ.PSQSkinColor = PendingAppearanceValue1
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      Int PendingAppearanceValue2 = colorcomponent.GetAlpha(PSQ.PSQSkinColor)
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 94, PendingAppearanceValue2, 0.0, False, False)
        PSQ.PSQSkinColorAlpha = PendingAppearanceValue2
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      PSQ.EndAppearanceEdit(MenuAppearanceOwner)
EndFunction

Function panel47_succubuseyematerial_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_SelectEyeMaterialInfo")
EndFunction

Function panel47_succubuseyematerial_onmenuacceptst(Int request47, Int i)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !PSQ.BeginAppearanceEdit()
        Return
      EndIf
      Int MenuAppearanceOwner = PSQ.AppearanceOperationId
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      Self.panel47_applyplayereyechoice(request47, i, MenuAppearanceOwner, True)
      PSQ.EndAppearanceEdit(MenuAppearanceOwner)
EndFunction

Function panel47_succubuseyematerial_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Int Count = PSQ.GetSuccubusEyeMaterialCount()
      If Count < 0 || Count > 127
        Return
      EndIf
      String[] Options = Utility.CreateStringArray(Count + 1, "")
      Options[0] = "$PSQ_EyeNoChange"
      Int i = 0
      While i < Count
        Options[i + 1] = PSQ.GetSuccubusEyeMaterialName(i + 1)
        If PSQ.GetExternalEyeTexture(i + 1, -1, False) == None
          Options[i + 1] = Options[i + 1] + "（缺少Tullius Eyes或对应材质）"
        EndIf
        i += 1
      EndWhile
      Int Selected = 0
      If PSQ.HenshinEyes
        Selected = PSQ.SuccubusEyeMaterialSelection
        If Selected < 1 || Selected > Count
          Selected = 1
        EndIf
      EndIf
      PSQPanel47.Choices(request47, Options)
      PSQPanel47.DialogInt(request47, "start", Selected)
      PSQPanel47.DialogInt(request47, "default", 0)
EndFunction

Function panel47_switchwings_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_WingsSwitchInfo")
EndFunction

Function panel47_switchwings_onmenuacceptst(Int request47, Int i)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If i > 0
        If !Self.IsOutfitMenuIdentityCurrent("PSQ_WingChoices") || i >= storageutil.IntListCount(Self, "PSQ_WingChoices")
          PSQPanel47.Message(request47, "服装列表已变化，请重新打开菜单。")
          Return
        EndIf
        i = storageutil.IntListGet(Self, "PSQ_WingChoices", i)
      EndIf
      If !PSQ.BeginAppearanceEdit()
        Return
      EndIf
      Int MenuAppearanceOwner = PSQ.AppearanceOperationId
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      Self.panel47_applyplayerwingchoice(request47, i, MenuAppearanceOwner, True)
      PSQ.EndAppearanceEdit(MenuAppearanceOwner)
EndFunction

Function panel47_switchwings_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_openbodymatchedwingmenu(request47)
EndFunction

Function panel47_transformhairmenu_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_TransformHairInfo")
EndFunction

Function panel47_transformhairmenu_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !PSQ.BeginAppearanceEdit()
        Return
      EndIf
      Int MenuAppearanceOwner = PSQ.AppearanceOperationId
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      Self.panel47_applyplayerhairchoice(request47, Choice, MenuAppearanceOwner, True)
      PSQ.EndAppearanceEdit(MenuAppearanceOwner)
EndFunction

Function panel47_transformhairmenu_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      String[] Options = new String[5]
      Int i = 0
      While i < 5
        Options[i] = Self.GetTransformHairLabel(i)
        i += 1
      EndWhile
      PSQPanel47.Choices(request47, Options)
      PSQPanel47.DialogInt(request47, "start", PSQ.SuccubusHairSelection)
      PSQPanel47.DialogInt(request47, "default", 0)
EndFunction

Function panel47_transformpart0_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_IndependentPartInfo")
EndFunction

Function panel47_transformpart0_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_acceptindependentpartmenu(request47, 0, Choice)
EndFunction

Function panel47_transformpart0_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_openindependentpartmenu(request47, 0)
EndFunction

Function panel47_transformpart1_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_IndependentPartInfo")
EndFunction

Function panel47_transformpart1_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_acceptindependentpartmenu(request47, 1, Choice)
EndFunction

Function panel47_transformpart1_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_openindependentpartmenu(request47, 1)
EndFunction

Function panel47_transformpart2_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_IndependentPartInfo")
EndFunction

Function panel47_transformpart2_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_acceptindependentpartmenu(request47, 2, Choice)
EndFunction

Function panel47_transformpart2_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_openindependentpartmenu(request47, 2)
EndFunction

Function panel47_transformpart3_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_IndependentPartInfo")
EndFunction

Function panel47_transformpart3_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_acceptindependentpartmenu(request47, 3, Choice)
EndFunction

Function panel47_transformpart3_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_openindependentpartmenu(request47, 3)
EndFunction

Function panel47_transformpart4_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_IndependentPartInfo")
EndFunction

Function panel47_transformpart4_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_acceptindependentpartmenu(request47, 4, Choice)
EndFunction

Function panel47_transformpart4_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel47_openindependentpartmenu(request47, 4)
EndFunction

Function panel48_acceptsuccubusthralleyesmenu(Int request47, Int Slot, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If !PSQ.SetSuccubusThrallEyes(Slot, Choice)
      PSQPanel47.Message(request47, "$PSQ_ThrallEyeUnavailable")
    EndIf
EndFunction

Function panel48_acceptsuccubusthralltattoomenu(Int request47, Int Slot, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Choice < 0 || Choice >= 18
      Return
    EndIf
    If !PSQ.SetSuccubusThrallTattoo(Slot, Choice + 1)
      PSQPanel47.Message(request47, "$PSQ_ThrallTattooUnavailable")
    EndIf
EndFunction

Function panel48_attributedrainmode_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_AttributeDrainInfo")
EndFunction

Function panel48_attributedrainmode_onmenuacceptst(Int request47, Int Mode)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If Mode < 0 || Mode > 1
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 143, Mode, 0.0, False, False)
        PSQ.AttributeDrainMode = Mode
      EndIf
EndFunction

Function panel48_attributedrainmode_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      String[] Modes = new String[2]
      Modes[0] = "$PSQ_AttributeDrainOff"
      Modes[1] = "$PSQ_AttributeDrainRank"
      PSQPanel47.Choices(request47, Modes)
      Int Selected = 0
      If PSQ.AttributeDrainMode == 1
        Selected = 1
      EndIf
      PSQPanel47.DialogInt(request47, "start", Selected)
      PSQPanel47.DialogInt(request47, "default", 1)
EndFunction

Function panel48_autoextractsemenpotionthreshold_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_SuccubusEPACThresholdInfo")
EndFunction

Function panel48_autoextractsemenpotionthreshold_onslideracceptst(Int request47, Float value)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 144, 0, value, False, False)
        PSQ.AutoExtractSemenPotionThreshold = value
      EndIf
EndFunction

Function panel48_autoextractsemenpotionthreshold_onslideropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.AutoExtractSemenPotionThreshold)
      PSQPanel47.DialogFloat(request47, "default", 80.0)
      PSQPanel47.Range(request47, 0.0, 100.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
EndFunction

Function panel48_calcmaxenergyhealth_onslideracceptst(Int request47, Float value)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 145, 0, value, False, False)
        PSQ.CalcMaxEnergyHealth = value
      EndIf
      PSQ.PublishEnergySenseConfig()
EndFunction

Function panel48_calcmaxenergyhealth_onslideropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.CalcMaxEnergyHealth)
      PSQPanel47.DialogFloat(request47, "default", 4.0)
      PSQPanel47.Range(request47, 0.0, 6.0)
      PSQPanel47.DialogFloat(request47, "step", 0.100000001)
EndFunction

Function panel48_checked_thralleyes0_commit(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralleyes0_onmenuacceptst(request47, Choice)
    EndIf
EndFunction

Function panel48_checked_thralleyes0_open(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralleyes0_onmenuopenst(request47)
    EndIf
EndFunction

Function panel48_checked_thralleyes1_commit(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralleyes1_onmenuacceptst(request47, Choice)
    EndIf
EndFunction

Function panel48_checked_thralleyes1_open(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralleyes1_onmenuopenst(request47)
    EndIf
EndFunction

Function panel48_checked_thralleyes2_commit(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralleyes2_onmenuacceptst(request47, Choice)
    EndIf
EndFunction

Function panel48_checked_thralleyes2_open(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralleyes2_onmenuopenst(request47)
    EndIf
EndFunction

Function panel48_checked_thralleyes3_commit(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralleyes3_onmenuacceptst(request47, Choice)
    EndIf
EndFunction

Function panel48_checked_thralleyes3_open(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralleyes3_onmenuopenst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallrecall0_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel47_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallrecall1_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel47_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallrecall2_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel47_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallrecall3_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel47_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallrelease0_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel47_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallrelease1_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel47_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallrelease2_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel47_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallrelease3_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel47_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallskilldetails0_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thrallskilldetails0_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallskilldetails1_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thrallskilldetails1_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallskilldetails2_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thrallskilldetails2_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thrallskilldetails3_commit(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thrallskilldetails3_onselectst(request47)
    EndIf
EndFunction

Function panel48_checked_thralltattoo0_commit(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralltattoo0_onmenuacceptst(request47, Choice)
    EndIf
EndFunction

Function panel48_checked_thralltattoo0_open(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralltattoo0_onmenuopenst(request47)
    EndIf
EndFunction

Function panel48_checked_thralltattoo1_commit(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralltattoo1_onmenuacceptst(request47, Choice)
    EndIf
EndFunction

Function panel48_checked_thralltattoo1_open(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralltattoo1_onmenuopenst(request47)
    EndIf
EndFunction

Function panel48_checked_thralltattoo2_commit(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralltattoo2_onmenuacceptst(request47, Choice)
    EndIf
EndFunction

Function panel48_checked_thralltattoo2_open(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralltattoo2_onmenuopenst(request47)
    EndIf
EndFunction

Function panel48_checked_thralltattoo3_commit(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralltattoo3_onmenuacceptst(request47, Choice)
    EndIf
EndFunction

Function panel48_checked_thralltattoo3_open(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor subject48 = PSQ.GetSuccubusThrall(PSQPanel47.ExpectedSlot(request47))
    If PSQPanel47.Matches(request47, subject48)
      Self.panel48_thralltattoo3_onmenuopenst(request47)
    EndIf
EndFunction

Function panel48_conditiontokill_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If PSQ.ConditionToKill == 0
        PSQPanel47.Info(request47, "$PSQ_DeathConditionInfo1")
      ElseIf PSQ.ConditionToKill == 1
        PSQPanel47.Info(request47, "$PSQ_DeathConditionInfo2")
      ElseIf PSQ.ConditionToKill == 2
        PSQPanel47.Info(request47, "$PSQ_DeathConditionInfo3")
      ElseIf PSQ.ConditionToKill == 3
        PSQPanel47.Info(request47, "$PSQ_DeathConditionInfo4")
      EndIf
EndFunction

Function panel48_conditiontokill_onmenuacceptst(Int request47, Int i)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      String[] Option = new String[4]
      Option[0] = "$PSQ_Unconditional"
      Option[1] = "$PSQ_WhenAggressor"
      Option[2] = "$PSQ_WhenVictim"
      Option[3] = "$PSQ_WhenBoth"
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 146, i, 0.0, False, False)
        PSQ.ConditionToKill = i
      EndIf
EndFunction

Function panel48_conditiontokill_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      String[] Option = new String[4]
      Option[0] = "$PSQ_Unconditional"
      Option[1] = "$PSQ_WhenAggressor"
      Option[2] = "$PSQ_WhenVictim"
      Option[3] = "$PSQ_WhenBoth"
      PSQPanel47.DialogInt(request47, "start", PSQ.ConditionToKill)
      PSQPanel47.DialogInt(request47, "default", 0)
      PSQPanel47.Choices(request47, Option)
EndFunction

Function panel48_conditiontosoultrap_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If PSQ.ConditionToSoulTrap == 0
        PSQPanel47.Info(request47, "$PSQ_SoulTrapConditionInfo1")
      ElseIf PSQ.ConditionToSoulTrap == 1
        PSQPanel47.Info(request47, "$PSQ_SoulTrapConditionInfo2")
      ElseIf PSQ.ConditionToSoulTrap == 2
        PSQPanel47.Info(request47, "$PSQ_SoulTrapConditionInfo3")
      ElseIf PSQ.ConditionToSoulTrap == 3
        PSQPanel47.Info(request47, "$PSQ_SoulTrapConditionInfo4")
      EndIf
EndFunction

Function panel48_conditiontosoultrap_onmenuacceptst(Int request47, Int i)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      String[] Option = new String[4]
      Option[0] = "$PSQ_Unconditional"
      Option[1] = "$PSQ_WhenAggressor"
      Option[2] = "$PSQ_WhenVictim"
      Option[3] = "$PSQ_WhenBoth"
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 147, i, 0.0, False, False)
        PSQ.ConditionToSoulTrap = i
      EndIf
EndFunction

Function panel48_conditiontosoultrap_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      String[] Option = new String[4]
      Option[0] = "$PSQ_Unconditional"
      Option[1] = "$PSQ_WhenAggressor"
      Option[2] = "$PSQ_WhenVictim"
      Option[3] = "$PSQ_WhenBoth"
      PSQPanel47.DialogInt(request47, "start", PSQ.ConditionToSoulTrap)
      PSQPanel47.DialogInt(request47, "default", 0)
      PSQPanel47.Choices(request47, Option)
EndFunction

Function panel48_drainvaluemultipliers_onhighlightst(Int request47)
  ; Retired in B06. Preserve old return offsets.
  Return
  Return
  Return
  Return
EndFunction

Function panel48_drainvaluemultipliers_onslideracceptst(Int request47, Float value)
  ; Retired in B06. Preserve old return offsets.
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
EndFunction

Function panel48_drainvaluemultipliers_onslideropenst(Int request47)
  ; Retired in B06. Preserve old return offsets.
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
EndFunction

Function panel48_drawsuccubusthrallpage(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If ThrallSkillDetailSlot >= 0
      Actor Selected = PSQ.GetSuccubusThrall(ThrallSkillDetailSlot)
    PSQPanel47.Member(request47, ThrallSkillDetailSlot, Selected)
      If Selected != None
        Self.panel48_drawthrallskilldetails(request47, Selected)
        Return
      EndIf
      ThrallSkillDetailSlot = -1
    EndIf
    PSQ.SyncManagedAbilities()
    PSQPanel47.TextRow(request47, "Header", "$PSQ_ThrallMagic", "", 1, "read")
    Int AbilityFlags = 1
    If PSQ.GetAbilityManagementMode() == 2
      AbilityFlags = 0
    EndIf
    Int CurseFlags = AbilityFlags
    If PSQ.SuccubusRank.GetValueInt() < 7
      CurseFlags = 1
    EndIf
    PSQPanel47.ToggleRow(request47, "SuccubusCurseSpell", "$PSQ_ThrallSpell", PSQ.PlayerRef.HasSpell(PSQ.SuccubusCurseSpell as Form), CurseFlags)
    PSQPanel47.ToggleRow(request47, "SuccubusArousalCloakSpell", PSQ.SuccubusArousalCloakSpell.GetName(), PSQ.PlayerRef.HasSpell(PSQ.SuccubusArousalCloakSpell as Form), AbilityFlags)
    PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallCapacity", (PSQ.GetSuccubusThrallCount() as String + " / ") + PSQ.GetSuccubusThrallCapacity() as String, 1, "read")
    PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallUnlock", "7级1名，8级2名，9级3名，10级4名", 1, "read")
    PSQPanel47.TextRow(request47, "ThrallRefresh", "$PSQ_ThrallRefresh", "$PSQ_Execute", 0, "text")
    PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallRule", "$PSQ_ThrallRuleValue", 1, "read")
    PSQPanel47.TextRow(request47, "Header", "$PSQ_ThrallRoster", "", 1, "read")
    Int i = 0
    While i < 4
      Actor Member = PSQ.GetSuccubusThrall(i)
      PSQPanel47.Member(request47, i, Member)
      If Member != None
        PSQPanel47.TextRow(request47, "Header", Member.GetDisplayName(), "", 1, "read")
        String Status = "$PSQ_ThrallAlive"
        If Member.IsDead()
          Status = "$PSQ_ThrallDead"
        EndIf
        PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallStatus", Status, 1, "read")
        PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallLevel", Member.GetLevel() as String, 1, "read")
        PSQPanel47.TextRow(request47, "ThrallSkillDetails" + i as String, "$PSQ_ThrallSkills", "$PSQ_ThrallSkillsView", 0, "text")
        PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallSkillRate", "+50%", 1, "read")
        PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallRace", Member.GetRace().GetName(), 1, "read")
        Int TattooChoice = PSQ.GetSuccubusThrallTattooSelection(Member)
        String[] TattooNames = Self.GetSuccubusTattooNames()
        Int TattooFlags = 1
        If PSQ.HasNiOverrideRuntime()
          TattooFlags = 0
        EndIf
        If TattooChoice >= 1 && TattooChoice < TattooNames.Length
          PSQPanel47.TextRow(request47, "ThrallTattoo" + i as String, "$PSQ_ThrallTattoo", TattooNames[TattooChoice], TattooFlags, "menu")
        Else
          PSQPanel47.TextRow(request47, "ThrallTattoo" + i as String, "$PSQ_ThrallTattoo", "$PSQ_ThrallTattooChoose", TattooFlags, "menu")
        EndIf
        PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallHealth", ((Member.GetActorValue("Health") as Int) as String + " / ") + (Member.GetActorValueMax("Health") as Int) as String, 1, "read")
        PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallMagicka", ((Member.GetActorValue("Magicka") as Int) as String + " / ") + (Member.GetActorValueMax("Magicka") as Int) as String, 1, "read")
        PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallStamina", ((Member.GetActorValue("Stamina") as Int) as String + " / ") + (Member.GetActorValueMax("Stamina") as Int) as String, 1, "read")
        PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallJoined", ((PSQ.GameDaysPassed.GetValue() - storageutil.GetFloatValue(Member as Form, "PSQ_ThrallJoinedDay", 0.0)) as Int) as String + " 天", 1, "read")
        Int EyeFlags = 1
        If PSQ.CanUseSuccubusThrallEyes()
          EyeFlags = 0
        EndIf
        PSQPanel47.TextRow(request47, "ThrallEyes" + i as String, "$PSQ_ThrallEyes", PSQ.GetSuccubusEyeMaterialName(PSQ.GetSuccubusThrallEyeSelection(Member)), EyeFlags, "menu")
        PSQPanel47.TextRow(request47, "ThrallRecall" + i as String, "$PSQ_ThrallRecall", "$PSQ_Execute", 0, "text")
        PSQPanel47.TextRow(request47, "ThrallRelease" + i as String, "$PSQ_ThrallRelease", "$PSQ_Execute", 0, "text")
      EndIf
      i += 1
    EndWhile
EndFunction

Function panel48_drawthrallskilldetails(Int request47, Actor Target)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    PSQPanel47.TextRow(request47, "ThrallSkillsBack", "$PSQ_ThrallSkillsBack", "", 0, "text")
    PSQPanel47.TextRow(request47, "Header", Target.GetDisplayName(), "", 1, "read")
    PSQPanel47.TextRow(request47, "Read", "$PSQ_ThrallSkillRate", "+50%", 1, "read")
    PSQPanel47.TextRow(request47, "Header", "$PSQ_ThrallSkillsBase", "", 1, "read")
    String[] Skills = PSQ.GetThrallSkillNames()
    Int i = 0
    While i < Skills.Length
      PSQPanel47.TextRow(request47, "Read", PSQ.GetDrainedSkillName(Skills[i]), Self.GrowthNumber(Target.GetBaseActorValue(Skills[i])), 1, "read")
      i += 1
    EndWhile
EndFunction

Function panel48_expgainedmultipliers_onhighlightst(Int request47)
  ; Retired in B06. Preserve old return offsets.
  Return
  Return
  Return
  Return
EndFunction

Function panel48_expgainedmultipliers_onslideracceptst(Int request47, Float value)
  ; Retired in B06. Preserve old return offsets.
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
EndFunction

Function panel48_expgainedmultipliers_onslideropenst(Int request47)
  ; Retired in B06. Preserve old return offsets.
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
EndFunction

Function panel48_fastmode_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_FastModeInfo")
EndFunction

Function panel48_fastmodetime_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_FastModeTimeInfo")
EndFunction

Function panel48_fastmodetime_onslideracceptst(Int request47, Float value)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 156, 0, value, False, False)
        PSQ.FastModeTime = value
      EndIf
EndFunction

Function panel48_fastmodetime_onslideropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.FastModeTime)
      PSQPanel47.DialogFloat(request47, "default", 60.0)
      PSQPanel47.Range(request47, 0.0, 300.0)
      PSQPanel47.DialogFloat(request47, "step", 1.0)
EndFunction

Function panel48_loversrestoremult_onslideracceptst(Int request47, Float value)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 157, 0, value, False, False)
        PSQ.LoversRestoreMult = value
      EndIf
      PSQ.PublishEnergySenseConfig()
EndFunction

Function panel48_loversrestoremult_onslideropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.LoversRestoreMult)
      PSQPanel47.DialogFloat(request47, "default", 1.5)
      PSQPanel47.Range(request47, 1.0, 6.0)
      PSQPanel47.DialogFloat(request47, "step", 0.100000001)
EndFunction

Function panel48_minenergyofhuman_onslideracceptst(Int request47, Float value)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 158, 0, value, False, False)
        PSQ.MinEnergyOfHuman = value
      EndIf
      PSQ.PublishEnergySenseConfig()
EndFunction

Function panel48_minenergyofhuman_onslideropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.MinEnergyOfHuman)
      PSQPanel47.DialogFloat(request47, "default", 500.0)
      PSQPanel47.Range(request47, 50.0, 2000.0)
      PSQPanel47.DialogFloat(request47, "step", 10.0)
EndFunction

Function panel48_onoptionhighlight(Int request47, Int Option)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Option == 702
      PSQPanel47.Info(request47, "$PSQ_TransformBuffInfo")
    ElseIf Option == 701
      PSQPanel47.Info(request47, "$PSQ_TransformBodyInfo")
    ElseIf Option == 703
      PSQPanel47.Info(request47, "$PSQ_DigestionModeInfo")
    ElseIf Option == SatiationModeOption
      PSQPanel47.Info(request47, "$PSQ_SatiationModeInfo")
    ElseIf Option == DragonSoulModeOption
      PSQPanel47.Info(request47, "$PSQ_DragonSoulInfo")
    Else
    EndIf
EndFunction

Function panel48_onoptionmenuaccept(Int request47, Int Option, Int Selection)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Option == 702
      If Selection >= 0 && Selection <= 2
        PSQ.SetTransformBuffMode(Selection)
      EndIf
    ElseIf Option == 701
      Int Count = PSQ.GetTransformBodyPresetCount(-1, False)
      Int BodyPageCount = (Count + 119) / 120
      If BodyPageCount < 1
        BodyPageCount = 1
      EndIf
      If Selection == 1
        BodyChangeMenuPage -= 1
        If BodyChangeMenuPage < 0
          BodyChangeMenuPage = BodyPageCount - 1
        EndIf
      ElseIf Selection == 2
        BodyChangeMenuPage = (BodyChangeMenuPage + 1) % BodyPageCount
      ElseIf Selection == 0
        If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236 && (!BodyMenuRace || PSQAppearance.MenuListChoice(PSQ.PlayerRef, BodyMenuRace, 0, 0, BodyMenuEpoch, PSQ.GetPSQLoadEpoch(), 0, 1) < 0)
          PSQPanel47.Message(request47, "身形列表已变化，请重新打开菜单。")
          Return
        EndIf
        If PSQ.SetSuccubusBodySelection(0)
        EndIf
      ElseIf Selection >= 3 && Selection < BodyChangeMenuCount + 3
        If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
          Int LocalIndex = Selection - 3
          String[] ActiveID = PSQAppearance.MenuBodyPageIDs(PSQ, BodyChangeMenuOffset + LocalIndex, 1)
          If !BodyMenuRace || PSQAppearance.MenuListChoice(PSQ.PlayerRef, BodyMenuRace, 0, 0, BodyMenuEpoch, PSQ.GetPSQLoadEpoch(), LocalIndex, BodyChangeMenuCount) < 0 || !BodyMenuIDs || LocalIndex >= BodyMenuIDs.Length || !ActiveID || ActiveID.Length != 1 || ActiveID[0] != BodyMenuIDs[LocalIndex]
            PSQPanel47.Message(request47, "身形列表已变化，请重新打开菜单。")
            Return
          EndIf
        EndIf
        If PSQ.SetSuccubusBodySelection(BodyChangeMenuOffset + Selection - 2)
        EndIf
      EndIf
    ElseIf Option == 703
      If Selection >= 0 && Selection <= 2
        If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 136, Selection, 0.0, False, False)
          PSQ.DigestionMode = Selection
        EndIf
      EndIf
    ElseIf Option == SatiationModeOption
      If Selection >= 0 && Selection <= 2
        PSQ.SetSatiationEffectMode(Selection)
      EndIf
    ElseIf Option == DragonSoulModeOption
      If Selection >= 0 && Selection <= 2
        DragonSoulExchangeMode = Selection
      EndIf
    Else
    EndIf
EndFunction

Function panel48_onoptionmenuopen(Int request47, Int Option)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Option == 702
      String[] Modes = new String[3]
      Modes[0] = "$PSQ_TransformBuffOff"
      Modes[1] = "$PSQ_TransformBuffRank"
      Modes[2] = "$PSQ_TransformBuffManual"
      PSQPanel47.Choices(request47, Modes)
      PSQPanel47.DialogInt(request47, "start", PSQ.GetTransformBuffMode())
      PSQPanel47.DialogInt(request47, "default", 1)
    ElseIf Option == 701
      PSQ.MigrateTransformPresetCatalog(-1, False)
      Int Count = PSQ.GetTransformBodyPresetCount(-1, False)
      If !PSQ.HasBodyChangeNGAPI()
        PSQPanel47.Message(request47, "$PSQ_BCNGRequirementInfo")
      EndIf
      If Count < 0
        Count = 0
      EndIf
      Int BodyPageCount = (Count + 119) / 120
      If BodyPageCount < 1
        BodyPageCount = 1
      EndIf
      If BodyChangeMenuPage < 0 || BodyChangeMenuPage >= BodyPageCount
        BodyChangeMenuPage = 0
      EndIf
      BodyChangeMenuOffset = BodyChangeMenuPage * 120
      BodyChangeMenuCount = Count - BodyChangeMenuOffset
      If BodyChangeMenuCount > 120
        BodyChangeMenuCount = 120
      EndIf
      String[] BodyOptions = Utility.CreateStringArray(BodyChangeMenuCount + 3, "")
      BodyOptions[0] = "$PSQ_BodyNoChange"
      BodyOptions[1] = "$PSQ_BCNGPreviousPage"
      BodyOptions[2] = "$PSQ_BCNGNextPage"
      If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
        BodyMenuEpoch = PSQ.GetPSQLoadEpoch()
        BodyMenuRace = PSQ.PlayerRef.GetRace()
        BodyMenuIDs = PSQAppearance.MenuBodyPageIDs(PSQ, BodyChangeMenuOffset, BodyChangeMenuCount)
      EndIf
      Int i = 0
      While i < BodyChangeMenuCount
        BodyOptions[i + 3] = PSQ.GetTransformBodyPresetName(BodyChangeMenuOffset + i + 1, -1, False)
        i += 1
      EndWhile
      Int Start = PSQ.SuccubusBodySelection - BodyChangeMenuOffset + 2
      If Start < 3 || Start >= BodyOptions.Length
        Start = 0
      EndIf
      PSQPanel47.Choices(request47, BodyOptions)
      PSQPanel47.DialogInt(request47, "start", Start)
      PSQPanel47.DialogInt(request47, "default", 0)
    ElseIf Option == 703
      String[] DigestionModes = new String[3]
      DigestionModes[0] = "$PSQ_DigestionAuto"
      DigestionModes[1] = "$PSQ_DigestionBoth"
      DigestionModes[2] = "$PSQ_DigestionActive"
      PSQPanel47.Choices(request47, DigestionModes)
      PSQPanel47.DialogInt(request47, "start", PSQ.GetDigestionMode())
      PSQPanel47.DialogInt(request47, "default", 1)
    ElseIf Option == SatiationModeOption
      String[] SatiationModes = new String[2]
      SatiationModes[0] = "$PSQ_SatiationOff"
      SatiationModes[1] = "$PSQ_SatiationXPMode"
      PSQPanel47.Choices(request47, SatiationModes)
      PSQPanel47.DialogInt(request47, "start", PSQ.GetSatiationEffectMode())
      PSQPanel47.DialogInt(request47, "default", 0)
    ElseIf Option == DragonSoulModeOption
      String[] modes = new String[3]
      modes[0] = "$PSQ_DragonSoulModeOff"
      modes[1] = "$PSQ_DragonSoulModeEnergy"
      modes[2] = "$PSQ_DragonSoulModeEnergyPerk"
      PSQPanel47.Choices(request47, modes)
      PSQPanel47.DialogInt(request47, "start", DragonSoulExchangeMode)
      PSQPanel47.DialogInt(request47, "default", 2)
    Else
    EndIf
EndFunction

Function panel48_onpagereset(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.TextRow(request47, "Header", "$PSQ_DrainSettings", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "EnableDrain", "$PSQ_EnableDrain", PSQ.EnableDrain, 0)
      PSQPanel47.TextRow(request47, "SkillDrainMode", "$PSQ_SkillDrainMode", Self.GetSkillDrainModeName(PSQ.SkillDrainMode), 0, "menu")
      PSQPanel47.TextRow(request47, "AttributeDrainMode", "$PSQ_AttributeDrainMode", Self.GetAttributeDrainModeName(), 0, "menu")
      PSQPanel47.TextRow(request47, "RacialTraitDrainMode", "$PSQ_RacialTraitDrainMode", Self.GetRacialTraitDrainModeName(), 0, "menu")
      PSQPanel47.ToggleRow(request47, "AllowDrainFromFemale", "$PSQ_AllowDrainFromFemale", PSQ.AllowDrainFromFemale, 0)
      PSQPanel47.ToggleRow(request47, "AllowDrainFromBeast", "$PSQ_AllowDrainFromBeast", PSQ.AllowDrainFromBeast, 0)
      PSQPanel47.ToggleRow(request47, "AllowDrainFromUndead", "$PSQ_AllowDrainFromUndead", PSQ.AllowDrainFromUndead, 0)
      PSQPanel47.ToggleRow(request47, "ExtractSemenPotion", "$PSQ_ExtractSemenPotion", PSQ.ExtractSemenPotion, 0)
      PSQPanel47.ToggleRow(request47, "AutoExtractSemenPotion", "$PSQ_AutoExtractSemenPotion", PSQ.AutoExtractSemenPotion, 0)
      PSQPanel47.SliderRow(request47, "AutoExtractSemenPotionThreshold", "$PSQ_AutoExtractSemenPotionThreshold", PSQ.AutoExtractSemenPotionThreshold, "{0}%", 0)
      PSQPanel47.ToggleRow(request47, "FastMode", "$PSQ_FastMode", PSQ.FastMode, 0)
      PSQPanel47.SliderRow(request47, "FastModeTime", "$PSQ_FastModeTime", PSQ.FastModeTime, "{0}", 0)
      PSQPanel47.TextRow(request47, "Header", "$PSQ_NPCEnergySettings", "", 1, "read")
      PSQPanel47.SliderRow(request47, "CalcMaxEnergyHealth", "$PSQ_CalcMaxEnergyHealth", PSQ.CalcMaxEnergyHealth, "{1}", 0)
      PSQPanel47.ToggleRow(request47, "AdjustMinEnergyOfHuman", "$PSQ_AdjustMinEnergyOfHuman", PSQ.AdjustMinEnergyOfHuman, 0)
      PSQPanel47.SliderRow(request47, "MinEnergyOfHuman", "$PSQ_MinEnergyOfHuman", PSQ.MinEnergyOfHuman, "{0}", 0)
      PSQPanel47.SliderRow(request47, "LoversRestoreMult", "$PSQ_LoversRestoreMult", PSQ.LoversRestoreMult, "{1}", 0)
      PSQPanel47.ToggleRow(request47, "AllowKill", "$PSQ_AllowKill", PSQ.AllowKill, 0)
      PSQPanel47.TextRow(request47, "ConditionToKill", "$PSQ_DeathCondition", Self.GetConditionalString(PSQ.ConditionToKill), 0, "menu")
      PSQPanel47.ToggleRow(request47, "EnableSoulTrap", "$PSQ_EnableSoulTrap", PSQ.EnableSoulTrap, 0)
      PSQPanel47.TextRow(request47, "ConditionToSoulTrap", "$PSQ_SoulTrapCondition", Self.GetConditionalString(PSQ.ConditionToSoulTrap), 0, "menu")
      PSQPanel47.ToggleRow(request47, "EnableCaptive", "$PSQ_EnableCaptive", PSQ.EnableCaptive, 0)
      PSQPanel47.ToggleRow(request47, "UseArousalAtDrain", "$PSQ_UseArousalAtDrain", PSQ.UseArousalAtDrain, 0)
      PSQPanel47.SliderRow(request47, "DrainValueMultipliers", "$PSQ_DrainValueMultipliers", PSQ.DrainValueMultipliers, "{2}", 0)
      PSQPanel47.SliderRow(request47, "EXPGainedMultipliers", "$PSQ_EXPGainedMultipliers", PSQ.EXPGainedMultipliers, "{2}", 0)
      PSQPanel47.TextRow(request47, "Header", "$PSQ_FeedSettings", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "AllowSneakFeed", "$PSQ_AllowSneakFeed", PSQ.AllowSneakFeed.GetValueInt() as Bool, 0)
      PSQPanel47.ToggleRow(request47, "AllowSleepFeed", "$PSQ_AllowSleepFeed", PSQ.AllowSleepFeed.GetValueInt() as Bool, 0)
      PSQPanel47.ToggleRow(request47, "AllowForceFeed", "$PSQ_AllowForceFeed", PSQ.AllowForceFeed.GetValueInt() as Bool, 0)
      PSQPanel47.ToggleRow(request47, "AllowTeamMateFeed", "$PSQ_AllowTeamMateFeed", PSQ.AllowTeamMateFeed.GetValueInt() as Bool, 0)
      PSQPanel47.TextRow(request47, "Header", "$PSQ_InternalReserveHeader", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "EnableCumInflation", "$PSQ_EnableCumInflation", PSQ.EnableCumInflation, 0)
      PSQPanel47.ToggleRow(request47, "AllowCumInflationAnal", "$PSQ_AllowCumInflationAnal", PSQ.CumInflationAnal, 0)
      PSQPanel47.ToggleRow(request47, "AllowCumInflationOral", "$PSQ_AllowCumInflationOral", PSQ.CumInflationOral, 0)
      PSQPanel47.TextRow(request47, "DigestionMode", "$PSQ_DigestionMode", Self.GetDigestionModeName(PSQ.GetDigestionMode()), 0, "menu")
      PSQPanel47.TextRow(request47, "HotkeyDigestion", "$PSQ_HotkeyDigestion", "在热键设置中修改", 1, "read")
      PSQPanel47.SliderRow(request47, "CumInflationIncrement", "$PSQ_CumInflationIncrement", PSQ.CumInflationIncrement, "{0}", 0)
EndFunction

Function panel48_opensuccubusthralleyesmenu(Int request47, Int Slot)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor Target = PSQ.GetSuccubusThrall(Slot)
    If Target == None || !PSQ.CanUseSuccubusThrallEyes()
      Return
    EndIf
    Int Count = PSQ.GetSuccubusEyeMaterialCount()
    If Count < 0 || Count > 127
      Return
    EndIf
    String[] Options = Utility.CreateStringArray(Count + 1, "")
    Options[0] = "$PSQ_EyeNoChange"
    Int i = 1
    While i <= Count
      Options[i] = PSQ.GetSuccubusEyeMaterialName(i)
      If PSQ.GetExternalEyeTexture(i, -1, False) == None
        Options[i] = Options[i] + "（缺少对应眼睛模组）"
      EndIf
      i += 1
    EndWhile
    Int Selected = PSQ.GetSuccubusThrallEyeSelection(Target)
    If Selected < 0 || Selected > Count
      Selected = 0
    EndIf
    PSQPanel47.Choices(request47, Options)
    PSQPanel47.DialogInt(request47, "start", Selected)
    PSQPanel47.DialogInt(request47, "default", 0)
EndFunction

Function panel48_opensuccubusthralltattoomenu(Int request47, Int Slot)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    Actor Target = PSQ.GetSuccubusThrall(Slot)
    If Target == None || !PSQ.HasNiOverrideRuntime()
      Return
    EndIf
    String[] Names = Self.GetSuccubusTattooNames()
    String[] Options = new String[18]
    Int i = 0
    While i < 18
      Options[i] = Names[i + 1]
      i += 1
    EndWhile
    Int Selected = PSQ.GetSuccubusThrallTattooSelection(Target) - 1
    If Selected < 0 || Selected >= 18
      Selected = 0
    EndIf
    PSQPanel47.Choices(request47, Options)
    PSQPanel47.DialogInt(request47, "start", Selected)
    PSQPanel47.DialogInt(request47, "default", Selected)
EndFunction

Function panel48_racialtraitdrainmode_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_RacialTraitDrainInfo")
EndFunction

Function panel48_racialtraitdrainmode_onmenuacceptst(Int request47, Int Mode)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If Mode < 0 || Mode > 1
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 159, Mode, 0.0, False, False)
        PSQ.RacialTraitDrainMode = Mode
      EndIf
EndFunction

Function panel48_racialtraitdrainmode_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      String[] Modes = new String[2]
      Modes[0] = "$PSQ_AttributeDrainOff"
      Modes[1] = "$PSQ_RacialTraitDrainRank"
      PSQPanel47.Choices(request47, Modes)
      PSQPanel47.DialogInt(request47, "start", PSQ.RacialTraitDrainMode)
      PSQPanel47.DialogInt(request47, "default", 1)
EndFunction

Function panel48_skilldrainmode_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_SkillDrainModeInfo")
EndFunction

Function panel48_skilldrainmode_onmenuacceptst(Int request47, Int Mode)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If Mode >= 0 && Mode <= 2
        If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 163, Mode, 0.0, False, False)
          PSQ.SkillDrainMode = Mode
        EndIf
      EndIf
EndFunction

Function panel48_skilldrainmode_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      String[] Modes = new String[3]
      Modes[0] = "$PSQ_SkillDrainOff"
      Modes[1] = "$PSQ_SkillDrainFixed"
      Modes[2] = "$PSQ_SkillDrainRank"
      PSQPanel47.Choices(request47, Modes)
      PSQPanel47.DialogInt(request47, "start", PSQ.SkillDrainMode)
      PSQPanel47.DialogInt(request47, "default", 2)
EndFunction

Function panel48_thralleyes0_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallEyesInfo")
EndFunction

Function panel48_thralleyes0_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_acceptsuccubusthralleyesmenu(request47, 0, Choice)
EndFunction

Function panel48_thralleyes0_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_opensuccubusthralleyesmenu(request47, 0)
EndFunction

Function panel48_thralleyes1_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallEyesInfo")
EndFunction

Function panel48_thralleyes1_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_acceptsuccubusthralleyesmenu(request47, 1, Choice)
EndFunction

Function panel48_thralleyes1_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_opensuccubusthralleyesmenu(request47, 1)
EndFunction

Function panel48_thralleyes2_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallEyesInfo")
EndFunction

Function panel48_thralleyes2_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_acceptsuccubusthralleyesmenu(request47, 2, Choice)
EndFunction

Function panel48_thralleyes2_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_opensuccubusthralleyesmenu(request47, 2)
EndFunction

Function panel48_thralleyes3_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallEyesInfo")
EndFunction

Function panel48_thralleyes3_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_acceptsuccubusthralleyesmenu(request47, 3, Choice)
EndFunction

Function panel48_thralleyes3_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_opensuccubusthralleyesmenu(request47, 3)
EndFunction

Function panel48_thrallskilldetails0_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallSkillInfo")
EndFunction

Function panel48_thrallskilldetails0_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      ThrallSkillDetailSlot = 0
EndFunction

Function panel48_thrallskilldetails1_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallSkillInfo")
EndFunction

Function panel48_thrallskilldetails1_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      ThrallSkillDetailSlot = 1
EndFunction

Function panel48_thrallskilldetails2_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallSkillInfo")
EndFunction

Function panel48_thrallskilldetails2_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      ThrallSkillDetailSlot = 2
EndFunction

Function panel48_thrallskilldetails3_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallSkillInfo")
EndFunction

Function panel48_thrallskilldetails3_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      ThrallSkillDetailSlot = 3
EndFunction

Function panel48_thrallskillsback_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      ThrallSkillDetailSlot = -1
EndFunction

Function panel48_thralltattoo0_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallTattooInfo")
EndFunction

Function panel48_thralltattoo0_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_acceptsuccubusthralltattoomenu(request47, 0, Choice)
EndFunction

Function panel48_thralltattoo0_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_opensuccubusthralltattoomenu(request47, 0)
EndFunction

Function panel48_thralltattoo1_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallTattooInfo")
EndFunction

Function panel48_thralltattoo1_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_acceptsuccubusthralltattoomenu(request47, 1, Choice)
EndFunction

Function panel48_thralltattoo1_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_opensuccubusthralltattoomenu(request47, 1)
EndFunction

Function panel48_thralltattoo2_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallTattooInfo")
EndFunction

Function panel48_thralltattoo2_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_acceptsuccubusthralltattoomenu(request47, 2, Choice)
EndFunction

Function panel48_thralltattoo2_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_opensuccubusthralltattoomenu(request47, 2)
EndFunction

Function panel48_thralltattoo3_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_ThrallTattooInfo")
EndFunction

Function panel48_thralltattoo3_onmenuacceptst(Int request47, Int Choice)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_acceptsuccubusthralltattoomenu(request47, 3, Choice)
EndFunction

Function panel48_thralltattoo3_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      Self.panel48_opensuccubusthralltattoomenu(request47, 3)
EndFunction

Function panel57_applyplayertattoochoice(Int request47, Int i, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Owner < 0
      Owner = PSQ.AppearanceOperationId
      RequireBusy = PSQ.AppearanceEditBusy
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236
      Int Epoch = PSQ.GetPSQLoadEpoch()
      Int Result = PSQAppearance.MenuChoiceCommit(PSQ, Owner, Epoch, RequireBusy, 2, i, 18, None, False)
      If Result != 0
        If Result > 0 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          Float Ratio = 0.0
          If PlayerIsSuccubus.GetValueInt() == 1
            Ratio = PSQ.GetEnergyRatio()
          EndIf
          PSQ.ChangeBodyPaint(Ratio, True)
        EndIf
        Return
      EndIf
    EndIf
    If i < 0 || i > 18
      Return
    EndIf
    If i == 0
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 141, 19, 0.0, False, False)
        PSQ.SuccubusTattooSelection = 19
      EndIf
    Else
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 141, i, 0.0, False, False)
        PSQ.SuccubusTattooSelection = i
      EndIf
    EndIf
    If PlayerIsSuccubus.GetValueInt() == 1 && PSQ.MaxEnergy > 0.0
      PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
    Else
      PSQ.ChangeBodyPaint(0.0, True)
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
EndFunction

Function panel57_customtattooglowcolor_oncoloracceptst(Int request47, Int Color)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236 && PSQAppearance.MenuGlowCommit(PSQ, 2, Color, True) > 0
        PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 148, Color, 0.0, False, False)
        PSQ.CustomTattooGlowColor = Color
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 149, 0, 0.0, False, False)
        PSQ.preservetattooglowcolor = False
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 150, 2, 0.0, False, False)
        PSQ.TattooGlowMode = 2
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 151, 0, 0.0, True, False)
        PSQ.EnableCustomTattooGlow = True
      EndIf
      PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
EndFunction

Function panel57_customtattooglowcolor_oncoloropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogInt(request47, "start", PSQ.CustomTattooGlowColor)
      PSQPanel47.DialogInt(request47, "default", 16738740)
EndFunction

Function panel57_customtattooglowcolor_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_CustomTattooGlowInfo")
EndFunction

Function panel57_enablegenitalschangesuccubus_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "开启后使用魅魔形态独立大小，关闭后沿用普通形态大小。已穿戴TRX部件时，关闭菜单后立即刷新。")
EndFunction

Function panel57_enablegenitalschangesuccubus_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 54, 0, 0.0, False, True)
        PSQ.EnableGenitalsChangeSuccubus = !PSQ.EnableGenitalsChangeSuccubus
      EndIf
      PSQ.QueueTRXFutaSize(PSQ.PlayerRef)
EndFunction

Function panel57_enablescrotumchangesuccubus_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "开启后使用魅魔形态独立大小，关闭后沿用普通形态大小。已穿戴TRX部件时，关闭菜单后立即刷新。")
EndFunction

Function panel57_enablescrotumchangesuccubus_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 55, 0, 0.0, False, True)
        PSQ.EnableScrotumChangeSuccubus = !PSQ.EnableScrotumChangeSuccubus
      EndIf
      PSQ.QueueTRXFutaSize(PSQ.PlayerRef)
EndFunction

Function panel57_energybardisplay_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_EnergyBarDisplayInfo")
EndFunction

Function panel57_energybardisplay_onmenuacceptst(Int request47, Int Mode)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If Mode >= 0 && Mode <= 2
        SEBU.SetEnergyBarDisplayMode(Mode)
      EndIf
EndFunction

Function panel57_energybardisplay_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      String[] Modes = new String[3]
      Modes[0] = "$PSQ_EnergyBarOff"
      Modes[1] = "$PSQ_EnergyBarClassic"
      Modes[2] = "$PSQ_EnergyBarAngular"
      PSQPanel47.Choices(request47, Modes)
      PSQPanel47.DialogInt(request47, "start", SEBU.GetEnergyBarDisplayMode())
      PSQPanel47.DialogInt(request47, "default", 1)
EndFunction

Function panel57_energybarfilldirection_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If SEBU.EnergyBarFillDirection == "Right"
        SEBU.EnergyBarFillDirection = "Left"
        SEBU.UpdateEnergyBarPosition()
      ElseIf SEBU.EnergyBarFillDirection == "Left"
        SEBU.EnergyBarFillDirection = "Both"
        SEBU.UpdateEnergyBarPosition()
      ElseIf SEBU.EnergyBarFillDirection == "Both"
        SEBU.EnergyBarFillDirection = "Right"
        SEBU.UpdateEnergyBarPosition()
      EndIf
EndFunction

Function panel57_getcurrentcolorasmax_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQ.GetBodyPaintData(True)
EndFunction

Function panel57_getcurrentcolorasmin_onselectst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQ.GetBodyPaintData(False)
EndFunction

Function panel57_handleappearanceoncoloracceptst(Int request47, Int Color, Int Owner, Bool RequireBusy)
    panel57_PSQ44_handleappearanceoncoloracceptst(request47, Color, Owner, RequireBusy)
EndFunction

Function panel57_PSQ44_handleappearanceoncoloracceptst(Int request47, Int Color, Int Owner, Bool RequireBusy)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    If Owner < 0
      Owner = PSQ.AppearanceOperationId
      RequireBusy = PSQ.AppearanceEditBusy
    EndIf
    If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
      Return
    EndIf
    Bool PSQVisualRuntime = skse.GetPluginVersion("skee") >= 0 || skse.GetPluginVersion("NiOverride") >= 0
    String Option = PSQPanel47.Key(request47)
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777236 && (Option == "PSQSkinColor" || Option == "PSQSuccubusHairColorInt")
      Int Epoch = PSQ.GetPSQLoadEpoch()
      Int Kind = (Option == "PSQSuccubusHairColorInt") as Int
      Int Result = PSQAppearance.MenuColorCommit(PSQ, Kind, Color, Owner, Epoch, RequireBusy)
      If Result != 0
        If Result > 0 && PSQ.IsEquipmentRecoveryCurrent(Owner, RequireBusy, Epoch)
          If Kind == 0
            PSQ.SyncTransformSkinColor(Owner, RequireBusy)
          Else
            PSQ.SyncTransformHairColor(Owner, RequireBusy)
          EndIf
        EndIf
        Return
      EndIf
    EndIf
    If Option == "PSQSkinColor"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      Int PendingAppearanceValue1 = PSQ.ComposeTransformSkinColor(Color, PSQ.PSQSkinColorAlpha)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 95, PendingAppearanceValue1, 0.0, False, False)
        PSQ.PSQSkinColor = PendingAppearanceValue1
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.SyncTransformSkinColor(Owner, RequireBusy)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "PSQSuccubusHairColorInt"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      If !(SKSE.GetPluginVersion("PSQ Appearance") >= 16777231) || !PSQAppearance.WriteMenuSetting(PSQ, 115, Color, 0.0, False, False)
        PSQ.PSQSuccubusHairColorInt = Color
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      PSQ.SyncTransformHairColor(Owner, RequireBusy)
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyBarColor1A"
      SEBU.EnergyBarColor1A = Color
      SEBU.UpdateEnergyBarPosition()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyBarColor1B"
      SEBU.EnergyBarColor1B = Color
      SEBU.UpdateEnergyBarPosition()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyBarColor2A"
      SEBU.EnergyBarColor2A = Color
      SEBU.UpdateEnergyBarPosition()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyBarColor2B"
      SEBU.EnergyBarColor2B = Color
      SEBU.UpdateEnergyBarPosition()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyBarColor3A"
      SEBU.EnergyBarColor3A = Color
      SEBU.UpdateEnergyBarPosition()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyBarColor3B"
      SEBU.EnergyBarColor3B = Color
      SEBU.UpdateEnergyBarPosition()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyBarColor4A"
      SEBU.EnergyBarColor4A = Color
      SEBU.UpdateEnergyBarPosition()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "EnergyBarColor4B"
      SEBU.EnergyBarColor4B = Color
      SEBU.UpdateEnergyBarPosition()
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    ElseIf Option == "NPCPSQSkinColor"
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
      storageutil.SetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkinColor", Color)
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Face [Ovl0]", 7, -1, Color, True)
      EndIf
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Body [Ovl0]", 7, -1, Color, True)
      EndIf
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Feet [Ovl0]", 7, -1, Color, True)
      EndIf
      If PSQVisualRuntime
        If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
          Return
        EndIf
        NiOverride.AddNodeOverrideInt(SuccubusNPC as ObjectReference, True, "Hands [Ovl0]", 7, -1, Color, True)
      EndIf
      If !PSQ.IsAppearanceOperationCurrent(Owner, RequireBusy)
        Return
      EndIf
    EndIf
EndFunction

Function panel57_oncoloracceptst(Int request47, Int Color)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    String ColorOption = PSQPanel47.Key(request47)
    Bool Guard = Self.IsPlayerAppearanceSetting(ColorOption)
    If Guard && !PSQ.BeginAppearanceEdit()
      Return
    EndIf
    Int MenuAppearanceOwner = PSQ.AppearanceOperationId
    If PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, Guard) && PSQPanel47.Key(request47) == ColorOption
      Self.panel57_handleappearanceoncoloracceptst(request47, Color, MenuAppearanceOwner, Guard)
    EndIf
    If Guard
      PSQ.EndAppearanceEdit(MenuAppearanceOwner)
    EndIf
EndFunction

Function panel57_oncoloropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
    String Option = PSQPanel47.Key(request47)
    If Option == "PSQSkinColor"
      PSQPanel47.DialogInt(request47, "start", PSQ.PSQSkinColor)
      PSQPanel47.DialogInt(request47, "default", PSQ.PSQSkinColor)
    ElseIf Option == "PSQSuccubusHairColorInt"
      PSQPanel47.DialogInt(request47, "start", PSQ.PSQSuccubusHairColorInt)
      PSQPanel47.DialogInt(request47, "default", PSQ.PSQSuccubusHairColorInt)
    ElseIf Option == "EnergyBarColor1A"
      PSQPanel47.DialogInt(request47, "start", SEBU.EnergyBarColor1A)
      PSQPanel47.DialogInt(request47, "default", SEBU.EnergyBarColor1A)
    ElseIf Option == "EnergyBarColor1B"
      PSQPanel47.DialogInt(request47, "start", SEBU.EnergyBarColor1B)
      PSQPanel47.DialogInt(request47, "default", SEBU.EnergyBarColor1B)
    ElseIf Option == "EnergyBarColor2A"
      PSQPanel47.DialogInt(request47, "start", SEBU.EnergyBarColor2A)
      PSQPanel47.DialogInt(request47, "default", SEBU.EnergyBarColor2A)
    ElseIf Option == "EnergyBarColor2B"
      PSQPanel47.DialogInt(request47, "start", SEBU.EnergyBarColor2B)
      PSQPanel47.DialogInt(request47, "default", SEBU.EnergyBarColor2B)
    ElseIf Option == "EnergyBarColor3A"
      PSQPanel47.DialogInt(request47, "start", SEBU.EnergyBarColor3A)
      PSQPanel47.DialogInt(request47, "default", SEBU.EnergyBarColor3A)
    ElseIf Option == "EnergyBarColor3B"
      PSQPanel47.DialogInt(request47, "start", SEBU.EnergyBarColor3B)
      PSQPanel47.DialogInt(request47, "default", SEBU.EnergyBarColor3B)
    ElseIf Option == "EnergyBarColor4A"
      PSQPanel47.DialogInt(request47, "start", SEBU.EnergyBarColor4A)
      PSQPanel47.DialogInt(request47, "default", SEBU.EnergyBarColor4A)
    ElseIf Option == "EnergyBarColor4B"
      PSQPanel47.DialogInt(request47, "start", SEBU.EnergyBarColor4B)
      PSQPanel47.DialogInt(request47, "default", SEBU.EnergyBarColor4B)
    ElseIf Option == "NPCPSQSkinColor"
      PSQPanel47.DialogInt(request47, "start", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkinColor", 0))
      PSQPanel47.DialogInt(request47, "default", storageutil.GetIntValue(SuccubusNPC as Form, "PSQ_NPCTransformSkinColor", 0))
    EndIf
EndFunction

Function panel57_other(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.TextRow(request47, "Header", "$PSQ_DragonbornTattooSettings", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "DragonbornSuccubusTattoo", "$PSQ_DragonbornSuccubusTattoo", PSQ.EnableDragonbornSuccubusTattoo, 0)
      PSQPanel47.TextRow(request47, "SuccubusTattooSelection", "$PSQ_SelectSuccubusTattoo", Self.GetSelectedSuccubusTattooName(), 0, "menu")
      PSQPanel47.ColorRow(request47, "CustomTattooGlowColor", "$PSQ_CustomTattooGlowColor", PSQ.CustomTattooGlowColor, (PSQ.GetTattooGlowMode() != 2) as Int)
      PSQPanel47.TextRow(request47, "TattooGlowMode", "$PSQ_TattooGlowMode", Self.GetTattooGlowModeName(PSQ.GetTattooGlowMode()), 0, "menu")
      PSQPanel47.TextRow(request47, "Header", "$PSQ_PSQSuccubusEye", "", 1, "read")
      PSQPanel47.SliderRow(request47, "SuccubusNightEyeStrength", "$PSQ_SuccubusNightEyeStrength", PSQ.SuccubusNightEyeStrength, "{2}", 0)
      PSQPanel47.TextRow(request47, "HotkeyDetectArousal", "$PSQ_HotkeyDetectArousal", "在热键设置中修改", 1, "read")
      PSQPanel47.TextRow(request47, "HotkeyNightEye", "$PSQ_HotkeyNightEye", "在热键设置中修改", 1, "read")
      PSQPanel47.TextRow(request47, "Header", "$PSQ_PSQRape", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "EnablePSQRape", "$PSQ_EnablePSQRape", PSQ.EnablePSQRape, 0)
      PSQPanel47.SliderRow(request47, "RapeHealthThreshold", "$PSQ_RapeHealthThreshold", PSQ.RapeHealthThreshold, "{0} %", 0)
      PSQPanel47.SliderRow(request47, "RapeArousalThreshold", "$PSQ_RapeArousalThreshold", PSQ.RapeArousalThreshold as Float, "{0} %", 0)
      PSQPanel47.SliderRow(request47, "RapeChance", "$PSQ_RapeChance", PSQ.RapeChance, "{0} %", 0)
      PSQPanel47.TextRow(request47, "Header", "$PSQ_PSQFlying", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "EnableAutoAddFlying", "自动启用 Wingflight 飞行能力", PSQ.EnableAutoAddFlying, (!PSQ.CanControlWingflightPolicy()) as Int)
      PSQPanel47.SliderRow(request47, "CanFlyingLevel", "$PSQ_CanFlyingLevel", PSQ.CanFlyingLevel as Float, "{0}", (!PSQ.CanControlWingflightPolicy()) as Int)
      PSQPanel47.TextRow(request47, "Header", "$PSQ_Lure", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "PSQ_LureEffectOnFemale", "$PSQ_LureEffectOnFemale", storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnFemale", 0) == 0, 0)
      PSQPanel47.ToggleRow(request47, "PSQ_LureEffectOnMale", "$PSQ_LureEffectOnMale", storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnMale", 0) == 0, 0)
      PSQPanel47.ToggleRow(request47, "PSQ_LureEffectOnBeast", "$PSQ_LureEffectOnBeast", storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnBeast", 0) == 0, 0)
      PSQPanel47.ToggleRow(request47, "PSQ_LureEffectOnUndead", "$PSQ_LureEffectOnUndead", storageutil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_LureEffectOnUndead", 0) == 1, 0)
      PSQPanel47.TextRow(request47, "Header", "$PSQ_OtherSettings", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "FluidNeedArousal", "$PSQ_FluidNeedArousal", PSQ.FluidNeedArousal, 0)
      PSQPanel47.SliderRow(request47, "RequiredToFluid", "$PSQ_RequiredToFluid", PSQ.RequiredToFluid, "{0}", 0)
      PSQPanel47.ToggleRow(request47, "AllowHybrid", "$PSQ_AllowHybrid", PSQ.AllowHybrid, 0)
      PSQPanel47.TextRow(request47, "Header", "$PSQ_TattooSettings", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "HenshinTattoo", "$PSQ_HenshinTattoo", PSQ.HenshinTattoo, 0)
      PSQPanel47.ToggleRow(request47, "EnableBodyPaintTintChangeSatiation", "$PSQ_EnableBodyPaintTintChangeSatiation", PSQ.EnableBodyPaintTintChangeSatiation, (PSQ.GetTattooGlowMode() == 1) as Int)
      PSQPanel47.ToggleRow(request47, "EnableBodyPaintAlphaChangeSatiation", "$PSQ_EnableBodyPaintAlphaChangeSatiation", PSQ.EnableBodyPaintAlphaChangeSatiation, 0)
      PSQPanel47.ToggleRow(request47, "EnableBodyPaintGlowTintChangeSatiation", "$PSQ_EnableBodyPaintGlowTintChangeSatiation", PSQ.EnableBodyPaintGlowTintChangeSatiation, (PSQ.GetTattooGlowMode() != 2) as Int)
      PSQPanel47.ToggleRow(request47, "EnableBodyPaintGlowAlphaChangeSatiation", "$PSQ_EnableBodyPaintGlowAlphaChangeSatiation", PSQ.EnableBodyPaintGlowAlphaChangeSatiation, (PSQ.GetTattooGlowMode() == 0) as Int)
      PSQPanel47.TextRow(request47, "GetCurrentColorAsMax", "", "$PSQ_GetCurrentColorAsMax", 0, "text")
      PSQPanel47.TextRow(request47, "GetCurrentColorAsMin", "", "$PSQ_GetCurrentColorAsMin", 0, "text")
      PSQPanel47.TextRow(request47, "Header", "$PSQ_Familiar", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "ChargeFull", "$PSQ_ChargeFull", PSQ.ChargeFull, 0)
      PSQPanel47.SliderRow(request47, "ChargeValueAuto", "$PSQ_ChargeValueAuto", PSQ.ChargeValueAuto, "{0}", 0)
      PSQPanel47.TextRow(request47, "Header", "$PSQ_EnergyBarHeader", "", 1, "read")
      PSQPanel47.TextRow(request47, "HotkeyEnergyBar", "$PSQ_HotkeyEnergyBar", "在热键设置中修改", 1, "read")
      PSQPanel47.TextRow(request47, "EnergyBarDisplay", "$PSQ_EnergyBarDisplay", Self.GetEnergyBarDisplayName(SEBU.GetEnergyBarDisplayMode()), 0, "menu")
      PSQPanel47.TextRow(request47, "EnergyBarFillDirection", "$PSQ_EnergyBarFillDirection", Self.GetEnergyBarFillDirectionName(), 0, "text")
      PSQPanel47.SliderRow(request47, "EnergyBarX", "$PSQ_EnergyBarX", SEBU.EnergyBarX, "{0}", 0)
      PSQPanel47.SliderRow(request47, "EnergyBarY", "$PSQ_EnergyBarY", SEBU.EnergyBarY, "{0}", 0)
      PSQPanel47.SliderRow(request47, "ColorChangeThreshould01", "$PSQ_ColorChangeThreshould01", SEBU.ColorChangeThreshould01 * 100.0, "{0} %", 0)
      PSQPanel47.SliderRow(request47, "ColorChangeThreshould02", "$PSQ_ColorChangeThreshould02", SEBU.ColorChangeThreshould02 * 100.0, "{0} %", 0)
      PSQPanel47.SliderRow(request47, "ColorChangeThreshould03", "$PSQ_ColorChangeThreshould03", SEBU.ColorChangeThreshould03 * 100.0, "{0} %", 0)
      PSQPanel47.ColorRow(request47, "EnergyBarColor1A", "$PSQ_EnergyBarColor1A", SEBU.EnergyBarColor1A, 0)
      PSQPanel47.ColorRow(request47, "EnergyBarColor1B", "$PSQ_EnergyBarColor1B", SEBU.EnergyBarColor1B, 0)
      PSQPanel47.ColorRow(request47, "EnergyBarColor2A", "$PSQ_EnergyBarColor2A", SEBU.EnergyBarColor2A, 0)
      PSQPanel47.ColorRow(request47, "EnergyBarColor2B", "$PSQ_EnergyBarColor2B", SEBU.EnergyBarColor2B, 0)
      PSQPanel47.ColorRow(request47, "EnergyBarColor3A", "$PSQ_EnergyBarColor3A", SEBU.EnergyBarColor3A, 0)
      PSQPanel47.ColorRow(request47, "EnergyBarColor3B", "$PSQ_EnergyBarColor3B", SEBU.EnergyBarColor3B, 0)
      PSQPanel47.ColorRow(request47, "EnergyBarColor4A", "$PSQ_EnergyBarColor4A", SEBU.EnergyBarColor4A, 0)
      PSQPanel47.ColorRow(request47, "EnergyBarColor4B", "$PSQ_EnergyBarColor4B", SEBU.EnergyBarColor4B, 0)
EndFunction

Function panel57_shape(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.TextRow(request47, "Header", "$PSQ_BodyShapeChange", "", 1, "read")
      PSQPanel47.ToggleRow(request47, "EnableHeightChangeSuccubus", "$PSQ_EnableHeightChangeSuccubus", PSQ.EnableHeightChangeSuccubus, 0)
      PSQPanel47.SliderRow(request47, "SuccubusHeight", "$PSQ_SuccubusHeight", PSQ.SuccubusHeight, "{2}", 0)
      PSQPanel47.ToggleRow(request47, "EnableButtChangeSuccubus", "$PSQ_EnableButtChangeSuccubus", PSQ.EnableButtChangeSuccubus, 0)
      PSQPanel47.SliderRow(request47, "SuccubusButt", "$PSQ_SuccubusButt", PSQ.SuccubusButt, "{2}", 0)
      PSQPanel47.ToggleRow(request47, "EnableGenitalsChangeSuccubus", "$EnableGenitalsChangeSuccubus", PSQ.EnableGenitalsChangeSuccubus, 0)
      PSQPanel47.SliderRow(request47, "SuccubusGenitals", "$PSQ_SuccubusGenitals", PSQ.SuccubusGenitals, "{2}", 0)
      PSQPanel47.ToggleRow(request47, "EnableScrotumChangeSuccubus", "$PSQ_EnableScrotumChangeSuccubus", PSQ.EnableScrotumChangeSuccubus, 0)
      PSQPanel47.SliderRow(request47, "SuccubusScrotum", "$PSQ_SuccubusScrotum", PSQ.SuccubusScrotum, "{2}", 0)
      PSQPanel47.TextRow(request47, "Header", "$PSQ_SchlongSettings", "", 1, "read")
      PSQPanel47.TextRow(request47, "PlayerHumanSchlong", "$PSQ_PlayerHumanSchlong", PSQ.GetTRXFutaLabel(False), 0, "menu")
      PSQPanel47.TextRow(request47, "PlayerSuccubusSchlong", "$PSQ_PlayerSuccubusSchlong", PSQ.GetTRXFutaLabel(True), 0, "menu")
      PSQPanel47.ToggleRow(request47, "AutoGenderSwitch", "$PSQ_AutoGenderSwitch", PSQ.AutoGenderSwitch, 0)
      PSQPanel47.ToggleRow(request47, "EnableFutanariPower", "$PSQ_EnableFutanariPower", PSQ.EnableFutanariPower, 0)
      PSQPanel47.TextRow(request47, "HotkeyCreatePenisSelf", "$PSQ_HotkeyCreatePenisSelf", "在热键设置中修改", 1, "read")
EndFunction

Function panel57_succubusgenitals_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "TRX骨骼大小倍率，范围0.25～3倍。1倍不额外放大，保留SOS等模组的缩放。确认后关闭菜单刷新；调整魅魔倍率会开启对应独立大小。只修改PSQ自己的缩放层。")
EndFunction

Function panel57_succubusgenitals_onslideracceptst(Int request47, Float Value)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQ.SetTRXFutaSize(True, False, Value)
EndFunction

Function panel57_succubusgenitals_onslideropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.GetTRXFutaSize(PSQ.PlayerRef, False, True))
      PSQPanel47.DialogFloat(request47, "default", 1.0)
      PSQPanel47.Range(request47, 0.25, 3.0)
      PSQPanel47.DialogFloat(request47, "step", 0.05)
EndFunction

Function panel57_succubusscrotum_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "TRX骨骼大小倍率，范围0.25～3倍。1倍不额外放大，保留SOS等模组的缩放。确认后关闭菜单刷新；调整魅魔倍率会开启对应独立大小。只修改PSQ自己的缩放层。")
EndFunction

Function panel57_succubusscrotum_onslideracceptst(Int request47, Float Value)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQ.SetTRXFutaSize(True, True, Value)
EndFunction

Function panel57_succubusscrotum_onslideropenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogFloat(request47, "start", PSQ.GetTRXFutaSize(PSQ.PlayerRef, True, True))
      PSQPanel47.DialogFloat(request47, "default", 1.0)
      PSQPanel47.Range(request47, 0.25, 3.0)
      PSQPanel47.DialogFloat(request47, "step", 0.05)
EndFunction

Function panel57_succubustattooselection_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_SelectSuccubusTattooInfo")
EndFunction

Function panel57_succubustattooselection_onmenuacceptst(Int request47, Int i)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If !PSQ.BeginAppearanceEdit()
        Return
      EndIf
      Int MenuAppearanceOwner = PSQ.AppearanceOperationId
      If !PSQ.IsAppearanceOperationCurrent(MenuAppearanceOwner, True)
        Return
      EndIf
      Self.panel57_applyplayertattoochoice(request47, i, MenuAppearanceOwner, True)
      PSQ.EndAppearanceEdit(MenuAppearanceOwner)
EndFunction

Function panel57_succubustattooselection_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.DialogInt(request47, "start", Self.GetSuccubusTattooSelection())
      PSQPanel47.DialogInt(request47, "default", 0)
      PSQPanel47.Choices(request47, Self.GetSuccubusTattooNames())
EndFunction

Function panel57_tattooglowmode_onhighlightst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      PSQPanel47.Info(request47, "$PSQ_TattooGlowModeInfo")
EndFunction

Function panel57_tattooglowmode_onmenuacceptst(Int request47, Int Index)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      If Index >= 0 && Index <= 2
        PSQ.SetTattooGlowMode(Index)
      EndIf
EndFunction

Function panel57_tattooglowmode_onmenuopenst(Int request47)
  If !PSQPanel47.Valid(request47)
    Return
  EndIf
      String[] Options = new String[3]
      Options[0] = "$PSQ_GlowOff"
      Options[1] = "$PSQ_GlowOriginal"
      Options[2] = "$PSQ_GlowCustom"
      PSQPanel47.Choices(request47, Options)
      PSQPanel47.DialogInt(request47, "start", PSQ.GetTattooGlowMode())
      PSQPanel47.DialogInt(request47, "default", 0)
EndFunction
