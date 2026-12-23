; PSQ v0.52 OStim only. Prepared tracks only the overrides this call added.
Bool Function PrepareFurniture047(Actor[] People, Actor Excluded, Actor[] Prepared) Global
    if !People || !Prepared || Prepared.Length < People.Length
        return False
    endif
    Package exitPackage = Game.GetFormFromFile(0xE13, "PSQ PlayerSuccubusQuest.esm") as Package
    Bool forceFloor = False
    Int i = 0
    while i < People.Length
        Actor person = People[i]
        if person != Excluded && CanPrepare044(person) && InFurniture044(person)
            forceFloor = True
            if exitPackage && person.GetCurrentPackage() != exitPackage
                ActorUtil.AddPackageOverride(person, exitPackage, 99)
                Prepared[i] = person
            endif
            ObjectReference furniture = person.GetFurnitureReference()
            ; Do not toggle furniture a second time during get-up.
            if furniture && (person.GetSleepState() == 3 || person.GetSitState() == 3)
                furniture.Activate(person, True)
            endif
            person.EvaluatePackage()
        endif
        i += 1
    endwhile
    if !forceFloor
        return False
    endif
    Int tries = 0
    while tries < 8 && AllEligible047(People) && !AllReady044(People, Excluded)
        Utility.Wait(0.25)
        tries += 1
    endwhile
    if !AllEligible047(People) || AllReady044(People, Excluded)
        return True
    endif
    Idle stopIdle = Game.GetFormFromFile(0x10D9EE, "Skyrim.esm") as Idle
    i = 0
    while i < People.Length
        Actor stuck = People[i]
        if stuck != Excluded && CanPrepare044(stuck) && InFurniture044(stuck)
            if stopIdle
                stuck.PlayIdle(stopIdle)
            endif
            Debug.Trace("[PSQ OStim Handoff] furniture timeout, floor handoff actor=" + stuck.GetFormID())
        endif
        i += 1
    endwhile
    Utility.Wait(0.1)
    return True
EndFunction

; A queued player scene can start after Start returns. Keep the temporary package
; briefly until OStim owns the participants. This wait never authorizes settlement.
Function HoldForHandoff052(Int Thread, String Request, Actor[] People) Global
    Int tries = 0
    while tries < 10
        if OThread.IsRunning(Thread)
            if !OThread.HasMetadata(Thread, Request)
                return
            endif
            if OThread.GetScene(Thread) != ""
                return
            endif
        endif
        Int i = 0
        while i < People.Length
            Actor who = People[i]
            if !who || !who.Is3DLoaded() || who.IsDead() || who.IsDisabled() || (OActor.IsInOStim(who) && OActor.GetThreadID(who) != Thread)
                return
            endif
            i += 1
        endwhile
        Utility.Wait(0.2)
        tries += 1
    endwhile
EndFunction

Bool Function LaunchWithHandoff047(Actor[] People, Actor PlayerActor, Actor ChargeTarget, Float Charge, String Mode, Bool ForceFloor) Global
    String lureTag = ""
    if StringUtil.Find(Mode, "lure.") == 0
        lureTag = "psq." + Mode
        Mode = "lure"
    endif
    ApplyRoleGear045(PlayerActor, False)
    Int preferred = PreferredSlot045(People, PlayerActor)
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
    ApplyRoleGear045(PlayerActor, False)
    if !AllEligible047(ordered) || !OActor.VerifyActors(ordered)
        return False
    endif
    Int builder = OThreadBuilder.Create(ordered)
    if builder < 0
        return False
    endif
    String request = "psq.drainrequest." + StorageUtil.AdjustIntValue(PlayerActor, "PSQ_OStimDrainSerial044", 1)
    String metadata = request
    if lureTag != ""
        metadata += "," + lureTag
        Int i = 0
        while i < ordered.Length
            if ordered[i] != PlayerActor
                metadata += ",psq.pick." + ordered[i].GetFormID()
            endif
            i += 1
        endwhile
    elseif Mode == "forced" && People.Length == 2
        Actor partner = People[1 - People.Find(PlayerActor)]
        metadata += ",PSQ.Drain.Forced." + partner.GetFormID()
    endif
    if preferred == 1 && opening != ""
        metadata += ",psq.rolegear"
    endif
    if ChargeTarget
        metadata += ",psq.charge." + ChargeTarget.GetFormID() + ":" + Charge
    endif
    OThreadBuilder.SetMetadataCSV(builder, metadata)
    if ForceFloor || opening != ""
        OThreadBuilder.NoFurniture(builder)
    endif
    if opening != ""
        OThreadBuilder.SetStartingAnimation(builder, opening)
    endif
    Int thread = OThreadBuilder.Start(builder)
    if thread >= 0 && ForceFloor
        HoldForHandoff052(thread, request, ordered)
    endif
    return thread >= 0
EndFunction

Function Stamp(Int Thread, String Token) Global
    OThread.SetMetaString(Thread, "PSQ.SceneOwner", Token)
    AcceptLaunch044(Thread, Token)
    if Thread == 0 && OThread.IsRunning(Thread) && OThread.GetMetaString(Thread, "PSQ.AppliedLaunch044") != ""
        playersuccubusquestscript psq = GetPSQ()
        if psq
            psq.ConfirmLure052(Thread, Token)
        endif
    endif
EndFunction
