ScriptName psqsuccubuspotioneffectscript Extends ActiveMagicEffect
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
Int Property MagnitudeExposure Auto
Int Property MagnitudeExposureRate Auto
Int Property MagnitudeTimeRate Auto
GlobalVariable Property PlayerIsSuccubus Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
  If akTarget == Game.GetPlayer() && PlayerIsSuccubus.GetValueInt() == 1
    
  Else
    psqarousalruntime.ModifyArousal(akTarget, MagnitudeExposure as Float)
    psqarousalruntime.ModifyLegacyRates(akTarget, MagnitudeTimeRate as Float, MagnitudeExposureRate as Float)
  EndIf
EndEvent
