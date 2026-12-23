ScriptName PSQKissingQuestScript Extends Quest

Bool AllowDrain
Actor KissingActor
Armor KissingActorHelmet
Float KissingActorScale
Bool KissingNow
Float LocX
Float LocY
Float LocZ
Armor PlayerRefHelmet
Float PlayerRefScale
Float RaiseArousalCount
Float RotX
Float RotY
Float RotZ

Keyword Property ArmorHelmet Auto
Keyword Property ClothingCirclet Auto
ImageSpaceModifier Property FadeToBlackHoldImod Auto
Package Property KissingDoNothing Auto
Spell Property KissingRaiseArousalSpell Auto
playersuccubusquestscript Property PSQ Auto
Actor Property PlayerRef Auto

; 0 idle, 1 waiting for dialogue, 2 starting, 3 active, 4 stopping.
Int ScenePhase
Int SceneSerial
Bool StopRequested
Bool ExitPressed
Bool CameraLocked
Int KeyboardActivate = -1
Int GamepadActivate = -1
Bool RestoreFirstPerson
Int FallbackKissSeconds

Function StartKissing(Actor Kiss)
  If ScenePhase != 0 || KissingNow || Kiss == PlayerRef || PSQ == None
    Return
  EndIf
  If !ActorReady(PlayerRef) || !ActorReady(Kiss)
    Return
  EndIf
  KissingActor = Kiss
  SceneSerial += 1
  ScenePhase = 1
  RegisterForMenu("Dialogue Menu")
  If !UI.IsMenuOpen("Dialogue Menu")
    BeginScene()
  EndIf
EndFunction

Event OnMenuClose(String MenuName)
  If MenuName == "Dialogue Menu"
    BeginScene()
  EndIf
EndEvent

Function BeginScene()
  If ScenePhase != 1
    Return
  EndIf
  ScenePhase = 2
  UnregisterForMenu("Dialogue Menu")
  Actor Target = KissingActor
  If !ActorsTogether(Target) || !Game.IsActivateControlsEnabled() || !Game.IsMovementControlsEnabled() || KissingDoNothing == None
    KissingActor = None
    ScenePhase = 0
    Return
  EndIf

  ; Let the mapped input cancel even when the player is AI driven.
  RegisterForControl("Activate")
  KeyboardActivate = Input.GetMappedKey("Activate", 0)
  GamepadActivate = Input.GetMappedKey("Activate", 2)
  If KeyboardActivate >= 0
    RegisterForKey(KeyboardActivate)
  EndIf
  If GamepadActivate >= 0 && GamepadActivate != KeyboardActivate
    RegisterForKey(GamepadActivate)
  EndIf

  RestoreFirstPerson = PSQKissAnimation66.FirstPerson()
  If RestoreFirstPerson
    Game.ForceThirdPerson()
  EndIf
  LockActor()

  Int Animation = 0
  If !StopRequested && ActorsTogether(Target)
    SyncLocation()
    Animation = StartKissAnimation(Target)
  EndIf

  ScenePhase = 3
  If Animation == 0 || StopRequested || !ActorsTogether(Target)
    EndKissing()
    Return
  EndIf

  KissingNow = True
  AllowDrain = PSQ.IsNotUndead(Target)
  RegisterForSingleUpdate(1.0)
  ; This call can take time. Exit remains available while it runs.
  If AllowDrain
    PSQ.SetEnergy(Target)
  EndIf
EndFunction

Int Function StartKissAnimation(Actor Target)
  If !StopRequested && StartBillyyKiss(Target)
    FallbackKissSeconds = 3
    Debug.Trace("[PSQ Kiss] Playing the Billyy standing kiss.", 0)
    Return 3
  EndIf
  If StopRequested
    Return 0
  EndIf
  If PlayKissPair(Target, "Arrok_StandingForeplay_A1_S1", "Arrok_StandingForeplay_A2_S1")
    Debug.Trace("[PSQ Kiss] Playing the Arrok standing kiss.", 0)
    Return 1
  EndIf
  If !StopRequested && Game.IsPluginInstalled("shadowman_anise.esp") && PlayKissPair(Target, "Anisestandingkiss1", "Anisestandingkiss2")
    ; The original Anise scene resets this pair after three seconds.
    FallbackKissSeconds = 3
    Debug.Trace("[PSQ Kiss] Playing the Anise standing kiss.", 0)
    Return 2
  EndIf
  Debug.Trace("[PSQ Kiss] No complete standing kiss pair was accepted.", 0)
  Return 0
