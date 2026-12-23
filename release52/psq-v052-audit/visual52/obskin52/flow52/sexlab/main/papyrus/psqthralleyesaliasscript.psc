ScriptName PSQThrallEyesAliasScript Extends ReferenceAlias
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Function RefreshEyes()
  playersuccubusquestscript PSQ = Game.GetFormFromFile(3426, "PSQ PlayerSuccubusQuest.esm") as playersuccubusquestscript ; #DEBUG_LINE_NO:4
  Actor Target = Self.GetActorReference() ; #DEBUG_LINE_NO:5
  If PSQ != None && Target != None ; #DEBUG_LINE_NO:6
    PSQ.ApplySuccubusThrallEyes(Target) ; #DEBUG_LINE_NO:7
    PSQ.ApplySuccubusThrallTattoo(Target) ; #DEBUG_LINE_NO:8
    PSQ.SyncThrallSkillGrowth(Target) ; #DEBUG_LINE_NO:9
    Self.StartSkillMonitor() ; #DEBUG_LINE_NO:10
  EndIf
EndFunction

Event OnLoad()
  Self.RefreshEyes() ; #DEBUG_LINE_NO:15
EndEvent

Event OnCellAttach()
  Self.RefreshEyes() ; #DEBUG_LINE_NO:19
EndEvent

Function StartSkillMonitor()
  Actor Target = Self.GetActorReference() ; #DEBUG_LINE_NO:24
  If Target != None && Target.Is3DLoaded() && !Target.IsDead() ; #DEBUG_LINE_NO:25
    Self.RegisterForSingleUpdate(15.0)
  EndIf
EndFunction

Event OnUpdate()
  Actor Target = Self.GetActorReference() ; #DEBUG_LINE_NO:31
  
  playersuccubusquestscript PSQ = Game.GetFormFromFile(3426, "PSQ PlayerSuccubusQuest.esm") as playersuccubusquestscript
  If Target == None || PSQ == None || !Target.Is3DLoaded() || Target.IsDead() || !PSQ.IsSuccubusThrall(Target) || PSQ.UninstallPrepared || PSQ.UninstallCleanupBusy ; #DEBUG_LINE_NO:33
    Return  ; #DEBUG_LINE_NO:34
  EndIf
  PSQ.SyncThrallSkillGrowth(Target) ; #DEBUG_LINE_NO:36
  Self.RegisterForSingleUpdate(15.0) ; #DEBUG_LINE_NO:37
EndEvent

Event OnUnload()
  Self.UnregisterForUpdate() ; #DEBUG_LINE_NO:41
EndEvent
