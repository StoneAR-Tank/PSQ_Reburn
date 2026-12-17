Scriptname BB_PimpingAutoQuestScript extends Quest  


Quest Property PoolerQuest Auto
Quest Property SceneQuest Auto
Quest Property OwningQuest Auto
Quest Property PimpingQuest Auto
Quest Property DanceSceneQuest Auto
ReferenceAlias Property PotentialClientREF Auto ;from pooler quest
ReferenceAlias Property HookerREF Auto ;from main quest
ReferenceAlias Property QuestClientREF Auto ;from scene quest
ReferenceAlias Property QuestHookerREF Auto ;from scene quest
ReferenceAlias Property QuestBedREF Auto ;from scene quest
ReferenceAlias Property WatcherREF Auto ;from main quest
Keyword[] Property SexKeywords Auto
string Property BBWrapUpAutoQuest Auto
string Property DanceAnimationName Auto
Spell Property OccupiedSpell Auto
Quest[] Property OtherDanceScenes Auto
GlobalVariable Property BB_NPCAutoDanceEnabled Auto

Event OnInit()
;RegisterForModEvent(BBWrapUpAutoQuest, "OnWrapUp")
RegisterForSingleUpdate(5)
endEvent

bool Function OtherDanceQuestsRunning ()
	bool DancerAlreadyDancing = false
	int x=0
	while (x < OtherDanceScenes.Length)
		quest fucko = OtherDanceScenes[x]
		if fucko != None && fucko.IsRunning() == true
			DancerAlreadyDancing = true
			x=OtherDanceScenes.Length
		endif
		x +=1
	endwhile
	return DancerAlreadyDancing
endFunction
		
Event OnUpdate()
  ; Do not schedule dance/client work for unassigned quests or during PSQ appearance edits.
  if Self.PSQAppearanceInProgress()
    RegisterForSingleUpdate(5.0)
    return
  endif
  if OwningQuest == None || !OwningQuest.IsRunning() || HookerREF == None
    RegisterForSingleUpdate(30.0)
    return
  endif
  Actor Assigned = HookerREF.GetActorRef()
  if Assigned == None || Assigned.IsDead()
    CheckIfHookerDied()
    RegisterForSingleUpdate(30.0)
    return
  endif


	CheckIfHookerDied()
	string DanceAnim = (PimpingQuest as BB_PimpingQuestScript).GetRandomDanceAnim()
	float WaitTime = (PimpingQuest as BB_PimpingQuestScript).GetDanceAnimTime(DanceAnim)
	string DanceName = (PimpingQuest as BB_PimpingQuestScript).GetDanceAnimationName(DanceAnim)
	int iRandom = Utility.RandomFloat(0,100) as int
	int DanceEnabled = (BB_NPCAutoDanceEnabled.GetValue() as string) as int
	if ((DanceSceneQuest.IsRunning() == true) && (HookerREF.GetActorRef() != None)) ; in case time runs about before the dance ends
		RegisterForSingleUpdate(15)
	elseif ((DanceEnabled > 0) && (DanceAnim != "null") && (iRandom < DanceEnabled) && (OwningQuest.IsRunning() == true) && (PoolerQuest.IsRunning() == false) && (OtherDanceQuestsRunning() == false) && (HookerREF.GetActorRef() != None) && (HookerREF.GetActorREF().HasKeyword(SexKeywords[0]) != true) && (HookerREF.GetActorREF().HasKeyword(SexKeywords[1]) != true) && (HookerREF.GetActorREF().HasKeyword(SexKeywords[2]) != true))
		Debug.Notification(HookerREF.GetActorRef().GetDisplayName() + "正在表演舞蹈：" + DanceName + ".")
		Debug.Trace(HookerREF.GetActorRef().GetDisplayName() + " now performing dance: " + DanceName + ".")
		OccupiedSpell.Cast(HookerREF.GetActorRef(), HookerREF.GetActorRef())
		DanceSceneQuest.Start()
		Utility.Wait(1)
		RegisterForSingleUpdate(WaitTime + 15.0)
		SendModEvent(DanceAnimationName, DanceAnim, WaitTime)
	else
		PoolerQuest.Start()
		if (OwningQuest.IsRunning() == true) && (DanceSceneQuest.IsRunning() == false) && (PotentialClientREF.GetActorRef() != None) && (HookerREF.GetActorRef() != None) && (HookerREF.GetActorREF().HasKeyword(SexKeywords[0]) != true) && (HookerREF.GetActorREF().HasKeyword(SexKeywords[1]) != true) && (HookerREF.GetActorREF().HasKeyword(SexKeywords[2]) != true) && (PotentialClientREF.GetActorREF().HasKeyword(SexKeywords[0]) != true) && (PotentialClientREF.GetActorREF().HasKeyword(SexKeywords[1]) != true) && (PotentialClientREF.GetActorREF().HasKeyword(SexKeywords[2]) != true) && (WatcherREF.GetRef() != true) ;we can proceed remember to add more conditions
			Actor Client = PotentialClientREF.GetActorRef()
			Actor Hooker = HookerREF.GetActorRef()
			SceneQuest.Start()
					QuestClientREF.ForceRefTo(Client)
			QuestHookerREF.ForceRefTo(Hooker)
			SceneQuest.SetStage(1)
		endif
		PoolerQuest.Stop()
		RegisterForSingleUpdate(60)
	endif
endEvent

Event OnWrapUp()	;(string BBWrapUpAutoQuest, string strArg, float numArg, Form sender)
	;Debug.Notification("Wrap Up called.")
	;UnregisterForUpdate()
	;Utility.Wait(3)
	UnregisterForUpdate()
	;UnregisterForModEvent(BBWrapUpAutoQuest)
	QuestClientREF.Clear()
	QuestHookerREF.Clear()
	QuestBedREF.Clear()
	PoolerQuest.Stop()
	SceneQuest.Stop()
	OwningQuest.Stop()
	;if (OwningQuest.IsRunning() == false)
		;Debug.Notification("Wrap Up success.")
	;endif
endEvent


Function CheckIfHookerDied()
	Actor Hooker = HookerREF.GetActorRef()
	;Debug.Notification("Check if Hooker Died: Hooker Name = " + Hooker.GetBaseObject().GetName() + ".")
	if (Hooker == NONE)
		;Debug.Notification("Unable to locate the hooker on quest: " +OwningQuest.GetName() + " : reads as NONE.")
		OwningQuest.Stop()
	elseif (Hooker.IsDead())
		Debug.Notification("工作者" + Hooker.GetBaseObject().GetName() + "已死亡，已从你的雇员名单移除。")
		OwningQuest.Stop()
	else
		;Debug.Notification("Hooker Name = " + Hooker.GetBaseObject().GetName() + " was found alive.")
	endif
endFunction

Bool Function PSQAppearanceInProgress()
  if !Game.IsPluginInstalled("PSQ PlayerSuccubusQuest.esm")
    return False
  endif
  return StorageUtil.GetIntValue(Game.GetPlayer(), "PSQ_TDFAppearanceBusy", 0) == 1
EndFunction
