Scriptname PSQSoulGemIncubateQuestScript Extends Quest

SexLabFramework Property SexLab Auto
PlayerSuccubusQuestScript Property PSQ Auto
Actor Property PlayerRef Auto
Import StorageUtil

Bool Property BirthingNow Auto Hidden
Bool StopOviposition
Bool IsMilking
Spell PregnantEffectX
Spell PregnantEffectY
Float AppliedPregnancySlow = -1.0

Int Property FillingChance = 3 Auto Hidden
Float Property SpeedDecreaseMax = 60.0 Auto Hidden
Float Property SpeedGrowthGemMult = 6.0 Auto Hidden
GlobalVariable Property GameDaysPassed Auto
GlobalVariable Property PlayerIsSuccubus Auto
Armor Property GushSmall Auto
Armor Property GushLarge Auto
Armor Property SuccubusNanka Auto
Sound Property SoundSio Auto
Sound Property SoundMilking Auto
Sound Property SoundOviposition Auto
Message Property SelectAnimationMSGBox Auto
ImageSpaceModifier Property FadeToBlackHoldImod Auto
Static Property XMarker Auto
Spell Property SoulGemPregnantEffectA Auto
Spell Property SoulGemPregnantEffectB Auto
SoulGem Property SoulgemPettyEgg Auto
SoulGem Property SoulgemPettyEggFilled Auto
SoulGem Property SoulGemLesserEgg Auto
SoulGem Property SoulGemLesserEggFilled Auto
SoulGem Property SoulGemCommonEgg Auto
SoulGem Property SoulGemCommonEggFilled Auto
SoulGem Property SoulGemGreaterEgg Auto
SoulGem Property SoulGemGreaterEggFilled Auto
SoulGem Property SoulGemGrandEgg Auto
SoulGem Property SoulGemGrandEggFilled Auto
SoulGem Property SoulGemBlackEgg Auto
SoulGem Property SoulGemBlackEggFilled Auto


; Retired gameplay: preserve script identity and bound properties for existing saves.

Event OnUpdate()
  Self.CleanupRetiredGameplay()
EndEvent

Event OnControlUp(String Control, Float HoldTime)
  ; Saved control callback retained without starting or extending an animation.
EndEvent

Function Impregnate()
  ; Pregnancy, gem growth, birth and milk production have been removed.
EndFunction

Function Filling()
  ; Pregnancy, gem growth, birth and milk production have been removed.
EndFunction

Function GrowthGem()
  ; Pregnancy, gem growth, birth and milk production have been removed.
EndFunction

Function AddBuff()
  ; Pregnancy, gem growth, birth and milk production have been removed.
EndFunction

Function Birthing()
  ; Pregnancy, gem growth, birth and milk production have been removed.
EndFunction

Function PreProcessing(sslBaseVoice Voice)
  ; Pregnancy, gem growth, birth and milk production have been removed.
EndFunction

Function PostProcessing()
  ; Pregnancy, gem growth, birth and milk production have been removed.
EndFunction

SoulGem Function GemSelect(Float Size, Int Filled)
  Return None
EndFunction

Function Oviposition(SoulGem BirthGem, sslBaseVoice Voice, ObjectReference EggMarkerV)
  ; Pregnancy, gem growth, birth and milk production have been removed.
EndFunction

Function SortSeeds()
  ; Pregnancy, gem growth, birth and milk production have been removed.
EndFunction

Function ClearUterus()
  Self.CleanupRetiredGameplay()
EndFunction

Bool Function IsBusyForUninstall()
  Return BirthingNow || IsMilking
EndFunction

