ScriptName PSQSexLabLegacyBridge hidden

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Bool Function UseSeparateOrgasms(sexLabFramework Framework) Global
  If Framework == None ; #DEBUG_LINE_NO:5
    Return False ; #DEBUG_LINE_NO:6
  EndIf
  If Framework.Config == None ; #DEBUG_LINE_NO:8
    Return False ; #DEBUG_LINE_NO:9
  EndIf
  Return Framework.Config.SeparateOrgasms ; #DEBUG_LINE_NO:11
EndFunction
