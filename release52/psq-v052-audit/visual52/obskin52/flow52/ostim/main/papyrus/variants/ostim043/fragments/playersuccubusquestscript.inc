Int PSQOStimOwner
Int PSQOStimThread
String PSQOStimToken
Bool PSQOStimEnding

Function BootstrapSexLab()
    if Self.IsIntegrationPluginLoaded("SexLab.esm")
        SexLab = Game.GetFormFromFile(0xD62, "SexLab.esm") as SexLabFramework
    endif
EndFunction

Int Function GetSceneFrameworkMode()
    return StorageUtil.GetIntValue(PlayerRef, "PSQ.SceneFramework", 0)
EndFunction

Int Function GetSceneFramework()
    Int Choice = Self.GetSceneFrameworkMode()
    Bool HasSL = Self.IsIntegrationPluginLoaded("SexLab.esm")
    if Choice != 2 && HasSL
        return 1
    endif
    if Choice != 1 && PSQOStimBridge.Installed()
        return 2
    endif
    return -1
EndFunction

Bool Function SetSceneFrameworkMode(Int Choice)
    if Choice < 0 || Choice > 2 || PSQOStimOwner > 0 || PSQOStimBridge.Active(PlayerRef) || PlayerRef.HasKeywordString("SexLabActive") || PPlusSettlementBusy
        return False
    endif
    Self.UnregisterSuccubusEvents()
    StorageUtil.SetIntValue(PlayerRef, "PSQ.SceneFramework", Choice)
    Self.RegisterSuccubusEvents()
    return True
EndFunction

String Function GetSexLabFrameworkStatus()
    Int Framework = Self.GetSceneFramework()
    if Framework == 2
        return "OStim Standalone"
    elseif Framework == 1
        Self.BootstrapSexLab()
        return Self.PSQOriginal_GetSexLabFrameworkStatus()
    endif
    return "未检测到所选框架"
EndFunction

Function RegisterSuccubusEvents()
    Self.RemoveOStimEvents()
    if Self.GetSceneFramework() == 1
        Self.BootstrapSexLab()
        Self.PSQOriginal_RegisterSuccubusEvents()
    elseif Self.GetSceneFramework() == 2 && !UninstallPrepared && !UninstallCleanupBusy
        Self.RegisterInflationFertilityEvents()
        RegisterForModEvent("ostim_thread_start", "PSQOStimStart")
        RegisterForModEvent("ostim_actor_orgasm", "PSQOStimClimax")
        RegisterForModEvent("ostim_thread_end", "PSQOStimEnd")
    endif
EndFunction

Function PSQStartSex(Form FormRef, Int TID)
    if Self.GetSceneFramework() == 1
        Self.PSQOriginal_PSQStartSex(FormRef, TID)
    endif
EndFunction

Function PSQEndSex(Form FormRef, Int TID)
    if Self.GetSceneFramework() == 1
        Self.PSQOriginal_PSQEndSex(FormRef, TID)
    endif
EndFunction

Function PSQOrgasmCore(Form FormRef, Int TID)
    if Self.GetSceneFramework() == 1
        Self.PSQOriginal_PSQOrgasmCore(FormRef, TID)
    endif
EndFunction

Function PSQOrgasmSeparateCore(Form FormRef, Int TID)
    if Self.GetSceneFramework() == 1
        Self.PSQOriginal_PSQOrgasmSeparateCore(FormRef, TID)
    endif
EndFunction

Function PSQPPlusOrgasm(Form FormRef, Int TID)
    if Self.GetSceneFramework() == 1
        Self.PSQOriginal_PSQPPlusOrgasm(FormRef, TID)
    endif
EndFunction

Function RemoveOStimEvents()
    UnregisterForModEvent("ostim_thread_start")
    UnregisterForModEvent("ostim_actor_orgasm")
    UnregisterForModEvent("ostim_thread_end")
EndFunction

Function UnregisterSuccubusEvents()
    Self.RemoveOStimEvents()
    Self.PSQOriginal_UnregisterSuccubusEvents()
EndFunction

Function ResetPSQSexSceneState()
    PSQOStimOwner = 0
    PSQOStimToken = ""
    PSQOStimEnding = False
    Self.PSQOriginal_ResetPSQSexSceneState()
