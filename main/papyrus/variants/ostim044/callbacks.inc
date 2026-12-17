Function PSQOrgasm35(form FormRef, Int TID)
  If SKSE.GetPluginVersion("PSQ Appearance") < 16777251
    Self.PSQOrgasmCompat34(FormRef,TID)
    Return
  EndIf
  Int[] i35 = new Int[7]
  Float[] f35 = new Float[1]
  Int[] b35 = new Int[2]
  Int Action35 = 0
  i35[0] = TID
  String CallbackKey
  String Temp35_temp1
  form Temp35_temp2
  i35[4] = PSQLoadEpoch
  i35[5] = PSQSexSceneEpoch
  i35[6] = FastModeCallbackGeneration
  While True
    Action35 = PSQAppearance.PSQOrgasmStep35(Self, Action35, i35, f35, b35, None)
    If Action35 <= 0
      Return
    EndIf
    If Action35 < 11
      If Action35 == 1
        b35[0] = (self.IsFastModeClosingScene(i35[0])) as Int
      ElseIf Action35 == 7
        Temp35_temp1 = self.GetFastModeCallbackKey(i35[0], i35[2], i35[1])
      ElseIf Action35 == 10
        CallbackKey = Temp35_temp1
        Temp35_temp2 = self as form
        i35[3] = storageUtil.AdjustIntValue(Temp35_temp2, CallbackKey, 1)
      Else
        Return
      EndIf
    Else
      If Action35 == 11
        b35[0] = (self.IsFastModeClosingScene(i35[0])) as Int
      ElseIf Action35 == 22
        self.PSQOrgasmCore(FormRef, i35[0])
      ElseIf Action35 == 24
        self.ReleaseFastModeCallback(CallbackKey, i35[2], i35[1])
      ElseIf Action35 == 32
        self.TryEndExhaustedFastScene(i35[0], FastModeSceneSerial, i35[1])
      Else
        Return
      EndIf
    EndIf
  EndWhile
EndFunction
Function PSQOrgasmCompat34(Form FormRef, Int TID)
  if Self.IsFastModeClosingScene(TID)
    return
  endif
  Int Epoch = PSQSexSceneEpoch
  Int Generation = FastModeCallbackGeneration
  String CallbackKey = Self.GetFastModeCallbackKey(TID, Generation, Epoch)
  StorageUtil.AdjustIntValue(Self as Form, CallbackKey, 1)
  ; Recheck after acquiring the count: closing may have started after entry.
  if !Self.IsFastModeClosingScene(TID) && Epoch == PSQSexSceneEpoch && Generation == FastModeCallbackGeneration
    Self.PSQOrgasmCore(FormRef, TID)
  endif
  Self.ReleaseFastModeCallback(CallbackKey, Generation, Epoch)
  if Epoch == PSQSexSceneEpoch && Generation == FastModeCallbackGeneration
    if FastMode
      Self.TryEndExhaustedFastScene(TID, FastModeSceneSerial, Epoch)
    endif
  endif
EndFunction
Function PSQOrgasmSeparate35(form FormRef, Int TID)
  If SKSE.GetPluginVersion("PSQ Appearance") < 16777251
    Self.PSQOrgasmSeparateCompat34(FormRef,TID)
    Return
  EndIf
  Int[] i35 = new Int[7]
  Float[] f35 = new Float[1]
  Int[] b35 = new Int[2]
  Int Action35 = 0
  i35[0] = TID
  String CallbackKey
  String Temp35_temp1
  form Temp35_temp2
  i35[4] = PSQLoadEpoch
  i35[5] = PSQSexSceneEpoch
  i35[6] = FastModeCallbackGeneration
  While True
    Action35 = PSQAppearance.PSQOrgasmSeparateStep35(Self, Action35, i35, f35, b35, None)
    If Action35 <= 0
      Return
    EndIf
    If Action35 < 11
      If Action35 == 1
        b35[0] = (self.IsFastModeClosingScene(i35[0])) as Int
      ElseIf Action35 == 7
        Temp35_temp1 = self.GetFastModeCallbackKey(i35[0], i35[2], i35[1])
      ElseIf Action35 == 10
        CallbackKey = Temp35_temp1
        Temp35_temp2 = self as form
        i35[3] = storageUtil.AdjustIntValue(Temp35_temp2, CallbackKey, 1)
      Else
        Return
      EndIf
    Else
      If Action35 == 11
        b35[0] = (self.IsFastModeClosingScene(i35[0])) as Int
      ElseIf Action35 == 22
        self.PSQOrgasmSeparateCore(FormRef, i35[0])
      ElseIf Action35 == 24
        self.ReleaseFastModeCallback(CallbackKey, i35[2], i35[1])
      ElseIf Action35 == 32
        self.TryEndExhaustedFastScene(i35[0], FastModeSceneSerial, i35[1])
      Else
        Return
      EndIf
    EndIf
  EndWhile
EndFunction
Function PSQOrgasmSeparateCompat34(Form FormRef, Int TID)
  if Self.IsFastModeClosingScene(TID)
    return
  endif
  Int Epoch = PSQSexSceneEpoch
  Int Generation = FastModeCallbackGeneration
  String CallbackKey = Self.GetFastModeCallbackKey(TID, Generation, Epoch)
  StorageUtil.AdjustIntValue(Self as Form, CallbackKey, 1)
  ; Recheck after acquiring the count: closing may have started after entry.
  if !Self.IsFastModeClosingScene(TID) && Epoch == PSQSexSceneEpoch && Generation == FastModeCallbackGeneration
    Self.PSQOrgasmSeparateCore(FormRef, TID)
  endif
  Self.ReleaseFastModeCallback(CallbackKey, Generation, Epoch)
  if Epoch == PSQSexSceneEpoch && Generation == FastModeCallbackGeneration
    if FastMode
      Self.TryEndExhaustedFastScene(TID, FastModeSceneSerial, Epoch)
    endif
  endif
EndFunction
