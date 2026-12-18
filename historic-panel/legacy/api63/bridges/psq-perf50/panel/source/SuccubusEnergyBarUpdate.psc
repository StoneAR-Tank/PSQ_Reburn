Scriptname SuccubusEnergyBarUpdate Extends Quest

SuccubusEnergyBar Property EnergyBar Auto
PlayerSuccubusQuestScript Property PSQ Auto
GlobalVariable CachedSuccubusFlag

Bool Property EnegyBarVisible = True Auto Hidden
Float Property ColorChangeThreshould01 = 0.85 Auto Hidden
Float Property ColorChangeThreshould02 = 0.50 Auto Hidden
Float Property ColorChangeThreshould03 = 0.30 Auto Hidden
Float Property EnergyBarX = 495.0 Auto Hidden
Float Property EnergyBarY = 700.0 Auto Hidden
String Property EnergyBarFillDirection = "Both" Auto Hidden
Int Property EnergyBarColor1A = 0xBF56A6 Auto Hidden
Int Property EnergyBarColor1B = 0x5F0026 Auto Hidden
Int Property EnergyBarColor2A = 0xFF96e6 Auto Hidden
Int Property EnergyBarColor2B = 0x9F1666 Auto Hidden
Int Property EnergyBarColor3A = 0xFFFFE0 Auto Hidden
Int Property EnergyBarColor3B = 0x9F9F80 Auto Hidden
Int Property EnergyBarColor4A = 0xAFEEEE Auto Hidden
Int Property EnergyBarColor4B = 0x2F8E8E Auto Hidden

Bool Function PSQ50ApplyHud(Float ratio, Bool force)
    If SKSE.GetPluginVersion("PSQ Appearance") < 16777266 || EnergyBar == None
        Return False
    EndIf
    Float[] plan = PSQPanel50.HudPlan(self, ratio, force, EnergyBar.Alpha)
    If plan.Length != 10
        Return False
    EndIf
    If plan[5] > 0
        EnergyBar.Alpha = plan[0]
    EndIf
    If plan[6] > 0
        EnergyBar.SetEnergyValues(plan[1], plan[2])
    EndIf
    If plan[7] > 0
        EnergyBar.SetPercent(ratio, plan[9] > 0)
    EndIf
    If plan[8] > 0
        EnergyBar.SetColors(plan[3] as Int, plan[4] as Int, -1)
    ElseIf plan[9] > 0
        EnergyBar.ForceCurrentColors()
    EndIf
    ; A hidden widget does not push numbers from its ordinary value setter.
    If plan[9] > 0 && (plan[6] == 0 || plan[0] == 0)
        EnergyBar.PushEnergyValues()
    EndIf
    Return True
EndFunction

Float Function PSQ50ApplyPosition()
    If SKSE.GetPluginVersion("PSQ Appearance") < 16777266 || EnergyBar == None || PSQ == None
        Return 0.0
    EndIf
    EnergyBar.HAnchor = "left"
    EnergyBar.VAnchor = "bottom"
    EnergyBar.X = EnergyBarX
    EnergyBar.Y = EnergyBarY
    EnergyBar.FillDirection = EnergyBarFillDirection
    Return PSQ50ApplyHud(PSQ.GetEnergyRatio(), True) as Float
EndFunction

Bool Function PSQ50ApplyMode(Int mode)
    If SKSE.GetPluginVersion("PSQ Appearance") < 16777266
        Return False
    EndIf
    If mode < 0 || mode > 2 || EnergyBar == None
        Return True
    EndIf
    EnegyBarVisible = mode != 0
    If mode > 0
        EnergyBar.PSQ50StyleOnly(mode)
    EndIf
    Return PSQ50ApplyPosition() > 0.0
EndFunction
