Scriptname succubusfeedscript Extends Perk
Function Fragment_7(ObjectReference akTargetRef, Actor akActor)
    Actor target = akTargetRef as Actor
    playersuccubusquestscript psq = PSQOStimBridge.GetPSQ()
    if !target || !psq || psq.GetSceneFramework() != 2 || !Game.GetFormFromFile(0xE00, "UIExtensions.esp")
        return
    endif
    UIMenuBase menu = UIExtensions.GetMenu("UITextEntryMenu", True)
    if !menu
        return
    endif
    menu.OpenMenu(None, None)
    String inputText = menu.GetResultString()
    if inputText == ""
        return
    endif
    Actor[] people = new Actor[2]
    people[0] = Game.GetPlayer()
    people[1] = target
    psq.StartPSQOStimWithCharge044(people, target, inputText as Float)
EndFunction

Function ChooseSex(Actor SexActor)
    Self.StartFeed045(SexActor, "normal")
EndFunction

Function StartFeed045(Actor target, String mode)
    playersuccubusquestscript psq = PSQOStimBridge.GetPSQ()
    if !target || !psq || psq.GetSceneFramework() != 2
        return
    endif
    Actor[] people = new Actor[2]
    people[0] = Game.GetPlayer()
    people[1] = target
    psq.StartPSQOStimMode045(people, mode)
EndFunction

Function Fragment_2(ObjectReference akTargetRef, Actor akActor)
    Self.StartFeed045(akTargetRef as Actor, "forced")
EndFunction

Function Fragment_3(ObjectReference akTargetRef, Actor akActor)
    Actor partner = akTargetRef as Actor
    if partner
        if !Game.GetPlayer().IsDetectedBy(partner)
            Self.StartFeed045(partner, "sneak")
        else
            Debug.Notification("$PSQ_DetectedFail")
        endif
    endif
EndFunction

Function Fragment_5(ObjectReference akTargetRef, Actor akActor)
    Self.StartFeed045(akTargetRef as Actor, "sleep")
EndFunction
