Scriptname PSQRoleFramework046 Hidden
Int Function ReadSex(SexLabFramework sl, Actor who) Global
    Return sl.GetGender(who)
EndFunction
Function Consent(sslThreadModel thread, Actor victim) Global
    ; Victim passed to AddActors.
EndFunction

Bool Function StrictPositions(sslBaseAnimation anim) Global
    Return True
EndFunction

Bool Function ThreadPairAllowed(sslThreadModel thread) Global
    Int[] counts = thread.Genders
    If counts.Length < 2
        Return False
    EndIf
    Debug.Trace("[PSQ roles] thread male/female counts=" + counts[0] + "/" + counts[1])
    Return counts[0]+counts[1] == 2 && counts[0] < 2
EndFunction
