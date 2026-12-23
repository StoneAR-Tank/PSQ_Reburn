ScriptName PSQRoseRuneDetector Extends PO3_RUNEDetectPlayerCasting

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Int Function PSQElement(Form item)
  If !item ; #DEBUG_LINE_NO:6
    Return -1 ; #DEBUG_LINE_NO:7
  EndIf
  Int id = Math.LogicalAnd(item.GetFormID(), 16777215) ; #DEBUG_LINE_NO:9
  If (id < 3725 || id > 3735) && id != 46848 ; #DEBUG_LINE_NO:10
    Return -1 ; #DEBUG_LINE_NO:11
  EndIf
  If Game.GetFormFromFile(id, "PSQ PlayerSuccubusQuest.esm") != item ; #DEBUG_LINE_NO:13
    Return -1 ; #DEBUG_LINE_NO:14
  EndIf
  If id == 46848 ; #DEBUG_LINE_NO:16
    Return 2 ; #DEBUG_LINE_NO:17
  EndIf
  Return (id - 3725) % 3 ; #DEBUG_LINE_NO:19
EndFunction

Int Function GetRuneType(Form akObject)
  Int element = Self.PSQElement(akObject) ; #DEBUG_LINE_NO:23
  If element >= 0 ; #DEBUG_LINE_NO:24
    Return element ; #DEBUG_LINE_NO:25
  EndIf
  Return Parent.GetRuneType(akObject) ; #DEBUG_LINE_NO:27
EndFunction

Int Function GetSpellType(Form akObject)
  If (akObject as Bool && Self.PSQElement(akObject) >= 0) && po3_RUNE_MasterSpellsToggle.GetValue() != 0.0 ; #DEBUG_LINE_NO:31
    Int id = Math.LogicalAnd(akObject.GetFormID(), 16777215) ; #DEBUG_LINE_NO:32
    If id == 3734 || id == 3735 || id == 46848 ; #DEBUG_LINE_NO:33
      Return 0 ; #DEBUG_LINE_NO:34
    EndIf
  EndIf
  Return Parent.GetSpellType(akObject) ; #DEBUG_LINE_NO:37
EndFunction

Spell Function CastSimpleRune(Spell NormSpell)
  Int slot = -1 ; #DEBUG_LINE_NO:41
  If NormSpell == po3_RUNE_FireLeft || NormSpell == po3_RUNE_FrostLeft || NormSpell == po3_RUNE_ShockLeft ; #DEBUG_LINE_NO:42
    slot = 0 ; #DEBUG_LINE_NO:43
  ElseIf NormSpell == po3_RUNE_FireRight || NormSpell == po3_RUNE_FrostRight || NormSpell == po3_RUNE_ShockRight ; #DEBUG_LINE_NO:44
    slot = 1 ; #DEBUG_LINE_NO:45
  ElseIf NormSpell == po3_RUNE_FireRitual || NormSpell == po3_RUNE_FrostRitual || NormSpell == po3_RUNE_ShockRitual ; #DEBUG_LINE_NO:46
    slot = 2 ; #DEBUG_LINE_NO:47
  EndIf
  If slot >= 0 ; #DEBUG_LINE_NO:49
    Int hand = slot ; #DEBUG_LINE_NO:50
    If slot == 2 ; #DEBUG_LINE_NO:51
      hand = 0 ; #DEBUG_LINE_NO:52
    EndIf
    Int element = Self.PSQElement(PlayerRef.GetEquippedObject(hand)) ; #DEBUG_LINE_NO:54
    Int expected = 0 ; #DEBUG_LINE_NO:55
    If NormSpell == po3_RUNE_FrostLeft || NormSpell == po3_RUNE_FrostRight || NormSpell == po3_RUNE_FrostRitual ; #DEBUG_LINE_NO:56
      expected = 1 ; #DEBUG_LINE_NO:57
    ElseIf NormSpell == po3_RUNE_ShockLeft || NormSpell == po3_RUNE_ShockRight || NormSpell == po3_RUNE_ShockRitual ; #DEBUG_LINE_NO:58
      expected = 2 ; #DEBUG_LINE_NO:59
    EndIf
    If element == expected ; #DEBUG_LINE_NO:61
      Spell pink = Game.GetFormFromFile(2064 + 3 * slot + element, "PSQ - Strange Runes.esp") as Spell ; #DEBUG_LINE_NO:62
      If pink as Bool ; #DEBUG_LINE_NO:63
        Return Parent.CastSimpleRune(pink) ; #DEBUG_LINE_NO:64
      EndIf
    EndIf
  EndIf
  Return Parent.CastSimpleRune(NormSpell) ; #DEBUG_LINE_NO:68
EndFunction

Function RemoveAllRunes()
  Parent.RemoveAllRunes() ; #DEBUG_LINE_NO:72
  pO3_SKSEFunctions.RemoveAddedSpells(PlayerRef, "PSQ - Strange Runes.esp", HandRuneTypes, False) ; #DEBUG_LINE_NO:73
EndFunction

Function RemoveAllRunesOnHand(Int handType)
  Parent.RemoveAllRunesOnHand(handType) ; #DEBUG_LINE_NO:77
  Keyword[] hand = new Keyword[1] ; #DEBUG_LINE_NO:78
  If handType == 0
    hand[0] = HandRuneTypes[0]
  Else
    hand[0] = HandRuneTypes[1]
  EndIf
  pO3_SKSEFunctions.RemoveAddedSpells(PlayerRef, "PSQ - Strange Runes.esp", hand, False) ; #DEBUG_LINE_NO:80
EndFunction
