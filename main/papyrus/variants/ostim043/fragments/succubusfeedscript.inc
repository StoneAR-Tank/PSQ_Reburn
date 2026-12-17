Function Fragment_3(ObjectReference akTargetRef, Actor akActor)
    Actor Partner = akTargetRef as Actor
    if Partner != None && !Game.GetPlayer().IsDetectedBy(Partner)
        Self.ChooseSex(Partner)
    elseif Partner != None
        Debug.Notification("$PSQ_DetectedFail")
    endif
EndFunction

Function ChooseSex(Actor SexActor)
    playersuccubusquestscript PSQ = PSQOStimBridge.GetPSQ()
    if PSQ == None
        return
    endif
    Int Framework = PSQ.GetSceneFramework()
    if Framework == 2
        Actor[] People = new Actor[2]
        People[0] = Game.GetPlayer()
        People[1] = SexActor
        PSQ.StartPSQOStim(People)
    elseif Framework == 1
        SexLab = Game.GetFormFromFile(0xD62, "SexLab.esm") as SexLabFramework
        if SexLab != None
            Self.PSQOriginal_ChooseSex(SexActor)
        endif
    endif
EndFunction
