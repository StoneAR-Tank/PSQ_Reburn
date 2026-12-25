Scriptname OBodyNative Hidden
; Compiler declarations only. Never ship a replacement for the provider.
String[] Function GetAllPossiblePresets(actor a_actor) Global Native
Function ResetActorOBodyMorphs(Actor a_actor) Global Native
Function ReapplyActorOBodyMorphs(Actor a_actor) Global Native
String Function GetPresetAssignedToActor(Actor a_actor) Global Native
Bool Function AssignPresetToActor(Actor a_actor, String a_presetName, Bool a_forceImmediateApplicationOfMorphs = True, Bool a_doNotApplyMorphs = False) Global Native
