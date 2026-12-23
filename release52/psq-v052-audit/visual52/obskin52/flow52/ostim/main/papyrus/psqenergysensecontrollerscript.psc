Scriptname PSQEnergySenseControllerScript Extends ActiveMagicEffect
; @B06 PSQ44. Compile with papyrus-check/build.py for native entry and legacy VM continuation layout.

; One player effect owns the entire detector. No NPC effects or queued jobs.
PlayerSuccubusQuestScript PSQ ; Retained for old saved instance compatibility.
Actor Player
Actor[] Targets
Int[] Tiers
Float[] LastPlayed
Float[] LastChecked
EffectShader[] Shaders
Actor[] Candidates
Actor[] Thralls
Float[] Config
GlobalVariable Days
Keyword HumanKeyword
Int Generation = -1
Int RuntimeEpoch = -1
String VisibleKey = ""
String ClaimKey = ""
Int TargetCount = 0
Int Cursor = 0
Int CandidateCursor = 0
Int CandidateLimit = 0
Int ConfigRevision = -1
Int ThrallRevision = -1
Int SlowTicks = 0
Float LastScan = -100.0
Float LastStats = -100.0
Float TickStarted = 0.0
Cell ScanCell
Bool Finished = False
Bool OwnWorker = False
Bool TickBusy = False

Event OnEffectStart(Actor akTarget, Actor akCaster)
  Player = akTarget
  if Player == None || Player != Game.GetPlayer()
    Finished = True
    return
  endif
  RuntimeEpoch = StorageUtil.GetIntValue(Player, "PSQ_EnergySenseEpoch", 0)
  if StorageUtil.GetIntValue(Player, "PSQ_EnergySenseStopRequested", 0) == 1
    Finished = True
    return
  endif
  ClaimKey = "PSQ_EnergySenseWorkerClaim_" + RuntimeEpoch
  ; Atomic claim: duplicate engine start callbacks cannot create another worker.
  if StorageUtil.AdjustIntValue(Player, ClaimKey, 1) != 1
    Finished = True
    return
  endif
  OwnWorker = True
  VisibleKey = "PSQ_EnergySenseVisibleTargets_" + RuntimeEpoch
  Targets = new Actor[24]
  Tiers = new Int[24]
  LastPlayed = new Float[24]
  LastChecked = new Float[24]
  Shaders = new EffectShader[3]
  Thralls = new Actor[4]
  Config = new Float[4]
  Days = Game.GetFormFromFile(0x39, "Skyrim.esm") as GlobalVariable
  HumanKeyword = Keyword.GetKeyword("ActorTypeNPC")
  Int i = 0
  while i < 3
    Shaders[i] = Game.GetFormFromFile(0xA278 + i, "PSQ PlayerSuccubusQuest.esm") as EffectShader
    i += 1
  endwhile
  if Days == None || HumanKeyword == None
    PSQEnergySenseRuntime.Stop(Player)
    Self.FinishSense()
    return
  endif
  Debug.Trace("[PSQ-SENSE] bounded detector started; epoch=" + RuntimeEpoch, 0)
  Self.UpdateSense()
EndEvent

Bool Function IsCurrent()
  return !Finished && OwnWorker && Player != None && StorageUtil.GetIntValue(Player, "PSQ_EnergySenseStopRequested", 0) == 0 && StorageUtil.GetIntValue(Player, "PSQ_EnergySenseEpoch", 0) == RuntimeEpoch && StorageUtil.GetIntValue(Player, "PSQ_EnergySenseRuntimeActive", 0) == 1
EndFunction

Bool Function Eligible(Actor Target)
  return Target != None && Target != Player && Target.Is3DLoaded() && !Target.IsDead() && !Target.IsDisabled() && Target.HasKeyword(HumanKeyword) && !Target.IsChild() && Target.GetDistance(Player) <= 2200.0
EndFunction

