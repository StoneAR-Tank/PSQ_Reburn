ScriptName PSQArousalProvider Extends Quest hidden
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

String Function GetProviderName()
  Return "External arousal provider"
EndFunction

Bool Function IsAvailable()
  Return Self.IsRunning()
EndFunction

Int Function GetCapabilities()
  Return 0
EndFunction

Float Function GetArousal(Actor Target)
  Return -1.0
EndFunction

Bool Function ModifyArousal(Actor Target, Float Amount)
  Return False
EndFunction

Bool Function ModifyLegacyRates(Actor Target, Float TimeRateDelta, Float ExposureRateDelta)
  Return False
EndFunction

Function RegisterProvider()
  psqarousalruntime.RegisterProvider(Self)
EndFunction

Function UnregisterProvider()
  psqarousalruntime.UnregisterProvider(Self)
EndFunction
