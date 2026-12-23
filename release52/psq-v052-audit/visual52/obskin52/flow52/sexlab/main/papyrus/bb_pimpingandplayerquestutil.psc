
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.
Scriptname BB_PimpingAndPlayerQuestUtil extends Quest  

GlobalVariable Property IncreaseDispositionGlobal Auto
Faction Property VendorDiscountFaction Auto

GlobalVariable Property PropositionGoldVeryLow Auto
GlobalVariable Property PropositionGoldLow Auto
GlobalVariable Property PropositionGoldAverage Auto
GlobalVariable Property PropositionGoldHigh Auto
GlobalVariable Property PropositionGoldVeryHigh Auto
GlobalVariable Property MoneyEarnedMult Auto
Faction Property HookerExperience Auto
Faction Property JobJarlFaction Auto
SexLabFramework Property SexLab Auto
MagicEffect Property AcceptanceMagicEffect Auto

GlobalVariable Property PropositionSpeechCheckLow Auto
GlobalVariable Property PropositionSpeechCheckAverage Auto
GlobalVariable Property PropositionSpeechCheckHigh Auto
GlobalVariable Property PropositionSpeechCheckVeryHigh Auto
Faction Property sla_Arousal Auto

ReferenceAlias Property HookerREF Auto
ReferenceAlias Property ClientREF Auto
GlobalVariable Property PlayerClientCount Auto
GlobalVariable Property SexType Auto
GlobalVariable Property PlayerSexGoldAmount Auto
MiscObject Property Gold Auto
Quest Property ThisQuest Auto
Spell Property AcceptanceDispelSpell Auto
Spell Property GICloak Auto

GlobalVariable Property PimpingAllowedDistance Auto
GlobalVariable Property BB_PimpingThreeway_OtherHooker1Availability Auto
GlobalVariable Property BB_PimpingThreeway_OtherHooker2Availability Auto
GlobalVariable Property BB_PimpingThreeway_OtherHooker3Availability Auto
GlobalVariable Property BB_PimpingThreeway_OtherHooker4Availability Auto
GlobalVariable Property BB_PimpingThreeway_OtherHooker5Availability Auto


Faction Property SexLabAnimatingFaction Auto
Keyword Property BB_HookerTravellingToBedKeyword Auto
Keyword Property BB_DancerKeyword Auto
Quest Property BB_PimpingAutoQuest1 Auto
Quest Property BB_PimpingAutoQuest2 Auto
Quest Property BB_PimpingAutoQuest3 Auto
Quest Property BB_PimpingAutoQuest4 Auto
Quest Property BB_PimpingAutoQuest5 Auto
Quest Property BB_PimpingAutoQuest6 Auto


ReferenceAlias[] Property QuestClear  Auto  

ReferenceAlias Property BB_PimpingOtherHooker1 Auto
ReferenceAlias Property BB_PimpingOtherHooker2 Auto
ReferenceAlias Property BB_PimpingOtherHooker3 Auto
ReferenceAlias Property BB_PimpingOtherHooker4 Auto
ReferenceAlias Property BB_PimpingOtherHooker5 Auto

; TDF Enhanced Code
Keyword Property LocationTypeInn Auto

GlobalVariable Property InnkeepersCut Auto

Bool Function CurrentLocationHasKeyword(ObjectReference akRef, Keyword akKeyword)
        Location kCurrentLoc = akRef.GetCurrentLocation()
        if (kCurrentLoc == none)
                return false
        endif

        if kCurrentLoc.HasKeyword(akKeyword)
                return true
        else
                return false
        endif
EndFunction


BB_TDFAPConfigMenu Property TDFConfig  Auto
SlenInterface property SlenIface auto

Function IncreaseDisposition(Actor a)
	if (a.GetRelationshipRank(Game.GetPlayer()) < 1) && (IncreaseDispositionGlobal.GetValue() == 1)
		a.SetRelationshipRank(Game.GetPlayer(), 1)
		a.AddToFaction(VendorDiscountFaction)
	endif
endFunction