Function RefreshSettings()
  Int Revision = StorageUtil.GetIntValue(Player, "PSQ_SenseConfigRevision", 0)
  if Revision != ConfigRevision
    Config[0] = StorageUtil.GetFloatValue(Player, "PSQ_SenseHealthFactor", 6.0)
    Config[1] = StorageUtil.GetFloatValue(Player, "PSQ_SenseHumanMinimum", 500.0)
    Config[2] = StorageUtil.GetFloatValue(Player, "PSQ_SenseLoverRecovery", 1.5)
    Config[3] = StorageUtil.GetIntValue(Player, "PSQ_SenseUseMinimum", 1) as Float
    ConfigRevision = Revision
  endif
  Revision = StorageUtil.GetIntValue(Player, "PSQ_SenseThrallRevision", 0)
  if Revision != ThrallRevision
    Quest Holder = Game.GetFormFromFile(0xA20D, "PSQ PlayerSuccubusQuest.esm") as Quest
    Int i = 0
    while i < 4
      Thralls[i] = None
      if Holder != None
        ReferenceAlias Seat = Holder.GetAlias(i) as ReferenceAlias
        if Seat != None
          Thralls[i] = Seat.GetActorReference()
        endif
      endif
      i += 1
    endwhile
    ThrallRevision = Revision
  endif
EndFunction

Function StopSlot(Int Slot)
  Int Tier = Tiers[Slot]
  Actor Target = Targets[Slot]
  Tiers[Slot] = 0
  LastPlayed[Slot] = -100.0
  if Player != None && Target != None && VisibleKey != ""
    StorageUtil.FormListRemove(Player, VisibleKey, Target, True)
    Bool MayStop = StorageUtil.GetIntValue(Player, "PSQ_EnergySenseRuntimeActive", 0) == 0 || StorageUtil.GetIntValue(Player, "PSQ_EnergySenseEpoch", 0) == RuntimeEpoch
    if MayStop && Tier > 0 && Tier <= 3 && Shaders[Tier - 1] != None
      Shaders[Tier - 1].Stop(Target)
    endif
  endif
EndFunction

Function ScanTargets(Float Now)
  ; A native query only. Candidate validation happens in later bounded slices.
  Candidates = MiscUtil.ScanCellNPCs(Player, 2200.0, HumanKeyword, True)
  CandidateCursor = 0
  CandidateLimit = 0
  if Candidates != None
    CandidateLimit = Candidates.Length
    if CandidateLimit > 64
      CandidateLimit = 64
    endif
  endif
  LastScan = Now
  ScanCell = Player.GetParentCell()
EndFunction

Function AddCandidate(Actor Target)
  if TargetCount >= 24 || Targets.Find(Target) >= 0 || !Self.Eligible(Target)
    return
  endif
  Int Slot = Targets.Find(None)
  if Slot >= 0
    Targets[Slot] = Target
    Tiers[Slot] = 0
    LastChecked[Slot] = -100.0
    LastPlayed[Slot] = -100.0
    TargetCount += 1
  endif
EndFunction