EndFunction

Bool Function CanPrepareUninstall()
    return PSQOStimOwner == 0 && !PSQOStimBridge.Active(PlayerRef) && Self.PSQOriginal_CanPrepareUninstall()
EndFunction

Function TriggerSex()
    Int Framework = Self.GetSceneFramework()
    if Framework == 2
        Actor[] People = Slots
        Self.ResetSlots()
        Self.StartPSQOStim(People)
    elseif Framework == 1
        Self.BootstrapSexLab()
        if SexLab != None
            Self.PSQOriginal_TriggerSex()
        endif
    endif
EndFunction

Bool Function StartPSQOStim(Actor[] People)
    if Self.GetSceneFramework() != 2 || UninstallPrepared || UninstallCleanupBusy || PSQOStimOwner > 0
        return False
    endif
    Self.RegisterSuccubusEvents()
    if PSQOStimBridge.Start(People)
        return True
    endif
    Debug.Notification("PSQ：OStim 无法开始场景，请检查参与者和动画包。")
    return False
EndFunction

Bool Function OStimSceneCurrent(Int Owner, Int Epoch, String Token)
    return Owner > 0 && PSQOStimOwner == Owner && PPlusThreadID == Owner && PSQSexSceneEpoch == Epoch && PSQOStimToken == Token && !UninstallPrepared && !UninstallCleanupBusy
EndFunction

Event PSQOStimStart(String EventName, String Args, Float ThreadID, Form Sender)
    ; Use only the all-thread event family. OStim also emits player-only events.
    if Self.GetSceneFramework() != 2 || UninstallPrepared || UninstallCleanupBusy || PlayerIsSuccubus.GetValueInt() != 1
        return
    endif
    Int Thread = ThreadID as Int
    Actor[] People = PSQOStimBridge.Participants(Thread)
    if !People || People.Find(PlayerRef) < 0
        return
    endif
    if PSQOStimOwner > 0
        if PPlusSettlementBusy || PSQOStimEnding || PSQOStimBridge.Owns(PSQOStimThread, PSQOStimToken)
            return
        endif
        ; A missed end event must not carry one scene's ledger into another.
        Self.ResetPSQSexSceneState()
    endif
    Int Epoch = PSQSexSceneEpoch
    Int Owner = 1000000 + FastModeSceneSerial % 1000000
    String Token = Epoch + ":" + Owner + ":" + Utility.GetCurrentRealTime()
    PSQOStimOwner = Owner
    PSQOStimThread = Thread
    PSQOStimToken = Token
    PSQOStimEnding = False
    PSQOStimBridge.Stamp(Thread, Token)
    Self.BeginPPlusScene(People, Owner, True)
    SexTimer = Utility.GetCurrentRealTime()
    Int Index = 0
    while Index < People.Length && Self.OStimSceneCurrent(Owner, Epoch, Token)
        Actor Person = People[Index]
        if Person != None
            Int Arousal = Self.GetActorArousal(Person)
            if !Self.OStimSceneCurrent(Owner, Epoch, Token)
                return
            endif
            StorageUtil.SetIntValue(Person, "PSQ_ArousalAtBeginning", Arousal)
            if Person != PlayerRef
                Self.BeginDeferredDrain(Person, Owner)
                Self.SetEnergy(Person)
            endif
        endif
        Index += 1
    endwhile
    if People.Length == 1 && Self.OStimSceneCurrent(Owner, Epoch, Token)
        if PSQLureMSGBox.Show() == 0 && Self.OStimSceneCurrent(Owner, Epoch, Token) && !PSQOStimEnding && PSQOStimBridge.Owns(Thread, Token)
            PlayerRef.AddSpell(PSQLureCastSpell, False)
        endif
    endif
EndEvent

