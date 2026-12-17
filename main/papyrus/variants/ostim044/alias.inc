Scriptname psqplayeraliasscript Extends ReferenceAlias
Function OnInit()
    Self.PSQOriginal_OnInit()
    Self.RegisterNPCDrain046()
EndFunction

Function OnPlayerLoadGame()
    Self.PSQOriginal_OnPlayerLoadGame()
    Self.RegisterNPCDrain046()
EndFunction

Function RegisterNPCDrain046()
    UnregisterForModEvent("ostim_actor_orgasm")
    UnregisterForModEvent("ostim_thread_end")
    Actor playerActor = Game.GetPlayer()
    Spell order = PSQOStimNPCDrain.OrderPower()
    If playerActor
        PSQOStimNPCDrain.ClearOrder(playerActor)
        If order && playerActor.HasSpell(order)
            playerActor.RemoveSpell(order)
        EndIf
    EndIf
    If PSQOStimBridge.Installed()
        RegisterForModEvent("ostim_thread_end", "PSQReleaseRole044")
        If PSQNPCReceipts.Enable()
            RegisterForModEvent("ostim_actor_orgasm", "PSQNPCOrgasm046")
        Else
            Debug.Trace("[PSQ OStim NPC] OStim native Threads interface unavailable")
        EndIf
    EndIf
EndFunction

Function PSQReleaseRole044(String eventName, String receipt, Float threadID, Form sender)
    If threadID != 0.0 || receipt == ""
        Return
    EndIf
    Actor playerActor = Game.GetPlayer()
    String request = StorageUtil.GetStringValue(playerActor, "PSQ_OStimRoleRequest045")
    If request != ""
        String[] tags = OJSON.GetMetadata(receipt)
        If tags && tags.Find(request) >= 0 && StorageUtil.GetStringValue(playerActor, "PSQ_OStimRoleRequest045") == request
            StorageUtil.UnsetStringValue(playerActor, "PSQ_OStimRoleRequest045")
            PSQOStimBridge.ApplyRoleGear045(playerActor, False)
        EndIf
    EndIf
EndFunction
Function PSQNPCOrgasm046(String eventName, String scene, Float thread, Form sender)
    PSQOStimNPCDrain.RecordOrgasm(sender as Actor, thread as Int, scene)
EndFunction
