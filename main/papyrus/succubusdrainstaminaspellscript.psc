ScriptName SuccubusDrainStaminaSpellScript Extends ActiveMagicEffect
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
Spell Property SuccubusCanFeedMarkSpell Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
  If akTarget.GetActorValue("Stamina") <= 0 as Float
    Debug.SendAnimationEvent(akTarget as ObjectReference, "BleedOutStart")
    SuccubusCanFeedMarkSpell.Cast(akTarget as ObjectReference, None)
    Utility.Wait(10.0)
    Debug.SendAnimationEvent(akTarget as ObjectReference, "BleedOutStop")
  EndIf
EndEvent
