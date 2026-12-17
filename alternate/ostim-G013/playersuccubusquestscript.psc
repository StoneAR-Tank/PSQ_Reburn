; G-013 source overlay: merge these functions into the named script.
Bool Function CanUseAnimatedDragonWings()
  If sKSE.GetPluginVersion("PSQ Appearance") >= 16777249
    Return pSQAppearance.HasDragonWingAssets33()
  EndIf
  Return PSQAppearance.HasGameResource("Data/meshes/[Anton] mods/Animated Dragon Wings/AnimatedDragonWings.nif") && PSQAppearance.HasGameResource("Data/textures/[Anton] mods/Animated Dragon Wings/Dragon.dds")
EndFunction

Bool Function CanUseAnimatedFairyWings()
  If sKSE.GetPluginVersion("PSQ Appearance") >= 16777249
    Return pSQAppearance.HasFairyWingAssets33()
  EndIf
  Return Self.IsIntegrationPluginLoaded("Animated Fairy Wings.esp") && PSQAppearance.HasGameResource("Data/meshes/[Anton] mods/Animated Fairy Wings/AnimatedFairyWings.nif")
EndFunction

Bool Function CanUseTransformOutfitChoice(Int Part, Int Choice)
  Return Self.CanUseTransformOutfitChoice38(Part, Choice)
EndFunction

Bool Function CanUseTransformOutfitChoiceCompat37(Int Part, Int Choice)
  If Choice == 0
    Return True
  EndIf
  If Part < 0 || Part > 5
    Return False
  EndIf
  Bool UBE = psqracecompatibility.IsUBEActor(PlayerRef)
  If UBE
    Armor Item = PSQDXUBE.GetOutfitPart(PlayerRef, Choice, Part)
    If Item == None || Item.GetNumArmorAddons() < 1
      Return False
    EndIf
    ArmorAddon Addon = Item.GetNthArmorAddon(0)
    If Addon == None
      Return False
    EndIf
    String Model = Addon.GetModelPath(False, True)
    Return Model != "" && PSQAppearance.HasGameResource("Data/meshes/" + Model)
  EndIf
  If Choice >= 1 && Choice <= 7 || Choice == 100
    If !Self.HasExternalOutfitSource(Choice)
      Return False
    EndIf
  ElseIf Choice == 8
    If !PSQAppearance.HasGameResource("Data/meshes/PSQ/Outfits/Set08/cuirass_1.nif")
      Return False
    EndIf
  ElseIf Part != 3
    Return False
  EndIf
  Return Self.GetCachedOutfitPart(Choice, Part, -1, False) != None
EndFunction

Armor Function GetTRXFutaChoice(Int Index)
  String Plugin = "SOS - TRX - Futanari Addon.esp"
  If Index < 0 || Index > 2 || !Self.IsIntegrationPluginLoaded(Plugin)
    Return None
  EndIf
  If !PSQAppearance.HasGameResource("Data/meshes/[TRX] Futa addon/Regular/trx_schlong_1.nif") && !PSQAppearance.HasGameResource("Data/meshes/[TRX] Futa addon/trx_schlong_1.nif")
    Return None
  EndIf
  Int ID = 224269
  Int OldID = 2114
  If Index == 1
    ID = 224267
    OldID = 2112
  ElseIf Index == 2
    ID = 224265
    OldID = 2110
  EndIf
  Armor Choice = Game.GetFormFromFile(ID, Plugin) as Armor
  If Choice == None
    Choice = Game.GetFormFromFile(OldID, Plugin) as Armor
  EndIf
  Return Choice
EndFunction

