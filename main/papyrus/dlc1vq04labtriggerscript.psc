ScriptName Dlc1vq04labtriggerscript Extends ObjectReference conditional
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
Quest Property pDLC1VQ04 Auto
dlc1vq04questscript Property pDLC1VQ04QS Auto
ReferenceAlias Property pDLC1VQ04RNPCAlias Auto
GlobalVariable Property pDLC1VQ04SoulTrapped Auto
Int Property pTriggered Auto
Keyword Property pVampire Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnTrigger(ObjectReference akActionRef)
  If pTriggered == 0
    If akActionRef == pDLC1VQ04RNPCAlias.GetActorRef() as ObjectReference
      If pDLC1VQ04.GetStage() == 35
        pDLC1VQ04.SetStage(40)
        pTriggered = 1
      EndIf
    EndIf
  EndIf
EndEvent

Event OnTriggerEnter(ObjectReference akActionRef)
  If pDLC1VQ04.GetStage() >= 90
    If (Game.GetPlayer().HasKeyword(pVampire) == 0 as Bool) && (pDLC1VQ04SoulTrapped.GetValue() == 0 as Float) && storageutil.GetIntValue(Game.GetPlayer() as Form, "PSQ_PlayerIsSuccubus", 0) == 0
      pDLC1VQ04QS.NoLongerAVamp()
    ElseIf Game.GetPlayer().HasKeyword(pVampire) == 1 as Bool
      pDLC1VQ04QS.IAmVampAgain()
    EndIf
  EndIf
EndEvent
