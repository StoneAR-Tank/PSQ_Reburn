ScriptName SuccubusEnergyBarWidget Extends SKI_WidgetBase

;-- Variables ---------------------------------------
String _fillDirection = "both"
Int _flashColor = -1
Float _height = 25.200000763
Float _percent = 0.0
Int _primaryColor = 4259840
Int _secondaryColor = 3342336
Float _width = 292.799987793

;-- Properties --------------------------------------
String Property FillDirection
{ The position at which the meter fills from, ["left", "center", "right"] . Default: center }
  String Function Get()
    Return _fillDirection ; #DEBUG_LINE_NO:91
  EndFunction
  Function Set(String a_val)
    _fillDirection = a_val ; #DEBUG_LINE_NO:95
    If Self.Ready ; #DEBUG_LINE_NO:96
      uI.InvokeString(Self.HUD_MENU, Self.WidgetRoot + ".setFillDirection", _fillDirection) ; #DEBUG_LINE_NO:97
    EndIf
  EndFunction
EndProperty
Int Property FlashColor
{ Color of the meter warning flash, -1 = automatic. RRGGBB [0x000000, 0xFFFFFF]. Default: -1. Convert to decimal when editing this in the CK }
  Int Function Get()
    Return _flashColor ; #DEBUG_LINE_NO:77
  EndFunction
  Function Set(Int a_val)
    _flashColor = a_val ; #DEBUG_LINE_NO:81
    If Self.Ready ; #DEBUG_LINE_NO:82
      uI.InvokeInt(Self.HUD_MENU, Self.WidgetRoot + ".setFlashColor", _flashColor) ; #DEBUG_LINE_NO:83
    EndIf
  EndFunction
EndProperty
Float Property Height
{ Height of the meter in pixels at a resolution of 1280x720. Default: 25.2 }
  Float Function Get()
    Return _height ; #DEBUG_LINE_NO:38
  EndFunction
  Function Set(Float a_val)
    _height = a_val ; #DEBUG_LINE_NO:42
    If Self.Ready ; #DEBUG_LINE_NO:43
      uI.InvokeFloat(Self.HUD_MENU, Self.WidgetRoot + ".setHeight", _height) ; #DEBUG_LINE_NO:44
    EndIf
  EndFunction
EndProperty
Float Property Percent
{ Percent of the meter [0.0, 1.0]. Default: 0.0 }
  Float Function Get()
    Return _percent ; #DEBUG_LINE_NO:105
  EndFunction
  Function Set(Float a_val)
    _percent = a_val ; #DEBUG_LINE_NO:109
    If Self.Ready ; #DEBUG_LINE_NO:110
      uI.InvokeFloat(Self.HUD_MENU, Self.WidgetRoot + ".setPercent", _percent) ; #DEBUG_LINE_NO:111
    EndIf
  EndFunction
EndProperty
Int Property PrimaryColor
{ Primary color of the meter gradient RRGGBB [0x000000, 0xFFFFFF]. Default: 0xFF0000. Convert to decimal when editing this in the CK }
  Int Function Get()
    Return _primaryColor ; #DEBUG_LINE_NO:52
  EndFunction
  Function Set(Int a_val)
    _primaryColor = a_val ; #DEBUG_LINE_NO:56
    If Self.Ready ; #DEBUG_LINE_NO:57
      uI.InvokeInt(Self.HUD_MENU, Self.WidgetRoot + ".setColor", _primaryColor) ; #DEBUG_LINE_NO:58
    EndIf
  EndFunction
EndProperty
Int Property SecondaryColor
{ Secondary color of the meter gradient, -1 = automatic. RRGGBB [0x000000, 0xFFFFFF]. Default: -1. Convert to decimal when editing this in the CK }
  Int Function Get()
    Return _secondaryColor ; #DEBUG_LINE_NO:66
  EndFunction
  Function Set(Int a_val)
    Self.SetColors(_primaryColor, a_val, _flashColor) ; #DEBUG_LINE_NO:70
  EndFunction
EndProperty
Float Property Width
{ Width of the meter in pixels at a resolution of 1280x720. Default: 292.8 }
  Float Function Get()
    Return _width ; #DEBUG_LINE_NO:24
  EndFunction
  Function Set(Float a_val)
    _width = a_val ; #DEBUG_LINE_NO:28
    If Self.Ready ; #DEBUG_LINE_NO:29
      uI.InvokeFloat(Self.HUD_MENU, Self.WidgetRoot + ".setWidth", _width) ; #DEBUG_LINE_NO:30
    EndIf
  EndFunction
EndProperty

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Function OnWidgetReset()
  Parent.OnWidgetReset() ; #DEBUG_LINE_NO:124
  Float[] numberArgs = new Float[6] ; #DEBUG_LINE_NO:127
  numberArgs[0] = _width ; #DEBUG_LINE_NO:128
  numberArgs[1] = _height ; #DEBUG_LINE_NO:129
  numberArgs[2] = _primaryColor as Float ; #DEBUG_LINE_NO:130
  numberArgs[3] = _secondaryColor as Float ; #DEBUG_LINE_NO:131
  numberArgs[4] = _flashColor as Float ; #DEBUG_LINE_NO:132
  numberArgs[5] = _percent ; #DEBUG_LINE_NO:133
  uI.InvokeFloatA(Self.HUD_MENU, Self.WidgetRoot + ".initNumbers", numberArgs) ; #DEBUG_LINE_NO:134
  String[] stringArgs = new String[1] ; #DEBUG_LINE_NO:137
  stringArgs[0] = _fillDirection ; #DEBUG_LINE_NO:138
  uI.InvokeStringA(Self.HUD_MENU, Self.WidgetRoot + ".initStrings", stringArgs) ; #DEBUG_LINE_NO:139
  uI.Invoke(Self.HUD_MENU, Self.WidgetRoot + ".initCommit") ; #DEBUG_LINE_NO:142
