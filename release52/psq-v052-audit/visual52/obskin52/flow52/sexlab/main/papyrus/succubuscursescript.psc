ScriptName SuccubusCurseScript Extends ActiveMagicEffect

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
playersuccubusquestscript Property PSQ Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
    If PSQ != None
        PSQ.ConvertSuccubusThrall(akTarget,akCaster)
    EndIf
EndEvent
