ScriptName PSQDSR052 Hidden Native
; The original controllers stay available when PSQ isn't installed, the
; player has another race, or the optional component isn't the winning mod.
Bool Function Active(Actor player) Global
    If !player || SKSE.GetPluginVersion("PSQ Appearance") < 16777285
        Return False
    EndIf
    If !MiscUtil.FileExists("Data/SKSE/Plugins/PSQ/DaedraSeducersRedux141.enabled")
        Return False
    EndIf
    Return Managed(player)
EndFunction
Bool Function Managed(Actor player) Global Native
Bool Function Valid(Actor player, Int owner, Int epoch) Global Native
Int Function WorldForm(Actor player) Global Native
Int Function Source(Int part) Global Native
Bool Function Grant(Int part, Int change) Global Native
Int Function DisplayForm(Actor player) Global Native
Function FinishEditor() Global Native
Bool Function RecoverFace() Global Native
String Function BeginFace(Actor player, String legacyId, Int origin, Int target, Bool save, Bool editor, Int owner, Int epoch) Global Native
Int Function ComposeFace(String token) Global Native
Bool Function AuthorizeFace(String token) Global Native
Bool Function FinishFace(String token, Bool success) Global Native
Function Defer() Global Native
Bool Function OwnFlight() Global Native
Bool Function Grounded() Global Native
Bool Function PermitMagic(Actor player) Global Native
Bool Function SharedKey(Int keyCode) Global Native
Spell Function Power(Actor player) Global Native
