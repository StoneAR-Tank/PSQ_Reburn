ScriptName PSQDXUBE hidden

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Bool Function HasOutfits() Global
  Return Game.GetModByName("PSQ UBE Outfits.esp") != 255 || Game.GetLightModByName("PSQ UBE Outfits.esp") != 65535 ; #DEBUG_LINE_NO:4
EndFunction

Armor Function GetRawPart(Int Part) Global
  If Part < 0 || Part > 5 || !pSQDXUBE.HasOutfits() || Game.GetModByName("DX Succubus Armor.esp") == 255 && Game.GetLightModByName("DX Succubus Armor.esp") == 65535 ; #DEBUG_LINE_NO:8
    Return None ; #DEBUG_LINE_NO:9
  EndIf
  Return Game.GetFormFromFile(2272 + Part, "PSQ UBE Outfits.esp") as Armor ; #DEBUG_LINE_NO:11
EndFunction

Armor Function GetConvertedPart(Int Selection, Int Part) Global
  If Part < 0 || Part > 5 ; #DEBUG_LINE_NO:15
    Return None ; #DEBUG_LINE_NO:16
  EndIf
  If Selection == 2 && !pSQDXUBE.HasHelenaSource() ; #DEBUG_LINE_NO:18
    Return None ; #DEBUG_LINE_NO:19
  EndIf
  If Selection == 1 ; #DEBUG_LINE_NO:21
    Return pSQDXUBE.GetRawPart(Part) ; #DEBUG_LINE_NO:22
  EndIf
  If !pSQDXUBE.HasOutfits() ; #DEBUG_LINE_NO:24
    Return None ; #DEBUG_LINE_NO:25
  EndIf
  If Selection >= 2 && Selection <= 8 ; #DEBUG_LINE_NO:27
    Return Game.GetFormFromFile(2304 + (Selection - 2) * 6 + Part, "PSQ UBE Outfits.esp") as Armor ; #DEBUG_LINE_NO:28
  ElseIf Selection == 100 && Part != 3 && Part != 5 ; #DEBUG_LINE_NO:29
    Return Game.GetFormFromFile(2368 + Part, "PSQ UBE Outfits.esp") as Armor ; #DEBUG_LINE_NO:30
  EndIf
  Return None ; #DEBUG_LINE_NO:32
EndFunction

Armor Function GetOriginalPart(Int Selection, Int Part) Global
  If Part < 0 || Part > 5 ; #DEBUG_LINE_NO:33
    Return None ; #DEBUG_LINE_NO:34
  EndIf
  If Selection >= 1 && Selection <= 8 ; #DEBUG_LINE_NO:36
    Return Game.GetFormFromFile(40835 + (Selection - 1) * 12 + Part * 2, "PSQ PlayerSuccubusQuest.esm") as Armor ; #DEBUG_LINE_NO:37
  ElseIf Selection == 100 && Part != 3 && Part != 5 ; #DEBUG_LINE_NO:38
    Return Game.GetFormFromFile(45056 + Part, "PSQ PlayerSuccubusQuest.esm") as Armor ; #DEBUG_LINE_NO:39
  EndIf
  Return None ; #DEBUG_LINE_NO:41
EndFunction

Armor Function GetOutfitPart(Actor Target, Int Selection, Int Part) Global
  If Target == None ; #DEBUG_LINE_NO:45
    Return None ; #DEBUG_LINE_NO:46
  EndIf
  If pSQRaceCompatibility.IsUBEActor(Target) ; #DEBUG_LINE_NO:48
    Return pSQDXUBE.GetConvertedPart(Selection, Part) ; #DEBUG_LINE_NO:49
  EndIf
  Return pSQDXUBE.GetOriginalPart(Selection, Part) ; #DEBUG_LINE_NO:51
EndFunction

Armor Function GetPart(Actor Target, Int Part) Global
  If Target == None || !pSQRaceCompatibility.IsUBEActor(Target) ; #DEBUG_LINE_NO:55
    Return None ; #DEBUG_LINE_NO:56
  EndIf
  Return pSQDXUBE.GetRawPart(Part) ; #DEBUG_LINE_NO:58
