ScriptName psqplayeraliasscript Extends ReferenceAlias
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------
Float BodyMorphIgnoreNodeUntil = 0.0
Bool BodyMorphRefreshForce = True
Bool BodyMorphRefreshQueued = False
Int BodyMorphRefreshRetries = 0
Bool PSQRuneRestorePending = False

;-- Properties --------------------------------------
playersuccubusquestscript Property PSQ Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnSpellCast(Form akSpell)
    Int action = PSQGameplay54.UtilityPower(akSpell)
    If action
        PSQ.PSQActivateUtilityPower(action)
    EndIf
EndEvent

Event OnObjectEquipped(Form akBaseObject, ObjectReference akReference)
  If PSQ != None && (akBaseObject as Armor) as Bool
    If Self.DeferSwapEquipmentReactions()
      Return
    EndIf
    PSQ.QueueTRXFutaClothingForArmor(PSQ.PlayerRef, akBaseObject as Armor)
    PSQ.RefreshWingflightState()
    Self.QueueEquipmentBodyMorphRefreshForEquipment()
  EndIf
EndEvent

Event OnObjectUnequipped(Form akBaseObject, ObjectReference akReference)
  If PSQ != None && (akBaseObject as Armor) as Bool
    If Self.DeferSwapEquipmentReactions()
      Return
    EndIf
    PSQ.QueueTRXFutaClothingForArmor(PSQ.PlayerRef, akBaseObject as Armor)
    PSQ.RefreshWingflightState()
    Self.QueueEquipmentBodyMorphRefreshForEquipment()
  EndIf
EndEvent

Event OnHit(ObjectReference akAggressor, Form akSrc, Projectile akProjectile, bool abPowerAttack, bool abSneakAttack, bool abBashAttack, bool abHitBlocked)
	If PSQ.PlayerIsSuccubus.GetValue() == 1 && PSQ.EnablePSQRape
		Actor Aggressor = akAggressor as Actor
		If IsRaper(Aggressor) && RapeIncidentOccurrence()
			If !PSQ.PlayerRef.HasKeywordString("SexLabActive")
				Debug.SendAnimationEvent(PSQ.PlayerRef, "BleedoutStart")
				Aggressor.AddToFaction(PSQ.PSQRapeNoAttackFaction)
				PSQ.PlayerRef.AddToFaction(PSQ.PSQRapeNoAttackFaction)
				Actor[] SexActors = new Actor[2]
				SexActors[0] = PSQ.PlayerRef
				SexActors[1] = Aggressor
				sslBaseAnimation[] anims = PSQ.SexLab.GetAnimationsByType(2, Aggressive = True)
				Int tid = PSQRoleGate046.StartPair(PSQ.SexLab, SexActors, anims, PSQ.PlayerRef)
                If tid < 0
                    Debug.SendAnimationEvent(PSQ.PlayerRef, "BleedoutStop")
                    Aggressor.RemoveFromFaction(PSQ.PSQRapeNoAttackFaction)
                    PSQ.PlayerRef.RemoveFromFaction(PSQ.PSQRapeNoAttackFaction)
                    PSQSceneRoles042.NotifyDeclined(PSQ.SexLab, Aggressor)
                EndIf
			EndIf
		EndIf
	EndIf
Endevent

Bool Function IsRaper(Actor Target)
  If PSQ.SexLab.ValidateActor(Target) == 1
    If Target.HasMagicEffectWithKeyword(PSQ.MagicInfluence) || PSQ.GetActorArousal(Target) >= PSQ.RapeArousalThreshold
      Return True
    EndIf
  EndIf
  Return False
EndFunction

Bool Function RapeIncidentOccurrence()
  If (Utility.RandomInt(1, 100) as Float <= PSQ.RapeChance) && PSQ.PlayerRef.GetActorValuePercentage("Health") * 100.0 <= PSQ.RapeHealthThreshold ; #DEBUG_LINE_NO:85
    Return True ; #DEBUG_LINE_NO:86
  EndIf
  Return False ; #DEBUG_LINE_NO:88
EndFunction

Event OnLoad()
  Self.RegisterForNiNodeUpdate() ; #DEBUG_LINE_NO:92
  Self.QueueEquipmentBodyMorphRefresh() ; #DEBUG_LINE_NO:93
  If PSQ != None ; #DEBUG_LINE_NO:94
    PSQ.InvalidateTattooPresentation() ; #DEBUG_LINE_NO:95
  EndIf
EndEvent

Event OnCellAttach()
  Self.RegisterForNiNodeUpdate() ; #DEBUG_LINE_NO:100
  Self.QueueEquipmentBodyMorphRefresh() ; #DEBUG_LINE_NO:101
  If PSQ != None ; #DEBUG_LINE_NO:102
    PSQ.InvalidateTattooPresentation() ; #DEBUG_LINE_NO:103
  EndIf
EndEvent

Event OnRaceSwitchComplete()
  If PSQ != None ; #DEBUG_LINE_NO:108
    PSQ.SyncPlayerAppearanceRace() ; #DEBUG_LINE_NO:109
  EndIf
EndEvent

Event OnInit()
  Self.RegisterForNiNodeUpdate() ; #DEBUG_LINE_NO:114
