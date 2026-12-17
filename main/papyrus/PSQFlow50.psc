Scriptname PSQFlow50 Hidden Native

; v0.5 internal API 68. No function mutates the player or a provider.
; A version guard in the quest keeps the original path for earlier DLLs.
Bool Function ObserveSkin(Quest source, Actor player, Int ticket, Float loadEpoch, String wanted) Global Native
Bool Function SameWeight(Actor player, Int owner, Int loadEpoch) Global Native

Bool Function CanReuseWeight(Actor player, Int owner, Int loadEpoch) Global
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777284
        Return SameWeight(player, owner, loadEpoch)
    EndIf
    Return False
EndFunction

Bool Function Covered(Quest source, Actor player, Form selected, Int owner, Int loadEpoch) Global Native
Bool Function SkipCovered(Quest source, Actor player, Form selected, Int owner, Int loadEpoch) Global
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777284
        If StorageUtil.GetIntValue(player, "PSQ_TRXFutaClothed", 0) == 1 && StorageUtil.GetIntValue(player, "PSQ_BCNGFutaForce", 0) == 0
            Return Covered(source, player, selected, owner, loadEpoch)
        EndIf
    EndIf
    Return False
EndFunction

Bool Function ClearPath(Quest source, Actor player, Int loadEpoch) Global Native
Bool Function KnownSafe(Quest source, Actor player, Int loadEpoch) Global
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777284
        Return ClearPath(source, player, loadEpoch)
    EndIf
    Return False
EndFunction