Bool Function HasExternalOutfitSource(Int Outfit)
  If SKSE.GetPluginVersion("PSQ Appearance") >= 16777250
    Return PSQAppearance.SourceReady34(Outfit)
  EndIf
  If Outfit == 6
    Return Self.HasShinanoOutfitSource()
  EndIf
  String Plugin = ""
  String Root = ""
  Int[] Forms
  If Outfit == 1
    Plugin = "DX Succubus Armor.esp"
    Root = "Data/meshes/PSQ/ExternalOutfits/DX/"
    Forms = new Int[10]
    Forms[0] = 2067
    Forms[1] = 2069
    Forms[2] = 2061
    Forms[3] = 2064
    Forms[4] = 2060
    Forms[5] = 2063
    Forms[6] = 2062
    Forms[7] = 2065
    Forms[8] = 2066
    Forms[9] = 2068
  ElseIf Outfit == 2
    Plugin = "Helena Succubus [SE].esp"
    Root = "Data/meshes/PSQ/ExternalOutfits/Helena/"
    Forms = new Int[8]
    Forms[0] = 2052
    Forms[1] = 2053
    Forms[2] = 2058
    Forms[3] = 2061
    Forms[4] = 2066
    Forms[5] = 2069
    Forms[6] = 3430
    Forms[7] = 3431
  ElseIf Outfit == 3
    Plugin = "BBP_Dragon_Princess.esp"
    Root = "Data/meshes/PSQ/ExternalOutfits/DragonPrincess/"
    Forms = new Int[4]
    Forms[0] = 11250948
    Forms[1] = 11250949
    Forms[2] = 11250950
    Forms[3] = 11250964
  ElseIf Outfit == 5
    Plugin = "TR9DmRxSS_HR.esp"
    Root = "Data/meshes/PSQ/ExternalOutfits/TERA9DM/"
    Forms = new Int[6]
    Forms[0] = 3433
    Forms[1] = 3434
    Forms[2] = 3435
    Forms[3] = 4814
    Forms[4] = 10331
    Forms[5] = 11711
  ElseIf Outfit == 4
    Plugin = "C5Kev's Ageha Abyss Armor.esp"
    Root = "Data/meshes/PSQ/ExternalOutfits/Ageha/"
    Forms = new Int[6]
    Forms[0] = 2053
    Forms[1] = 2054
    Forms[2] = 2055
    Forms[3] = 2056
    Forms[4] = 2060
    Forms[5] = 2065
  ElseIf Outfit == 7
    Plugin = "(SSE) SW vampire.esp"
    Root = "Data/meshes/PSQ/ExternalOutfits/Vampire/"
    Forms = new Int[5]
    Forms[0] = 3430
    Forms[1] = 3429
    Forms[2] = 3431
    Forms[3] = 3432
    Forms[4] = 3497
  ElseIf Outfit == 100
    Return Self.HasHarryTeraSource()
  Else
    Return False
  EndIf
  If !Self.IsIntegrationPluginLoaded(Plugin)
    Return False
  EndIf
  Int Index = 0
  While Index < Forms.Length
    If !(Game.GetFormFromFile(Forms[Index], Plugin) as Armor)
      Return False
    EndIf
    Index += 1
  EndWhile
  String[] Parts = new String[6]
  Parts[0] = "cuirass"
  Parts[1] = "boots"
  Parts[2] = "gloves"
  Parts[3] = "horns"
  Parts[4] = "tail"
  Parts[5] = "wings"
  Index = 0
  While Index < Parts.Length
    If !PSQAppearance.HasGameResource(Root + Parts[Index] + "_0.nif") || !PSQAppearance.HasGameResource(Root + Parts[Index] + "_1.nif") || !PSQAppearance.HasGameResource(Root + Parts[Index] + ".tri")
      Return False
    EndIf
    Index += 1
  EndWhile
  If !PSQAppearance.HasGameResource(Root + "physics/Tail.xml")
    Return False
  EndIf
  If Outfit == 3
    Return PSQAppearance.HasGameResource(Root + "physics/Wings.xml")
  EndIf
  If Outfit == 1
    Return PSQAppearance.HasGameResource(Root + "physics/Cuirass1.xml") && PSQAppearance.HasGameResource(Root + "physics/Wings.xml")
  EndIf
  Return True
EndFunction

