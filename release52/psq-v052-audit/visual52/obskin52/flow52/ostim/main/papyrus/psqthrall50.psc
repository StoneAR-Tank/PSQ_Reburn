Scriptname PSQThrall50 Hidden Native

Bool Function Start(Actor target) Global Native
Bool Function NeedsCopy(Actor target, Float[] previous, Float[] current) Global Native

Bool Function TryStart(Actor target) Global
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777266
        Return Start(target)
    EndIf
    Return False
EndFunction

Bool Function ShouldCopy(Actor target, Float[] previous, Float[] current) Global
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777266
        Return NeedsCopy(target, previous, current)
    EndIf
    Return True
EndFunction
