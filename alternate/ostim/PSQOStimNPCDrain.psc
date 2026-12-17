ScriptName PSQOStimNPCDrain Native
bool Function IsSuccubus(actor person) Global Native
Function RecordOrgasm(Actor Donor, Int Thread, String Scene) Global
    ; The native listener captures the event before OStim changes or ends the scene.
    ; A repeated Papyrus notification can only wake a pending worker.
    PSQNPCReceipts.Wake()
EndFunction

Function SettleLocked(Actor Donor, Int Thread, String Scene) Global
    PSQNPCReceipts.Wake()
EndFunction

Function ProcessReceipts044(Int worker) Global
    Int[] item = PSQNPCReceipts.Next(worker)
    While item && item.Length >= 4
        Float amount = PSQOStimNPCDrain.TransferCaptured044(worker, item)
        If PSQNPCReceipts.Finish(worker, item[0], amount)
            Debug.Trace("[PSQ OStim NPC] paid receipt=" + item[0] + " thread=" + item[1] + " donor=" + item[2] + " energy=" + amount)
        EndIf
        item = PSQNPCReceipts.Next(worker)
    EndWhile
EndFunction

Float Function TransferCaptured044(Int worker, Int[] item) Global
    Actor donor = PSQSceneQueue.ResolveMember(item[2])
    If !donor || donor.IsChild() || !donor.HasKeywordString("ActorTypeNPC") || PSQOStimNPCDrain.IsSuccubus(donor)
        Return 0.0
    EndIf
    Actor receiver
    Int i = 3
    While i < item.Length && !receiver
        Actor candidate = PSQSceneQueue.ResolveMember(item[i])
        If candidate && candidate != donor && !candidate.IsChild() && candidate.HasKeywordString("ActorTypeNPC") && PSQOStimNPCDrain.IsSuccubus(candidate)
            receiver = candidate
        EndIf
        i += 1
    EndWhile
    PlayerSuccubusQuestScript psq = PSQOStimBridge.GetPSQ()
    If !receiver || !psq || !psq.GameDaysPassed
        Return 0.0
    EndIf
    Float[] from = psq.GetNPCEnergySnapshot(donor)
    Float[] to = psq.GetNPCEnergySnapshot(receiver)
    If !from || !to || from.Length < 2 || to.Length < 2
        Return 0.0
    EndIf
    String key = "PSQ_OStimNPCEnergy046"
    Float stored = StorageUtil.GetFloatValue(receiver, key)
    Float amount = PSQSceneQueue.Affordable(50.0, from[0])
    amount = PSQSceneQueue.Affordable(amount, to[1] - stored)
    Float now = psq.GameDaysPassed.GetValue()
    If amount <= 0.0 || !PSQNPCReceipts.Current(worker, item[0])
        Return 0.0
    EndIf
    Float balance = from[0] - amount
    If StorageUtil.SetFloatValue(donor, "PSQ_EnergyOfActor", balance) != balance
        Return 0.0
    EndIf
    Float credited = StorageUtil.SetFloatValue(receiver, key, stored + amount)
    If credited != stored + amount
        StorageUtil.SetFloatValue(donor, "PSQ_EnergyOfActor", from[0])
        Return 0.0
    EndIf
    StorageUtil.SetFloatValue(donor, "PSQ_LastEnergyCalcTime", now)
    receiver.RestoreActorValue("Magicka", amount)
    Return amount
EndFunction
