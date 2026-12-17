ScriptName SuccubusMasturbationSpellScript Extends ActiveMagicEffect
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
sexlabframework Property SexLab Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor akTarget, Actor akCaster)
  If !SexLab.PlayerRef.HasKeywordString("SexLabActive")
    sslBaseAnimation[] anims
    Actor[] SexActors = new Actor[1]
    SexActors[0] = SexLab.PlayerRef
    SexLab.StartSex(SexActors, anims, None, None, True, "")
  EndIf
EndEvent
