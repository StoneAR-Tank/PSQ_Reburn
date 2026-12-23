Scriptname PSQSLIFNG Hidden

; Optional native calls stay in this PSQ helper. Never distribute SLIFNG.pex
; or the external framework itself as part of this adapter.
Bool Function IsInstalled() Global
  Return Game.GetModByName("SexLab Inflation Framework.esp") != 255 && SKSE.GetPluginVersion("SLIFNG") >= 0
EndFunction

Bool Function IsAvailable() Global
  If !IsInstalled()
    Return False
  EndIf
  Return SLIFNG.GetVersion() >= 2
EndFunction

Bool Function IsReady() Global
  If !IsAvailable()
    Return False
  EndIf
  Return SLIFNG.IsMorphEngineReady() || SLIFNG.IsNodeEngineReady()
EndFunction

Bool Function IsAccepted(Actor Target, String Morph, Float Amount) Global
; Retired: readback/unregister remain for save migration only.
  Return False
EndFunction

Bool Function Submit(Actor Target, String Morph, Float Amount) Global
; Retired: readback/unregister remain for save migration only.
  Return False
EndFunction

Bool Function HasLegacyMorphs(Actor Target) Global
  If Target == None || !IsAvailable()
    Return False
  EndIf
  String[] Morphs = SLIFNG.GetMorphTargets(Target)
  Int i = 0
  While i < Morphs.Length
    If SLIFNG.GetValue(Target, "PSQ Reburn", "morph:" + Morphs[i], -999999.0) != -999999.0
      Return True
    EndIf
    i += 1
  EndWhile
  Return False
EndFunction

Function RemoveLegacyMorphs(Actor Target) Global
  If Target == None || !IsAvailable()
    Return
  EndIf
  String[] Morphs = SLIFNG.GetMorphTargets(Target)
  Int i = 0
  While i < Morphs.Length
    If SLIFNG.GetValue(Target, "PSQ Reburn", "morph:" + Morphs[i], -999999.0) != -999999.0
      SLIFNG.UnregisterMorph(Target, Morphs[i], "PSQ Reburn")
    EndIf
    i += 1
  EndWhile
EndFunction

Bool Function HasSource(Actor Target) Global
  If Target == None || !IsAvailable()
    Return False
  EndIf
  If SLIFNG.GetValue(Target, "PSQ Reburn", "slif_belly", -1.0) >= 0.0 || SLIFNG.GetValue(Target, "PSQ Reburn", "slif_breast", -1.0) >= 0.0
    Return True
  EndIf
  Return HasLegacyMorphs(Target)
EndFunction

Function RemoveSource(Actor Target) Global
  ; Cleanup must still work while PSQ is disabled or preparing to uninstall.
  If Target != None && IsAvailable()
    SLIFNG.UnregisterMod(Target, "PSQ Reburn")
  EndIf
EndFunction

String Function GetMigrationStatus() Global
  If !IsAvailable()
    Return "未启用 SLIF NG"
  EndIf
  If SLIFNG.HasMigrated()
    Return "SLIF NG 已记录旧数据导入"
  EndIf
  If StorageUtil.FormListCount(None, "slif_actor_list") > 0 || StorageUtil.FormListCount(None, "slif_morph_actor_list") > 0
    Return "检测到旧记录：请在 SLIF NG 中导入"
  EndIf
  Return "未检测到需要导入的旧记录"
EndFunction
