Scriptname PSQGrowthReader Hidden

; Existing saves bind the effect and its quest. This bridge only reads their data.
Function OpenReport(SuccubusStatsMSGBoxScript effect, PlayerSuccubusQuestScript q) Global
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777261
    Float[] values = new Float[25]
    Int rank = 0
    If q.PlayerIsSuccubus.GetValueInt() == 1
      rank = q.SuccubusRank.GetValueInt()
    EndIf
    values[0] = q.SuccubusEXP.GetValue() * 100.0
    values[1] = PSQAppearance.NextXP34(q.SuccubusRank)
    values[2] = q.SuccubusEnergy.GetValue()
    values[3] = q.MaxEnergy
    values[4] = q.GetGrowthAbsorbed("Attribute", "Health")
    values[5] = q.GetGrowthAbsorbed("Attribute", "Magicka")
    values[6] = q.GetGrowthAbsorbed("Attribute", "Stamina")
    String[] keys = PSQGrowthView.SkillKeys()
    If keys.Length == 18
      Int i = 0
      While i < keys.Length
        values[7 + i] = q.GetGrowthAbsorbed("Skill", keys[i])
        i += 1
      EndWhile
      If PSQGrowthView.Show(q, rank, values, StorageUtil.FormListCount(q.PlayerRef, "PSQ_RacialDrainAcquiredTraits"))
        Return
      EndIf
    EndIf
  EndIf
  effect.Menu(0)
EndFunction

; Called only when the trait detail is first opened. The catalog reader is
; shared with the existing collection page and never opens or refreshes MCM.
Function ReadTraits(Quest owner, Int ticket) Global
  PlayerSuccubusQuestScript q = owner as PlayerSuccubusQuestScript
  PlayerSuccubusMenu catalogReader = Game.GetFormFromFile(0xD63, "PSQ PlayerSuccubusQuest.esm") as PlayerSuccubusMenu
  Spell[] sources = new Spell[64]
  String[] names = new String[64]
  String[] races = new String[64]
  Int[] statuses = new Int[64]
  Int filled = -1
  If q && catalogReader && q.PlayerRef
    String activeCatalog = q.GetRacialTraitCatalog()
    Race ownRace = q.PlayerRef.GetRace()
    filled = catalogReader.AddRacialCollectionRows(activeCatalog, False, sources, names, races, statuses, 0, ownRace)
    If activeCatalog != "PSQ/RacialTraitsVanilla"
      filled = catalogReader.AddRacialCollectionRows("PSQ/RacialTraitsVanilla", True, sources, names, races, statuses, filled, ownRace)
    EndIf
    If activeCatalog != "PSQ/RacialTraitsMannaz"
      filled = catalogReader.AddRacialCollectionRows("PSQ/RacialTraitsMannaz", True, sources, names, races, statuses, filled, ownRace)
    EndIf
  EndIf
  PSQGrowthView.FinishTraits(ticket, names, races, statuses, filled)
EndFunction
