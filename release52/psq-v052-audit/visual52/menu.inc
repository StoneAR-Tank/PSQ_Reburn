Event OnMenuClose(String menuName)
    If menuName != "RaceSex Menu" || !PSQ || !PSQ.PlayerRef
        Return
    EndIf
    Actor target = PSQ.PlayerRef
    Int epoch = PSQ.GetPSQLoadEpoch()
    Int request = StorageUtil.AdjustIntValue(target, "PSQ_RaceMenuRefresh052", 1)
    Int tries = 0
    While tries < 12
        Utility.Wait(0.25)
        If !PSQ || target != PSQ.PlayerRef || PSQ.GetPSQLoadEpoch() != epoch || PSQ.UninstallPrepared || PSQ.UninstallCleanupBusy
            Return
        EndIf
        If UI.IsMenuOpen("RaceSex Menu") || StorageUtil.GetIntValue(target, "PSQ_RaceMenuRefresh052") != request
            Return
        EndIf
        If !PSQ.PlayerIsSuccubus || PSQ.PlayerIsSuccubus.GetValueInt() != 1 || target.IsDead()
            Return
        EndIf
        If tries >= 1 && target.Is3DLoaded() && !PSQ.AppearanceEditBusy && !PSQ.AppearanceRecoveryInProgress
            If PSQ.HasNiOverrideRuntime() && PSQAppearance.IsReady()
                PSQ.InvalidateTattooPresentation()
                PSQ.ChangeBodyPaint(PSQ.GetEnergyRatio(), True)
                Debug.Trace("[PSQ Visual52] RaceMenu closed, requested tattoo refresh")
            EndIf
            Return
        EndIf
        tries += 1
    EndWhile
    Debug.Trace("[PSQ Visual52] RaceMenu refresh deferred to next model update")
EndEvent

Function BindMenu052()
    RegisterForMenu("RaceSex Menu")
EndFunction
