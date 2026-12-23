ScriptName PSQFamiliarFAScript Extends Actor

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
Spell Property PSQFlameAtronachFirebolt1 Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnActivate(ObjectReference akActionRef)
  ; Empty function
EndEvent

Event OnInit()
  Self.AddSpell(PSQFlameAtronachFirebolt1, True)
EndEvent