Function TickSense()
  if Player.IsDead()
    PSQEnergySenseRuntime.Stop(Player)
    return
  endif
  if Utility.IsInMenuMode() || !Player.Is3DLoaded()
    return
  endif
  Self.RefreshSettings()
  Cell CurrentCell = Player.GetParentCell()
  if CurrentCell != ScanCell
    ; Discard old-cell candidates. Existing tracked slots expire incrementally.
    Self.ScanTargets(TickStarted)
  elseif TickStarted - LastScan >= 20.0 && CandidateCursor >= CandidateLimit
    Self.ScanTargets(TickStarted)
  endif
  Int Checked = 0
  while Checked < 2 && TargetCount < 24 && CandidateCursor < CandidateLimit && Self.IsCurrent()
    Self.AddCandidate(Candidates[CandidateCursor])
    CandidateCursor += 1
    Checked += 1
  endwhile
  if Checked < 2 && CandidateCursor >= CandidateLimit && TargetCount < 24 && CurrentCell != None && !CurrentCell.IsInterior() && Self.IsCurrent()
    ; At most one sample across exterior cell borders, no eight-call burst.
    Self.AddCandidate(Game.FindRandomActorFromRef(Player, 2200.0))
  endif
  Int Evaluated = 0
  Int Visited = 0
  while Evaluated < 2 && Visited < 24 && TargetCount > 0
    if Cursor >= 24
      Cursor = 0
    endif
    Int Slot = Cursor
    Cursor += 1
    Visited += 1
    Actor Target = Targets[Slot]
    if Target != None
      if !Self.IsCurrent()
        return
      endif
      Evaluated += 1
      if !Self.Eligible(Target)
        Self.StopSlot(Slot)
        Targets[Slot] = None
        TargetCount -= 1
      elseif TickStarted - LastChecked[Slot] >= 8.0
        ; The read-only human energy formula uses this session's cached config.
        Int Desired = PSQEnergySenseRuntime.HumanTier(Target, Player, Config, Thralls, Days.GetValue())
        LastChecked[Slot] = TickStarted
        if !Self.IsCurrent()
          return
        endif
        if Desired != Tiers[Slot] || (Desired > 0 && TickStarted - LastPlayed[Slot] >= 16.0)
          Self.StopSlot(Slot)
          if Desired > 0 && Desired <= 3 && Self.IsCurrent()
            StorageUtil.FormListAdd(Player, VisibleKey, Target, False)
            if Self.IsCurrent() && Shaders[Desired - 1] != None
              Shaders[Desired - 1].Play(Target, 30.0)
              Tiers[Slot] = Desired
              LastPlayed[Slot] = TickStarted
              if !Self.IsCurrent()
                Self.StopSlot(Slot)
                return
              endif
            endif
          endif
        endif
      endif
      if Utility.GetCurrentRealTime() - TickStarted >= 0.75
        ; No catch-up loop. Leave the next target for the next update.
        Evaluated = 2
      endif
    endif
  endwhile
  if CandidateCursor < CandidateLimit && TargetCount >= 24
    CandidateCursor = CandidateLimit
  endif
EndFunction

Function UpdateSense()
  if TickBusy || Finished
    return
  endif
  TickBusy = True
  if !Self.IsCurrent()
    TickBusy = False
    Self.FinishSense()
    return
  endif
  TickStarted = Utility.GetCurrentRealTime()
  Self.TickSense()
  Float Elapsed = Utility.GetCurrentRealTime() - TickStarted
  if Elapsed >= 2.0
    SlowTicks += 1
  else
    SlowTicks = 0
  endif
  if TickStarted - LastStats >= 10.0 && Self.IsCurrent()
    StorageUtil.SetIntValue(Player, "PSQ_SenseTracked", TargetCount)
    StorageUtil.SetIntValue(Player, "PSQ_SenseCandidateCount", CandidateLimit)
    StorageUtil.SetFloatValue(Player, "PSQ_SenseLastSliceSeconds", Elapsed)
    StorageUtil.SetFloatValue(Player, "PSQ_SenseHeartbeat", TickStarted)
    LastStats = TickStarted
  endif
  TickBusy = False
  if SlowTicks >= 3 && Self.IsCurrent()
    ; Fail closed under sustained script load, never start compensating workers.
    Debug.Notification("$PSQ_EnergySenseBusyStopped")
    PSQEnergySenseRuntime.Stop(Player)
  endif
  if Self.IsCurrent()
    if SlowTicks > 0
      Self.RegisterForSingleUpdate(6.0)
    else
      Self.RegisterForSingleUpdate(2.0)
    endif
  else
    Self.FinishSense()
  endif
EndFunction

Function FinishSense()
  if Finished || !OwnWorker
    return
  endif
  Finished = True
  TickBusy = False
  ; The global stop owns shader cleanup. Do not duplicate it in finish events.
  if Player != None
    if StorageUtil.GetIntValue(Player, "PSQ_EnergySenseEpoch", 0) == RuntimeEpoch && StorageUtil.GetIntValue(Player, "PSQ_EnergySenseRuntimeActive", 0) == 1
      PSQEnergySenseRuntime.Stop(Player)
    endif
    StorageUtil.UnsetIntValue(Player, ClaimKey)
  endif
EndFunction

Event OnUpdate()
  Self.UpdateSense()
EndEvent

Event OnEffectFinish(Actor akTarget, Actor akCaster)
  Self.FinishSense()
EndEvent
