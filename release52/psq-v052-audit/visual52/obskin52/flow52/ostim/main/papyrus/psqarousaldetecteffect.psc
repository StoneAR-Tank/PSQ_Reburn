ScriptName PSQArousalDetectEffect Extends ActiveMagicEffect
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------
Bool ShaderActive = False
Actor TargetActor

;-- Properties --------------------------------------
EffectShader Property DetectionShader Auto
Bool Property IncludeMaximum = True Auto
Bool Property IncludeMinimum = True Auto
Float Property MaximumArousal = 100.0 Auto
Float Property MinimumArousal = 0.0 Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
  ; Retired in B06. Preserve old return offsets.
  Return
  Return
  Return
EndEvent

Event OnUpdate()
  ; Retired in B06. Preserve old return offsets.
  Return
  Return
  Return
  Return
  Return
  Return
  Return
EndEvent

Function RefreshDetection()
  ; Retired in B06. Preserve old return offsets.
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
  Return
EndFunction

Event OnEffectFinish(Actor akTarget, Actor akCaster)
  Self.UnregisterForUpdate()
  If ShaderActive && DetectionShader != None && TargetActor != None
    DetectionShader.Stop(TargetActor as ObjectReference)
  EndIf
  ShaderActive = False
  TargetActor = None
EndEvent
