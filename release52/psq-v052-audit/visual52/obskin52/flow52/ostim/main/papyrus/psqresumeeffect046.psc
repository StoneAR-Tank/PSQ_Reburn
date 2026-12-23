Scriptname PSQResumeEffect046 extends SuccubusHESHINNScript

Int PSQResumeTicket

Event OnEffectStart(Actor target, Actor caster)
    PSQResumeTicket = PSQExternalForm046.ReadTicket(Self)
    If PSQResumeTicket > 0 && target == Game.GetPlayer() && caster == target
        Parent.OnEffectStart(target, caster)
        PSQExternalForm046.CloseTicket(PSQResumeTicket)
    EndIf
EndEvent
