Bool Function StartPSQOStim(Actor[] People)
    return Self.StartPSQOStimMode045(People, "")
EndFunction

Bool Function StartPSQOStimWithCharge044(Actor[] People, Actor ChargeTarget, Float Charge)
    return Self.QueueOStimStart045(People, ChargeTarget, Charge, "charge")
EndFunction

Bool Function StartPSQOStimMode045(Actor[] People, String Mode)
    return Self.QueueOStimStart045(People, None, 0.0, Mode)
EndFunction

Bool Function QueueOStimStart045(Actor[] People, Actor ChargeTarget, Float Charge, String Mode)
    if Self.GetSceneFramework() != 2 || UninstallPrepared || UninstallCleanupBusy || !PlayerRef
        return False
    endif
    String key = "PSQ_OStimDrainStartBusy044"
    if StorageUtil.AdjustIntValue(PlayerRef, key, 1) != 1
        StorageUtil.AdjustIntValue(PlayerRef, key, -1)
        return False
    endif
    Bool started = Self.TryStartPSQOStim045(People, ChargeTarget, Charge, Mode)
    StorageUtil.AdjustIntValue(PlayerRef, key, -1)
    if !started
        Debug.Notification("PSQ：OStim 未能接管场景。请检查参与者状态或可用动画。")
    endif
    return started
EndFunction

Bool Function TryStartPSQOStim044(Actor[] People, Actor ChargeTarget, Float Charge)
    return Self.TryStartPSQOStim045(People, ChargeTarget, Charge, "")
EndFunction

Bool Function TryStartPSQOStim045(Actor[] People, Actor ChargeTarget, Float Charge, String Mode)
    if PSQOStimOwner > 0
        if PSQOStimEnding || PSQOStimBridge.Owns(PSQOStimThread, PSQOStimToken) || PSQOStimBridge.Active(PlayerRef)
            return False
        endif
        Self.ResetPSQSexSceneState()
    endif
    Self.RegisterSuccubusEvents()
    return PSQOStimBridge.StartRequest045(People, ChargeTarget, Charge, Mode)
EndFunction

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
    if confirmed.Length > 1 && Self.FishMenuCurrent044(epoch, generation) && Self.StartPSQOStimMode045(confirmed, "lure")
        Self.DischargeFish()
    endif
EndFunction

Function PSQActorChange044(String eventName, String args, Float frameworkID, Form sender)
    Int tid = PSQOStimOwner
    String token = PSQOStimToken
    if tid > 0 && frameworkID as Int == PSQOStimThread && !PSQOStimEnding && PSQOStimBridge.Owns(PSQOStimThread, token) && token == PSQOStimToken
        Self.SignalRoster044(tid)
        PSQOStimBridge.SyncRoleGear045(PlayerRef)
    endif
EndFunction

Function OnUpdate()
    PSQOStimBridge.SyncRoleGear045(PlayerRef)
    Self.PSQOriginal_OnUpdate()
EndFunction

Function SampleOStim044(String SceneName, Int thread, Actor source, Int expectedHandle)
    Int tid = PSQOStimOwner
    Int epoch = PSQSexSceneEpoch
    Int gen = FastModeCallbackGeneration
    String token = PSQOStimToken
    if !source || thread != PSQOStimThread || PSQOStimEnding || !Self.OStimSceneCurrent(tid, epoch, token)
        return
    endif
    Int handle = PSQSceneQueue.Current(tid, epoch, gen)
    if expectedHandle != 0 && expectedHandle != handle
        return
    endif
    Int ticket = PSQSceneQueue.Reserve(handle, source.GetFormID())
    if ticket == 0
        return
    endif
    Int flags = -1
    Float elapsed = 0.0
    if PSQOStimBridge.Owns(thread, token)
        Actor[] roster = OThread.GetActors(thread)
        if roster
            Int sourceSlot = roster.Find(source)
            Int playerSlot = roster.Find(PlayerRef)
            if sourceSlot >= 0 && playerSlot >= 0 && Self.NeedsReceipt044(source, PSQOStimBridge.Count(source), ticket)
                elapsed = Utility.GetCurrentRealTime() - SexTimer
                Int mask = PSQOStimBridge.ContactAt044(thread, SceneName, source, PlayerRef, sourceSlot, playerSlot)
                Bool slotsCurrent = PSQSceneQueue.CurrentRoster(ticket)
                if !slotsCurrent
                    Actor[] latest = OThread.GetActors(thread)
                    slotsCurrent = latest && sourceSlot < latest.Length && playerSlot < latest.Length && latest[sourceSlot] == source && latest[playerSlot] == PlayerRef
                endif
                if !slotsCurrent
                    mask = 0
                endif
                if PSQOStimBridge.Owns(thread, token) || (PSQOStimEnding && !OThread.IsRunning(thread) && Self.OStimSceneCurrent(tid, epoch, token))
                    flags = mask
                    if slotsCurrent
                        flags = PSQOStimBridge.ReceiptFlags045(mask, thread, SceneName, source, PlayerRef, sourceSlot, playerSlot)
                    endif
                    if mask != 0
                        flags += 8
                    endif
                    if FastMode
                        flags += 64
                    endif
                endif
            endif
        endif
    endif
    PSQSceneQueue.Publish(ticket, flags, elapsed)
    Self.DrainReceipts044(tid, epoch, gen, handle)
EndFunction
