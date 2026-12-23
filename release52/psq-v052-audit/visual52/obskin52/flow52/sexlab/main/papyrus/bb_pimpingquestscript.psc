Scriptname BB_PimpingQuestScript extends Quest  

SexLabFramework Property SexLab  Auto  
string Property BeginMasturbationScene Auto
string Property AnimationEnd Auto
Keyword Property Active Auto
ReferenceAlias Property WatcherRef Auto
ReferenceAlias Property HookerRef Auto
float Property fBB_BoPeep = 95.0 Auto
float Property fBB_CyberThunderCider = 95.0 Auto
float Property fBB_DoubleLariat = 95.0 Auto
float Property fBB_EvenEvenEven = 95.0 Auto
float Property fBB_Galaxias = 95.0 Auto
float Property fBB_HurlyBurly = 95.0 Auto
float Property fBB_KissMe = 95.0 Auto
float Property fBB_LilyLilyBurningNight = 95.0 Auto
float Property fBB_MassaraBlueJeans = 95.0 Auto
float Property fBB_MeguMeguFire = 95.0 Auto
float Property fBB_MosaicRoll = 95.0 Auto
float Property fBB_SweetDevil = 95.0 Auto
float Property fBB_DanceAnim1Begin = 30.0 Auto



Event OnInIt()
	RegisterForModEvent(BeginMasturbationScene, "OnStartWatcherMasturbation")
	;Debug.Notification("ModEvent registered.")
EndEvent

Event OnStartWatcherMasturbation(String BeginMasturbationScene, String asArguments, Float afNum, Form akSender)
	;Debug.Notification("Mod Event triggered.")
	Utility.Wait(10)
	if HookerRef.GetActorRef().HasKeyword(Active)
		Actor Watcher = WatcherRef.GetActorRef()
		RegisterForModEvent(AnimationEnd, "OnStoppingScene")
		Watcher.PathToReference(HookerRef.GetActorRef(), 0.3)
		sslBaseAnimation[] SexAnimationList
		Actor[] SexActorList = New Actor[1]
		SexActorList[0] = Watcher
		if SexLab.GetGender(Watcher) == 1
		SexAnimationList = SexLab.GetAnimationsByTags(1,"F")
		else
		SexAnimationList = SexLab.GetAnimationsByTags(1,"M")
		endif
		sslThreadModel th = SexLab.NewThread()
		th.AddActor(SexActorList[0])
		th.SetAnimations(SexAnimationList)
			bool[] strip = new bool[33]
			strip[2] = true
			strip[16] = true
			strip[32] = true
		th.SetStrip(SexActorList[0], strip)
		th.DisableLeadIn()
		th.SetBedding(-1)
		th.StartThread()
	endif
EndEvent

Event OnStoppingScene(String AnimationEnd, String asArguments, Float afNum, Form akSender)
	SexLab.GetActorController(WatcherRef.GetActorRef()).EndAnimation()
EndEvent


string Function GetRandomDanceAnim()
	int a = DanceAnimAllowed[0].GetValue() as int
	int b = DanceAnimAllowed[1].GetValue() as int
	int c = DanceAnimAllowed[2].GetValue() as int
	int d = DanceAnimAllowed[3].GetValue() as int
	int e = DanceAnimAllowed[4].GetValue() as int
	int f = DanceAnimAllowed[5].GetValue() as int
	int g = DanceAnimAllowed[6].GetValue() as int
	int h = DanceAnimAllowed[7].GetValue() as int
	int i = DanceAnimAllowed[8].GetValue() as int
	int j = DanceAnimAllowed[9].GetValue() as int
	int a1 = DanceAnimAllowed[10].GetValue() as int
	int b1 = DanceAnimAllowed[11].GetValue() as int
	int c1 = DanceAnimAllowed[12].GetValue() as int
	int d1 = DanceAnimAllowed[13].GetValue() as int
	int e1 = DanceAnimAllowed[14].GetValue() as int

	string[] DanceAnimArray
	DanceAnimArray = new string[15]
	int n = -1

	if a == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_BoPeep"
	endif
	if b == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_CyberThunderCider"
	endif
	if c == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_DoubleLariat"
	endif
	if d == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_EvenEvenEven"
	endif
	if e == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_Galaxias"
	endif
	if f == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_HurlyBurly"
	endif
	if g == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_KissMe"
	endif
	if h == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_LilyLilyBurningNight"
	endif
	if i == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_MassaraBlueJeans"
	endif
	if j == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_MeguMeguFire"
	endif
	if a1 == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_MosaicRoll"
	endif
	if b1 == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_SweetDevil"
	endif
	if c1 == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_DanceAnim1Begin"
	endif
	if d1 == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_CustomDanceAnim1"
	endif
	if e1 == 1
		n += 1
		;DanceAnimArray = New string[1]
		DanceAnimArray[n] = "BB_CustomDanceAnim2"
	endif
	;Debug.Notification("n is " + n)
	if n == -1
		return "null"
	elseif n == 0
		return DanceAnimArray[0]
	else
		int x = Utility.RandomInt(0,n)
		;Debug.Notification("x is " + x)
		return DanceAnimArray[x]
	endif