Function RegisterFish(Actor FishActor, Int AI)
    Int Framework = Self.GetSceneFramework()
    if Framework == 1
        Self.BootstrapSexLab()
        if SexLab != None
            Self.PSQOriginal_RegisterFish(FishActor, AI)
        endif
        return
    endif
    if Framework != 2 || !PSQOStimBridge.Eligible(FishActor) || FishActor == PlayerRef || !PlayerRef.HasSpell(PSQLureCastSpell)
        return
    endif
    ActorBase Base = FishActor.GetLeveledActorBase()
    if Base == None
        return
    endif
    Int Gender = Base.GetSex()
    if (Gender == 1 && StorageUtil.GetIntValue(PlayerRef, "PSQ_LureEffectOnFemale", 0) == 1) || (Gender == 0 && StorageUtil.GetIntValue(PlayerRef, "PSQ_LureEffectOnMale", 0) == 1)
        return
    endif
    if StorageUtil.GetIntValue(PlayerRef, "PSQ_LureEffectOnUndead", 0) == 0 && (FishActor.HasKeyword(ActorTypeUndead) || FishActor.IsCommandedActor())
        return
    endif
    PSQArousalRuntime.ModifyArousal(FishActor, AI as Float)
    if !Fish || FishCount < 0 || FishCount >= Fish.Length || Fish.Find(FishActor) >= 0 || !PlayerRef.HasSpell(PSQLureCastSpell) || Self.GetActorArousal(FishActor) <= 70
        return
    endif
    Fish[FishCount] = FishActor
    FishCount += 1
    PSQLureSelfCalmSpell.Cast(FishActor, FishActor)
    ActorUtil.AddPackageOverride(FishActor, PSQFishPackage, 98, 0)
    FishActor.EvaluatePackage()
EndFunction

Function Fishery()
    if Self.GetSceneFramework() != 2
        Self.PSQOriginal_Fishery()
        return
    endif
    Int Epoch = PSQSexSceneEpoch
    Actor[] Selected = new Actor[1]
    Selected[0] = PlayerRef
    Actor[] Available = new Actor[128]
    Int Count = 0
    Int Index = 0
    while Fish && Index < FishCount && Index < Fish.Length
        Actor Candidate = Fish[Index]
        if PSQOStimBridge.Eligible(Candidate) && Available.Find(Candidate) < 0
            Available[Count] = Candidate
            Count += 1
        endif
        Index += 1
    endwhile
    Bool Cancelled = False
    Bool Done = False
    while Count > 0 && Selected.Length < 5 && !Done && Epoch == PSQSexSceneEpoch
        UIListMenu Menu = UIExtensions.GetMenu("UIListMenu", True) as UIListMenu
        if Menu == None
            Done = True
        else
            Menu.ResetMenu()
            Menu.AddEntryItem("完成", -1, -1, False)
            Index = 0
            while Index < Count
                Menu.AddEntryItem(Available[Index].GetDisplayName(), -1, -1, False)
                Index += 1
            endwhile
            Menu.OpenMenu(None, None)
            Int Result = Menu.GetResultInt()
            if Epoch != PSQSexSceneEpoch || Self.GetSceneFramework() != 2 || PSQOStimBridge.Active(PlayerRef)
                return
            endif
            if Result <= 0 || Result > Count
                Cancelled = Result != 0
                Done = True
            else
                Actor Chosen = Available[Result - 1]
                if PSQOStimBridge.Eligible(Chosen)
                    Selected = PapyrusUtil.PushActor(Selected, Chosen)
                endif
                Index = Result - 1
                Count -= 1
                while Index < Count
                    Available[Index] = Available[Index + 1]
                    Index += 1
                endwhile
            endif
        endif
    endwhile
    if Epoch == PSQSexSceneEpoch && !PSQOStimBridge.Active(PlayerRef)
        Self.DischargeFish()
        if !Cancelled && Selected.Length > 1
            Self.StartPSQOStim(Selected)
        endif
    endif
EndFunction

