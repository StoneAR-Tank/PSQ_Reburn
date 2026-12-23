ScriptName PSQTerminateLureScript Extends ActiveMagicEffect

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
Package Property PSQFishPackage Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnEffectStart(Actor Target, Actor Caster)
  actorutil.RemovePackageOverride(Target, PSQFishPackage)
  Target.EvaluatePackage()
EndEvent
