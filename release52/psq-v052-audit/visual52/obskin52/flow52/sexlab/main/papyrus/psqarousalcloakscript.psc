ScriptName psqarousalcloakscript Extends ActiveMagicEffect

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
Int Property Magnitude Auto
GlobalVariable Property SuccubusRank Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
  psqarousalruntime.ModifyArousal(akTarget, (SuccubusRank.GetValueInt() * Magnitude) as Float)
EndEvent