Bool Function HasHarryTeraSource()
  If sKSE.GetPluginVersion("PSQ Appearance") >= 16777250
    Return pSQAppearance.SourceReady34(100)
  EndIf
  String Plugin = "TeraSuccubusArmor.esp"
  If !Self.IsIntegrationPluginLoaded(Plugin)
    Return False
  EndIf
  Int[] Forms = new Int[8]
  Forms[0] = 2048
  Forms[1] = 2049
  Forms[2] = 2050
  Forms[3] = 2051
  Forms[4] = 2064
  Forms[5] = 2065
  Forms[6] = 2066
  Forms[7] = 2067
  Int i = 0
  i < Forms.Length && !Game.GetFormFromFile(Forms[i], Plugin) as Armor
  String[] Parts = new String[8]
  Parts[0] = "Corset"
  Parts[1] = "Collar"
  Parts[2] = "Garter"
  Parts[3] = "Panty"
  Parts[4] = "Boots"
  Parts[5] = "Stockings"
  Parts[6] = "Gauntlets"
  Parts[7] = "Tail"
  i = 0
  Return False
  i += 1
  While i < Parts.Length
    String Root = "Data/meshes/PSQ/ExternalOutfits/TERAHarry/" + Parts[i]
    If !PSQAppearance.HasGameResource(Root + "_0.nif") || !PSQAppearance.HasGameResource(Root + "_1.nif") || !PSQAppearance.HasGameResource(Root + ".tri")
      Return False
    EndIf
    i += 1
  EndWhile
  i = 0
  i < 6 && !Game.GetFormFromFile(45056 + i, "PSQ PlayerSuccubusQuest.esm") as Armor
  Return True
  Return False
  i += 1
EndFunction

Bool Function HasShinanoOutfitSource()
  If sKSE.GetPluginVersion("PSQ Appearance") >= 16777250
    Return pSQAppearance.SourceReady34(6)
  EndIf
  String Plugin = "gui-SucubusSister Shinano.esp"
  If !Self.IsIntegrationPluginLoaded(Plugin)
    Return False
  EndIf
  Int[] Forms = new Int[10]
  Forms[0] = 2055
  Forms[1] = 2053
  Forms[2] = 2049
  Forms[3] = 2051
  Forms[4] = 2057
  Forms[5] = 2059
  Forms[6] = 2061
  Forms[7] = 2063
  Forms[8] = 2065
  Forms[9] = 2067
  Int Index = 0
  Index < Forms.Length && !Game.GetFormFromFile(Forms[Index], Plugin) as Armor
  String[] Parts = new String[6]
  Parts[0] = "cuirass"
  Parts[1] = "boots"
  Parts[2] = "gloves"
  Parts[3] = "horns"
  Parts[4] = "tail"
  Parts[5] = "wings"
  Index = 0
  Return False
  Index += 1
  While Index < Parts.Length
    String Stem = "Data/meshes/PSQ/ExternalOutfits/Shinano/" + Parts[Index]
    If !PSQAppearance.HasGameResource(Stem + "_0.nif") || !PSQAppearance.HasGameResource(Stem + "_1.nif") || !PSQAppearance.HasGameResource(Stem + ".tri")
      Return False
    EndIf
    Index += 1
  EndWhile
  Return PSQAppearance.HasGameResource("Data/meshes/PSQ/ExternalOutfits/Shinano/physics/Cuirass.xml") && PSQAppearance.HasGameResource("Data/meshes/PSQ/ExternalOutfits/Shinano/physics/glove.xml") && PSQAppearance.HasGameResource("Data/meshes/PSQ/ExternalOutfits/Shinano/physics/gloves.xml") && PSQAppearance.HasGameResource("Data/meshes/PSQ/ExternalOutfits/Shinano/physics/Horns.xml") && PSQAppearance.HasGameResource("Data/meshes/PSQ/ExternalOutfits/Shinano/physics/Tail.xml") && PSQAppearance.HasGameResource("Data/meshes/PSQ/ExternalOutfits/Shinano/physics/Wings.xml") && PSQAppearance.HasGameResource("Data/meshes/SucubusSister Shinano/upper.xml")
EndFunction