Function UpdatePlayerPropositionGoldAmounts(Actor Client)
	float TotalGoldMultiplier = (((Game.GetPlayer().GetFactionRank(HookerExperience) as float) / 100.00) + 1) * (((SexLab.GetStatFloat("Client Count") as float) / 250.00) + 1) * (((Game.GetPlayer().GetAV("Speechcraft") as float) / 500.00) + 1) * (MoneyEarnedMult.GetValue() as float)
	if Client.IsInFaction(JobJarlFaction)
		TotalGoldMultiplier *= 1.25
	endif
	if Client.HasMagicEffect(AcceptanceMagicEffect)
		TotalGoldMultiplier *=1.25
	endif
	PropositionGoldVeryLow.SetValue((50 * TotalGoldMultiplier) as int)
	PropositionGoldLow.SetValue((75 * TotalGoldMultiplier) as int)
	PropositionGoldAverage.SetValue((100 * TotalGoldMultiplier) as int)
	PropositionGoldHigh.SetValue((150 * TotalGoldMultiplier) as int)
	PropositionGoldVeryHigh.SetValue((200 * TotalGoldMultiplier) as int)
	UpdateCurrentInstanceGlobal(PropositionGoldVeryLow)
	UpdateCurrentInstanceGlobal(PropositionGoldLow)
	UpdateCurrentInstanceGlobal(PropositionGoldAverage)
	UpdateCurrentInstanceGlobal(PropositionGoldHigh)
	UpdateCurrentInstanceGlobal(PropositionGoldVeryHigh)
endFunction

Function UpdatePlayerPropositionSpeechChecks(Actor Client)
	float ArousalLevel = PSQArousalRuntime.GetArousal(Client)
    If ArousalLevel < 0.0
        ArousalLevel = 0.0
    EndIf
	float SpeechLevelMult = 1 + ((ArousalLevel / 100) * 0.2)
	if Client.HasMagicEffect(AcceptanceMagicEffect)
		SpeechLevelMult *= 1.1
	endif
	if SexType.GetValue() == 1
		SpeechLevelMult *= 0.9
	elseif SexType.GetValue() == 2
	; do nothing
	elseif SexType.GetValue() == 3
		SpeechLevelMult *= 1.1
	endif

	PropositionSpeechCheckLow.SetValue((25 / SpeechLevelMult) as int)
	PropositionSpeechCheckAverage.SetValue((50 / SpeechLevelMult) as int)
	PropositionSpeechCheckHigh.SetValue((75 / SpeechLevelMult) as int)
	PropositionSpeechCheckVeryHigh.SetValue((100 / SpeechLevelMult) as int)
endFunction