EndFunction

String Function GetWidgetSource()
  Return "skyui/meter.swf" ; #DEBUG_LINE_NO:153
EndFunction

String Function GetWidgetType()
  Return "SuccubusEnergyBarWidget" ; #DEBUG_LINE_NO:158
EndFunction

Function SetPercent(Float a_percent, Bool a_force)
{ Sets the meter percent, a_force sets the meter percent without animation }
  If _percent == a_percent && !a_force ; #DEBUG_LINE_NO:164
    Return  ; #DEBUG_LINE_NO:165
  EndIf
  _percent = a_percent ; #DEBUG_LINE_NO:167
  If Self.Ready && (Self.Alpha > 0.0 || a_force) ; #DEBUG_LINE_NO:168
    Float[] args = new Float[2] ; #DEBUG_LINE_NO:169
    args[0] = a_percent ; #DEBUG_LINE_NO:170
    args[1] = a_force as Float ; #DEBUG_LINE_NO:171
    uI.InvokeFloatA(Self.HUD_MENU, Self.WidgetRoot + ".setPercent", args) ; #DEBUG_LINE_NO:172
  EndIf
EndFunction

Function ForcePercent(Float a_percent)
{ Convenience function for SetPercent(a_percent, true) }
  Self.SetPercent(a_percent, True) ; #DEBUG_LINE_NO:178
EndFunction

Function StartFlash(Bool a_force)
{ Starts meter flashing. a_force starts the meter flashing if it's already animating }
  If Self.Ready ; #DEBUG_LINE_NO:184
    uI.InvokeBool(Self.HUD_MENU, Self.WidgetRoot + ".startFlash", a_force) ; #DEBUG_LINE_NO:185
  EndIf
EndFunction

Function ForceFlash()
{ Convenience function for StartFlash(true) }
  Self.StartFlash(True) ; #DEBUG_LINE_NO:192
EndFunction

Function SetColors(Int a_primaryColor, Int a_secondaryColor, Int a_flashColor)
{ Sets the meter percent, a_force sets the meter percent without animation }
  If _primaryColor == a_primaryColor && _secondaryColor == a_secondaryColor && _flashColor == a_flashColor ; #DEBUG_LINE_NO:197
    Return  ; #DEBUG_LINE_NO:198
  EndIf
  _primaryColor = a_primaryColor ; #DEBUG_LINE_NO:200
  _secondaryColor = a_secondaryColor ; #DEBUG_LINE_NO:201
  _flashColor = a_flashColor ; #DEBUG_LINE_NO:202
  If Self.Ready && Self.Alpha > 0.0 ; #DEBUG_LINE_NO:204
    Int[] args = new Int[3] ; #DEBUG_LINE_NO:205
    args[0] = a_primaryColor ; #DEBUG_LINE_NO:206
    args[1] = a_secondaryColor ; #DEBUG_LINE_NO:207
    args[2] = a_flashColor ; #DEBUG_LINE_NO:208
    uI.InvokeIntA(Self.HUD_MENU, Self.WidgetRoot + ".setColors", args) ; #DEBUG_LINE_NO:209
  EndIf
EndFunction

Function TransitionColors(Int a_primaryColor, Int a_secondaryColor, Int a_flashColor, Int a_duration)
{ Sets the meter percent, a_force sets the meter percent without animation }
  _primaryColor = a_primaryColor ; #DEBUG_LINE_NO:215
  _secondaryColor = a_secondaryColor ; #DEBUG_LINE_NO:216
  _flashColor = a_flashColor ; #DEBUG_LINE_NO:217
  If Self.Ready ; #DEBUG_LINE_NO:219
    Int[] args = new Int[4] ; #DEBUG_LINE_NO:220
    args[0] = a_primaryColor ; #DEBUG_LINE_NO:221
    args[1] = a_secondaryColor ; #DEBUG_LINE_NO:222
    args[2] = a_flashColor ; #DEBUG_LINE_NO:223
    args[3] = a_duration ; #DEBUG_LINE_NO:224
    uI.InvokeIntA(Self.HUD_MENU, Self.WidgetRoot + ".transitionColors", args) ; #DEBUG_LINE_NO:225
  EndIf
EndFunction

Function ForceCurrentColors()
  If Self.Ready && Self.Alpha > 0.0 ; #DEBUG_LINE_NO:230
    Int[] args = new Int[3] ; #DEBUG_LINE_NO:231
    args[0] = _primaryColor ; #DEBUG_LINE_NO:232
    args[1] = _secondaryColor ; #DEBUG_LINE_NO:233
    args[2] = _flashColor ; #DEBUG_LINE_NO:234
    uI.InvokeIntA(Self.HUD_MENU, Self.WidgetRoot + ".setColors", args) ; #DEBUG_LINE_NO:235
  EndIf
EndFunction
