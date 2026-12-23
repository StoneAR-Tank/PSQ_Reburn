Scriptname PSQBackground039 Hidden Native

Function QueueSatietyPaint(Quest owner) Global Native

Function RefreshPaint(PlayerSuccubusQuestScript owner, Float ratio) Global
    If SKSE.GetPluginVersion("PSQ Appearance") >= 16777280 && PSQAppearance.IsReady()
        If !PSQSceneQueue.HoldDrainPaint()
            QueueSatietyPaint(owner)
        EndIf
    Else
        owner.ChangeBodyPaint(ratio, False)
    EndIf
EndFunction

Function RefreshDrainStats(Quest owner) Global
    PlayerSuccubusQuestScript q = owner as PlayerSuccubusQuestScript
    If q && !q.UninstallPrepared && !q.UninstallCleanupBusy
        q.RefreshSatiationAttributes(q.GetEnergyRatio())
    EndIf
EndFunction
