ScriptName PSQEnergySenseToggleScript Extends ActiveMagicEffect

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
  Actor Player = Game.GetPlayer() ; #DEBUG_LINE_NO:4
  If akCaster != Player ; #DEBUG_LINE_NO:5
    Return  ; #DEBUG_LINE_NO:6
  EndIf
  Float Now = Utility.GetCurrentRealTime() ; #DEBUG_LINE_NO:8
  Float Last = storageUtil.GetFloatValue(Player as Form, "PSQ_EnergySenseInputTime", -1.0) ; #DEBUG_LINE_NO:9
  If Last >= 0.0 && Now >= Last && Now - Last < 0.400000006 ; #DEBUG_LINE_NO:10
    Return  ; #DEBUG_LINE_NO:11
  EndIf
  storageUtil.SetFloatValue(Player as Form, "PSQ_EnergySenseInputTime", Now) ; #DEBUG_LINE_NO:13
  Spell Controller = Game.GetFormFromFile(41600, "PSQ PlayerSuccubusQuest.esm") as Spell ; #DEBUG_LINE_NO:14
  Debug.Trace("[PSQ-SENSE] ability input received", 0) ; #DEBUG_LINE_NO:15
  If storageUtil.GetIntValue(Player as Form, "PSQ_EnergySenseRuntimeActive", 0) == 1 || storageUtil.GetIntValue(Player as Form, "PSQ_EnergySenseStartPending", 0) == 1 || Controller != None && Player.HasSpell(Controller as Form) ; #DEBUG_LINE_NO:16
    pSQEnergySenseRuntime.Stop(Player, True, False) ; #DEBUG_LINE_NO:18
    Return  ; #DEBUG_LINE_NO:19
  EndIf
  Int RequestEpoch = storageUtil.GetIntValue(Player as Form, "PSQ_EnergySenseEpoch", 0) ; #DEBUG_LINE_NO:21
  storageUtil.SetIntValue(Player as Form, "PSQ_EnergySenseStartPending", 1) ; #DEBUG_LINE_NO:22
  playersuccubusquestscript PSQ = Game.GetFormFromFile(3426, "PSQ PlayerSuccubusQuest.esm") as playersuccubusquestscript ; #DEBUG_LINE_NO:23
  If PSQ != None ; #DEBUG_LINE_NO:24
    PSQ.ToggleEnergySense(RequestEpoch) ; #DEBUG_LINE_NO:25
  Else
    pSQEnergySenseRuntime.ReleaseStart(Player, RequestEpoch) ; #DEBUG_LINE_NO:27
  EndIf
EndEvent
