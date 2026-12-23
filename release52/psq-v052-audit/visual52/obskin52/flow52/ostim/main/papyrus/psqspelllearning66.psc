Scriptname PSQSpellLearning66 Hidden

Int Function Learn(Quest Owner, Spell LearningSpell, Int RequiredRank, Float Cost, Float RequiredSkill, String School, Int Epoch) Global
    PlayerSuccubusQuestScript PSQ = Owner as PlayerSuccubusQuestScript
    If !PSQ || !LearningSpell || Cost <= 0.0
        Return -1
    EndIf
    Actor Player = PSQ.PlayerRef
    GlobalVariable Energy = PSQ.SuccubusEnergy
    GlobalVariable Rank = PSQ.SuccubusRank
    GlobalVariable IsSuccubus = PSQ.PlayerIsSuccubus
    If !Player || !Energy || !Rank || !IsSuccubus || !PSQ.IsPSQLoadCurrent(Epoch)
        Return -1
    EndIf
    If Player.HasSpell(LearningSpell)
        Return -2
    EndIf
    If PSQ.UninstallPrepared || PSQ.UninstallCleanupBusy || IsSuccubus.GetValueInt() != 1
        Return -1
    EndIf
    If Rank.GetValueInt() < RequiredRank
        Return -3
    EndIf
    If !(Player.GetBaseAV(School) >= RequiredSkill)
        Return -4
    EndIf
    If !(Energy.GetValue() >= Cost)
        Return -5
    EndIf
    If !PSQ.IsPSQLoadCurrent(Epoch)
        Return -1
    EndIf
    If !Player.AddSpell(LearningSpell, True)
        If Player.HasSpell(LearningSpell)
            Return -2
        EndIf
        Return -6
    EndIf
    If PSQ.IsPSQLoadCurrent(Epoch)
        PSQ.Satiety(-Cost)
        PSQ.SatietyNotification(-Cost, True)
    EndIf
    Return 1
EndFunction
