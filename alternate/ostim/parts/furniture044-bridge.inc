Bool Function Start(Actor[] People) Global
    return StartWithCharge044(People, None, 0.0)
EndFunction

Bool Function StartWithCharge044(Actor[] People, Actor ChargeTarget, Float Charge) Global
    return StartRequest045(People, ChargeTarget, Charge, "")
EndFunction

Bool Function StartRequest045(Actor[] People, Actor ChargeTarget, Float Charge, String Mode) Global
    if !Installed() || !People || People.Length == 0
        return False
    endif
    Actor playerRef = Game.GetPlayer()
    if People.Find(playerRef) < 0 || (ChargeTarget && People.Find(ChargeTarget) < 0)
        return False
    endif
    Int i = 0
    while i < People.Length
        if !CanPrepare044(People[i]) || People.Find(People[i]) != i
            return False
        endif
        i += 1
    endwhile
    if !OActor.VerifyActors(People)
        return False
    endif

    Actor[] prepared = PapyrusUtil.ActorArray(People.Length)
    Bool forceFloor = PrepareFurniture047(People, playerRef, prepared)
    Bool started = False
    if AllEligible047(People)
        started = LaunchWithHandoff047(People, playerRef, ChargeTarget, Charge, Mode, forceFloor)
    endif
    ReleaseFurniture047(prepared)
    return started
EndFunction

Bool Function PrepareFurniture047(Actor[] People, Actor Excluded, Actor[] Prepared) Global
    Package exitPackage = Game.GetFormFromFile(0xE13, "PSQ PlayerSuccubusQuest.esm") as Package
    Int i = 0
    while i < People.Length
        Actor participant = People[i]
        if participant != Excluded && CanPrepare044(participant) && InFurniture044(participant)
            if exitPackage && participant.GetCurrentPackage() != exitPackage
                Prepared[i] = participant
                ActorUtil.AddPackageOverride(participant, exitPackage, 99)
            endif
            ObjectReference furniture = participant.GetFurnitureReference()
            if furniture && (participant.GetSleepState() == 3 || participant.GetSitState() == 3)
                furniture.Activate(participant, True)
            endif
            participant.EvaluatePackage()
        endif
        i += 1
    endwhile
    Int retries = 0
    while retries < 8 && AllEligible047(People) && !AllReady044(People, Excluded)
        Utility.Wait(0.25)
        retries += 1
    endwhile
    if !AllEligible047(People) || AllReady044(People, Excluded)
        return False
    endif
    Idle exitIdle = Game.GetFormFromFile(0x10D9EE, "Skyrim.esm") as Idle
    i = 0
    while i < People.Length
        Actor participant = People[i]
        if participant != Excluded && CanPrepare044(participant) && InFurniture044(participant)
            if exitIdle
                participant.PlayIdle(exitIdle)
            endif
            Debug.Trace("[PSQ OStim Handoff] furniture timeout; requesting OStim control for actor " + participant.GetFormID())
        endif
        i += 1
    endwhile
    Utility.Wait(0.1)
    return True
EndFunction

Function ReleaseFurniture047(Actor[] Prepared) Global
    Package exitPackage = Game.GetFormFromFile(0xE13, "PSQ PlayerSuccubusQuest.esm") as Package
    if !exitPackage
        return
    endif
    Int i = 0
    while i < prepared.Length
        Actor participant = prepared[i]
        if participant
            ActorUtil.RemovePackageOverride(participant, exitPackage)
            if participant.Is3DLoaded() && !participant.IsDead() && !OActor.IsInOStim(participant)
                participant.EvaluatePackage()
            endif
        endif
        i += 1
    endwhile
EndFunction

Bool Function AllEligible047(Actor[] People) Global
    Int i = 0
    while i < People.Length
        if !CanPrepare044(People[i])
            return False
        endif
        i += 1
    endwhile
    return True
EndFunction

Bool Function CanPrepare044(Actor Person) Global
    return Person && !Person.IsChild() && !Person.IsDead() && !Person.IsDisabled() && Person.Is3DLoaded() && Person.HasKeywordString("ActorTypeNPC") && !OActor.IsInOStim(Person)