Function BeginClientPlayerSex()


    int Payout = PlayerSexGoldAmount.GetValue() as int
	int FinalPay = Payout
    if (CurrentLocationHasKeyword(Game.GetPlayer(),LocationTypeInn))
		int InnCut = InnkeepersCut.GetValueInt()
		int InnCoin = (((Payout as float) * (InnCut as float))/100) as int
		FinalPay = Payout - InnCoin
		Debug.Notification ("初始报酬：" + (Payout as string) + ".")
		Debug.Notification ("旅店老板分成：" + (InnCut as string) + "%, " + InnCoin as string + " 金币。")
		Debug.Notification ("最终报酬：" + (FinalPay as string) + ".")
	endif

	Game.GetPlayer().AddItem(Gold, FinalPay)
	int PreviousClientCount = PlayerClientCount.GetValueInt()
	int SexLabClientCount = SexLab.GetStatInt("Client Count")
	PlayerClientCount.SetValue(PreviousClientCount + 1)
	if PlayerClientCount.Value > SexLabClientCount
		if SexLab.FindStat("Client Count") == -1
			SexLab.RegisterStat("Client Count", PlayerClientCount.Value)
		else
			SexLab.SetStat("Client Count", PlayerClientCount.Value)
		endif
	else
		SexLab.AdjustBy("Client Count", 1)
		PlayerClientCount.SetValue(SexLabClientCount + 1)
	endif

	;float AnalChance = Utility.RandomFloat(0,100)
	sslBaseAnimation[] anims
	sslBaseAnimation[] Leadanims
	actor[] sexActors
	;ActorBase Client = ClientREF.GetActorRef().GetBaseObject() as ActorBase
	;ActorBase Player = SexLab.PlayerREF.GetActorBase()

	if SexType.GetValue() == 1 ; oral sex
		if (SexLab.GetGender(SexLab.PlayerRef) == 1) && (SexLab.GetGender(ClientRef.GetActorRef()) == 0) ; player is female and client is male
			sexActors = new actor[2]
			sexActors[0] = SexLab.PlayerRef
			sexActors[1] = ClientREF.GetActorRef()
			anims = SexLab.GetAnimationsByTags(2, "Blowjob", "AggressiveDefault,Zaz")

		elseif (SexLab.GetGender(SexLab.PlayerRef) == 0) && (SexLab.GetGender(ClientRef.GetActorRef()) == 0) ; player and client are male
			sexActors = new actor[2]
			sexActors[0] = SexLab.PlayerRef
			sexActors[1] = ClientREF.GetActorRef()
			anims = SexLab.GetAnimationsByTags(2, "Blowjob", "AggressiveDefault,Zaz")

		elseif (SexLab.GetGender(SexLab.PlayerRef) == 1) && (SexLab.GetGender(ClientRef.GetActorRef()) == 1) ; player and client are female
			sexActors = new actor[2]
			sexActors[0] = ClientREF.GetActorRef()
			sexActors[1] = SexLab.PlayerRef
			anims = SexLab.GetAnimationsByTags(2, "Cunnilingus", "AggressiveDefault,Zaz")

		elseif (SexLab.GetGender(SexLab.PlayerRef) == 0) && (SexLab.GetGender(ClientRef.GetActorRef()) == 1) ; player is male and client is female
			sexActors = new actor[2]
			sexActors[0] = ClientREF.GetActorRef()
			sexActors[1] = SexLab.PlayerRef
			anims = SexLab.GetAnimationsByTags(2, "Cunnilingus", "AggressiveDefault,Zaz")
		endif

		sslThreadModel th = SexLab.NewThread()
		th.AddActor(SexActors[0])
		th.AddActor(SexActors[1])
		;th.SetLeadAnimations(Leadanims)
		th.SetAnimations(anims)
		th.DisableLeadIn()
		th.SetHook("TDFAP_PlayerClientScene")
		PSQRoleGate046.StartPrepared(th)
		GICloak.Cast(Game.GetPlayer(), Game.GetPlayer())

	elseif SexType.GetValue() == 2 ; vaginal, or anal, for homosexual scenes
		if (SexLab.GetGender(SexLab.PlayerRef) == 1) && (SexLab.GetGender(ClientRef.GetActorRef()) == 0) ; player is female and client is male
			sexActors = new actor[2]
			sexActors[0] = SexLab.PlayerRef
			sexActors[1] = ClientREF.GetActorRef()
			Leadanims = SexLab.GetAnimationsByTags(2, "Kissing", "Lesbian,AggressiveDefault,Zaz")
			anims = SexLab.GetAnimationsByTags(2, "Sex,Vaginal", "Anal,AggressiveDefault,Zaz", false)

		elseif (SexLab.GetGender(SexLab.PlayerRef) == 0) && (SexLab.GetGender(ClientRef.GetActorRef()) == 0) ; player and client are male
			sexActors = new actor[2]
			sexActors[0] = SexLab.PlayerRef
			sexActors[1] = ClientREF.GetActorRef()
			Leadanims = SexLab.GetAnimationsByTags(2, "Kissing, Blowjob", "Lesbian,AggressiveDefault,Zaz", false)
			anims = SexLab.GetAnimationsByTags(2, "Anal", "AggressiveDefault,Zaz")

		elseif (SexLab.GetGender(SexLab.PlayerRef) == 1) && (SexLab.GetGender(ClientRef.GetActorRef()) == 1) ; player and client are female
			sexActors = new actor[2]
			sexActors[0] = ClientREF.GetActorRef()
			sexActors[1] = SexLab.PlayerRef
			Leadanims = SexLab.GetAnimationsByTags(2, "Kissing", "AggressiveDefault,Zaz")
			anims = SexLab.GetAnimationsByTags(2, "Sex, Vaginal", "Anal,Cunnilingus,AggressiveDefault,Zaz", false)

		elseif (SexLab.GetGender(SexLab.PlayerRef) == 0) && (SexLab.GetGender(ClientRef.GetActorRef()) == 1) ; player is male and client is female
			sexActors = new actor[2]
			sexActors[0] = ClientREF.GetActorRef()
			sexActors[1] = SexLab.PlayerRef
			Leadanims = SexLab.GetAnimationsByTags(2, "Kissing, Cunnilingus", "AggressiveDefault,Zaz", false)
			anims = SexLab.GetAnimationsByTags(2, "Sex, Vaginal", "Anal, Cunnilingus, AggressiveDefault,Zaz", false)
		endif

		sslThreadModel th = SexLab.NewThread()
		th.AddActor(SexActors[0])
		th.AddActor(SexActors[1])
		th.SetLeadAnimations(Leadanims)
		th.SetAnimations(anims)
		;th.DisableLeadIn()
		th.SetHook("TDFAP_PlayerClientScene")
		PSQRoleGate046.StartPrepared(th)
		GICloak.Cast(Game.GetPlayer(), Game.GetPlayer())

	elseif SexType.GetValue() == 3 ; anal
		if (SexLab.GetGender(SexLab.PlayerRef) == 1) && (SexLab.GetGender(ClientRef.GetActorRef()) == 0) ; player is female and client is male
			sexActors = new actor[2]
			sexActors[0] = SexLab.PlayerRef
			sexActors[1] = ClientREF.GetActorRef()
			Leadanims = SexLab.GetAnimationsByTags(2, "Kissing", "Lesbian,AggressiveDefault,Zaz")
			anims = SexLab.GetAnimationsByTags(2, "Anal")

		elseif (SexLab.GetGender(SexLab.PlayerRef) == 0) && (SexLab.GetGender(ClientRef.GetActorRef()) == 0) ; player and client are male
			sexActors = new actor[2]
			sexActors[0] = SexLab.PlayerRef
			sexActors[1] = ClientREF.GetActorRef()
			Leadanims = SexLab.GetAnimationsByTags(2, "Kissing, Blowjob", "Lesbian,AggressiveDefault,Zaz", false)
			anims = SexLab.GetAnimationsByTags(2, "Anal")

		elseif (SexLab.GetGender(SexLab.PlayerRef) == 1) && (SexLab.GetGender(ClientRef.GetActorRef()) == 1) ; player and client are female
			sexActors = new actor[2]
			sexActors[0] = ClientREF.GetActorRef()
			sexActors[1] = SexLab.PlayerRef
			Leadanims = SexLab.GetAnimationsByTags(2, "Kissing", "AggressiveDefault,Zaz")
			anims = SexLab.GetAnimationsByTags(2, "Anal")

		elseif (SexLab.GetGender(SexLab.PlayerRef) == 0) && (SexLab.GetGender(ClientRef.GetActorRef()) == 1) ; player is male and client is female
			sexActors = new actor[2]
			sexActors[0] = ClientREF.GetActorRef()
			sexActors[1] = SexLab.PlayerRef
			Leadanims = SexLab.GetAnimationsByTags(2, "Kissing, Cunnilingus", "AggressiveDefault,Zaz", false)
			anims = SexLab.GetAnimationsByTags(2, "Anal")
		endif

		sslThreadModel th = SexLab.NewThread()
		th.AddActor(SexActors[0])
		th.AddActor(SexActors[1])
		th.SetLeadAnimations(Leadanims)
		th.SetAnimations(anims)
		;th.DisableLeadIn()
		th.SetHook("TDFAP_PlayerClientScene")
		PSQRoleGate046.StartPrepared(th)
		GICloak.Cast(Game.GetPlayer(), Game.GetPlayer())

	endif

	SlenRelUp(sexActors)
	(ThisQuest as BB_PimpingAndPlayerQuestUtil).IncreaseDisposition(ClientREF.GetActorRef())
	AcceptanceDispelSpell.Cast(ClientREF.GetActorRef(), ClientREF.GetActorRef())
	ClientREF.Clear()