Event PSQOStimClimax(String EventName, String SceneName, Float ThreadID, Form Sender)
    Actor Donor = Sender as Actor
    Int Thread = ThreadID as Int
    Int Owner = PSQOStimOwner
    Int Epoch = PSQSexSceneEpoch
    String Token = PSQOStimToken
    if Donor == None || Thread != PSQOStimThread || PSQOStimEnding || !Self.OStimSceneCurrent(Owner, Epoch, Token) || !PSQOStimBridge.Owns(Thread, Token)
        return
    endif
    Actor[] People = PPlusSceneActors
    Int Index = People.Find(Donor)
    if Index < 0 || Index >= PPlusOrgasmCounts.Length
        return
    endif
    Int Count = PSQOStimBridge.Count(Donor)
    Float Elapsed = Utility.GetCurrentRealTime() - SexTimer
    Int Mask = PSQOStimBridge.ContactMask(Thread, SceneName, Donor, PlayerRef)
    if !Self.OStimSceneCurrent(Owner, Epoch, Token) || PSQOStimEnding || !PSQOStimBridge.Owns(Thread, Token)
        return
    endif
    PPlusCallbacksPending += 1
    Int Attempts = 0
    while PPlusSettlementBusy && Attempts < 200 && Self.OStimSceneCurrent(Owner, Epoch, Token)
        Utility.Wait(0.05)
        Attempts += 1
    endwhile
    if !Self.OStimSceneCurrent(Owner, Epoch, Token)
        return
    endif
    if !PPlusSettlementBusy && Count > PPlusOrgasmCounts[Index]
        PPlusSettlementBusy = True
        Int NextCount = PPlusOrgasmCounts[Index] + 1
        if !FastMode
            NextCount = Count
        endif
        while NextCount <= Count && Self.OStimSceneCurrent(Owner, Epoch, Token)
            Self.SettlePPlusOrgasm(Donor, Owner, People, NextCount, Elapsed, Mask != 0, Mask, False, False)
            NextCount += 1
        endwhile
        if Self.OStimSceneCurrent(Owner, Epoch, Token)
            PPlusSettlementBusy = False
        endif
    endif
    if Self.OStimSceneCurrent(Owner, Epoch, Token)
        PPlusCallbacksPending -= 1
        if FastMode && !PSQOStimEnding && !PPlusSettlementBusy && PPlusCallbacksPending == 0 && Self.FastModeTargetsExhausted(People, Owner) && PSQOStimBridge.Owns(Thread, Token)
            PSQOStimBridge.Stop(Thread)
        endif
    endif
EndEvent

Event PSQOStimEnd(String EventName, String Receipt, Float ThreadID, Form Sender)
    Int Thread = ThreadID as Int
    Int Owner = PSQOStimOwner
    Int Epoch = PSQSexSceneEpoch
    String Token = PSQOStimToken
    if Thread != PSQOStimThread || PSQOStimEnding || !Self.OStimSceneCurrent(Owner, Epoch, Token)
        return
    endif
    Actor[] People = PSQOStimBridge.EndParticipants(Receipt)
    if !People || People.Find(PlayerRef) < 0 || People.Length != PPlusSceneActors.Length
        return
    endif
    Int Index = 0
    while Index < People.Length
        if PPlusSceneActors.Find(People[Index]) < 0
            return
        endif
        Index += 1
    endwhile
    ; Permit already dispatched actor callbacks to take their snapshot first.
    Utility.Wait(0.2)
    Int ClosingWaits = 0
    while Self.OStimSceneCurrent(Owner, Epoch, Token) && PSQOStimBridge.Owns(Thread, Token) && ClosingWaits < 20
        Utility.Wait(0.1)
        ClosingWaits += 1
    endwhile
    if !Self.OStimSceneCurrent(Owner, Epoch, Token) || PSQOStimEnding || PSQOStimBridge.Owns(Thread, Token) || PSQOStimBridge.Active(PlayerRef)
        return
    endif
    PSQOStimEnding = True
    Int Attempts = 0
    while (PPlusCallbacksPending > 0 || PPlusSettlementBusy) && Attempts < 200 && Self.OStimSceneCurrent(Owner, Epoch, Token)
        Utility.Wait(0.05)
        Attempts += 1
    endwhile
    Index = 0
    while Index < People.Length && Self.OStimSceneCurrent(Owner, Epoch, Token)
        if People[Index] != None && People[Index] != PlayerRef
            Self.FlushDeferredDrain(People[Index], Owner)
        endif
        Index += 1
    endwhile
    if Self.OStimSceneCurrent(Owner, Epoch, Token)
        PlayerRef.RemoveSpell(PSQLureCastSpell)
        PPlusSceneClosed = True
        PSQOStimEnding = False
        PSQOStimOwner = 0
        if FishCount > 0
            Self.Fishery()
        endif
    endif
EndEvent
