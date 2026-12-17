ScriptName psqsoulgemimpregnateeffectscript Extends ActiveMagicEffect

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
psqsoulgemincubatequestscript Property SGI Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
  ; Retired ability: existing effects must not restart removed gameplay.
  Self.Dispel()
EndEvent
