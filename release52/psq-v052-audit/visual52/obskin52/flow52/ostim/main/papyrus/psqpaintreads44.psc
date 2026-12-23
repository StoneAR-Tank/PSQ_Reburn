Scriptname PSQPaintReads44 Hidden Native

Bool Function SameTexturePath46(String first, String second) Global Native

Bool Function MatchesTexture(String first, String second) Global
  Return first == second || SameTexturePath46(first, second)
EndFunction

; Read the player's existing receipt and the live provider in one VM request.
; A negative result asks C++ to run its original migration/slot search.
Int Function ConfirmPlayerSlot49(ObjectReference target, Bool female, String wanted) Global
  If target == None || wanted == "" || !NiOverride.HasOverlays(target)
    Return -1
  EndIf
  If StorageUtil.GetIntValue(target, "PSQ_DragonbornTattoo_Active", 0) == 1 || StorageUtil.GetIntValue(target, "PSQ_DefaultTattooActive", 0) == 1
    Return -1
  EndIf
  If StorageUtil.GetIntValue(target, "PSQ_PlayerTattoo_Active", 0) != 1 || (StorageUtil.GetIntValue(target, "PSQ_PlayerTattoo_Female", 0) == 1) != female
    Return -1
  EndIf
  String node = StorageUtil.GetStringValue(target, "PSQ_PlayerTattoo_Node", "")
  Int slot = StorageUtil.GetIntValue(target, "PSQ_PlayerTattoo_Slot", -1)
  If slot < 0 && node == "Body [Ovl0]"
    slot = 0
  EndIf
  If slot < 0 || slot >= NiOverride.GetNumBodyOverlays()
    Return -1
  EndIf
  If node != ("Body [Ovl" + slot + "]") || !MatchesTexture(StorageUtil.GetStringValue(target, "PSQ_PlayerTattoo_Texture", ""), wanted)
    Return -1
  EndIf
  If StorageUtil.GetStringValue(target, "PSQ_PlayerTattoo_PendingTexture", "") != "" || !MatchesTexture(NiOverride.GetNodeOverrideString(target, female, node, 9, 0), wanted)
    Return -1
  EndIf
  Return slot
EndFunction

; A short-lived model receipt is used only to skip a write-free pass.
; Verify the live overlay, including its rendered material, before returning.
Bool Function VisiblePlayerMatches49(ObjectReference target, Bool female, String node, Int slot, String texture, Int tint, Float opacity, Int glow, Float intensity) Global
  If !NiOverride.HasOverlays(target) || slot >= NiOverride.GetNumBodyOverlays()
    Return False
  EndIf
  If StorageUtil.GetIntValue(target, "PSQ_PlayerTattoo_Active", 0) != 1 || StorageUtil.GetStringValue(target, "PSQ_PlayerTattoo_Node", "") != node
    Return False
  EndIf
  String actual = NiOverride.GetNodePropertyString(target, False, node, 9, 0)
  If !MatchesTexture(actual, texture)
    Return False
  EndIf
  Return Differences(target, female, node, texture, tint, opacity, glow, intensity) == 0
EndFunction

Int Function Differences(ObjectReference target, Bool female, String node, String texture, Int tint, Float opacity, Int glow, Float intensity) Global
  If !MatchesTexture(NiOverride.GetNodeOverrideString(target, female, node, 9, 0), texture)
    Return -1
  EndIf
  Int mask = 0
  If NiOverride.GetNodeOverrideInt(target, female, node, 7, -1) != tint || !NiOverride.HasNodeOverride(target, female, node, 7, -1)
    mask += 1
  EndIf
  If NiOverride.GetNodeOverrideFloat(target, female, node, 8, -1) != opacity || !NiOverride.HasNodeOverride(target, female, node, 8, -1)
    mask += 2
  EndIf
  If NiOverride.GetNodeOverrideInt(target, female, node, 0, -1) != glow || !NiOverride.HasNodeOverride(target, female, node, 0, -1)
    mask += 4
  EndIf
  If NiOverride.GetNodeOverrideFloat(target, female, node, 1, -1) != intensity || !NiOverride.HasNodeOverride(target, female, node, 1, -1)
    mask += 8
  EndIf
  Return mask
EndFunction

Int Function BuiltinReceipts(Form owner) Global
  Int mask = 0
  If StorageUtil.GetIntValue(owner, "PSQ_BuiltinBody_Active", 0) == 1
    mask += 1
  EndIf
  If StorageUtil.GetIntValue(owner, "PSQ_BuiltinHands_Active", 0) == 1
    mask += 2
  EndIf
  If StorageUtil.GetIntValue(owner, "PSQ_BuiltinFeet_Active", 0) == 1
    mask += 4
  EndIf
  If StorageUtil.GetIntValue(owner, "PSQ_BuiltinFace_Active", 0) == 1
    mask += 8
  EndIf
  Return mask
EndFunction
