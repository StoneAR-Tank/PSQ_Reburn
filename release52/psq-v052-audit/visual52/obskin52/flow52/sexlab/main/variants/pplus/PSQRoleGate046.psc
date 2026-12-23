Scriptname PSQRoleGate046 Hidden

; -1 unknown, 0 male role, 1 female role. SexLab handles race/base and overrides.
Bool Function IsHumanPairActor(Actor who) Global
    If !who
        Return False
    EndIf
    If who.HasKeywordString("ActorTypeNPC")
        Return True
    EndIf
    ActorBase base = who.GetLeveledActorBase()
    Return base && !sslCreatureAnimationSlots.HasRaceType(base.GetRace())
EndFunction

Int Function EffectiveSex(SexLabFramework sl, Actor who) Global
    If !sl || !who || !IsHumanPairActor(who) || who.IsChild()
        Return -1
    EndIf
    Int frameworkSex = PSQRoleFramework046.ReadSex(sl, who)
    If frameworkSex < 0 || frameworkSex > 1
        Return -1
    EndIf
    If frameworkSex == 0
        Return 0
    EndIf
    Int wornRole = PSQSceneQueue.WornRole(who)
    If wornRole <= 0
        Return wornRole
    EndIf
    Form tracked = StorageUtil.GetFormValue(who, "PSQ_TRXFutaItem")
    If tracked && who.IsEquipped(tracked)
        Return 0
    EndIf
    If wornRole == 2
        PlayerSuccubusQuestScript psq = Game.GetFormFromFile(0xD62, "PSQ PlayerSuccubusQuest.esm") as PlayerSuccubusQuestScript
        If psq && psq.IsRetiredFutaArmor(who.GetWornForm(4194304) as Armor)
            Return 0
        EndIf
    EndIf
    Return frameworkSex
EndFunction

Actor Function Partner(Actor[] pair) Global
    If pair.Length != 2
        Return None
    EndIf
    Int i = pair.Find(Game.GetPlayer())
    If i < 0
        Return None
    EndIf
    Return pair[1-i]
EndFunction

Bool Function StrictPair(Actor[] pair) Global
    If !PSQSceneRoles042.Enabled()
        Return False
    EndIf
    Actor other = Partner(pair)
    Return IsHumanPairActor(other)
EndFunction

Int Function PartnerRole(SexLabFramework sl, Actor other) Global
    Actor player = Game.GetPlayer()
    Int p = EffectiveSex(sl, player)
    Int n = EffectiveSex(sl, other)
    Debug.Trace("[PSQ roles] effective player/partner=" + p + "/" + n)
    If player == other || p < 0 || n < 0 || (p == 0 && n == 0)
        Debug.Trace("[PSQ roles] declined before scene: player=" + p + " partner=" + n)
        Return -1
    EndIf
    Return n
EndFunction

Bool Function Mixed(sslBaseAnimation anim) Global
    If !anim || !anim.Enabled || anim.PositionCount != 2 || anim.HasTag("MM") || anim.HasTag("Gay") || anim.HasTag("FF") || anim.HasTag("Lesbian")
        Return False
    EndIf
    Int a = anim.GetGender(0)
    Int b = anim.GetGender(1)
    Return ((a == 0 && b == 1) || (a == 1 && b == 0)) && PSQRoleFramework046.StrictPositions(anim)
EndFunction

sslBaseAnimation Function Pick(sslBaseAnimation[] pool, Int partnerSex, Int playerIndex = -1) Global
    Int n = pool.Length
    If n < 1
        Return None
    EndIf
    Int i = Utility.RandomInt(0, n-1)
    While n > 0
        sslBaseAnimation anim = pool[i]
        If Mixed(anim) && (playerIndex < 0 || anim.GetGender(playerIndex) == 1-partnerSex)
            Return anim
        EndIf
        i = (i+1) % pool.Length
        n -= 1
    EndWhile
    Return None
EndFunction