endFunction

float Function GetDanceAnimTime(string DanceAnim)
	float Duration

	if DanceAnim == "BB_BoPeep"
		Duration = fBB_BoPeep
	elseif DanceAnim == "BB_CyberThunderCider"
		Duration = fBB_CyberThunderCider
	elseif DanceAnim == "BB_DoubleLariat"
		Duration = fBB_DoubleLariat
	elseif DanceAnim == "BB_EvenEvenEven"
		Duration = fBB_EvenEvenEven
	elseif DanceAnim == "BB_Galaxias"
		Duration = fBB_Galaxias
	elseif DanceAnim == "BB_HurlyBurly"
		Duration = fBB_HurlyBurly
	elseif DanceAnim == "BB_KissMe"
		Duration = fBB_KissMe
	elseif DanceAnim == "BB_LilyLilyBurningNight"
		Duration = fBB_LilyLilyBurningNight
	elseif DanceAnim == "BB_MassaraBlueJeans"
		Duration = fBB_MassaraBlueJeans
	elseif DanceAnim == "BB_MeguMeguFire"
		Duration = fBB_MeguMeguFire
	elseif DanceAnim == "BB_MosaicRoll"
		Duration = fBB_MosaicRoll
	elseif DanceAnim == "BB_SweetDevil"
		Duration = fBB_SweetDevil
	elseif DanceAnim == "BB_DanceAnim1Begin"
		Duration = fBB_DanceAnim1Begin
	elseif DanceAnim == "BB_CustomDanceAnim1"
		Duration = (CustomDanceAnimDuration[0].GetValue() as float)
	elseif DanceAnim == "BB_CustomDanceAnim2"
		Duration = (CustomDanceAnimDuration[1].GetValue() as float)
	else
		Duration = 10
	endif

	return Duration
endFunction

GlobalVariable[] Property DanceAnimAllowed  Auto  

GlobalVariable[] Property CustomDanceAnimDuration  Auto  


string Function GetDanceAnimationName(string DanceAnim)
	string DanceName

	if DanceAnim == "BB_BoPeep"
		DanceName = "Bo Peep"
	elseif DanceAnim == "BB_CyberThunderCider"
		DanceName = "Cyber Thunder Cider"
	elseif DanceAnim == "BB_DoubleLariat"
		DanceName = "Double Lariat"
	elseif DanceAnim == "BB_EvenEvenEven"
		DanceName = "Even Even Even"
	elseif DanceAnim == "BB_Galaxias"
		DanceName = "Galaxias"
	elseif DanceAnim == "BB_HurlyBurly"
		DanceName = "Hurly Burly"
	elseif DanceAnim == "BB_KissMe"
		DanceName = "Kiss Me"
	elseif DanceAnim == "BB_LilyLilyBurningNight"
		DanceName = "Lily Lily Burning Night"
	elseif DanceAnim == "BB_MassaraBlueJeans"
		DanceName = "Massara Blue Jeans"
	elseif DanceAnim == "BB_MeguMeguFire"
		DanceName = "Megu Megu Fire"
	elseif DanceAnim == "BB_MosaicRoll"
		DanceName = "Mosaic Roll"
	elseif DanceAnim == "BB_SweetDevil"
		DanceName = "Sweet Devil"
	elseif DanceAnim == "BB_DanceAnim1Begin"
		DanceName = "[Dance Animation 1 Begin]"
	elseif DanceAnim == "BB_CustomDanceAnim1"
		DanceName = "[Custom Dance 1]"
	elseif DanceAnim == "BB_CustomDanceAnim2"
		DanceName = "[Custom Dance 2]"
	else
		DanceName = "???"
	endif

	return DanceName
endFunction
