Scriptname PSQEnergySenseRuntime Hidden
; @B06 PSQ44. Compile with papyrus-check/build.py for native entry and legacy VM continuation layout.

; These functions deliberately do not call the PSQ quest. Saved legacy NPC
; callbacks can occupy that object's execution queue for several minutes.
Bool Function StopStillCurrent(Actor Player, Int Epoch) Global
  return Player != None && StorageUtil.GetIntValue(Player, "PSQ_EnergySenseStopRequested", 0) == 1 && StorageUtil.GetIntValue(Player, "PSQ_EnergySenseEpoch", 0) == Epoch
EndFunction

Int Function AppendTargets(Form[] Source, Actor[] Targets, Int Count) Global
  if !Source || !Targets
    return Count
  endif
  Int i = 0
  while i < Source.Length && i < 40 && Count < Targets.Length
    Actor Target = Source[i] as Actor
    if Target != None && Targets.Find(Target) < 0
      Targets[Count] = Target
      Count += 1
    endif
    i += 1
  endwhile
  return Count
EndFunction

Function Stop(Actor Player, Bool Notify = False, Bool Sweep = False) Global
  if Player == None
    return
  endif
  ; Publish the cancellation before any effect cleanup or quest access.
  StorageUtil.SetIntValue(Player, "PSQ_EnergySenseStopRequested", 1)
  Int Epoch = StorageUtil.AdjustIntValue(Player, "PSQ_EnergySenseEpoch", 1)
  StorageUtil.SetIntValue(Player, "PSQ_EnergySenseRuntimeActive", 0)
  StorageUtil.SetIntValue(Player, "PSQ_EnergySenseStartPending", 0)
  StorageUtil.SetIntValue(Player, "PSQ_SenseTracked", 0)
  StorageUtil.SetIntValue(Player, "PSQ_SenseCandidateCount", 0)
  Debug.Trace("[PSQ-SENSE] off requested; epoch=" + Epoch + "; sweep=" + Sweep, 0)
  if Notify
    Debug.Notification("$PSQ_EnergySenseOff")
  endif
  Actor[] Targets = new Actor[80]
  String VisibleKey = "PSQ_EnergySenseVisibleTargets_" + (Epoch - 1)
  Form[] Visible = StorageUtil.FormListToArray(Player, VisibleKey)
  Form[] Legacy = StorageUtil.FormListToArray(Player, "PSQ_EnergySenseTargets")
  ; This key belongs to the cancelled session, never a newly enabled one.
  StorageUtil.FormListClear(Player, VisibleKey)
  StorageUtil.FormListClear(Player, "PSQ_EnergySenseTargets")
  Spell Controller = Game.GetFormFromFile(0xA280, "PSQ PlayerSuccubusQuest.esm") as Spell
  if Controller != None && PSQEnergySenseRuntime.StopStillCurrent(Player, Epoch)
    ; Dispel even when HasSpell is false: old saves can contain an orphan effect.
    Player.DispelSpell(Controller)
    if PSQEnergySenseRuntime.StopStillCurrent(Player, Epoch)
      Player.RemoveSpell(Controller)
    endif
  endif
  if !PSQEnergySenseRuntime.StopStillCurrent(Player, Epoch)
    return
  endif
  Int Count = PSQEnergySenseRuntime.AppendTargets(Visible, Targets, 0)
  Count = PSQEnergySenseRuntime.AppendTargets(Legacy, Targets, Count)
  Bool FirstCleanup = StorageUtil.GetIntValue(Player, "PSQ_EnergySenseDirectOffMigration", 0) == 0
  if (Sweep || FirstCleanup) && PSQEnergySenseRuntime.StopStillCurrent(Player, Epoch)
    ; Recover the previous controller's private list, which older saves lack.
    Actor[] Nearby = MiscUtil.ScanCellNPCs(Player, 2200.0, Keyword.GetKeyword("ActorTypeNPC"), True)
    Int j = 0
    if Nearby
      while j < Nearby.Length && j < 128 && Count < Targets.Length && PSQEnergySenseRuntime.StopStillCurrent(Player, Epoch)
        Actor Near = Nearby[j]
        if Near != None && Near != Player && Targets.Find(Near) < 0
          Targets[Count] = Near
          Count += 1
        endif
        j += 1
      endwhile
    endif
  endif
  if Count == 0
    StorageUtil.SetIntValue(Player, "PSQ_EnergySenseDirectOffMigration", 1)
    Debug.Trace("[PSQ-SENSE] off cleanup finished; no tracked targets", 0)
    return
  endif
  EffectShader[] Shaders = new EffectShader[3]
  Int i = 0
  while i < 3
    Shaders[i] = Game.GetFormFromFile(0xA278 + i, "PSQ PlayerSuccubusQuest.esm") as EffectShader
    i += 1
  endwhile
  i = 0
  while i < Count && PSQEnergySenseRuntime.StopStillCurrent(Player, Epoch)
    Int Tier = 0
    while Tier < 3 && PSQEnergySenseRuntime.StopStillCurrent(Player, Epoch)
      if Shaders[Tier] != None
        Shaders[Tier].Stop(Targets[i])
      endif
      Tier += 1
    endwhile
    i += 1
  endwhile
  if PSQEnergySenseRuntime.StopStillCurrent(Player, Epoch)
    StorageUtil.SetIntValue(Player, "PSQ_EnergySenseDirectOffMigration", 1)
  endif
  Debug.Trace("[PSQ-SENSE] off cleanup finished; epoch=" + Epoch + "; targets=" + i, 0)
EndFunction


Function ReleaseStart(Actor Player, Int Epoch) Global
  if Player != None && StorageUtil.GetIntValue(Player, "PSQ_EnergySenseEpoch", 0) == Epoch
    StorageUtil.SetIntValue(Player, "PSQ_EnergySenseStartPending", 0)
  endif
EndFunction

; Read-only equivalent of GetNPCEnergySnapshot for validated ActorTypeNPCs.
; No main-quest object, no storage writes on the NPC, no per-target arrays.
Int Function HumanTier(Actor Target, Actor Player, Float[] Config, Actor[] Thralls, Float Now) Global
  if Target == None || !Config || Config.Length < 4
    return 0
  endif
  Float BaseHealth = Target.GetBaseActorValue("Health")
  Float Capacity = BaseHealth * Config[0]
  Bool UseMinimum = Config[3] != 0.0 && Capacity < Config[1]
  if UseMinimum
    Capacity = Config[1]
  endif
  Float Last = StorageUtil.GetFloatValue(Target, "PSQ_LastEnergyCalcTime", 0.0)
  Float Timer = Now - Last
  if Last == 0.0
    Timer = 1000.0
  endif
  if Target.GetRelationshipRank(Player) == 4
    Timer *= Config[2]
  endif
  if Thralls && Thralls.Find(Target) >= 0
    Timer *= 1.5
    Capacity *= 2.0
  endif
  Float Recovery = BaseHealth
  if UseMinimum
    Recovery = Config[1] / 3.0
  endif
  Float Energy = StorageUtil.GetFloatValue(Target, "PSQ_EnergyOfActor", 0.0) + Recovery * Timer
  if Energy > Capacity
    Energy = Capacity
  endif
  if Capacity <= 0.0 || Energy < 200.0 || Energy / Capacity < 0.5
    return 0
  endif
  if Energy / Capacity >= 0.8
    if Energy >= 2000.0
      return 3
    elseif Energy >= 640.0
      return 2
    endif
  endif
  return 1
EndFunction
