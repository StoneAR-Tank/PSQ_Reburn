ScriptName PSQSexLabPPlusBridge hidden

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

Bool Function IsSemenSource(sslThreadController Thread, Actor Source) Global
  If Thread == None || Source == None || Thread.Positions.find(Source, 0) < 0 ; #DEBUG_LINE_NO:8
    Return False ; #DEBUG_LINE_NO:9
  EndIf
  Int Sex = Thread.GetActorSex(Source) ; #DEBUG_LINE_NO:11
  If Sex != 0 && Sex != 2 && Sex != 3 ; #DEBUG_LINE_NO:14
    Return False ; #DEBUG_LINE_NO:15
  EndIf
  sslactoralias SourceAlias = Thread.ActorAlias(Source) ; #DEBUG_LINE_NO:17
  Return SourceAlias != None && !SourceAlias.IsUsingStrapon() ; #DEBUG_LINE_NO:18
EndFunction

Int Function GetOrgasmCount(sslThreadController Thread, Actor Source) Global
  If Thread == None || Source == None || Thread.Positions.find(Source, 0) < 0 ; #DEBUG_LINE_NO:22
    Return 0 ; #DEBUG_LINE_NO:23
  EndIf
  sslactoralias SourceAlias = Thread.ActorAlias(Source) ; #DEBUG_LINE_NO:25
  If SourceAlias == None ; #DEBUG_LINE_NO:26
    Return 0 ; #DEBUG_LINE_NO:27
  EndIf
  Return SourceAlias.GetOrgasmCount() ; #DEBUG_LINE_NO:29
EndFunction

Int Function GetContactMask(sslThreadController Thread, Actor Source, Actor Recipient) Global
  If Thread == None || Source == None || Recipient == None || Source == Recipient ; #DEBUG_LINE_NO:35
    Return 0 ; #DEBUG_LINE_NO:36
  EndIf
  Actor[] Actors = Thread.Positions ; #DEBUG_LINE_NO:38
  If Actors.find(Source, 0) < 0 || Actors.find(Recipient, 0) < 0 ; #DEBUG_LINE_NO:39
    Return 0 ; #DEBUG_LINE_NO:40
  EndIf
  Bool[] Flags = Thread.GetInteractionFlagsImpl(Source, Recipient) ; #DEBUG_LINE_NO:42
  Bool Vaginal = False ; #DEBUG_LINE_NO:43
  Bool Anal = False ; #DEBUG_LINE_NO:44
  Bool Oral = False ; #DEBUG_LINE_NO:45
  Bool HasInteractionData = False ; #DEBUG_LINE_NO:46
  Int i = 0 ; #DEBUG_LINE_NO:47
  While i < Flags.Length ; #DEBUG_LINE_NO:48
    If Flags[i] ; #DEBUG_LINE_NO:49
      HasInteractionData = True ; #DEBUG_LINE_NO:50
    EndIf
    i += 1 ; #DEBUG_LINE_NO:52
  EndWhile
  If Flags.Length >= 27 ; #DEBUG_LINE_NO:54
    Vaginal = Flags[23] ; #DEBUG_LINE_NO:55
    Anal = Flags[25] ; #DEBUG_LINE_NO:56
    Oral = Flags[18] || Flags[20] || Flags[16] ; #DEBUG_LINE_NO:57
  EndIf
  If Actors.Length == 2 && !HasInteractionData ; #DEBUG_LINE_NO:63
    Vaginal = Thread.IsVaginal() ; #DEBUG_LINE_NO:64
    Anal = Thread.IsAnal() ; #DEBUG_LINE_NO:65
    Oral = Thread.IsOral() ; #DEBUG_LINE_NO:66
  EndIf
  Int Mask = 0 ; #DEBUG_LINE_NO:68
  If Vaginal ; #DEBUG_LINE_NO:69
    Mask += 1 ; #DEBUG_LINE_NO:70
  EndIf
  If Anal ; #DEBUG_LINE_NO:72
    Mask += 2 ; #DEBUG_LINE_NO:73
  EndIf
  If Oral ; #DEBUG_LINE_NO:75
    Mask += 4 ; #DEBUG_LINE_NO:76
  EndIf
  Return Mask ; #DEBUG_LINE_NO:78
EndFunction
