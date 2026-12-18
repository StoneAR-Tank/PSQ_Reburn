Scriptname PlayerSuccubusMenu extends Quest
playersuccubusquestscript Property PSQ Auto
Function Panel50_Transform(int ticket)

EndFunction
Function Panel51_Transform(Int ticket)
    If !PSQPanel47.Valid(ticket)
        Return
    EndIf
    Bool skinAvailable = PSQ.HasBCNGSkinAPI()
    String skinID = StorageUtil.GetStringValue(PSQ, "PSQ_BCNGTransformSkin", "")
    String skinLabel = "保留当前皮肤"
    If skinID != ""
        skinLabel = ""
        If skinAvailable
            skinLabel = BCNGPSQBridge.GetSkinName(skinID)
        EndIf
        If skinLabel == ""
            skinLabel = "已选皮肤暂不可用"
        EndIf
    EndIf
    Bool hideAccessories = StorageUtil.GetIntValue(PSQ, "PSQ_HideOriginalAccessories", 1) == 1
    String awuLabel = ""
    If PSQ.HenshinWings
        Int wingID = PSQ.AWUWingID
        If wingID > 0
            awuLabel = PSQ.GetAWUWingName(wingID)
        EndIf
    EndIf
    String eyeLabel = ""
    If PSQ.HenshinEyes
        Int eyeIndex = PSQ.SuccubusEyeMaterialSelection - 1
        If eyeIndex >= 0 && eyeIndex < JsonUtil.StringListCount("PSQ/EyeMaterials", "displaynames")
            eyeLabel = JsonUtil.StringListGet("PSQ/EyeMaterials", "displaynames", eyeIndex)
        EndIf
    EndIf
    If PSQPanel47.Valid(ticket)
        If !PSQPanel51.Transform(ticket, PSQ, skinLabel, skinAvailable, hideAccessories, awuLabel, eyeLabel) && PSQPanel47.Valid(ticket)
            Panel50_Transform(ticket)
        EndIf
    EndIf
EndFunction