endFunction

Function BeginClientPlayerAggressiveSex(Actor Aggressor)
	actor[] sexActors = new actor[2]
	sexActors[0] = SexLab.PlayerRef
	sexActors[1] = Aggressor
	sslBaseAnimation[] anims
	anims = SexLab.GetAnimationsByTags(2, "AggressiveDefault, Anal", "false")
	PSQRoleGate046.StartPair(SexLab, sexActors, anims, SexLab.PlayerRef, None, False)
endFunction

Function ReassessGlobalsForThreewayAvailability()
	Actor akOtherHooker1 = BB_PimpingOtherHooker1.GetRef() as Actor
	Actor akOtherHooker2 = BB_PimpingOtherHooker2.GetRef() as Actor
	Actor akOtherHooker3 = BB_PimpingOtherHooker3.GetRef() as Actor
	Actor akOtherHooker4 = BB_PimpingOtherHooker4.GetRef() as Actor
	Actor akOtherHooker5 = BB_PimpingOtherHooker5.GetRef() as Actor
	
	
	if (AssessHookerAvailability(akOtherHooker1) == true)
		BB_PimpingThreeway_OtherHooker1Availability.SetValue(1)
	else
		BB_PimpingThreeway_OtherHooker1Availability.SetValue(0)
	endif

	if (AssessHookerAvailability(akOtherHooker2) == true)
		BB_PimpingThreeway_OtherHooker2Availability.SetValue(1)
	else
		BB_PimpingThreeway_OtherHooker2Availability.SetValue(0)
	endif

	if (AssessHookerAvailability(akOtherHooker3) == true)
		BB_PimpingThreeway_OtherHooker3Availability.SetValue(1)
	else
		BB_PimpingThreeway_OtherHooker3Availability.SetValue(0)
	endif
	if (AssessHookerAvailability(akOtherHooker4) == true)
		BB_PimpingThreeway_OtherHooker4Availability.SetValue(1)
	else
		BB_PimpingThreeway_OtherHooker4Availability.SetValue(0)
	endif	
	if (AssessHookerAvailability(akOtherHooker5) == true)
		BB_PimpingThreeway_OtherHooker5Availability.SetValue(1)
	else
		BB_PimpingThreeway_OtherHooker5Availability.SetValue(0)
	endif
	
