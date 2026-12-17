Scriptname PSQStandardOutfitLog Hidden

String Function SourceName(Int source) Global
    If source == 0
        Return "default -> Ageha(4)"
    ElseIf source == 1
        Return "DX(1)"
    ElseIf source == 2
        Return "Helena(2)"
    ElseIf source == 3
        Return "Dragon Princess(3)"
    ElseIf source == 4
        Return "Ageha(4)"
    ElseIf source == 5
        Return "TERA 2(5)"
    ElseIf source == 6
        Return "Shinano(6)"
    ElseIf source == 7
        Return "Vampire(7)"
    ElseIf source == 8
        Return "Hiroshi(8)"
    ElseIf source == 100
        Return "TERA(100)"
    EndIf
    Return "catalog ID " + source
EndFunction

Function Start(Int owner, Int selection, Int[] sources, String hornKey, Int wingID) Global
    String line = "[PSQ-STANDARD] outfit owner=" + owner + " savedSet=" + SourceName(selection)
    If sources && sources.Length == 5
        line += " chest=" + SourceName(sources[0]) + " boots=" + SourceName(sources[1]) + " gloves=" + SourceName(sources[2]) + " horns=" + SourceName(sources[3]) + " tail=" + SourceName(sources[4])
    Else
        line += " saved per-part choices absent or incomplete"
    EndIf
    Debug.Trace(line + " wingsFromSet=" + SourceName(selection) + " hornKey=" + hornKey + " AWUwing=" + wingID,0)
EndFunction

Function Part(Int owner, String slot, Int source, Bool enabled, Armor item) Global
    Debug.Trace("[PSQ-STANDARD] outfit owner=" + owner + " slot=" + slot + " source=" + SourceName(source) + " enabled=" + enabled + " resolved=" + item,0)
EndFunction

Function Failed(Int owner, String step, Int activeOwner, Bool busy, Bool transforming) Global
    If step == "selection.range-or-transform-active"
        If transforming
            step = "selection.transform-in-progress"
        Else
            step = "selection.unknown-set"
        EndIf
    ElseIf owner != activeOwner
        step += ".owner-changed"
    ElseIf !busy
        step += ".appearance-lock-released"
    EndIf
    Debug.Trace("[PSQ-STANDARD] outfit owner=" + owner + " failedAt=" + step + " activeOwner=" + activeOwner + " busy=" + busy + " transforming=" + transforming,1)
EndFunction


