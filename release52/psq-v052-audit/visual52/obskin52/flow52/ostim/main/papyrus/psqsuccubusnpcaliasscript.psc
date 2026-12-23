ScriptName psqsuccubusnpcaliasscript Extends ReferenceAlias
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------

;-- Properties --------------------------------------
psqsuccubusnpcaliasscript Property NPCSuccubusQ Auto
playersuccubusquestscript Property PSQ Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnUpdateGameTime()
  ; Empty function
EndEvent

Event OnInit()
  Self.RegisterForSingleUpdateGameTime(0.01) ; #DEBUG_LINE_NO:13
EndEvent

Event OnHit(ObjectReference akAggressor, Form akSrc, Projectile akProjectile, Bool abPowerAttack, Bool abSneakAttack, Bool abBashAttack, Bool abHitBlocked)
  If PSQ.PlayerIsSuccubus.GetValue() == 1.0 && PSQ.EnablePSQRape ; #DEBUG_LINE_NO:29
    Actor Aggressor = akAggressor as Actor ; #DEBUG_LINE_NO:30
    If Self.IsRaper(Aggressor) && Self.RapeIncidentOccurrence() ; #DEBUG_LINE_NO:31
      If !PSQ.PlayerRef.HasKeywordString("SexLabActive") ; #DEBUG_LINE_NO:32
        Debug.SendAnimationEvent(PSQ.PlayerRef as ObjectReference, "BleedoutStart") ; #DEBUG_LINE_NO:33
        Aggressor.AddToFaction(PSQ.PSQRapeNoAttackFaction) ; #DEBUG_LINE_NO:34
        PSQ.PlayerRef.AddToFaction(PSQ.PSQRapeNoAttackFaction) ; #DEBUG_LINE_NO:35
        Actor[] SexActors = new Actor[2] ; #DEBUG_LINE_NO:36
        SexActors[0] = PSQ.PlayerRef ; #DEBUG_LINE_NO:37
        SexActors[1] = Aggressor ; #DEBUG_LINE_NO:38
        sslbaseanimation[] anims = PSQ.SexLab.GetAnimationsByType(2, -1, -1, -1, True, True) ; #DEBUG_LINE_NO:39
        PSQRoleGate046.StartPair(PSQ.SexLab, SexActors, anims, PSQ.PlayerRef, None, True, "") ; #DEBUG_LINE_NO:40
      EndIf
    EndIf
  EndIf
EndEvent

Bool Function IsRaper(Actor Target)
  If PSQ.SexLab.ValidateActor(Target) == 1 ; #DEBUG_LINE_NO:48
    If Target.HasMagicEffectWithKeyword(PSQ.MagicInfluence) || PSQ.GetActorArousal(Target) >= PSQ.RapeArousalThreshold ; #DEBUG_LINE_NO:49
      Return True ; #DEBUG_LINE_NO:50
    EndIf
  EndIf
  Return False ; #DEBUG_LINE_NO:53
EndFunction

Bool Function RapeIncidentOccurrence()
  If (Utility.RandomInt(1, 100) as Float <= PSQ.RapeChance) && PSQ.PlayerRef.GetActorValuePercentage("Health") * 100.0 <= PSQ.RapeHealthThreshold ; #DEBUG_LINE_NO:58
    Return True ; #DEBUG_LINE_NO:59
  EndIf
  Return False ; #DEBUG_LINE_NO:61
EndFunction