EndFunction

Bool Function StartBillyyKiss(Actor Target)
  ActorBase PlayerBase = PlayerRef.GetLeveledActorBase()
  ActorBase TargetBase = Target.GetLeveledActorBase()
  If PlayerBase == None || TargetBase == None
    Return False
  EndIf
  Int PlayerSex = PlayerBase.GetSex()
  Int TargetSex = TargetBase.GetSex()
  If PlayerSex == 1 && TargetSex == 1
    Return PlayKissPair(Target, "B_B_LSKiss1_A1_S1", "B_B_LSKiss1_A2_S1")
  ElseIf PlayerSex == 1 && TargetSex == 0
    Return PlayKissPair(Target, "B_B_SKiss1_A1_S1", "B_B_SKiss1_A2_S1")
  ElseIf PlayerSex == 0 && TargetSex == 1
    Return PlayKissPair(Target, "B_B_SKiss1_A2_S1", "B_B_SKiss1_A1_S1")
  EndIf
  Return False
EndFunction

Bool Function PlayKissPair(Actor Target, String PlayerEvent, String TargetEvent)
  If StopRequested
    Return False
  EndIf
  Return PSQKissAnimation66.PlayPair(PlayerRef, Target, PlayerEvent, TargetEvent)
EndFunction

Bool Function ActorReady(Actor Target)
  Return Target != None && !Target.IsChild() && !Target.IsDead() && !Target.IsDisabled() && Target.Is3DLoaded() && !Target.IsBleedingOut() && !Target.IsInCombat() && !Target.IsOnMount() && Target.GetSitState() == 0 && Target.GetSleepState() == 0 && Target.GetCurrentScene() == None
EndFunction

Bool Function ActorsTogether(Actor Target)
  Return ActorReady(PlayerRef) && ActorReady(Target) && PlayerRef.GetDistance(Target) <= 256.0
EndFunction

Event OnControlDown(String Control)
  If Control == "Activate" && (ScenePhase == 2 || ScenePhase == 3)
    ExitPressed = True
  EndIf
EndEvent

Event OnControlUp(String Control, Float HoldTime)
  If Control == "Activate" && (ExitPressed || (ScenePhase == 0 && KissingNow))
    EndKissing()
  EndIf
EndEvent

Event OnKeyDown(Int KeyCode)
  If ScenePhase == 2 || ScenePhase == 3
    If KeyCode == KeyboardActivate || KeyCode == GamepadActivate
      ExitPressed = True
    EndIf
  EndIf
EndEvent

Event OnKeyUp(Int KeyCode, Float HoldTime)
  If ExitPressed && (KeyCode == KeyboardActivate || KeyCode == GamepadActivate)
    EndKissing()
  EndIf
EndEvent

Event OnUpdate()
  If ScenePhase == 0 && KissingNow
    ; A save from before the update can still have an active legacy session.
    EndKissing()
    Return
  EndIf
  If ScenePhase != 3
    Return
  EndIf
  Actor Target = KissingActor
  Int Serial = SceneSerial
  If !ActorsTogether(Target)
    EndKissing()
    Return
  EndIf
  If AllowDrain
    KissDrain()
  EndIf
  ; Satiety or lethal drain may yield or end the scene. A cancelled or replaced scene owns no further work.
  If ScenePhase != 3 || SceneSerial != Serial
    Return
  EndIf
  If FallbackKissSeconds > 0
    FallbackKissSeconds -= 1
    If FallbackKissSeconds == 0
      EndKissing()
      Return
    EndIf
  EndIf
  RaiseArousalCount += PSQ.SuccubusRank.GetValue()
  If RaiseArousalCount >= 8.0 && KissingRaiseArousalSpell != None
    RaiseArousalCount -= 8.0
    KissingRaiseArousalSpell.Cast(Target, None)
  EndIf
  RegisterForSingleUpdate(1.0)
