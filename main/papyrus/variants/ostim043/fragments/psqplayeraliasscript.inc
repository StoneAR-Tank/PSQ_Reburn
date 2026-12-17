Bool Function IsRaper(Actor Target)
    if PSQ.GetSceneFramework() != 1
        return False
    endif
    return Self.PSQOriginal_IsRaper(Target)
EndFunction
