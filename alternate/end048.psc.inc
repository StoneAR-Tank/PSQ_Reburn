; Archived PSC bodies only. Missing 044 dependencies. Never compile the empty declarations from the donor.
Int Function FinishTargets048(Actor[] people, Int tid, Int epoch, Int gen)
    If !people || people.Length == 0
        Return 0
    EndIf
    Float[] health = Utility.CreateFloatArray(people.Length, 0.0)
    Float[] stamina = Utility.CreateFloatArray(people.Length, 0.0)
    Int first = 0
    Int i = 0
    Int count = 0
    If !health || !stamina || health.Length != people.Length || stamina.Length != people.Length
        While i < people.Length && Self.SceneMatches044(tid,epoch,gen)
            Actor single = people[i]
            If single
                single.RemoveFromFaction(PSQRapeNoAttackFaction)
                If single != PlayerRef
                    count += 1
                    Self.FlushDeferredDrain(single,tid)
                    Self.ClearClosedTarget044(single,tid,epoch,gen)
                EndIf
            EndIf
            i += 1
        EndWhile
        Return count
    EndIf
    While i < people.Length && Self.SceneMatches044(tid,epoch,gen)
        Actor who = people[i]
        ; A death mark is an ordering barrier, including when soul trapping is off.
        Bool barrier = who && who != PlayerRef && StorageUtil.GetIntValue(who,"PSQ_DeathMark",0) == 1
        If barrier
            Self.CommitEnd048(people,health,stamina,first,i,tid,epoch,gen)
            first = i + 1
        EndIf
        If who && Self.SceneMatches044(tid,epoch,gen)
            If who != PlayerRef
                count += 1
                If barrier
                    who.RemoveFromFaction(PSQRapeNoAttackFaction)
                    Self.FlushDeferredDrain(who,tid)
                    Self.ClearClosedTarget044(who,tid,epoch,gen)
                Else
                    Self.ClaimEnd048(who,i,health,stamina,tid,epoch,gen)
                EndIf
            EndIf
        EndIf
        i += 1
    EndWhile
    Self.CommitEnd048(people,health,stamina,first,i,tid,epoch,gen)
    Return count
EndFunction

Function ClaimEnd048(Actor who, Int i, Float[] health, Float[] stamina, Int tid, Int epoch, Int gen)
    If StorageUtil.GetIntValue(who,"PSQ_DrainDamageThread",-1) != tid || StorageUtil.GetIntValue(who,"PSQ_DrainGeneration044",gen) != gen
        Return
    EndIf
    If StorageUtil.AdjustIntValue(who,"PSQ_DrainFlushClaims",1) != 1 || !Self.SceneMatches044(tid,epoch,gen)
        Return
    EndIf
    health[i] = StorageUtil.GetFloatValue(who,"PSQ_DrainDamageHealth",0.0)
    stamina[i] = StorageUtil.GetFloatValue(who,"PSQ_DrainDamageStamina",0.0)
    If !Self.SceneMatches044(tid,epoch,gen)
        health[i] = 0.0
        stamina[i] = 0.0
        Return
    EndIf
    StorageUtil.SetIntValue(who,"PSQ_DrainClosedThread",tid)
    StorageUtil.SetIntValue(who,"PSQ_DrainDamageThread",-1)
    StorageUtil.UnsetFloatValue(who,"PSQ_DrainDamageHealth")
    StorageUtil.UnsetFloatValue(who,"PSQ_DrainDamageStamina")
    StorageUtil.UnsetIntValue(who,"PSQ_DeathMark")
    StorageUtil.UnsetIntValue(who,"PSQ_SoulTrapMark")
    StorageUtil.UnsetIntValue(who,"PSQ_DrainGeneration044")
EndFunction

Function CommitEnd048(Actor[] people, Float[] health, Float[] stamina, Int first, Int stop, Int tid, Int epoch, Int gen)
    If first >= stop || !Self.SceneMatches044(tid,epoch,gen)
        Return
    EndIf
    Int resumeAt = PSQSceneQueue.CommitNonlethal048(Self,people,health,stamina,first,stop,tid,epoch,gen,PSQRapeNoAttackFaction)
    ; Only unreached entries may use the saveable fallback.
    While resumeAt >= first && resumeAt < stop && Self.SceneMatches044(tid,epoch,gen)
        Actor target = people[resumeAt]
        If target
            target.RemoveFromFaction(PSQRapeNoAttackFaction)
            If target != PlayerRef && PSQSceneQueue.MemberState(target) != 0
                PSQAppearance.FlushDrainDamage(target,PSQSceneQueue.Positive(health[resumeAt]),PSQSceneQueue.Positive(stamina[resumeAt]),False)
            EndIf
        EndIf
        resumeAt += 1
    EndWhile
    While first < stop && Self.SceneMatches044(tid,epoch,gen)
        Actor who = people[first]
        If who && who != PlayerRef
            Self.ClearClosedTarget044(who,tid,epoch,gen)
        EndIf
        first += 1
    EndWhile
EndFunction
Float[] Function PriceDrain048(Actor target, Float requested, Float experience)
    Float available = StorageUtil.GetFloatValue(target,"PSQ_EnergyOfActor",0.0)
    Return PSQAppearance.DrainSettlement(requested,available,SuccubusRank.GetValue(),experience)
EndFunction
