Function Fishery()
    Int epoch = PSQSexSceneEpoch
    Int generation = FastModeCallbackGeneration
    if !PlayerRef || !Self.FishMenuCurrent044(epoch, generation) || Self.GetSceneFramework() != 2
        return
    endif
    Actor[] choices = new Actor[128]
    Int count = 0
    Int i = 0
    while Fish && i < Fish.Length && i < FishCount && count < choices.Length
        Actor candidate = Fish[i]
        if Self.FishEligible044(candidate) && choices.Find(candidate) < 0
            choices[count] = candidate
            count += 1
        endif
        i += 1
    endwhile
    Actor[] selected = new Actor[1]
    selected[0] = PlayerRef
    while count > 0 && selected.Length < 5 && Self.FishMenuCurrent044(epoch, generation)
        UIListMenu menu = UIExtensions.GetMenu("UIListMenu", False) as UIListMenu
        if !menu
            return
        endif
        menu.ResetMenu()
        menu.AddEntryItem("完成")
        i = 0
        while i < count
            menu.AddEntryItem(choices[i].GetDisplayName())
            i += 1
        endwhile
        if !Self.FishMenuCurrent044(epoch, generation)
            return
        endif
        menu.OpenMenu()
        if !Self.FishMenuCurrent044(epoch, generation)
            return
        endif
        Int result = menu.GetResultInt()
        if result < 0 || result > count
            return
        elseif result == 0
            count = 0
        else
            Int slot = result - 1
            Actor picked = choices[slot]
            if Self.FishListed044(picked) && Self.FishEligible044(picked)
                selected = PapyrusUtil.PushActor(selected, picked)
            endif
            count -= 1
            while slot < count
                choices[slot] = choices[slot + 1]
                slot += 1
            endwhile
        endif
    endwhile
    if !Self.FishMenuCurrent044(epoch, generation) || PSQOStimBridge.Active(PlayerRef)
        return
    endif
    Actor[] confirmed = new Actor[1]
    confirmed[0] = PlayerRef
    i = 1
    while i < selected.Length
        Actor picked = selected[i]
        if Self.FishListed044(picked) && Self.FishEligible044(picked)
            confirmed = PapyrusUtil.PushActor(confirmed, picked)
        endif
        i += 1
    endwhile
    if confirmed.Length > 1 && Self.FishMenuCurrent044(epoch, generation)
        ; Snapshot before the furniture handoff. Never discharge on builder acceptance.
        Self.StartPSQOStimMode045(confirmed, "lure." + FishCount + "." + confirmed.Length)
    endif
EndFunction

Function ConfirmLure052(Int thread, String token)
    if thread != 0 || !PlayerRef || !Fish || FishCount < 1 || PSQOStimEnding || token != PSQOStimToken || UninstallPrepared || UninstallCleanupBusy
        return
    endif
    if !PSQOStimBridge.Owns(thread, token) || OThread.GetScene(thread) == "" || OThread.GetMetaString(thread, "PSQ.LureDone052") != ""
        return
    endif
    String request = "psq.drainrequest." + StorageUtil.GetIntValue(PlayerRef, "PSQ_OStimDrainSerial044")
    if OThread.GetMetaString(thread, "PSQ.AppliedLaunch044") != request || !OThread.HasMetadata(thread, request)
        return
    endif
    Actor[] roster = OThread.GetActors(thread)
    Int before = FishCount
    if !roster || roster.Length < 2 || roster.Find(PlayerRef) < 0 || !OThread.HasMetadata(thread, "psq.lure." + before + "." + roster.Length)
        return
    endif
    Int i = 0
    while i < roster.Length
        Actor person = roster[i]
        if !person || roster.Find(person) != i || OActor.GetThreadID(person) != thread
            return
        endif
        if person != PlayerRef && (!Self.FishListed044(person) || !OThread.HasMetadata(thread, "psq.pick." + person.GetFormID()))
            return
        endif
        i += 1
    endwhile
    if !PSQOStimBridge.Owns(thread, token) || !OThread.HasMetadata(thread, request) || OThread.GetMetaString(thread, "PSQ.LureDone052") != ""
        return
    endif
    OThread.SetMetaString(thread, "PSQ.LureDone052", request)
    if before == FishCount && token == PSQOStimToken && !PSQOStimEnding && !UninstallPrepared && !UninstallCleanupBusy
        Self.DischargeFish()
        Debug.Trace("[PSQ OStim] lure confirmed " + request)
    endif
EndFunction

Function PSQActorChange044(String eventName, String args, Float frameworkID, Form sender)
    Int tid = PSQOStimOwner
    String token = PSQOStimToken
    if tid > 0 && frameworkID as Int == PSQOStimThread && !PSQOStimEnding && PSQOStimBridge.Owns(PSQOStimThread, token) && token == PSQOStimToken
        Self.SignalRoster044(tid)
        PSQOStimBridge.SyncRoleGear045(PlayerRef, False)
        if FishCount > 0
            Self.ConfirmLure052(frameworkID as Int, token)
        endif
    endif
EndFunction
