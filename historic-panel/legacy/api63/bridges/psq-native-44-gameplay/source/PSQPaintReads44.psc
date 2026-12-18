Scriptname PSQPaintReads44 Hidden

Int Function Differences(ObjectReference target, Bool female, String node, String texture, Int tint, Float opacity, Int glow, Float intensity) Global
  If NiOverride.GetNodeOverrideString(target, female, node, 9, 0) != texture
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
