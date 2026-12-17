ScriptName PSQKissingDialogScript Extends TopicInfo hidden
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Function Fragment_0(ObjectReference akSpeakerRef)
  Actor akSpeaker = akSpeakerRef as Actor ; #DEBUG_LINE_NO:7
  (Self.GetOwningQuest() as psqkissingquestscript).StartKissing(akSpeaker) ; #DEBUG_LINE_NO:9
EndFunction
