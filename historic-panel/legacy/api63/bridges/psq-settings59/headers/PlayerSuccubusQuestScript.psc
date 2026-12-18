Scriptname PlayerSuccubusQuestScript extends Quest
Actor Property PlayerRef Auto
GlobalVariable Property SuccubusEnergy Auto
int Function BeginStrongBodyMenu()
Return 0
EndFunction
bool Function IsStrongBodyMenuCurrent(int ticket)
Return false
EndFunction
Function EndStrongBodyMenu(int ticket)
EndFunction
Function RecordStrongBodyPurchase(int choice)
EndFunction
Function Satiety(float delta)
EndFunction
Function SatietyNotification(float delta, bool flag)
EndFunction
