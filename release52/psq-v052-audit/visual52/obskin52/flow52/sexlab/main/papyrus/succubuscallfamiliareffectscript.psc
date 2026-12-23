Scriptname SuccubusCallFamiliarEffectScript Extends ActiveMagicEffect
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

Actor Property FamiliarActorRef Auto
SuccubusFamiliarQuestScript Property CFQ Auto
ReferenceAlias Property FamiliarAlias Auto

Event OnEffectStart(Actor akTarget, Actor akCaster)
	If StorageUtil.GetIntValue(FamiliarActorRef, "PSQ_IsSummoned") == 0
		CFQ.CallFamiliar(FamiliarActorRef)
		CFQ.SetFamiliar(FamiliarActorRef, FamiliarAlias)
		Debug.Notification("使魔剩余能量：" + (StorageUtil.GetFloatValue(FamiliarActorRef, "PSQ_FamiliarEnergy")))
	Else
		CFQ.EnergyConsume(FamiliarActorRef)
		CFQ.DismissFamiliar(FamiliarActorRef, FamiliarAlias)
		CFQ.ReturnFamiliar(FamiliarActorRef)
	EndIf
EndEvent