EndFunction

Int Function GetItemPart(Armor Item) Global
  If Item == None ; #DEBUG_LINE_NO:62
    Return -1 ; #DEBUG_LINE_NO:63
  EndIf
  Int ID = pSQDXUBE.GetLocalFormID(Item) ; #DEBUG_LINE_NO:65
  Return pSQDXUBE.GetVerifiedPartForID(Item, ID) ; #DEBUG_LINE_NO:66
EndFunction

Int Function GetItemSelection(Armor Item) Global
  Int ID = pSQDXUBE.GetLocalFormID(Item) ; #DEBUG_LINE_NO:70
  If pSQDXUBE.GetVerifiedPartForID(Item, ID) < 0 ; #DEBUG_LINE_NO:71
    Return 0 ; #DEBUG_LINE_NO:72
  EndIf
  Return pSQDXUBE.GetSelectionForVerifiedID(ID) ; #DEBUG_LINE_NO:74
EndFunction

Armor Function ResolvePart(Actor Target, Armor Item, Int Part) Global
  If Target == None || Item == None || Part < 0 || Part > 5 ; #DEBUG_LINE_NO:92
    Return None ; #DEBUG_LINE_NO:93
  EndIf
  Int ID = pSQDXUBE.GetLocalFormID(Item) ; #DEBUG_LINE_NO:95
  Int FoundPart = pSQDXUBE.GetVerifiedPartForID(Item, ID) ; #DEBUG_LINE_NO:96
  If FoundPart >= 0 && FoundPart != Part ; #DEBUG_LINE_NO:97
    Return None ; #DEBUG_LINE_NO:98
  EndIf
  If FoundPart >= 0 && pSQDXUBE.GetSelectionForVerifiedID(ID) == 2 && !pSQDXUBE.HasHelenaSource() ; #DEBUG_LINE_NO:100
    Return None ; #DEBUG_LINE_NO:101
  EndIf
  Bool WantUBE = pSQRaceCompatibility.IsUBEActor(Target) ; #DEBUG_LINE_NO:103
  If FoundPart < 0 ; #DEBUG_LINE_NO:104
    If WantUBE ; #DEBUG_LINE_NO:105
      Return None ; #DEBUG_LINE_NO:106
    EndIf
    Return Item ; #DEBUG_LINE_NO:108
  EndIf
  Bool AlreadyUBE = ID >= 2080 && ID <= 2372 ; #DEBUG_LINE_NO:112
  If WantUBE == AlreadyUBE ; #DEBUG_LINE_NO:113
    Return Item ; #DEBUG_LINE_NO:114
  EndIf
  Int Selection = pSQDXUBE.GetSelectionForVerifiedID(ID) ; #DEBUG_LINE_NO:116
  If WantUBE ; #DEBUG_LINE_NO:117
    Return pSQDXUBE.GetConvertedPart(Selection, Part) ; #DEBUG_LINE_NO:118
  EndIf
  Return pSQDXUBE.GetOriginalPart(Selection, Part) ; #DEBUG_LINE_NO:120
EndFunction

Int Function GetLocalFormID(Armor Item) Global
  If Item == None ; #DEBUG_LINE_NO:115
    Return -1 ; #DEBUG_LINE_NO:116
  EndIf
  Int ID = Item.GetFormID() ; #DEBUG_LINE_NO:118
  If Math.LogicalAnd(Math.RightShift(ID, 24), 255) == 254 ; #DEBUG_LINE_NO:119
    Return Math.LogicalAnd(ID, 4095) ; #DEBUG_LINE_NO:120
  EndIf
  Return Math.LogicalAnd(ID, 16777215) ; #DEBUG_LINE_NO:122
EndFunction

