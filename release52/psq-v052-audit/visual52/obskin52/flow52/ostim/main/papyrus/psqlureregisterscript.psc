ScriptName PSQLureRegisterScript Extends ActiveMagicEffect
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
playersuccubusquestscript Property PSQ Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor Target, Actor Caster)
  PSQ.RegisterFish(Target, PSQ.PSQLureRegisterSpell.GetNthEffectMagnitude(0) as Int)
EndEvent
