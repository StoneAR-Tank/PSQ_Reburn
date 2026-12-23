Scriptname PSQVis50 Hidden Native

Bool Function Arm(Quest q, Int owner, Int epoch, Int ticket) Global Native
Bool Function Publish(Quest q, Int owner, Int epoch, Form[] protection, Form trx) Global Native
Int Function Pending(Quest q, Actor a, Int kind, Int owner, Int epoch) Global Native
Bool Function Merge(Quest q, Actor a, Int kind, Int owner, Int epoch, Int actual) Global Native
Function Note(Quest q, Actor a, Int kind, Int ticket, Float epoch, Int phase) Global Native
Bool Function NeedsDelay(Quest q, Actor a, Int kind) Global Native
Bool Function CanRetry(Quest q, Int kind, Float epoch, Int attempt) Global Native
Bool Function Park(Quest q, Actor a, Int kind, Int ticket, Float epoch) Global Native
Bool Function Due(Quest q, Actor a, Int kind, Int ticket, Float epoch) Global Native

Bool Function Available() Global
    Return SKSE.GetPluginVersion("PSQ Appearance") >= 16777266 && PSQAppearance.IsReady()
EndFunction

; The public queues always take new requests. Only an internal finishing pass may join
; an earlier request while it is still waiting to examine live settings and the model.
Bool Function MergeAtFinish(Quest q, Actor a, Int kind, Int owner, Int epoch) Global
    Int pendingTicket = Pending(q, a, kind, owner, epoch)
    If pendingTicket < 0
        Return False
    EndIf
    Int actual = -1
    If kind == 0
        actual = StorageUtil.GetIntValue(q, "PSQ_BCNGSkinTicket", -1)
    ElseIf kind == 1
        If StorageUtil.GetIntValue(a, "PSQ_BCNGFutaForce", 0) != 0
            Return False
        EndIf
        actual = StorageUtil.GetIntValue(a, "PSQ_BCNGFutaTicket", -1)
    ElseIf kind == 2
        actual = StorageUtil.GetIntValue(a, "PSQ_TRXFutaSizeTicket", -1)
    EndIf
    If actual != pendingTicket
        Return False
    EndIf
    Return Merge(q, a, kind, owner, epoch, actual)
EndFunction