Bool Function CleanupRetiredGameplay()
  Self.UnregisterForUpdate()
  Self.UnregisterForUpdateGameTime()
  Self.UnregisterForAllControls()
  StopOviposition = True
  If PlayerRef == None
    Return False
  EndIf
  ; Avoid releasing camera/controls or restoring armor owned by another scene.
  If SexLab != None && SexLab.IsActorActive(PlayerRef)
    Return False
  EndIf
  Armor OriginalArmor = StorageUtil.GetFormValue(PlayerRef, "PRG_Armor", None) as Armor
  If BirthingNow && (!PlayerRef.Is3DLoaded() || Utility.IsInMenuMode())
    Return False
  EndIf
  If BirthingNow
    If PSQ != None && (PSQ.IsHenshinchu || PSQ.AppearanceEditBusy)
      Return False
    EndIf
    Debug.SendAnimationEvent(PlayerRef, "IdleForceDefaultState")
    Game.SetPlayerAIDriven(False)
    ; The former birth routine disabled only POV switching.
    Game.EnablePlayerControls(False, False, False, False, False, False, True, False, 0)
    If FadeToBlackHoldImod != None
      FadeToBlackHoldImod.Remove()
    EndIf
    If Game.GetCameraState() == 3
      MiscUtil.ToggleFreeCamera(False)
    EndIf
    ImageSpaceModifier.RemoveCrossFade(0.2)
    PlayerRef.ClearExpressionOverride()
    If SKSE.GetPluginVersion("mfgfix") >= 0
      mfgconsolefunc.ResetPhonemeModifier(PlayerRef)
    EndIf
  EndIf
  ; Historical completed births left PRG_Armor behind. Never equip that stale record.
  ; For an interrupted birth, restore only an empty body slot outside transformation.
  If BirthingNow && OriginalArmor != None && PlayerRef.GetWornForm(4) == None && PlayerRef.GetItemCount(OriginalArmor) > 0
    If PSQ == None || !PSQ.IsHenshined
      PlayerRef.EquipItem(OriginalArmor, False, True)
    EndIf
  EndIf
  If SoulGemPregnantEffectA != None
    PlayerRef.RemoveSpell(SoulGemPregnantEffectA)
  EndIf
  If SoulGemPregnantEffectB != None
    PlayerRef.RemoveSpell(SoulGemPregnantEffectB)
  EndIf
  ; Remove only temporary birth visuals; never delete produced gems, food or personal armor.
  If GushSmall != None && PlayerRef.IsEquipped(GushSmall)
    PlayerRef.UnequipItem(GushSmall, False, True)
  EndIf
  If GushLarge != None && PlayerRef.IsEquipped(GushLarge)
    PlayerRef.UnequipItem(GushLarge, False, True)
  EndIf
  StorageUtil.FloatListClear(PlayerRef, "PRG_Seeds")
  StorageUtil.IntListClear(PlayerRef, "PRG_SeedsFilled")
  StorageUtil.UnsetFormValue(PlayerRef, "PRG_Armor")
  StorageUtil.UnsetIntValue(PlayerRef, "PRG_IsPregnant")
  StorageUtil.UnsetIntValue(PlayerRef, "PRG_SeedsNum")
  StorageUtil.UnsetIntValue(PlayerRef, "PSQ_SoulGemPregnancyON")
  StorageUtil.UnsetFloatValue(PlayerRef, "PRG_SeedsTotal")
  StorageUtil.UnsetFloatValue(PlayerRef, "PRG_IncubateEXP")
  StorageUtil.UnsetFloatValue(PlayerRef, "PRG_LastOvipositionTime")
  StorageUtil.UnsetFloatValue(PlayerRef, "PRG_LastUpdateTimeGem")
  StorageUtil.UnsetFloatValue(PlayerRef, "PRG_LastUpdateTimeMilk")
  StorageUtil.UnsetFloatValue(PlayerRef, "PRG_MilkBonus")
  StorageUtil.UnsetFloatValue(PlayerRef, "PRG_MilkTotal")
  PregnantEffectX = None
  PregnantEffectY = None
  AppliedPregnancySlow = -1.0
  BirthingNow = False
  IsMilking = False
  Return True
EndFunction
