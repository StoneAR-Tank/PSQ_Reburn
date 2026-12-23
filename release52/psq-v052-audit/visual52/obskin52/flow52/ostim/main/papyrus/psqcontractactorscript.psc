ScriptName PSQContractActorScript Extends Actor
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
Spell Property CallMePower Auto
EffectShader Property ConjureEffect Auto
Actor Property FamiliarActorRef Auto
Float Property FamiliarEnergy Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnActivate(ObjectReference akActionRef)
  Self.RegisterForModEvent("OrgasmEnd", "ContractFormation")
EndEvent

Function ContractFormation(String HookName, String ArgString, Float ArgNum, Form Sender)
  Self.RegisterForModEvent("AnimationEnd", "ContractFormationFinish")
EndFunction

Function ContractFormationFinish(String HookName, String ArgString, Float ArgNum, Form Sender)
  Game.GetPlayer().AddSpell(CallMePower, True)
  storageutil.SetFloatValue(FamiliarActorRef as Form, "PSQ_FamiliarMaxEnergy", FamiliarEnergy)
  storageutil.SetFloatValue(FamiliarActorRef as Form, "PSQ_FamiliarEnergy", FamiliarEnergy)
  ConjureEffect.Play(Self as ObjectReference, 1 as Float)
  Self.Disable(True)
  Self.Delete()
EndFunction
