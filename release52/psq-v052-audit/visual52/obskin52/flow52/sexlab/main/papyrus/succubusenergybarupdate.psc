ScriptName SuccubusEnergyBarUpdate Extends Quest
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

;-- Variables ---------------------------------------
GlobalVariable CachedSuccubusFlag

;-- Properties --------------------------------------
Float Property ColorChangeThreshould01 = 0.850000024 Auto hidden hidden
Float Property ColorChangeThreshould02 = 0.5 Auto hidden hidden
Float Property ColorChangeThreshould03 = 0.300000012 Auto hidden hidden
Bool Property EnegyBarVisible = True Auto hidden hidden
succubusEnergyBar Property EnergyBar Auto
Int Property EnergyBarColor1A = 12539558 Auto hidden hidden
Int Property EnergyBarColor1B = 6225958 Auto hidden hidden
Int Property EnergyBarColor2A = 16750310 Auto hidden hidden
Int Property EnergyBarColor2B = 10425958 Auto hidden hidden
Int Property EnergyBarColor3A = 16777184 Auto hidden hidden
Int Property EnergyBarColor3B = 10461056 Auto hidden hidden
Int Property EnergyBarColor4A = 11529966 Auto hidden hidden
Int Property EnergyBarColor4B = 3116686 Auto hidden hidden
String Property EnergyBarFillDirection = "Both" Auto hidden hidden
Float Property EnergyBarX = 495.0 Auto hidden hidden
Float Property EnergyBarY = 700.0 Auto hidden hidden
playersuccubusquestscript Property PSQ Auto

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Event OnInit()
  EnergyBar.HAnchor = "left" ; #DEBUG_LINE_NO:24
  EnergyBar.VAnchor = "bottom" ; #DEBUG_LINE_NO:25
  EnergyBar.X = EnergyBarX ; #DEBUG_LINE_NO:26
  EnergyBar.Y = EnergyBarY ; #DEBUG_LINE_NO:27
  EnergyBar.Alpha = 0.0 ; #DEBUG_LINE_NO:28
  EnergyBar.SetPercent(1.0, False) ; #DEBUG_LINE_NO:29
  EnergyBar.FillDirection = EnergyBarFillDirection ; #DEBUG_LINE_NO:30
  EnergyBar.SetColors(EnergyBarColor2B, EnergyBarColor2A, -1) ; #DEBUG_LINE_NO:31
  Self.SyncVisibility() ; #DEBUG_LINE_NO:32
EndEvent

Bool Function PSQ50ApplyHud(Float ratio, Bool force)
  If sKSE.GetPluginVersion("PSQ Appearance") < 16777266 || EnergyBar == None ; #DEBUG_LINE_NO:24
    Return False ; #DEBUG_LINE_NO:25
  EndIf
  Float[] plan = pSQPanel50.HudPlan(Self as Quest, ratio, force, EnergyBar.Alpha) ; #DEBUG_LINE_NO:27
  If plan.Length != 10 ; #DEBUG_LINE_NO:28
    Return False ; #DEBUG_LINE_NO:29
  EndIf
  If plan[5] > 0.0 ; #DEBUG_LINE_NO:31
    EnergyBar.Alpha = plan[0] ; #DEBUG_LINE_NO:32
  EndIf
  If plan[6] > 0.0 ; #DEBUG_LINE_NO:34
    EnergyBar.SetEnergyValues(plan[1], plan[2]) ; #DEBUG_LINE_NO:35
  EndIf
  If plan[7] > 0.0 ; #DEBUG_LINE_NO:37
    EnergyBar.SetPercent(ratio, plan[9] > 0.0) ; #DEBUG_LINE_NO:38
  EndIf
  If plan[8] > 0.0 ; #DEBUG_LINE_NO:40
    EnergyBar.SetColors(plan[3] as Int, plan[4] as Int, -1) ; #DEBUG_LINE_NO:41
  ElseIf plan[9] > 0.0 ; #DEBUG_LINE_NO:42
    EnergyBar.ForceCurrentColors() ; #DEBUG_LINE_NO:43
  EndIf
  If plan[9] > 0.0 && (plan[6] == 0.0 || plan[0] == 0.0) ; #DEBUG_LINE_NO:46
    EnergyBar.PushEnergyValues() ; #DEBUG_LINE_NO:47
  EndIf
  Return True ; #DEBUG_LINE_NO:49
EndFunction

Function UpdateEnergyBar(Float Manpukudo)
  Self.SyncVisibility()
  if PSQ != None
    EnergyBar.SetEnergyValues(PSQ.SuccubusEnergy.GetValue(), PSQ.MaxEnergy)
  endif
	EnergyBar.SetPercent(Manpukudo,False)
	If Manpukudo >= ColorChangeThreshould01
		EnergyBar.SetColors(EnergyBarColor1A, EnergyBarColor1B,-1)
	ElseIf Manpukudo >= ColorChangeThreshould02
		EnergyBar.SetColors(EnergyBarColor2A, EnergyBarColor2B,-1)
	ElseIf Manpukudo >= ColorChangeThreshould03
		EnergyBar.SetColors(EnergyBarColor3A, EnergyBarColor3B,-1)
	Else
		EnergyBar.SetColors(EnergyBarColor4A, EnergyBarColor4B,-1)
	EndIf
