; G-013 source overlay: merge these functions into the named script.
Function DrawTransformCompatibility()
  Self.AddHeaderOption("$PSQ_CompatTransform", 0)
  Self.CompatibilityRow("$PSQ_CompatHairBDOR", Self.CompatibilityPluginLoaded("[Dint999] BDOr_Hairstyles.esp"))
  Int HairCount = 0
  Int i = 1
  While i <= 4
    If PSQ.GetTransformHairChoice(i, -1, False) != None
      HairCount += 1
    EndIf
    i += 1
  EndWhile
  Self.AddTextOption("$PSQ_CompatHairCount", HairCount as String + "/4", 1)
  Self.CompatibilityRow("$PSQ_CompatEyesTullius", Self.CompatibilityPluginLoaded("Tullius Eyes.esp"))
  Bool PapyrusReady = skse.GetPluginVersion("papyrusutil plugin") >= 0 || skse.GetPluginVersion("PapyrusUtil") >= 0
  Int BodyCount = 0
  String BuildBase = "$PSQ_CompatMissing"
  Bool BodyTRI = False
  Bool BodySlidePresent = False
  If PapyrusReady
    BodyCount = PSQ.GetTransformBodyPresetCount(-1, False)
    BuildBase = PSQ.GetBodyChangeStatusName()
    BodyTRI = PSQAppearance.HasGameResource("Data/meshes/actors/character/character assets/femalebody.tri")
    BodySlidePresent = miscutil.FileExists("Data/CalienteTools/BodySlide/BodySlide.exe") || miscutil.FileExists("Data/CalienteTools/BodySlide/BodySlide x64.exe")
  EndIf
  Self.AddTextOptionST("TulliusEyeMaterialsCheck", "$PSQ_CompatEyeCount", "$PSQ_CompatEyeCheck", (!PapyrusReady) as Int)
  Self.CompatibilityRow("$PSQ_CompatBodyRuntime", PSQ.HasBodyChangeNGAPI())
  Self.CompatibilityRow("$PSQ_CompatBodySlide", BodySlidePresent)
  Self.CompatibilityRow("$PSQ_CompatPresetIndex", PSQ.HasBodyChangeNGAPI() && BodyCount > 0)
  Self.AddTextOption("$PSQ_CompatBodyCount", BodyCount as String, 1)
  Self.AddTextOption("$PSQ_CompatBuildBase", BuildBase, 1)
  Self.CompatibilityRow("$PSQ_CompatBodyTRI", BodyTRI)
  Self.AddTextOptionST("SelectedOutfitTRI", "$PSQ_CompatOutfitTRI", "$PSQ_CompatCheckTRI", (!PapyrusReady) as Int)
  Self.CompatibilityRow("$PSQ_CompatTattooRuntime", PSQ.HasNiOverrideRuntime())
  Self.AddTextOptionST("TransformCompatibilityInfo", "$PSQ_CompatTransformNotes", "$PSQ_CompatManual", 0)
EndFunction

State selectedoutfittri
  Function OnSelectST()
    Armor[] Parts = new Armor[3]
    Int Capacity = 0
    Int i = 0
    While i < Parts.Length
      If PSQ.IsTransformPartSelected(i)
        Parts[i] = PSQ.GetTransformPartArmor(i)
        If Parts[i]
          Capacity += Parts[i].GetNumArmorAddons()
        EndIf
      EndIf
      i += 1
    EndWhile
    Int Total = 0
    Int Found = 0
    If Capacity > 0
      String[] Paths = Utility.CreateStringArray(Capacity, "")
      i = 0
      While i < Parts.Length
        If Parts[i]
          Int j = Parts[i].GetNumArmorAddons()
          While j > 0
            j -= 1
            ArmorAddon Addon = Parts[i].GetNthArmorAddon(j)
            If Addon
              String Model = Addon.GetModelPath(False, True)
              Int Suffix = StringUtil.GetLength(Model) - 6
              If Suffix > 0 && (StringUtil.Substring(Model, Suffix) == "_1.nif" || StringUtil.Substring(Model, Suffix) == "_0.nif")
                String TRI = StringUtil.Substring(Model, 0, Suffix) + ".tri"
                If Paths.Find(TRI) == -1
                  Paths[Total] = TRI
                  Total += 1
                  If PSQAppearance.HasGameResource("Data/meshes/" + TRI)
                    Found += 1
                  EndIf
                EndIf
              EndIf
            EndIf
          EndWhile
        EndIf
        i += 1
      EndWhile
    EndIf
    If Total > 0
      Self.SetTextOptionValueST(Found as String + "/" + Total as String, False, "")
    Else
      Self.SetTextOptionValueST("$PSQ_CompatNoSelectedMesh", False, "")
    EndIf
  EndFunction
EndState