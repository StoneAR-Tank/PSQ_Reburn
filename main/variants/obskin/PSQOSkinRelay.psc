Scriptname PSQOSkinRelay Hidden

; PSQ v0.52 provider protocol. No quest, polling loop or event registration.
Int Function GetVersion() Global
    Return 4
EndFunction

Bool Function IsReady() Global
    Return SKSE.GetPluginVersion("OBody") >= 0x05030020 && SKSE.GetPluginVersion("OSkin") >= 0x01030000 && Game.GetModByName("OBody.esp") != 255
EndFunction

Bool Function PlayerOK(Actor Target) Global
    Return Target && Target == Game.GetPlayer() && IsReady()
EndFunction

String[] Function GetPresetIds(Actor Target) Global
    If PlayerOK(Target)
        Return OBodyNative.GetAllPossiblePresets(Target)
    EndIf
    Return None
EndFunction

String Function GetPresetName(String PresetId) Global
    Return PresetId
EndFunction

String Function FindPresetId(Actor Target, String PresetName) Global
    String[] names = GetPresetIds(Target)
    If PresetName != "" && names && names.Find(PresetName) >= 0
        Return PresetName
    EndIf
    Return ""
EndFunction

Int Function Ticket(Actor Target, Int result) Global
    Int id = StorageUtil.AdjustIntValue(Target,"PSQ_OB52_Ticket",1)
    StorageUtil.SetIntValue(Target,"PSQ_OB52_Result",result)
    Return id
EndFunction

Int Function GetRequestStatus(Actor Target, Int Request) Global
    If Request > 0 && PlayerOK(Target) && StorageUtil.GetIntValue(Target,"PSQ_OB52_Ticket",0) == Request
        Return StorageUtil.GetIntValue(Target,"PSQ_OB52_Result",-4)
    EndIf
    Return -4
EndFunction

Function ForgetBody(Actor Target) Global
    StorageUtil.UnsetStringValue(Target,"PSQ_OB52_Original")
    StorageUtil.UnsetStringValue(Target,"PSQ_OB52_Applied")
EndFunction

Int Function ApplyTemporaryPreset(Actor Target, String PresetId) Global
    If !PlayerOK(Target) || Target.IsDead() || FindPresetId(Target,PresetId) == ""
        Return -3
    EndIf
    String prior = OBodyNative.GetPresetAssignedToActor(Target)
    String last = StorageUtil.GetStringValue(Target,"PSQ_OB52_Applied","")
    If last != "" && prior != last
        ; An external assignment won. Do not overwrite it on a refresh.
        Return -4
    EndIf
    If last == ""
        StorageUtil.SetStringValue(Target,"PSQ_OB52_Original",prior)
    EndIf
    StorageUtil.SetStringValue(Target,"PSQ_OB52_Applied",PresetId)
    If prior != PresetId && !OBodyNative.AssignPresetToActor(Target,PresetId,True,False)
        If last == ""
            ForgetBody(Target)
        Else
            StorageUtil.SetStringValue(Target,"PSQ_OB52_Applied",last)
        EndIf
        Return -4
    EndIf
    If OBodyNative.GetPresetAssignedToActor(Target) != PresetId
        Return -4
    EndIf
    Return Ticket(Target,1)
EndFunction

Int Function ClearTemporaryPreset(Actor Target) Global
    If !PlayerOK(Target)
        Return -4
    EndIf
    String last = StorageUtil.GetStringValue(Target,"PSQ_OB52_Applied","")
    If last != "" && OBodyNative.GetPresetAssignedToActor(Target) == last
        String prior = StorageUtil.GetStringValue(Target,"PSQ_OB52_Original","")
        If prior != last
            If !OBodyNative.AssignPresetToActor(Target,prior,True,False)
                Return -4
            EndIf
            If OBodyNative.GetPresetAssignedToActor(Target) != prior
                Return -4
            EndIf
            If prior == ""
                OBodyNative.ResetActorOBodyMorphs(Target)
            EndIf
        EndIf
    EndIf
    ForgetBody(Target)
    Return Ticket(Target,2)