EndFunction

Float Function PSQ50ApplyPosition()
  If sKSE.GetPluginVersion("PSQ Appearance") < 16777266 || EnergyBar == None || PSQ == None ; #DEBUG_LINE_NO:53
    Return 0.0 ; #DEBUG_LINE_NO:54
  EndIf
  EnergyBar.HAnchor = "left" ; #DEBUG_LINE_NO:56
  EnergyBar.VAnchor = "bottom" ; #DEBUG_LINE_NO:57
  EnergyBar.X = EnergyBarX ; #DEBUG_LINE_NO:58
  EnergyBar.Y = EnergyBarY ; #DEBUG_LINE_NO:59
  EnergyBar.FillDirection = EnergyBarFillDirection ; #DEBUG_LINE_NO:60
  Return Self.PSQ50ApplyHud(PSQ.GetEnergyRatio(), True) as Float ; #DEBUG_LINE_NO:61
EndFunction

Function UpdateEnergyBarPosition()
	EnergyBar.HAnchor = "left"
	EnergyBar.VAnchor = "bottom"
	EnergyBar.X = EnergyBarX
	EnergyBar.Y = EnergyBarY
	EnergyBar.FillDirection = EnergyBarFillDirection
  Self.SyncVisibility()
  Float Ratio = PSQ.GetEnergyRatio()
  ; Showing/repositioning immediately restores the current meter and palette.
  EnergyBar.SetPercent(Ratio, True)
  Self.UpdateEnergyBar(Ratio)
  EnergyBar.ForceCurrentColors()
  EnergyBar.PushEnergyValues()
EndFunction

Bool Function PSQ50ApplyMode(Int mode)
  If sKSE.GetPluginVersion("PSQ Appearance") < 16777266 ; #DEBUG_LINE_NO:65
    Return False ; #DEBUG_LINE_NO:66
  EndIf
  If mode < 0 || mode > 2 || EnergyBar == None ; #DEBUG_LINE_NO:68
    Return True ; #DEBUG_LINE_NO:69
  EndIf
  EnegyBarVisible = mode != 0 ; #DEBUG_LINE_NO:71
  If mode > 0 ; #DEBUG_LINE_NO:72
    EnergyBar.PSQ50StyleOnly(mode) ; #DEBUG_LINE_NO:73
  EndIf
  Return Self.PSQ50ApplyPosition() > 0.0 ; #DEBUG_LINE_NO:75
EndFunction

Function SyncVisibility()
  If EnergyBar == None ; #DEBUG_LINE_NO:69
    Return  ; #DEBUG_LINE_NO:70
  EndIf
  If CachedSuccubusFlag == None ; #DEBUG_LINE_NO:72
    CachedSuccubusFlag = Game.GetFormFromFile(3503, "PSQ PlayerSuccubusQuest.esm") as GlobalVariable ; #DEBUG_LINE_NO:73
  EndIf
  Bool ShouldShow = False ; #DEBUG_LINE_NO:75
  If CachedSuccubusFlag != None && EnegyBarVisible ; #DEBUG_LINE_NO:76
    ShouldShow = CachedSuccubusFlag.GetValueInt() == 1 ; #DEBUG_LINE_NO:77
  EndIf
  Float DesiredAlpha = 0.0 ; #DEBUG_LINE_NO:79
  If ShouldShow ; #DEBUG_LINE_NO:80
    DesiredAlpha = 100.0 ; #DEBUG_LINE_NO:81
  EndIf
  If EnergyBar.Alpha != DesiredAlpha ; #DEBUG_LINE_NO:83
    EnergyBar.Alpha = DesiredAlpha ; #DEBUG_LINE_NO:84
  EndIf
EndFunction

Int Function GetEnergyBarDisplayMode()
  If !EnegyBarVisible ; #DEBUG_LINE_NO:91
    Return 0 ; #DEBUG_LINE_NO:92
  EndIf
  If EnergyBar == None ; #DEBUG_LINE_NO:94
    Return 1 ; #DEBUG_LINE_NO:95
  EndIf
  Return EnergyBar.GetMeterStyle() ; #DEBUG_LINE_NO:97
EndFunction

; Skipped inoperative debug function SetEnergyBarDisplayMode

Function SetEnergyBarDisplayMode(Int Mode)
  if Mode < 0 || Mode > 2 || EnergyBar == None
    return
  endif
  EnegyBarVisible = Mode != 0
  if Mode > 0
    EnergyBar.SetMeterStyle(Mode)
  endif
  ; Restores value and palette immediately when coming from a hidden state.
  Self.UpdateEnergyBarPosition()
EndFunction
