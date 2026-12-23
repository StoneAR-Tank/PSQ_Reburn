Function RegisterNPCDrain046()
    UnregisterForModEvent("ostim_actor_orgasm")
    UnregisterForModEvent("ostim_thread_end")
    Actor playerActor = Game.GetPlayer()
    Spell order = PSQOStimNPCDrain.OrderPower()
    if playerActor
        PSQOStimNPCDrain.ClearOrder(playerActor)
        if order && playerActor.HasSpell(order)
            playerActor.RemoveSpell(order)
        endif
    endif
    if !PSQOStimBridge.Installed()
        return
    endif
    RegisterForModEvent("ostim_thread_end", "PSQReleaseRole044")
    ; Retain the original receipt owner. Retry transient registration failures only.
    Int attempt = 0
    while attempt < 3
        if PSQNPCReceipts.Enable()
            RegisterForModEvent("ostim_actor_orgasm", "PSQNPCOrgasm046")
            Debug.Trace("[PSQ OStim NPC] native Threads ready, attempt=" + (attempt + 1))
            return
        endif
        attempt += 1
        if attempt < 3
            Utility.WaitMenuMode(0.5)
        endif
    endwhile
    Debug.Trace("[PSQ OStim NPC] OStim native Threads interface unavailable after 3 attempts", 1)
EndFunction
