Scriptname SuccubusEnergyBar Extends SuccubusEnergyBarWidget

; New variables default to classic. Existing saves retain their visibility,
; position, palette and direction; the former meter.swf remains untouched.
Int MeterStyle = 1
Float EnergyCurrent = 0.0
Float EnergyMaximum = 0.0
Bool StylesSourceInstalled = False

String Function GetWidgetSource()

	Return "PSQ/meter_styles.swf"
	
EndFunction


Event OnWidgetReset()
  ; A new widget defaults to alpha 100 in SkyUI. Hide before its first reset
  ; commit, also repairing old non-succubus saves with cached visible alpha.
  Float DesiredAlpha = Self.Alpha
  GlobalVariable Identity = Game.GetFormFromFile(0x00000DAF, "PSQ PlayerSuccubusQuest.esm") as GlobalVariable
  if Identity == None || Identity.GetValueInt() != 1
    DesiredAlpha = 0.0
  endif
  Self.Alpha = 0.0
  Parent.OnWidgetReset()
  ; Reset fires after Scaleform has loaded the movie. Replay cached style and
  ; values after the parent's initCommit, including previously hidden widgets.
  UI.InvokeInt(HUD_MENU, WidgetRoot + ".setStyle", Self.GetMeterStyle())
  Self.PushEnergyValues()
  ; Reveal only the fully configured skin; preserve an originally hidden bar.
  Self.Alpha = DesiredAlpha
EndEvent


Function OnWidgetManagerReady(String a_eventName, String a_strArg, Float a_numArg, Form a_sender)
  ; SkyUI persists its source path in the save. Changing GetWidgetSource alone
  ; does not migrate a previously registered widget. Reuse its existing ID.
  Bool MigrateExisting = !StylesSourceInstalled && WidgetID >= 0
  Parent.OnWidgetManagerReady(a_eventName, a_strArg, a_numArg, a_sender)
  SKI_WidgetManager Manager = a_sender as SKI_WidgetManager
  if Manager != None && WidgetID >= 0
    if MigrateExisting
      Manager.CreateWidget(WidgetID, Self.GetWidgetSource())
    endif
    StylesSourceInstalled = True
  endif
EndFunction

Int Function GetMeterStyle()
  if MeterStyle != 2
    return 1
  endif
  return 2
EndFunction

Function SetMeterStyle(Int Style)
  if Style < 1 || Style > 2
    return
  endif
  MeterStyle = Style
  if Ready
    UI.InvokeInt(HUD_MENU, WidgetRoot + ".setStyle", MeterStyle)
    Self.PushEnergyValues()
  endif
EndFunction

Function SetEnergyValues(Float Current, Float Maximum)
  if Current < 0.0
    Current = 0.0
  endif
  if Maximum < 0.0
    Maximum = 0.0
  endif
  if EnergyCurrent == Current && EnergyMaximum == Maximum
    return
  endif
  EnergyCurrent = Current
  EnergyMaximum = Maximum
  if Ready && Alpha > 0.0
    Self.PushEnergyValues()
  endif
EndFunction

Function PushEnergyValues()
  Float[] Values = new Float[2]
  Values[0] = EnergyCurrent
  Values[1] = EnergyMaximum
  UI.InvokeFloatA(HUD_MENU, WidgetRoot + ".setEnergyValues", Values)
EndFunction

Function PSQ50StyleOnly(Int Style)
  if Style < 1 || Style > 2
    return
  endif
  MeterStyle = Style
  if Ready
    UI.InvokeInt(HUD_MENU, WidgetRoot + ".setStyle", MeterStyle)
    
  endif
EndFunction
