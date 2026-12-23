ScriptName succubusmilkerscript Extends ObjectReference

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
Spell Property PSQMilkingSpell Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEquipped(Actor akActor)
    If akActor != None && PSQMilkingSpell != None
        akActor.RemoveSpell(PSQMilkingSpell)
    EndIf
EndEvent

Event OnUnequipped(Actor akActor)
    If akActor != None && PSQMilkingSpell != None
        akActor.RemoveSpell(PSQMilkingSpell)
    EndIf
EndEvent