EndEvent

Event OnPlayerLoadGame()
  Self.PSQRefreshRuneMonitor() ; #DEBUG_LINE_NO:118
  If PSQ != None ; #DEBUG_LINE_NO:119
    PSQ.BeginPSQLoadSession() ; #DEBUG_LINE_NO:120
  EndIf
  Self.RegisterForNiNodeUpdate() ; #DEBUG_LINE_NO:122
  BodyMorphRefreshQueued = False ; #DEBUG_LINE_NO:123
  BodyMorphRefreshRetries = 0 ; #DEBUG_LINE_NO:124
  BodyMorphIgnoreNodeUntil = 0.0 ; #DEBUG_LINE_NO:125
  Self.QueueEquipmentBodyMorphRefresh() ; #DEBUG_LINE_NO:126
  If PSQ != None ; #DEBUG_LINE_NO:127
    PSQ.PSQReload() ; #DEBUG_LINE_NO:128
  EndIf
EndEvent

Function OnNiNodeUpdate(ObjectReference ActorRef)
  If PSQ != None && (ActorRef == PSQ.PlayerRef as ObjectReference) && Utility.GetCurrentRealTime() >= BodyMorphIgnoreNodeUntil ; #DEBUG_LINE_NO:130
    If Self.DeferSwapEquipmentReactions()
      Return
    EndIf
    Self.QueueEquipmentBodyMorphRefresh() ; #DEBUG_LINE_NO:131
  EndIf
EndFunction

Function QueueEquipmentBodyMorphRefresh()
  BodyMorphRefreshForce = True ; #DEBUG_LINE_NO:143
  Self.QueueEquipmentBodyMorphRefreshCore() ; #DEBUG_LINE_NO:144
EndFunction

Function QueueEquipmentBodyMorphRefreshForEquipment()
  If !BodyMorphRefreshQueued ; #DEBUG_LINE_NO:149
    BodyMorphRefreshForce = False ; #DEBUG_LINE_NO:150
  EndIf
  Self.QueueEquipmentBodyMorphRefreshCore() ; #DEBUG_LINE_NO:152
EndFunction

Function QueueEquipmentBodyMorphRefreshCore()
  If PSQ == None || BodyMorphRefreshQueued
    Return
  EndIf
  BodyMorphRefreshQueued = True
  BodyMorphRefreshRetries = 0
  Self.RegisterForSingleUpdate(0.25)
EndFunction

Event OnUpdate()
  If !BodyMorphRefreshQueued
    Return 
  EndIf
  BodyMorphRefreshQueued = False
  If PSQ == None
    Return 
  EndIf
  BodyMorphIgnoreNodeUntil = Utility.GetCurrentRealTime() + 1.0
  Bool Complete
  If BodyMorphRefreshForce
    Complete = PSQ.RefreshEquipmentBodyMorphs()
  Else
    Complete = PSQ.RefreshEquipmentBodyMorphsForEquipment()
  EndIf
  If !Complete && BodyMorphRefreshRetries < 5
    BodyMorphRefreshRetries += 1
    BodyMorphRefreshQueued = True
    Self.RegisterForSingleUpdate(0.5)
  Else
    If !Complete && !BodyMorphRefreshForce
      PSQ.RefreshEquipmentBodyMorphs()
    EndIf
    BodyMorphRefreshRetries = 0
    BodyMorphRefreshForce = True
  EndIf
EndEvent

Bool Function DeferSwapEquipmentReactions()
  If PSQ != None && (PSQ.AppearanceEditBusy || PSQ.IsHenshinchu)
    Self.RegisterForModEvent("PSQ_EquipmentSwapComplete", "OnPSQEquipmentSwapComplete")
    Return True
  EndIf
  Return False
EndFunction

Function OnPSQEquipmentSwapComplete(String EventName, String Argument, Float Number, Form Sender)
  If PSQ == None || Sender != PSQ as Form || Number as Int != PSQ.GetBCNGFutaLoadEpoch() || Argument as Int != PSQ.AppearanceOperationId
    Return
  EndIf
  Self.QueueEquipmentBodyMorphRefreshForEquipment()
EndFunction

Function PSQRefreshRuneMonitor()
    Actor p = Game.GetPlayer()
    Spell detector = Game.GetFormFromFile(0x884, "StrangeRunes.esp") as Spell
    MagicEffect oldFx = Game.GetFormFromFile(0x883, "StrangeRunes.esp") as MagicEffect
    MagicEffect ourFx = Game.GetFormFromFile(0x800, "PSQ - Strange Runes.esp") as MagicEffect
    If !p || !detector || !oldFx || !ourFx
        Return
    EndIf
    If PSQRuneRestorePending && !p.HasSpell(detector)
        p.AddSpell(detector, False)
    ElseIf p.HasSpell(detector) && p.HasMagicEffect(oldFx)
        PSQRuneRestorePending = True
        p.RemoveSpell(detector)
        Utility.Wait(0.2)
        p.AddSpell(detector, False)
    EndIf
    If p.HasSpell(detector)
        PSQRuneRestorePending = False
    EndIf
EndFunction
