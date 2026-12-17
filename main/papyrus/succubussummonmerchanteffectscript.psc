Scriptname SuccubusSummonMerchantEffectScript Extends ActiveMagicEffect

ActorBase Property SuccubusMerchant Auto
Static Property XMarker Auto
Activator Property SummonTargetFXActivator Auto
Actor SuccubusMerchantRef

Event OnEffectStart(Actor akTarget, Actor akCaster)
    PlayerSuccubusQuestScript PSQ = Game.GetFormFromFile(0xD62, "PSQ PlayerSuccubusQuest.esm") as PlayerSuccubusQuestScript
    if PSQ == None || akCaster == None
        Return
    endif
    if PSQ.UninstallPrepared
        Return
    endif
    PSQ.PrepareSuccubusMerchantTrade()

	ObjectReference SMMarker = akCaster.PlaceAtme(XMarker)
	SMMarker.MoveTo(akCaster, 120.0 * Math.Sin(akCaster.GetAngleZ()), 120.0 * Math.Cos(akCaster.GetAngleZ()))
	SMMarker.SetAngle(akCaster.GetAngleX(), akCaster.GetAngleY(), akCaster.GetAngleZ() + 180)
	SMMarker.PlaceAtme(SummonTargetFXActivator)
	Utility.Wait(0.5)
	SuccubusMerchantRef = SMMarker.PlaceAtMe(SuccubusMerchant) As Actor
	SMMarker.Disable()
	SMMarker.Delete()
	SMMarker = None
EndEvent

Event OnEffectFinish(Actor akTarget, Actor akCaster)
    if SuccubusMerchantRef != None
        SuccubusMerchantRef.Disable()
        SuccubusMerchantRef.Delete()
        SuccubusMerchantRef = None
    endif
EndEvent
