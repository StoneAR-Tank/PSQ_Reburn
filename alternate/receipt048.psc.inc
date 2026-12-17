; Archived PSC bodies only. Missing 044 dependencies. Never compile the empty declarations from the donor.
Function ReceiptSeparate048(Form sender, Int tid)
    Int gen = FastModeCallbackGeneration
    Int epoch = PSQSexSceneEpoch
    Int load = PSQLoadEpoch
    If UninstallPrepared || UninstallCleanupBusy
        Return
    EndIf
    If Self.IsSexLabPPlus()
        If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
            Return
        EndIf
        Self.PSQPPlusOrgasm(sender,tid)
        Return
    EndIf
    If !Self.IsLegacySeparateOrgasmMode() || !SexLab || PlayerIsSuccubus.GetValue() != 1.0
        Return
    EndIf
    sslThreadController thread = SexLab.GetController(tid)
    If !thread
        Return
    EndIf
    sslBaseAnimation anim = thread.Animation
    Actor[] actors = thread.Positions
    Int playerSlot = actors.Find(PlayerRef)
    If !anim || playerSlot < 0
        Return
    EndIf
    If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
        Return
    EndIf
    If actors.Length == 1
        Self.AddSuccubusFluid()
    Else
        Int contact = 0
        If !thread.ActorAlias(PlayerRef).MalePosition
            contact = anim.GetCumID(playerSlot,thread.Stage)
        EndIf
        Bool oral = contact == 2 || contact == 4 || contact == 6 || contact == 7
        Bool anal = contact == 3 || contact == 5 || contact == 6 || contact == 7
        Bool vaginal = contact == 1 || contact == 4 || contact == 5 || contact == 7
        Bool store = EnableCumInflation && (vaginal || (CumInflationAnal && anal) || (CumInflationOral && oral))
        Bool victim = thread.IsVictim(PlayerRef)
        Bool aggressor = thread.IsAggressor(PlayerRef)
        If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
            Return
        EndIf
        CumInflationValue = 0.0
        StorageUtil.SetFloatValue(PlayerRef,"PSQ_IncreaseEXP",0.0)
        If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
            Return
        EndIf
        Actor source = sender as Actor
        If source && source != PlayerRef
            Int slot = actors.Find(source)
            If slot >= 0 && !Self.SkipSeparateTarget044(source,actors,slot,tid,sender)
                Float duration = FastModeTime
                If !FastMode
                    duration = Self.SeparateClock044(sender,tid) - SexTimer
                EndIf
                Int arousal = 50
                If UseArousalAtDrain
                    arousal = StorageUtil.GetIntValue(PlayerRef,"PSQ_ArousalAtBeginning",0)
                EndIf
                Float amount = PSQSceneQueue.SeparateAmount(duration,SuccubusRank.GetValue(),arousal,aggressor)
                Bool allowDrain = Self.IsNotUndead(source)
                sslActorAlias role = thread.ActorAlias(source)
                Bool realPenis = !role.IsUsingStrapon()
                Bool malePosition = role.MalePosition || !source.HasKeywordString("ActorTypeNPC")
                If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
                    Return
                EndIf
                If allowDrain && Self.EnsureDeferredDrain(source,tid)
                    If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
                        Return
                    EndIf
                    Self.DrainMember044(source,amount,victim,aggressor,contact > 0,False,oral,store,malePosition,realPenis,tid,gen)
                EndIf
                If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
                    Return
                EndIf
                If Self.IsFamiliar(source)
                    If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
                        Return
                    EndIf
                    Self.ChargeMember044(source,tid,gen)
                EndIf
                If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
                    Return
                EndIf
                If EnableCaptive
                    Self.CaptiveMember044(source,amount,tid,gen)
                EndIf
            EndIf
        EndIf
        ; The original descending slot loop leaves i35[8] at slot zero.
        ; StoreSlot044 checks donor ownership and liveness itself.
        If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
            Return
        EndIf
        If store
            Self.StoreSlot044(PlayerRef,None,tid,gen,actors,0)
        EndIf
        If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
            Return
        EndIf
        Self.Satiety(0.0)
        If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
            Return
        EndIf
        Self.SatietyNotification(0.0,False)
        Float xp = StorageUtil.GetFloatValue(PlayerRef,"PSQ_IncreaseEXP",0.0)
        If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
            Return
        EndIf
        Self.SuccubusLevelUp(xp)
    EndIf
    Float now = Utility.GetCurrentRealTime()
    If load != PSQLoadEpoch || epoch != PSQSexSceneEpoch || gen != FastModeCallbackGeneration
        Return
    EndIf
    SexTimer = now
EndFunction
Function PayBurst048(Actor source, Int tid, Int epoch, Int gen, Int owner, Int[] data, Float[] clock)
    Self.PayReceipt044(source,tid,epoch,gen,data[1],data[2],clock[0])
    While PSQSceneQueue.NextSame(owner,source,data,clock)
        If Self.SceneMatches044(tid,epoch,gen) && !PPlusSceneClosed
            Self.PayReceipt044(source,tid,epoch,gen,data[1],data[2],clock[0])
        EndIf
    EndWhile
EndFunction
