ScriptName SuccubusStatsMSGBoxScript Extends ActiveMagicEffect

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
playersuccubusquestscript Property PSQ Auto
Message Property SuccubusStatsMSGBoxBuff Auto
Message Property SuccubusStatsMSGBoxEnergy Auto
Message Property SuccubusStatsMSGBoxStats Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
  If PSQ == None || akCaster != PSQ.PlayerRef || PSQ.UninstallPrepared || PSQ.UninstallCleanupBusy ; #DEBUG_LINE_NO:9
    Return  ; #DEBUG_LINE_NO:10
  EndIf
  If storageUtil.GetIntValue(PSQ.PlayerRef as Form, "PSQ_MedicalReportBusy", 0) != 0 ; #DEBUG_LINE_NO:12
    Return  ; #DEBUG_LINE_NO:13
  EndIf
  storageUtil.SetIntValue(PSQ.PlayerRef as Form, "PSQ_MedicalReportBusy", 1) ; #DEBUG_LINE_NO:15
  PSQPanelRead.OpenReport(Self, PSQ) ; #DEBUG_LINE_NO:16
  storageUtil.UnsetIntValue(PSQ.PlayerRef as Form, "PSQ_MedicalReportBusy") ; #DEBUG_LINE_NO:17
EndEvent

Function Menu(Int Page)
  While Page >= 0 && Page < 7 && !PSQ.UninstallPrepared && !PSQ.UninstallCleanupBusy ; #DEBUG_LINE_NO:21
    Int Choice = Self.ShowReportPage(Page) ; #DEBUG_LINE_NO:22
    If Choice == 0 ; #DEBUG_LINE_NO:23
      Page = (Page + 6) % 7 ; #DEBUG_LINE_NO:24
    ElseIf Choice == 1 ; #DEBUG_LINE_NO:25
      Page = (Page + 1) % 7 ; #DEBUG_LINE_NO:26
    ElseIf Choice == 2 ; #DEBUG_LINE_NO:27
      Message Index = Game.GetFormFromFile(41591, "PSQ PlayerSuccubusQuest.esm") as Message ; #DEBUG_LINE_NO:28
      If Index == None ; #DEBUG_LINE_NO:29
        Return  ; #DEBUG_LINE_NO:30
      EndIf
      Page = Index.Show(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0) ; #DEBUG_LINE_NO:32
    Else
      Return  ; #DEBUG_LINE_NO:34
    EndIf
  EndWhile
EndFunction

