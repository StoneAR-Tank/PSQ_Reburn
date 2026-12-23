Scriptname PSQPanelRead Hidden
; PapyrusUtil owns these save-specific values. All key selection and interpretation is native.
Function OpenReport(SuccubusStatsMSGBoxScript effect, PlayerSuccubusQuestScript q) Global
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777262
    Int ticket = PSQPanelSnapshot.BeginReport(q)
    If ticket < 0
      Return
    EndIf
    Actor player = q.PlayerRef
    String[] fk = PSQPanel46.FloatKeys()
    String[] ik = PSQPanel46.IntKeys()
    Float[] values = Utility.CreateFloatArray(fk.Length)
    Int[] counts = Utility.CreateIntArray(ik.Length)
    Int i = 0
    While i < fk.Length
      values[i] = StorageUtil.GetFloatValue(player, fk[i], 0.0)
      i += 1
    EndWhile
    i = 0
    While i < ik.Length
      counts[i] = StorageUtil.GetIntValue(player, ik[i], 0)
      i += 1
    EndWhile
    Int acquired = StorageUtil.FormListCount(player,"PSQ_RacialDrainAcquiredTraits")
    If ticket > 0
      PSQPanelSnapshot.FinishReport(ticket, values, counts, acquired)
      Return
    EndIf
    If PSQPanel46.Open(q, values, counts, acquired)
      Return
    EndIf
  EndIf
  effect.Menu(0)
EndFunction

Bool Function ReadOne(String file, Int ticket, Bool historical, Form[] acquired) Global
  Return PSQPanel46.Catalog(ticket, historical, acquired, JsonUtil.StringListToArray(file,"Owner"), JsonUtil.IntListToArray(file,"primary"), JsonUtil.IntListToArray(file,"Grant"), JsonUtil.StringListToArray(file,"Name"), JsonUtil.StringListToArray(file,"Race"))
EndFunction
Function ReadTraits(Quest owner, Int ticket) Global
  Form[] acquired = StorageUtil.FormListToArray(Game.GetPlayer(), "PSQ_RacialDrainAcquiredTraits")
  String active = PSQPanel46.ActiveCatalog()
  Bool ok = ReadOne(active, ticket, False, acquired)
  If ok && active != "PSQ/RacialTraitsVanilla"
    ok = ReadOne("PSQ/RacialTraitsVanilla", ticket, True, acquired)
  ElseIf ok
    ok = ReadOne("PSQ/RacialTraitsMannaz", ticket, True, acquired)
  EndIf
  PSQPanel46.EndCatalog(ticket, ok)
EndFunction
