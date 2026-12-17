ScriptName PSQEnergySenseTargetScript Extends ActiveMagicEffect

;-- Variables ---------------------------------------
Int CurrentTier = 0
Bool Finished = False
Int Generation = -1
Float LastGlowRefresh = -1.0
playersuccubusquestscript PSQ
Actor Target

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
  Finished = True ; #DEBUG_LINE_NO:12
EndEvent

Function UpdateGlow()
  Finished = True ; #DEBUG_LINE_NO:16
EndFunction

Event OnUpdate()
  Finished = True ; #DEBUG_LINE_NO:20
EndEvent

Function FinishGlow()
  Finished = True ; #DEBUG_LINE_NO:24
EndFunction

Event OnEffectFinish(Actor akTarget, Actor akCaster)
  Finished = True ; #DEBUG_LINE_NO:28
EndEvent