Bool Function Bind(sslThreadModel thread, sslBaseAnimation anim) Global
    If !Mixed(anim) || !PSQRoleFramework046.ThreadPairAllowed(thread)
        Return False
    EndIf
    sslBaseAnimation[] one = new sslBaseAnimation[1]
    one[0] = anim
    thread.DisableLeadIn(True)
    thread.SetAnimations(one)
    thread.SetForcedAnimations(one)
    sslBaseAnimation[] actual = thread.GetForcedAnimations()
    Return actual.Length == 1 && actual[0] == anim
EndFunction

Int Function StartPair(SexLabFramework sl, Actor[] pair, sslBaseAnimation[] anims, Actor victim = None, ObjectReference center = None, Bool bed = True, String hook = "") Global
    Int token = PSQSceneQueue.BeginPreparation()
    Int result = StartPairCore(sl, pair, anims, victim, center, bed, hook)
    PSQSceneQueue.EndPreparation(token)
    Return result
EndFunction

Int Function StartPairCore(SexLabFramework sl, Actor[] pair, sslBaseAnimation[] anims, Actor victim, ObjectReference center, Bool bed, String hook) Global
    If !StrictPair(pair)
        Return sl.StartSex(pair, anims, victim, center, bed, hook)
    EndIf
    Float startTime = Utility.GetCurrentRealTime()
    Actor other = Partner(pair)
    Int role = PartnerRole(sl, other)
    If role < 0
        Return -1
    EndIf
    If !anims || anims.Length == 0
        anims = sl.GetAnimationsByDefault(1, 1, victim != None, False, True)
    EndIf
    sslBaseAnimation anim = Pick(anims, role)
    If !anim
        Debug.Trace("[PSQ roles] declined: no permitted mixed animation")
        Return -1
    EndIf
    Actor[] ordered = new Actor[2]
    Int slot = PSQSceneRoles042.WantedSlot(role, anim.GetGender(0), anim.GetGender(1))
    ordered[slot] = Game.GetPlayer()
    ordered[1-slot] = other
    sslThreadModel thread = sl.NewThread()
    If !thread
        Return -1
    EndIf
    If !thread.AddActors(ordered, victim)
        ; AddActor failure is released by SexLab's Fatal/Initialize path.
        Return -1
    EndIf
    thread.CenterOnObject(center)
    thread.DisableBedUse(!bed)
    thread.SetHook(hook)
    PSQRoleFramework046.Consent(thread, victim)
    If !Bind(thread, anim)
        thread.Initialize()
        Return -1
    EndIf
    Debug.Trace("[PSQ roles] start playerSlot=" + slot + " partnerRole=" + role + " animation=" + anim.Name)
    PSQSceneQueue.StampRole(thread, other, anim, slot, role)
    Debug.Trace("[PSQ-SCENE] startPairMs=" + ((Utility.GetCurrentRealTime()-startTime)*1000.0) + " scope=strict-preflight-including-framework-setup")
    sslThreadController running = thread.StartThread()
    If running
        Return running.tid
    EndIf
    PSQSceneQueue.DropRole(thread)
    Return -1
EndFunction

sslThreadController Function StartPrepared(sslThreadModel thread) Global
    If !thread
        Return None
    EndIf
    Actor[] pair = thread.Positions
    If !StrictPair(pair)
        Return thread.StartThread()
    EndIf
    SexLabFramework sl = SexLabUtil.GetAPI()
    Int role = PartnerRole(sl, Partner(pair))
    If role < 0
        thread.Initialize()
        Return None
    EndIf
    sslBaseAnimation[] pool = thread.GetForcedAnimations()
    If !pool || pool.Length == 0
        pool = thread.GetAnimations()
    EndIf
    If !pool || pool.Length == 0
        pool = sl.GetAnimationsByDefault(1, 1, thread.IsAggressive, False, True)
    EndIf
    sslBaseAnimation anim = Pick(pool, role, pair.Find(Game.GetPlayer()))
    If !Bind(thread, anim)
        Debug.Trace("[PSQ roles] declined prepared scene: role or animation mismatch")
        thread.Initialize()
        Return None
    EndIf
    Return thread.StartThread()
EndFunction
