ScriptName PSQSpectralFamiliarScript Extends Actor
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
EffectShader Property GhostFXShader Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnLoad()
  If !storageutil.GetIntValue(Self as Form, "PSQ_AstralEffectNone", 0) == 1 as Bool
    GhostFXShader.Play(Self as ObjectReference, -1.0)
    Self.SetAlpha(0.300000012, False)
  EndIf
EndEvent