EndEvent

Function EndKissing()
  If ScenePhase == 2
    StopRequested = True
    Return
  EndIf
  Bool Legacy = ScenePhase == 0 && KissingNow
  If ScenePhase != 3 && !Legacy
    Return
  EndIf
  ScenePhase = 4
  KissingNow = False
  FallbackKissSeconds = 0
  UnregisterForUpdate()
  UnregisterForControl("Activate")
  If KeyboardActivate >= 0
    UnregisterForKey(KeyboardActivate)
  EndIf
  If GamepadActivate >= 0 && GamepadActivate != KeyboardActivate
    UnregisterForKey(GamepadActivate)
  EndIf
  If Legacy
    If KissingActor != None
      KissingActor.StopTranslation()
      KissingActor.SetRestrained(False)
      KissingActor.SetDontMove(False)
    EndIf
    If PlayerRef != None
      PlayerRef.StopTranslation()
    EndIf
    ImageSpaceModifier.RemoveCrossFade(0.0)
  EndIf
  UnLockActor()
  If RestoreFirstPerson
    Game.ForceFirstPerson()
    RestoreFirstPerson = False
  EndIf
  If Legacy
    Game.EnablePlayerControls(False, False, True, False, False, False, True, False)
  EndIf
  KissingActor = None
  KissingActorHelmet = None
  PlayerRefHelmet = None
  KissingActorScale = 0.0
  PlayerRefScale = 0.0
  RaiseArousalCount = 0.0
  AllowDrain = False
  CameraLocked = False
  StopRequested = False
  ExitPressed = False
  KeyboardActivate = -1
  GamepadActivate = -1
  ScenePhase = 0
EndFunction

Function LockActor()
  Scaling()
  ClearHandsAndHead()
  ActorUtil.AddPackageOverride(PlayerRef, KissingDoNothing, 100, 0)
  ActorUtil.AddPackageOverride(KissingActor, KissingDoNothing, 100, 0)
  CameraLocked = Game.IsCamSwitchControlsEnabled()
  If CameraLocked
    Game.DisablePlayerControls(False, False, True, False, False, False, False, False)
  EndIf
  Game.SetPlayerAIDriven(True)
  PlayerRef.EvaluatePackage()
  KissingActor.EvaluatePackage()
  If SKSE.GetPluginVersion("mfgfix") >= 0
    MfgConsoleFunc.SetPhonemeModifier(KissingActor, 0, 15, 50)
    MfgConsoleFunc.SetPhonemeModifier(PlayerRef, 0, 15, 50)
  EndIf
EndFunction

Function UnLockActor()
  Game.SetPlayerAIDriven(False)
  If CameraLocked
    Game.EnablePlayerControls(False, False, True, False, False, False, False, False)
  EndIf
  RestoreActor(PlayerRef, PlayerRefScale, PlayerRefHelmet)
  RestoreActor(KissingActor, KissingActorScale, KissingActorHelmet)
EndFunction

Function RestoreActor(Actor Target, Float PreviousScale, Armor Helmet)
  If Target == None
    Return
  EndIf
  If KissingDoNothing != None
    ActorUtil.RemovePackageOverride(Target, KissingDoNothing)
  EndIf
  If Target.Is3DLoaded() && !Target.IsDead() && !Target.IsBleedingOut()
    Debug.SendAnimationEvent(Target, "IdleForceDefaultState")
    Target.ClearExpressionOverride()
    If SKSE.GetPluginVersion("mfgfix") >= 0
      MfgConsoleFunc.ResetPhonemeModifier(Target)
    EndIf
  EndIf
  If PreviousScale > 0.0
    Target.SetScale(PreviousScale)
  EndIf
  If !Target.IsDead()
    Target.EvaluatePackage()
    If Helmet != None && Target.GetWornForm(4096) == None && Target.GetItemCount(Helmet) > 0
      Target.EquipItem(Helmet, False, Target == PlayerRef)
    EndIf
  EndIf
