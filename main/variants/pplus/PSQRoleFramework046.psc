Scriptname PSQRoleFramework046 Hidden
Int Function ReadSex(SexLabFramework sl, Actor who) Global
    Int sex = sl.GetSex(who)
    If sex == 2
        Return 0
    ElseIf sex > 2
        Return -1
    EndIf
    Return sex
EndFunction
Function Consent(sslThreadModel thread, Actor victim) Global
    thread.SetConsent(victim == None)
EndFunction

Bool Function StrictPositions(sslBaseAnimation anim) Global
    Return !SexLabRegistry.GetIsFutaPositon(anim.Registry, 0) && !SexLabRegistry.GetIsFutaPositon(anim.Registry, 1)
EndFunction

Bool Function ThreadPairAllowed(sslThreadModel thread) Global
    Int[] sexes = thread.GetPositionSexes()
    If sexes.Length != 2
        Return False
    EndIf
    Debug.Trace("[PSQ roles] P+ thread position sexes=" + sexes[0] + "/" + sexes[1])
    Return sexes[0] >= 0 && sexes[0] <= 2 && sexes[1] >= 0 && sexes[1] <= 2 && (sexes[0] == 1 || sexes[1] == 1)
EndFunction