Bool Function SupportsItem(Actor Target, Armor Item) Global
  If Target == None || Item == None || !pSQRaceCompatibility.IsUBEActor(Target) ; #DEBUG_LINE_NO:118
    Return False ; #DEBUG_LINE_NO:119
  EndIf
  Int ID = pSQDXUBE.GetLocalFormID(Item) ; #DEBUG_LINE_NO:121
  Return ID >= 2080 && ID <= 2372 && pSQDXUBE.GetVerifiedPartForID(Item, ID) >= 0 ; #DEBUG_LINE_NO:122
EndFunction

Int Function GetVerifiedPartForID(Armor Item, Int ID) Global
  If Item == None ; #DEBUG_LINE_NO:134
    Return -1 ; #DEBUG_LINE_NO:135
  EndIf
  Int Part = -1 ; #DEBUG_LINE_NO:137
  Int Selection = 0 ; #DEBUG_LINE_NO:138
  If ID >= 40835 && ID <= 40929 && (ID - 40835) % 2 == 0 ; #DEBUG_LINE_NO:139
    Part = (ID - 40835) % 12 / 2 ; #DEBUG_LINE_NO:140
    Selection = (ID - 40835) / 12 + 1 ; #DEBUG_LINE_NO:141
    If Item == pSQDXUBE.GetOriginalPart(Selection, Part) ; #DEBUG_LINE_NO:142
      Return Part ; #DEBUG_LINE_NO:143
    EndIf
  ElseIf ID >= 45056 && ID <= 45060 ; #DEBUG_LINE_NO:145
    Part = ID - 45056 ; #DEBUG_LINE_NO:146
    If Item == pSQDXUBE.GetOriginalPart(100, Part) ; #DEBUG_LINE_NO:147
      Return Part ; #DEBUG_LINE_NO:148
    EndIf
  ElseIf ID >= 2272 && ID <= 2277 ; #DEBUG_LINE_NO:150
    Part = ID - 2272 ; #DEBUG_LINE_NO:151
    If Item == pSQDXUBE.GetRawPart(Part) ; #DEBUG_LINE_NO:152
      Return Part ; #DEBUG_LINE_NO:153
    EndIf
  ElseIf ID >= 2304 && ID <= 2345 ; #DEBUG_LINE_NO:155
    Part = (ID - 2304) % 6 ; #DEBUG_LINE_NO:156
    Selection = (ID - 2304) / 6 + 2 ; #DEBUG_LINE_NO:157
    If Item == pSQDXUBE.GetConvertedPart(Selection, Part) ; #DEBUG_LINE_NO:158
      Return Part ; #DEBUG_LINE_NO:159
    EndIf
  ElseIf ID >= 2368 && ID <= 2372 ; #DEBUG_LINE_NO:161
    Part = ID - 2368 ; #DEBUG_LINE_NO:162
    If Item == pSQDXUBE.GetConvertedPart(100, Part) ; #DEBUG_LINE_NO:163
      Return Part ; #DEBUG_LINE_NO:164
    EndIf
  EndIf
  Return -1 ; #DEBUG_LINE_NO:167
EndFunction

Int Function GetSelectionForVerifiedID(Int ID) Global
  If ID >= 40835 && ID <= 40929 ; #DEBUG_LINE_NO:171
    Return (ID - 40835) / 12 + 1 ; #DEBUG_LINE_NO:172
  ElseIf ID >= 2304 && ID <= 2345 ; #DEBUG_LINE_NO:173
    Return (ID - 2304) / 6 + 2 ; #DEBUG_LINE_NO:174
  ElseIf ID >= 2272 && ID <= 2277 ; #DEBUG_LINE_NO:175
    Return 1 ; #DEBUG_LINE_NO:176
  EndIf
  Return 100 ; #DEBUG_LINE_NO:178
EndFunction

Bool Function HasHelenaSource() Global
  Return Game.GetModByName("Helena Succubus [SE].esp") != 255 || Game.GetLightModByName("Helena Succubus [SE].esp") != 65535 ; #DEBUG_LINE_NO:182
EndFunction
