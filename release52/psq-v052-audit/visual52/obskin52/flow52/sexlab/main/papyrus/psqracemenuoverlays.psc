ScriptName PSQRaceMenuOverlays Extends RaceMenuBase

;-- Functions ---------------------------------------

; Skipped compiler generated GetState

; Skipped compiler generated GotoState

Function OnBodyPaintRequest()
  Self.AddBodyPaint("PSQ 身体纹身", "PSQ\\Overlays\\Body_0.dds") ; #DEBUG_LINE_NO:4
EndFunction

Function OnHandPaintRequest()
  Self.AddHandPaint("PSQ 手部纹身", "PSQ\\Overlays\\Hand_0.dds") ; #DEBUG_LINE_NO:8
EndFunction

Function OnFeetPaintRequest()
  Self.AddFeetPaint("PSQ 足部纹身", "PSQ\\Overlays\\Feet_0.dds") ; #DEBUG_LINE_NO:12
EndFunction

Function OnFacePaintRequest()
  Self.AddFacePaint("PSQ 面部纹身", "PSQ\\Overlays\\Face_0.dds") ; #DEBUG_LINE_NO:16
  Self.AddFacePaint("PSQ 随从魅魔面部纹身", "PSQ\\Overlays\\FollowerSuccubusFace_0.dds") ; #DEBUG_LINE_NO:17
EndFunction
