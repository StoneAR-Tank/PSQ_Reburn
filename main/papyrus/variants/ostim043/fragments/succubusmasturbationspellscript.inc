Event OnEffectStart(Actor akTarget, Actor akCaster)
    playersuccubusquestscript PSQ = PSQOStimBridge.GetPSQ()
    if PSQ == None
        return
    endif
    Int Framework = PSQ.GetSceneFramework()
    if Framework == 2
        Actor[] People = new Actor[1]
        People[0] = Game.GetPlayer()
        PSQ.StartPSQOStim(People)
    elseif Framework == 1
        SexLab = Game.GetFormFromFile(0xD62, "SexLab.esm") as SexLabFramework
        if SexLab != None
            Self.PSQOriginal_OnEffectStart(akTarget, akCaster)
        endif
    endif
EndEvent
