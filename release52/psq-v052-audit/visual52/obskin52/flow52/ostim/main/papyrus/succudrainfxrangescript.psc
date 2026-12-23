ScriptName SuccuDrainFXRangeScript Extends ActiveMagicEffect

;-- Variables ---------------------------------------
Actor CastingActor
Actor TargetActor
Bool bKeepUpdating = True

;-- Properties --------------------------------------
Float Property fMaxFXRangeValue = 2048.0 Auto
Float Property fUpdateTime = 0.100000001 Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor Target, Actor Caster)
  bKeepUpdating = True ; #DEBUG_LINE_NO:12
  CastingActor = Caster ; #DEBUG_LINE_NO:13
  TargetActor = Target ; #DEBUG_LINE_NO:14
  Self.RunDistanceChecksAndStuff() ; #DEBUG_LINE_NO:15
EndEvent

Function RunDistanceChecksAndStuff()
  Float fCurrentRangeValue = 0.0 ; #DEBUG_LINE_NO:20
  Float LastRange = -1.0 ; #DEBUG_LINE_NO:21
  While (bKeepUpdating && CastingActor as Bool) && TargetActor as Bool ; #DEBUG_LINE_NO:23
    fCurrentRangeValue = CastingActor.GetDistance(TargetActor as ObjectReference) ; #DEBUG_LINE_NO:25
    If fMaxFXRangeValue <= 0.0 ; #DEBUG_LINE_NO:26
      Return  ; #DEBUG_LINE_NO:27
    EndIf
    fCurrentRangeValue /= fMaxFXRangeValue ; #DEBUG_LINE_NO:29
    If fCurrentRangeValue != LastRange ; #DEBUG_LINE_NO:31
      Self.AdjustGraphValueForRange(CastingActor, fCurrentRangeValue) ; #DEBUG_LINE_NO:32
      Self.AdjustGraphValueForRange(TargetActor, fCurrentRangeValue) ; #DEBUG_LINE_NO:33
      LastRange = fCurrentRangeValue ; #DEBUG_LINE_NO:34
    EndIf
    If fUpdateTime > 0.0 ; #DEBUG_LINE_NO:37
      Utility.Wait(fUpdateTime) ; #DEBUG_LINE_NO:38
    Else
      Utility.Wait(0.100000001) ; #DEBUG_LINE_NO:40
    EndIf
  EndWhile
EndFunction

Function AdjustGraphValueForRange(Actor ActiveActor, Float fDistance)
  ActiveActor.SetSubGraphFloatVariable("fAbsorbRangeValue", fDistance) ; #DEBUG_LINE_NO:46
EndFunction

Event OnEffectFinish(Actor Target, Actor Caster)
  bKeepUpdating = False ; #DEBUG_LINE_NO:50
EndEvent
