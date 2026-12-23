ScriptName PSQLureCastScript Extends ActiveMagicEffect
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------
Float ArousalIncrement
Float Increment

;-- Properties --------------------------------------
playersuccubusquestscript Property PSQ Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor Target, Actor Caster)
  Int Area = PSQ.SuccubusRank.GetValueInt() * PSQ.SuccubusRank.GetValueInt() * 10
  If Area < 50
    Area = 50
  EndIf
  PSQ.PSQLureRegisterSpell.SetNthEffectArea(0, Area)
  Increment = PSQ.SuccubusRank.GetValue() / 2 as Float
  Self.RegisterForSingleUpdate(2 as Float)
EndEvent

Event OnUpdate()
  ArousalIncrement += Increment
  If ArousalIncrement > 1 as Float
    Int I = Math.Floor(ArousalIncrement)
    PSQ.PSQLureRegisterSpell.SetNthEffectMagnitude(0, I as Float)
    PSQ.PSQLureRegisterSpell.Cast(PSQ.PlayerRef as ObjectReference, PSQ.PlayerRef as ObjectReference)
    ArousalIncrement -= I as Float
  EndIf
  PSQ.Satiety(-1 as Float * PSQ.SuccubusRank.GetValue())
  Self.RegisterForSingleUpdate(1 as Float)
EndEvent
