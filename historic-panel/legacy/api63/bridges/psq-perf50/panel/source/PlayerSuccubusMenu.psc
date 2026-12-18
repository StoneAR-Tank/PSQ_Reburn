Scriptname PlayerSuccubusMenu extends Quest
playersuccubusquestscript Property PSQ Auto
Int ThrallSkillDetailSlot
string Function GetTransformBodySelectionName()
Return ""
EndFunction
string Function GetSelectedEyeMaterialMenuName()
Return ""
EndFunction
string Function GetPlayerWingSelectionLabel()
Return ""
EndFunction
string Function GetIndependentPartLabel(int Part)
Return ""
EndFunction
string Function GetTransformHairLabel(int Choice)
Return ""
EndFunction
int Function GetContinuousOptionsFlags()
Return 0
EndFunction
string[] Function GetSuccubusTattooNames()
Return None
EndFunction
Function Panel47_onpagereset(int request47)

EndFunction
Function Panel48_onpagereset(int request47)

EndFunction
Function Panel48_drawsuccubusthrallpage(int request47)

EndFunction
; Read optional provider labels through the same menu API used by MCM.
; The native commit takes one snapshot and never exposes a partially built page.
Function Panel50_Transform(Int ticket)
    If !PSQPanel47.Valid(ticket)
        Return
    EndIf
    String[] labels = new String[10]
    labels[0] = GetTransformBodySelectionName()
    labels[1] = PSQ.GetBCNGTransformSkinName()
    labels[2] = GetSelectedEyeMaterialMenuName()
    labels[3] = GetPlayerWingSelectionLabel()
    Int i = 0
    While i < 5
        labels[4 + i] = GetIndependentPartLabel(i)
        i += 1
    EndWhile
    labels[9] = GetTransformHairLabel(PSQ.SuccubusHairSelection)
    Int[] modes = new Int[7]
    modes[0] = PSQ.HasBCNGSkinAPI() as Int
    modes[1] = PSQ.HasPSQAppearanceAPI() as Int
    modes[2] = PSQ.GetOriginalEquipmentHideEnabled() as Int
    modes[3] = PSQ.GetContinuousOptionEnabled(10) as Int
    modes[4] = GetContinuousOptionsFlags()
    modes[5] = PSQ.GetTransformBuffMode()
    Float[] amounts = new Float[6]
    i = 0
    While i < 4
        amounts[i] = PSQ.GetTransformBuffRate(i)
        i += 1
    EndWhile
    amounts[4] = PSQ.GetTransformArmorPerRank()
    amounts[5] = PSQ.GetTransformArmorBonus()
    If !PSQPanel50.Transform(ticket, PSQ, labels, amounts, modes) && PSQPanel47.Valid(ticket)
        Panel47_OnPageReset(ticket)
    EndIf
EndFunction

Function Panel50_Drain(Int ticket)
    If !PSQPanel50.Drain(ticket, PSQ) && PSQPanel47.Valid(ticket)
        Panel48_OnPageReset(ticket)
    EndIf
EndFunction

Function Panel50_Thralls(Int ticket)
    If !PSQPanel47.Valid(ticket)
        Return
    EndIf
    Int detailSlot = ThrallSkillDetailSlot
    If detailSlot >= 0
        Actor selected = PSQ.GetSuccubusThrall(detailSlot)
        If selected
            String[] skills = PSQ.GetThrallSkillNames()
            String[] names = Utility.CreateStringArray(skills.Length)
            Int k = 0
            While k < skills.Length
                names[k] = PSQ.GetDrainedSkillName(skills[k])
                k += 1
            EndWhile
            If !PSQPanel50.Detail(ticket, detailSlot, selected, skills, names) && PSQPanel47.Valid(ticket)
                Panel48_DrawSuccubusThrallPage(ticket)
            EndIf
            Return
        EndIf
        ThrallSkillDetailSlot = -1
    EndIf
    PSQ.SyncManagedAbilities()
    Actor[] members = new Actor[4]
    String[] tattoo = new String[4]
    String[] eyes = new String[4]
    Float[] joined = new Float[4]
    Int[] settings = new Int[4]
    settings[0] = PSQ.GetSuccubusThrallCount()
    settings[1] = PSQ.GetSuccubusThrallCapacity()
    If settings[0] > 0
        settings[2] = PSQ.HasNiOverrideRuntime() as Int
        settings[3] = PSQ.CanUseSuccubusThrallEyes() as Int
    EndIf
    String[] tattooNames = GetSuccubusTattooNames()
    Int i = 0
    While i < 4
        Actor subject = PSQ.GetSuccubusThrall(i)
        members[i] = subject
        If subject
            Int choice = PSQ.GetSuccubusThrallTattooSelection(subject)
            tattoo[i] = "$PSQ_ThrallTattooChoose"
            If choice >= 1 && choice < tattooNames.Length
                tattoo[i] = tattooNames[choice]
            EndIf
            eyes[i] = PSQ.GetSuccubusEyeMaterialName(PSQ.GetSuccubusThrallEyeSelection(subject))
            joined[i] = StorageUtil.GetFloatValue(subject, "PSQ_ThrallJoinedDay", 0.0)
        EndIf
        i += 1
    EndWhile
    If !PSQPanel50.Thralls(ticket, PSQ, members, tattoo, eyes, joined, settings) && PSQPanel47.Valid(ticket)
        Panel48_DrawSuccubusThrallPage(ticket)
    EndIf
EndFunction
