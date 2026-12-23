ScriptName PSQInternalSemenScript Extends ActiveMagicEffect
PlayerSuccubusQuestScript Property PSQ Auto

Event OnEffectStart(Actor akTarget, Actor akCaster)
    If !PSQ || !PSQ.PlayerRef
        Return
    EndIf
    Actor person = PSQ.PlayerRef
    If (akTarget && akTarget != person) || (!akTarget && akCaster != person)
        Return
    EndIf
    If person.HasKeywordString("SexLabActive")
        CreditStored044(person,PSQ.CumInflationValue)
    EndIf
EndEvent

Function CreditStored044(Actor person, Float amount)
    amount = PSQSceneQueue.Positive(amount)
    If PSQ && person && person == PSQ.PlayerRef && amount > 0.0
        StorageUtil.AdjustFloatValue(person,"PSQ_InternalSemen",amount)
        PSQ.SetBellyScale()
    EndIf
EndFunction