Int Function ShowReportPage(Int Page)
  Message Panel = Game.GetFormFromFile(41584 + Page, "PSQ PlayerSuccubusQuest.esm") as Message ; #DEBUG_LINE_NO:40
  If Panel == None ; #DEBUG_LINE_NO:41
    Return 3 ; #DEBUG_LINE_NO:42
  EndIf
  Actor Player = PSQ.PlayerRef ; #DEBUG_LINE_NO:44
  If Page == 0 ; #DEBUG_LINE_NO:45
    Float Remaining = 0.0 ; #DEBUG_LINE_NO:46
    If PSQ.SuccubusRank.GetValueInt() < 10 && PSQ.PlayerIsSuccubus.GetValueInt() == 1 ; #DEBUG_LINE_NO:47
      playersuccubusmenu MCM = Game.GetFormFromFile(3427, "PSQ PlayerSuccubusQuest.esm") as playersuccubusmenu ; #DEBUG_LINE_NO:48
      If MCM != None ; #DEBUG_LINE_NO:49
        Remaining = MCM.GetNextExp() - PSQ.SuccubusEXP.GetValue() * 100.0 ; #DEBUG_LINE_NO:50
        If Remaining < 0.0 ; #DEBUG_LINE_NO:51
          Remaining = 0.0 ; #DEBUG_LINE_NO:52
        EndIf
      EndIf
    EndIf
    Return Panel.Show(PSQ.SuccubusRank.GetValue(), PSQ.SuccubusEXP.GetValue() * 100.0, Remaining, PSQ.SuccubusEnergy.GetValue(), PSQ.MaxEnergy, PSQ.GetEnergyRatio() * 100.0, PSQ.EnergyConsumption, PSQ.PlayerIsSuccubus.GetValue(), (PSQ.IsHenshined as Int) as Float) ; #DEBUG_LINE_NO:56
  ElseIf Page == 1 ; #DEBUG_LINE_NO:57
    Return Panel.Show(Player.GetBaseActorValue("Health"), Player.GetActorValue("Health"), Player.GetActorValueMax("Health"), Player.GetBaseActorValue("Magicka"), Player.GetActorValue("Magicka"), Player.GetActorValueMax("Magicka"), Player.GetBaseActorValue("Stamina"), Player.GetActorValue("Stamina"), Player.GetActorValueMax("Stamina")) ; #DEBUG_LINE_NO:58
  ElseIf Page == 2 ; #DEBUG_LINE_NO:59
    Return Panel.Show(Player.GetBaseActorValue("CarryWeight"), Player.GetActorValue("CarryWeight"), Player.GetActorValue("InventoryWeight"), Player.GetActorValue("DamageResist"), Player.GetActorValue("MagicResist"), Player.GetActorValue("FireResist"), Player.GetActorValue("FrostResist"), Player.GetActorValue("ElectricResist"), Player.GetActorValue("SpeedMult")) ; #DEBUG_LINE_NO:60
  ElseIf Page == 3 ; #DEBUG_LINE_NO:61
    Return Panel.Show(PSQ.ReadAppliedSatiationMagnitude(0), PSQ.ReadAppliedSatiationMagnitude(1), PSQ.ReadAppliedSatiationMagnitude(2), PSQ.ReadAppliedSatiationMagnitude(3), PSQ.ReadAppliedSatiationMagnitude(4), PSQ.ReadAppliedSatiationMagnitude(5), PSQ.ReadAppliedSatiationMagnitude(7), 0.0, 0.0) ; #DEBUG_LINE_NO:62
  ElseIf Page == 4 ; #DEBUG_LINE_NO:63
    Return Panel.Show(PSQ.ReadAppliedPSQSpellMagnitude(PSQ.SuccubusHenshinBonusSpell, 0), PSQ.ReadAppliedPSQSpellMagnitude(PSQ.SuccubusHenshinBonusSpell, 1), PSQ.ReadAppliedPSQSpellMagnitude(PSQ.SuccubusHenshinBonusSpell, 2), PSQ.ReadAppliedPSQSpellMagnitude(PSQ.SuccubusHenshinBonusSpell, 3), PSQ.ReadAppliedPSQSpellMagnitude(PSQ.SuccubusArmorSpell, 0), PSQ.ReadAppliedPSQMagicCostReduction(), PSQ.ReadAppliedPSQShoutReduction(), Player.GetActorValue("ShoutRecoveryMult"), 0.0) ; #DEBUG_LINE_NO:64
  ElseIf Page == 5 ; #DEBUG_LINE_NO:65
    Return Panel.Show(PSQ.GetGrowthAbsorbed("Attribute", "Health"), PSQ.GetGrowthAbsorbed("Attribute", "Magicka"), PSQ.GetGrowthAbsorbed("Attribute", "Stamina"), PSQ.GetGrowthAbsorbed("Attribute", "Total"), PSQ.GetGrowthAbsorbed("Skill", "Total"), storageUtil.GetIntValue(Player as Form, "PSQ_Growth_RacialTraits", 0) as Float, PSQ.GetSuccubusThrallCount() as Float, PSQ.GetSuccubusThrallCapacity() as Float, Player.GetLevel() as Float) ; #DEBUG_LINE_NO:66
  EndIf
  Float Rate = 0.0 ; #DEBUG_LINE_NO:68
  Int Mode = PSQ.GetDigestionMode() ; #DEBUG_LINE_NO:69
  If Mode != 2 ; #DEBUG_LINE_NO:70
    Rate = PSQ.GetAutomaticDigestionRate() ; #DEBUG_LINE_NO:71
  EndIf
  Return Panel.Show(storageUtil.GetFloatValue(Player as Form, "PSQ_InternalSemen", 0.0), PSQ.GetFHUDigestibleReserve(), Mode as Float, Rate, 0.0, 0.0, 0.0, 0.0) ; #DEBUG_LINE_NO:73
EndFunction
