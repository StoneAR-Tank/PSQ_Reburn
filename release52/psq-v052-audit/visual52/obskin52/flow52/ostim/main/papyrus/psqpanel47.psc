Scriptname PSQPanel47 Hidden Native
Bool Function Valid(Int ticket) Global Native
String Function Key(Int ticket) Global Native
Bool Function Message(Int ticket, String message) Global Native
Function Info(Int ticket, String message) Global Native
Function TextRow(Int ticket, String key, String label, String value, Int flags, String kind) Global Native
Function SliderRow(Int ticket, String key, String label, Float value, String format, Int flags) Global Native
Function ToggleRow(Int ticket, String key, String label, Bool value, Int flags) Global Native
Function ColorRow(Int ticket, String key, String label, Int value, Int flags) Global Native
Function Choices(Int ticket, String[] values) Global Native
Function DialogInt(Int ticket, String field, Int value) Global Native
Function DialogFloat(Int ticket, String field, Float value) Global Native
Function Range(Int ticket, Float low, Float high) Global Native

Function Member(Int ticket, Int slot, Actor subject) Global Native
Int Function ExpectedSlot(Int ticket) Global Native
Bool Function Matches(Int ticket, Actor subject) Global Native