EndFunction

Bool Function InFurniture044(Actor Person) Global
    return Person.GetSleepState() != 0 || Person.GetSitState() != 0 || Person.GetFurnitureReference() != None
EndFunction

Bool Function AllReady044(Actor[] People, Actor PlayerActor) Global
    Int i = 0
    while i < People.Length
        Actor participant = People[i]
        if !CanPrepare044(participant) || (participant != PlayerActor && InFurniture044(participant))
            return False
        endif
        i += 1
    endwhile
    return True
EndFunction

Bool Function LaunchPrepared044(Actor[] People, Actor PlayerActor, Actor ChargeTarget, Float Charge) Global
    return LaunchPrepared045(People, PlayerActor, ChargeTarget, Charge, "")
EndFunction

Bool Function LaunchPrepared045(Actor[] People, Actor PlayerActor, Actor ChargeTarget, Float Charge, String Mode) Global
    return LaunchWithHandoff047(People, PlayerActor, ChargeTarget, Charge, Mode, False)
EndFunction

Bool Function LaunchWithHandoff047(Actor[] People, Actor PlayerActor, Actor ChargeTarget, Float Charge, String Mode, Bool ForceFloor) Global
    ApplyRoleGear045(PlayerActor, False)
    Int preferred = PreferredSlot045(People, PlayerActor)
    ; The native PSQ preference uses the pair [female, male].
    if preferred == 1
        ApplyRoleGear045(PlayerActor, True)
    endif
    Actor[] ordered = People
    if People.Length > 1
        ordered = OActorUtil.Sort(People, OActorUtil.EmptyArray(), preferred)
    endif
    if !ordered || ordered.Length != People.Length
        ApplyRoleGear045(PlayerActor, False)
        return False
    endif
    String opening = Opening045(ordered, PlayerActor, Mode)
    if opening == "" && preferred >= 0
        opening = OLibrary.GetRandomSceneSuperloadCSV(ordered, AnySceneTag = "intro,idle", SceneTagBlacklist = "transition")
    endif
    if opening == ""
        ApplyRoleGear045(PlayerActor, False)
    endif
    Int builder = OThreadBuilder.Create(ordered)
    if builder < 0
        ApplyRoleGear045(PlayerActor, False)
        return False
    endif
    String request = "PSQ.DrainRequest." + StorageUtil.AdjustIntValue(PlayerActor, "PSQ_OStimDrainSerial044", 1)
    String metadata = request
    if Mode == "forced" && People.Length == 2
        Actor partner = People[1 - People.Find(PlayerActor)]
        metadata += ",PSQ.Drain.Forced." + partner.GetFormID()
    endif
    OThreadBuilder.SetMetadataCSV(builder, metadata)
    if ForceFloor || opening != ""
        OThreadBuilder.NoFurniture(builder)
    endif
    if opening != ""
        OThreadBuilder.SetStartingAnimation(builder, opening)
    endif
    StorageUtil.SetStringValue(PlayerActor, "PSQ_OStimRoleRequest045", request)

    String chargeKey = "PSQ_ChargeValue"
    Bool hadCharge = False
    Float previousCharge = 0.0
    if ChargeTarget
        hadCharge = StorageUtil.HasFloatValue(ChargeTarget, chargeKey)
        previousCharge = StorageUtil.GetFloatValue(ChargeTarget, chargeKey)
        StorageUtil.SetFloatValue(ChargeTarget, chargeKey, Charge)
    endif

    Int thread = OThreadBuilder.Start(builder)
    if ForceFloor
        Debug.Trace("[PSQ OStim Handoff] player scene start returned " + thread)
    endif
    Bool started = False
    if thread >= 0
        started = WaitForLaunch044(thread, request, ordered)
    endif
    if !started && ChargeTarget && StorageUtil.HasFloatValue(ChargeTarget, chargeKey) && StorageUtil.GetFloatValue(ChargeTarget, chargeKey) == Charge
        if hadCharge
            StorageUtil.SetFloatValue(ChargeTarget, chargeKey, previousCharge)
        else
            StorageUtil.UnsetFloatValue(ChargeTarget, chargeKey)
        endif
    endif
    if started
        SyncRoleGear045(PlayerActor, True)
    else
        StorageUtil.UnsetStringValue(PlayerActor, "PSQ_OStimRoleRequest045")
        ApplyRoleGear045(PlayerActor, False)
    endif
    return started