EndFunction

Function SyncLocation()
  RotX = PlayerRef.GetAngleX()
  RotY = PlayerRef.GetAngleY()
  RotZ = PlayerRef.GetAngleZ()
  LocX = PlayerRef.GetPositionX() + Math.Sin(RotZ)
  LocY = PlayerRef.GetPositionY() + Math.Cos(RotZ)
  LocZ = PlayerRef.GetPositionZ()
  KissingActor.SetPosition(LocX, LocY, LocZ)
  KissingActor.SetAngle(RotX, RotY, RotZ)
EndFunction

Float Function MatchScale(Actor Target, Float DesiredScale)
  Float Display = Target.GetScale()
  Target.SetScale(1.0)
  Float Base = Target.GetScale()
  If Base <= 0.0
    Return 1.0
  EndIf
  Target.SetScale(DesiredScale / Base)
  Return Display / Base
EndFunction

Function Scaling()
  PlayerRefScale = MatchScale(PlayerRef, 0.985)
  KissingActorScale = MatchScale(KissingActor, 1.0)
EndFunction

Function KissDrain()
  Actor Target = KissingActor
  If ScenePhase != 3 || Target == None || !PSQ.IsNotUndead(Target)
    Return
  EndIf
  Float Energy = StorageUtil.GetFloatValue(Target, "PSQ_EnergyOfActor", 0.0)
  Float[] NativeTick = PSQKissAnimation66.DrainTick(PSQ, Target, Energy)
  If NativeTick.Length == 3
    If ScenePhase == 3 && Target == KissingActor
      Float NextEnergy = NativeTick[0]
      Float SatietyGain = NativeTick[1]
      Float ShouldKill = NativeTick[2]
      StorageUtil.SetFloatValue(Target, "PSQ_EnergyOfActor", NextEnergy)
      If SatietyGain > 0.0
        PSQ.Satiety(SatietyGain)
      EndIf
      If ShouldKill > 0.5
        If !Target.IsDead() && Target.GetActorValue("Health") <= 0.0
          Target.Kill(None)
        EndIf
        EndKissing()
      ElseIf Target.IsDead() || Target.IsBleedingOut()
        EndKissing()
      EndIf
    EndIf
  Else
    Float TargetHealth = Target.GetActorValue("Health")
    Float Power = PSQ.SuccubusRank.GetValue() * 6.0
    If Power > TargetHealth - 1.0
      Power = TargetHealth - 1.0
    EndIf
    If Power > Energy
      Power = Energy
    EndIf
    If Power > 0.0 && ScenePhase == 3 && Target == KissingActor
      Target.DamageActorValue("Health", Power)
      Target.DamageActorValue("Stamina", Power)
      StorageUtil.SetFloatValue(Target, "PSQ_EnergyOfActor", Energy - Power)
      PlayerRef.RestoreActorValue("Magicka", Power)
      PSQ.Satiety(Power)
    EndIf
  EndIf
EndFunction

Armor Function RemoveHelmet(Actor Target)
  If Target.IsWeaponDrawn()
    Target.SheatheWeapon()
  EndIf
  Armor Helmet = Target.GetWornForm(4096) as Armor
  If Helmet != None && Helmet.HasKeyword(ArmorHelmet) && !Helmet.HasKeyword(ClothingCirclet)
    Target.UnequipItem(Helmet, False, Target == PlayerRef)
    Return Helmet
  EndIf
  Return None
EndFunction

Function ClearHandsAndHead()
  KissingActorHelmet = RemoveHelmet(KissingActor)
  PlayerRefHelmet = RemoveHelmet(PlayerRef)
EndFunction



