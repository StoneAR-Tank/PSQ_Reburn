ScriptName PSQArousalSLA hidden
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event onBeginState()
{ Event received when this state is switched to }
  ; Empty function
EndEvent

Event onEndState()
{ Event received when this state is switched away from }
  ; Empty function
EndEvent

slaUtilScr Function GetAPI() Global
  If Game.GetModByName("SexLabAroused.esm") == 255
    Return None
  EndIf
  Return Quest.GetQuest("sla_Framework") as slaUtilScr
EndFunction

Bool Function IsAvailable() Global
  Return PSQArousalSLA.GetAPI() != None
EndFunction

Int Function GetVersion() Global
  slaUtilScr API = PSQArousalSLA.GetAPI()
  If API == None
    Return 0
  EndIf
  Return API.GetVersion()
EndFunction

Float Function GetArousal(Actor Target) Global
  slaUtilScr API = PSQArousalSLA.GetAPI()
  If Target == None || API == None
    Return -1.0
  EndIf
  Return API.GetActorArousal(Target) as Float
EndFunction

Bool Function ModifyArousal(Actor Target, Float Amount) Global
  slaUtilScr API = PSQArousalSLA.GetAPI()
  If Target == None || API == None
    Return False
  EndIf
  Float Pending = storageutil.GetFloatValue(Target as Form, "PSQ_ArousalSLAFraction", 0.0) + Amount
  Int Delta = Pending as Int
  storageutil.SetFloatValue(Target as Form, "PSQ_ArousalSLAFraction", Pending - Delta as Float)
  If Delta != 0
    API.UpdateActorExposure(Target, Delta, "PSQ")
  EndIf
  Return True
EndFunction

Bool Function ModifyLegacyRates(Actor Target, Float TimeRateDelta, Float ExposureRateDelta) Global
  slaUtilScr API = PSQArousalSLA.GetAPI()
  If Target == None || API == None
    Return False
  EndIf
  If TimeRateDelta != 0.0
    API.UpdateActorTimeRate(Target, TimeRateDelta)
  EndIf
  If ExposureRateDelta != 0.0
    API.UpdateActorExposureRate(Target, ExposureRateDelta)
  EndIf
  Return True
EndFunction