EndFunction

Int Function PreferredSlot045(Actor[] People, Actor PlayerActor) Global
    if People.Length != 2 || !PSQSceneRoles042.Enabled()
        return -1
    endif
    Actor partner = People[1 - People.Find(PlayerActor)]
    ActorBase partnerBase = partner.GetLeveledActorBase()
    if !partnerBase
        return -1
    endif
    Int selection = PSQSceneRoles042.WantedSlot(partnerBase.GetSex(), 1, 0)
    if selection == 0 || selection == 1
        return selection
    endif
    return -1
EndFunction

String Function Opening045(Actor[] People, Actor PlayerActor, String Mode) Global
    if People.Length < 2
        return ""
    endif
    if Mode == "normal" || Mode == "lure"
        return OLibrary.GetRandomSceneSuperloadCSV(People, AnySceneTag = "intro,idle", AnyActorTagForAny = "standing", SceneTagBlacklist = "transition")
    elseif Mode == "sneak"
        return PositionOpening045(People, People.Find(PlayerActor), "kneeling,squatting")
    elseif Mode == "sleep"
        return PositionOpening045(People, 1 - People.Find(PlayerActor), "lyingback,lyingside,lyingfront")
    elseif Mode == "forced"
        return OLibrary.GetRandomSceneSuperloadCSV(People, AnyActionType = "holdingarm,holdingwrist", AnyActionActor = People.Find(PlayerActor) as String, SceneTagBlacklist = "transition")
    elseif Mode == "charge"
        return OLibrary.GetRandomSceneSuperloadCSV(People, AnyActionType = "holdinghand,hugging", SceneTagBlacklist = "transition")
    endif
    return ""
EndFunction

String Function PositionOpening045(Actor[] People, Int Position, String Tags) Global
    Int attempts = 0
    while attempts < 4
        String scene = OLibrary.GetRandomSceneWithAnySingleActorTagCSV(People, Position, Tags)
        if scene == "" || !OMetadata.HasSceneTag(scene, "transition")
            return scene
        endif
        attempts += 1
    endwhile
    return ""
EndFunction

Function ApplyRoleGear045(Actor PlayerActor, Bool Needed) Global
    String lockKey = "PSQ_OStimRoleGearBusy045"
    if StorageUtil.AdjustIntValue(PlayerActor, lockKey, 1) == 1
        ApplyOwnedRoleGear045(PlayerActor, Needed)
    endif
    StorageUtil.AdjustIntValue(PlayerActor, lockKey, -1)
EndFunction

Function ApplyOwnedRoleGear045(Actor PlayerActor, Bool Needed) Global
    String ownerKey = "PSQ_OStimOwnedTRX045"
    String gearKey = "PSQ_TRXFutaItem"
    Form temporary = StorageUtil.GetFormValue(PlayerActor, ownerKey)
    Form equippedByPSQ = StorageUtil.GetFormValue(PlayerActor, gearKey)
    playersuccubusquestscript psq = GetPSQ()
    if !psq
        return
    endif
    if !Needed
        if temporary
            StorageUtil.UnsetFormValue(PlayerActor, ownerKey)
            if temporary == equippedByPSQ
                psq.RemoveTRXFuta(PlayerActor, True)
            endif
        endif
    elseif !temporary && !equippedByPSQ && !PlayerActor.GetWornForm(4194304) && !OActorUtil.HasSchlong(PlayerActor) && PSQSceneRoles042.Enabled()
        if psq.PlayerIsSuccubus.GetValueInt() == 1 && psq.GetSelectedTRXFuta(psq.IsHenshined)
            if psq.EquipTRXFuta(PlayerActor, psq.IsHenshined)
                Form item = StorageUtil.GetFormValue(PlayerActor, gearKey)
                if item
                    StorageUtil.SetFormValue(PlayerActor, ownerKey, item)
                endif
            endif
        endif
    endif
