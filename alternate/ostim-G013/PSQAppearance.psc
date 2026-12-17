ScriptName PSQAppearance Hidden Native
Bool Function HasResource33(String path) Global Native

Bool Function HasGameResource(String path) Global
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777283
        Return HasResource33(path)
    EndIf
    Return MiscUtil.FileExists(path)
EndFunction
