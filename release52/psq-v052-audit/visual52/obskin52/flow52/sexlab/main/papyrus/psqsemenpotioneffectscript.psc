ScriptName psqsemenpotioneffectscript Extends ActivemagicEffect
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
playersuccubusquestscript Property PSQ Auto
Float Property value Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
  If !akCaster.IsInCombat()
    If Value < 50 as Float
      Debug.SendanimationEvent(akCaster as ObjectReference, "IdleDrinkPotion")
    Else
      Debug.SendanimationEvent(akCaster as ObjectReference, "IdleDrink")
    EndIf
  EndIf
  PSQ.SexLabCumOralShaderPSQ.Play(akCaster as ObjectReference, 30 as Float)
  If akCaster == PSQ.PlayerRef
    If PSQ.PlayerIsSuccubus.GetValue() == 1 as Float
      Debug.Notification("$PSQ_DrinkSemenNotice")
      PSQ.Satiety(Value)
      PSQ.SatietyNotification(Value, False)
    Else
      Debug.Notification("$PSQ_DrinkSemenNotice")
      Debug.Notification("$PSQ_DisgustingNotice.")
    EndIf
  EndIf
EndEvent
