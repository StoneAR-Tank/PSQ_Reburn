Scriptname PlayerSuccubusQuestScript extends Quest
bool Function CanUseSuccubusThrallEyes()
Return False
EndFunction
string Function GetBCNGTransformSkinName()
Return ""
EndFunction
bool Function GetContinuousOptionEnabled(int Index)
Return False
EndFunction
string Function GetDrainedSkillName(string Skill)
Return ""
EndFunction
float Function GetEnergyRatio()
Return 0.0
EndFunction
bool Function GetOriginalEquipmentHideEnabled()
Return False
EndFunction
string Function GetSuccubusEyeMaterialName(int Index)
Return ""
EndFunction
actor Function GetSuccubusThrall(int Slot)
Return None
EndFunction
int Function GetSuccubusThrallCapacity()
Return 0
EndFunction
int Function GetSuccubusThrallCount()
Return 0
EndFunction
int Function GetSuccubusThrallEyeSelection(actor Target)
Return 0
EndFunction
int Function GetSuccubusThrallTattooSelection(actor Target)
Return 0
EndFunction
string[] Function GetThrallSkillNames()
Return None
EndFunction
float Function GetTransformArmorBonus()
Return 0.0
EndFunction
float Function GetTransformArmorPerRank()
Return 0.0
EndFunction
int Function GetTransformBuffMode()
Return 0
EndFunction
float Function GetTransformBuffRate(int EffectIndex)
Return 0.0
EndFunction
bool Function HasBCNGSkinAPI()
Return False
EndFunction
bool Function HasNiOverrideRuntime()
Return False
EndFunction
bool Function HasPSQAppearanceAPI()
Return False
EndFunction
Function SyncManagedAbilities()

EndFunction
int Property SuccubusHairSelection Auto
globalvariable Property SuccubusEnergy Auto
float Property MaxEnergy Auto