EndFunction

Function SyncRoleGear045(Actor PlayerActor, Bool JustStarted = False) Global
    if !PlayerActor || !Installed() || (!JustStarted && StorageUtil.GetIntValue(PlayerActor, "PSQ_OStimDrainStartBusy044") > 0)
        return
    endif
    String request = StorageUtil.GetStringValue(PlayerActor, "PSQ_OStimRoleRequest045")
    if request == ""
        if StorageUtil.GetFormValue(PlayerActor, "PSQ_OStimOwnedTRX045")
            ApplyRoleGear045(PlayerActor, False)
        endif
        return
    endif
    Int thread = OActor.GetThreadID(PlayerActor)
    if thread < 0 || !OThread.IsRunning(thread) || !OThread.HasMetadata(thread, request)
        StorageUtil.UnsetStringValue(PlayerActor, "PSQ_OStimRoleRequest045")
        ApplyRoleGear045(PlayerActor, False)
        return
    endif
    String scene = OThread.GetScene(thread)
    Int slot = OThread.GetActorPosition(thread, PlayerActor)
    if scene == "" || slot < 0
        return
    endif
    Bool needsGear = OMetadata.FindActionSuperloadCSVv2(scene, ActorPositions = slot as String, AnyActionTag = "vaginalpenetration,analpenetration") >= 0
    needsGear = needsGear || OMetadata.FindAnyActionForTargetsCSV(scene, slot as String, "blowjob,deepthroating,handjob") >= 0
    ; A neutral intro can lead directly into the planned position.
    if JustStarted && (OMetadata.HasSceneTag(scene, "intro") || OMetadata.HasSceneTag(scene, "idle"))
        needsGear = needsGear || StorageUtil.GetFormValue(PlayerActor, "PSQ_OStimOwnedTRX045") != None
    endif
    ApplyRoleGear045(PlayerActor, needsGear)
EndFunction

Int Function ReceiptFlags045(Int Mask, Int Thread, String Scene, Actor Source, Actor PlayerActor, Int SourceSlot, Int PlayerSlot) Global
    if !Source || !PlayerActor || SourceSlot == PlayerSlot || Scene == "" || !OThread.IsRunning(Thread) || OThread.GetScene(Thread) != Scene
        return Mask
    endif
    if OThread.HasMetadata(Thread, "PSQ.Drain.Forced." + Source.GetFormID())
        if OMetadata.FindAnyActionForActorAndTargetCSV(Scene, PlayerSlot, SourceSlot, "holdingarm,holdingwrist,holdingbody,vaginalsex,analsex") >= 0
            return Mask + 32
        endif
    elseif OMetadata.HasSceneTag(Scene, "aggressive")
        if OMetadata.HasActorTag(Scene, PlayerSlot, "victim") && OMetadata.HasActorTag(Scene, SourceSlot, "aggressor")
            return Mask + 16
        elseif OMetadata.HasActorTag(Scene, PlayerSlot, "aggressor") && OMetadata.HasActorTag(Scene, SourceSlot, "victim")
            return Mask + 32
        endif
    endif
    return Mask
EndFunction

Bool Function WaitForLaunch044(Int Thread, String Request, Actor[] People) Global
    ; Wait runs outside menus, so a furniture or position prompt does not use the retry budget.
    Int retries = 0
    while retries < 48
        if OThread.IsRunning(Thread) && OThread.GetScene(Thread) != ""
            if !OThread.HasMetadata(Thread, Request)
                return False
            endif
            Actor[] roster = OThread.GetActors(Thread)
            if !roster
                return False
            endif
            Int i = 0
            while i < People.Length
                if roster.Find(People[i]) < 0
                    return False
                endif
                i += 1
            endwhile
            return True
        endif
        Utility.Wait(0.25)
        retries += 1
    endwhile
    return False
EndFunction