EndFunction

Int Function RequestEquipmentMorphRefresh(Actor Target) Global
    If PlayerOK(Target) && Target.Is3DLoaded() && OBodyNative.GetPresetAssignedToActor(Target) != ""
        OBodyNative.ReapplyActorOBodyMorphs(Target)
        Return StorageUtil.AdjustIntValue(Target,"PSQ_OB52_Equip",1)
    EndIf
    Return -1
EndFunction

Int Function GetEquipmentMorphRefreshStatus(Actor Target, Int Ticket) Global
    If Ticket > 0 && PlayerOK(Target) && StorageUtil.GetIntValue(Target,"PSQ_OB52_Equip",0) == Ticket
        Return 1
    EndIf
    Return -1
EndFunction

String[] Function GetSkinIds(Actor Target) Global
    If PlayerOK(Target) && OSkin.IsSkinnable(Target)
        Return OSkin.GetSkinsFor(Target)
    EndIf
    Return None
EndFunction

String Function GetSkinName(String ProfileId) Global
    Return ProfileId
EndFunction

String Function GetSkinSelectionId(Actor Target) Global
    If PlayerOK(Target)
        Return OSkin.GetSkin(Target)
    EndIf
    Return ""
EndFunction

Int Function GetSkinSelectionMode(Actor Target) Global
    If PlayerOK(Target) && OSkin.IsSkinPickedByHand(Target)
        Return 2
    EndIf
    Return 0
EndFunction

Int Function GetSkinApplicationState(Actor Target, String ProfileId) Global
    If ProfileId != "" && GetSkinSelectionMode(Target) == 2 && GetSkinSelectionId(Target) == ProfileId
        Return 1
    EndIf
    Return 0
EndFunction

Int Function RequestSkin(Actor Target, String ProfileId) Global
    String[] names = GetSkinIds(Target)
    If ProfileId == "" || !names || names.Find(ProfileId) < 0 || Target.IsDead()
        Return -1
    EndIf
    If OSkin.SetSkin(Target,ProfileId)
        StorageUtil.SetStringValue(Target,"PSQ_OS52_Applied",ProfileId)
        Return 1
    EndIf
    Return -1
EndFunction

Int Function RestoreSkinSelection(Actor Target, String ExpectedId, String OriginalId, Int OriginalMode) Global
    If !PlayerOK(Target) || !OSkin.IsSkinnable(Target)
        Return -1
    EndIf
    If ExpectedId == "" || StorageUtil.GetStringValue(Target,"PSQ_OS52_Applied","") != ExpectedId
        Return 2
    EndIf
    If !OSkin.IsSkinPickedByHand(Target) || OSkin.GetSkin(Target) != ExpectedId
        StorageUtil.UnsetStringValue(Target,"PSQ_OS52_Applied")
        Return 2
    EndIf
    If OriginalMode == 2
        If !OSkin.SetSkin(Target,OriginalId)
            Return -1
        EndIf
    ElseIf OriginalMode == 0
        OSkin.FollowRules(Target)
    Else
        Return -1
    EndIf
    StorageUtil.UnsetStringValue(Target,"PSQ_OS52_Applied")
    Return 1
EndFunction

String[] Function GetFutanariIds(actor Target) Global
    Return None
EndFunction

String Function GetFutanariName(String ProfileId) Global
    Return ""
EndFunction

String Function GetFutanariSelectionId(actor Target) Global
    Return ""
EndFunction

Int Function GetFutanariSelectionMode(actor Target) Global
    Return -1
EndFunction

Int Function RequestFutanariSkin(actor Target, String ProfileId) Global
    Return -1
EndFunction

Int Function RestoreFutanariSelection(actor Target, String ExpectedId, String OriginalId, Int OriginalMode) Global
    Return -1
EndFunction

; Revision expected by the existing appearance status and recovery checks.
Int Function ProviderRevision() Global
    If IsReady()
        Return 16973953
    EndIf
    Return -1
EndFunction
