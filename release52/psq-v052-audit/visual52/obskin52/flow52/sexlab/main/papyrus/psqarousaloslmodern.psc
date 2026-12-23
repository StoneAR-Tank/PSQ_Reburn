Scriptname PSQArousalOSLModern Hidden

; Optional OSL >= 2.9.3 API. The 2.3-compatible adapter checks the DLL version
; before entering this script. Never deploy OSL's own native declaration PEX.
Int Function GetCapabilities() Global
    If SKSE.GetPluginVersion("OSLAroused") < 0x02090030
        Return 11
    EndIf
    If OSLArousedNativeConfig.IsInOSLMode()
        Return 11
    EndIf
    Return 15
EndFunction

Bool Function ModifyTimeRate(Actor Target, Float Amount) Global
    If Target == None || Amount == 0.0 || SKSE.GetPluginVersion("OSLAroused") < 0x02090030
        Return False
    EndIf
    If OSLArousedNativeConfig.IsInOSLMode()
        Return False
    EndIf
    OSLArousedNative.ModifyActorTimeRate(Target, Amount)
    Return True
EndFunction