endFunction

bool Function AssessHookerAvailability(Actor akHooker)
	bool HookerAvailable = false
	if (akHooker != None) && (akHooker.GetDistance(Game.GetPlayer()) < PimpingAllowedDistance.Value) && (akHooker.GetFactionRank(SexLabAnimatingFaction) < 0) && (akHooker.HasKeyword(BB_HookerTravellingToBedKeyword) == false) && (akHooker.HasKeyword(BB_DancerKeyword) == false)
		HookerAvailable = true
		if (BB_PimpingAutoQuest1.IsRunning()) && (((BB_PimpingAutoQuest1 as BB_PimpingAutoQuestScript).HookerREF).GetRef() as Actor == akHooker)
			HookerAvailable = false
		endif
		if (BB_PimpingAutoQuest2.IsRunning()) && (((BB_PimpingAutoQuest2 as BB_PimpingAutoQuestScript).HookerREF).GetRef() as Actor == akHooker)
			HookerAvailable = false
		endif
		if (BB_PimpingAutoQuest3.IsRunning()) && (((BB_PimpingAutoQuest3 as BB_PimpingAutoQuestScript).HookerREF).GetRef() as Actor == akHooker)
			HookerAvailable = false
		endif
		if (BB_PimpingAutoQuest4.IsRunning()) && (((BB_PimpingAutoQuest4 as BB_PimpingAutoQuestScript).HookerREF).GetRef() as Actor == akHooker)
			HookerAvailable = false
		endif
		if (BB_PimpingAutoQuest5.IsRunning()) && (((BB_PimpingAutoQuest5 as BB_PimpingAutoQuestScript).HookerREF).GetRef() as Actor == akHooker)
			HookerAvailable = false
		endif
		if (BB_PimpingAutoQuest6.IsRunning()) && (((BB_PimpingAutoQuest6 as BB_PimpingAutoQuestScript).HookerREF).GetRef() as Actor == akHooker)
			HookerAvailable = false
		endif
	endif
	return HookerAvailable
endFunction


Function SlenRelUp(Actor[] sexActors)
	if !TDFConfig.ToggleStateSlen
		return
	endif
	int iSlenChance = utility.randomint(0, 99)
	SlenIface.SlenRelUpdate(sexActors, iSlenChance)
EndFunction


Function CheckIfHookerDied()
	;Debug.Notification("Check if Hooker Died: Hooker Name = " + HookerREF.GetActorRef().GetBaseObject().GetName() + ".")
	Actor Member = None
	if HookerREF != None
		Member = HookerREF.GetActorRef()
	endif
	if Member != None && Member.IsDead()
		Debug.Notification("工作者" + Member.GetDisplayName() + "已死亡，已从你的雇员名单移除。")
		int x = 0
		while (x < QuestClear.Length)
			if QuestClear[x] != None
				QuestClear[x].Clear()
			endif
			x += 1
		endwhile

		Self.ResolveTDFThisQuest().Stop()
		Self.ResolveTDFThisQuest().SetStage(0)

	elseif Member == None
		;Debug.Notification("Unable to locate the hooker on quest: " +Self.ResolveTDFThisQuest().GetName() + " : Actor reads as NONE.")
		int x = 0
		while (x < QuestClear.Length)
			if QuestClear[x] != None
				QuestClear[x].Clear()
			endif
			x += 1
		endwhile

		Self.ResolveTDFThisQuest().Stop()
		Self.ResolveTDFThisQuest().SetStage(0)
	endif
    RegisterForSingleUpdate(15.0)	

endFunction

Event OnInit()
	;Debug.Notification("Initializing Quest for: " + Self.ResolveTDFThisQuest().GetName() + ".")
	if (Self.ResolveTDFThisQuest().GetStage() == 10)
		CheckIfHookerDied()
	else
		RegisterForSingleUpdate(15.0)
	endif
endEvent

Event OnUpdate()
	if (Self.ResolveTDFThisQuest().GetStage() == 10)
		;Debug.Notification("Check if Hooker Died: On Update, Quest Active. Quest: " + Self.ResolveTDFThisQuest().GetName() + ".")
		CheckIfHookerDied()
	else
		RegisterForSingleUpdate(15.0)
	endif
endEvent

Quest Function ResolveTDFThisQuest()
  if ThisQuest != None
    return ThisQuest
  endif
  return Self as Quest
EndFunction
