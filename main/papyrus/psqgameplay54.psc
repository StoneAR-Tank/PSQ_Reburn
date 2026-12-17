Scriptname PSQGameplay54 Hidden Native
Bool Function QueueRefresh(Quest psq, Bool wasQueued) Global Native
Int Function RefreshNext(Bool complete, Int retries, Bool force) Global Native
Bool Function NeedsSubscription() Global Native
Function Registered() Global Native
Function LocalRefresh(Int owner, Int epoch) Global Native
Bool Function Busy(Quest psq) Global Native
Int Function Submitted(Int owner, Int epoch, Int ticket) Global Native
Int Function SubmissionAction(Int owner, Int epoch) Global Native
Int Function Polled(Int owner, Int epoch, Int ticket, Int status) Global Native
String[] Function SkillNames(String[] ids) Global Native
Actor[] Function Scan(Actor player, Keyword human) Global Native
Bool Function Eligible(Actor target, Actor player, Keyword human) Global Native
Bool Function InsertCandidate(Actor target) Global Native
Int Function ReleaseSlot(Int slot) Global Native
Int Function Append(Form[] source, Actor[] targets, Int count) Global Native
Float Function Cost(Form item, Quest psq, Int effectiveCost) Global Native
Bool Function Chargeable(Form item, Quest psq) Global Native
Bool Function Friendly(Actor target, Actor caster, Faction followers, Faction thralls) Global Native
Bool Function HealChain(Actor target, Actor caster, Faction followers, Faction thralls) Global Native
Int Function StockPlan(Bool initialized, Float now, Float last) Global Native
Bool Function Stock(ObjectReference chest, Form gold, GlobalVariable rank) Global Native
Float Function StockHours(Float now, Float last) Global Native
Form[] Function FinishAward(Actor player, Form[] award, GlobalVariable experience, Float credit) Global Native
Actor[] Function Roster() Global Native
String Function Label(Bool wings, Int id) Global Native
String Function Remember(Bool wings, Int id, String label) Global Native
Function Node() Global Native
Function Arm(Int owner, Float epoch) Global Native
Function Normal() Global Native
Function Done() Global Native
Int[] Function AwardWrites(Actor player, Form[] award, GlobalVariable experience) Global Native
Int Function GrowthWrites(String[] keys) Global Native

; Keep provider calls on a saveable frame. The source receipt gates both credits.
Form[] Function PersistAward(Actor player, Form[] award, GlobalVariable experience) Global
    Int[] writes = AwardWrites(player, award, experience)
    Float credit = 0.0
    Int i = 0
    While i < writes.Length
        Int action = writes[i]
        If action == 1 || action == 2
            StorageUtil.FormListAdd(player, "PSQ_RacialDrainOwnedSpells", award[action + 1], False)
        ElseIf action == 3
            Int receipt = StorageUtil.FormListAdd(player, "PSQ_RacialDrainAcquiredTraits", award[1], False)
            credit = PSQSettlement50.TraitCredit(player, award, receipt)
            If credit <= 0.0
                Return FinishAward(player, award, experience, credit)
            EndIf
        ElseIf action == 4
            StorageUtil.AdjustIntValue(player, "PSQ_Growth_RacialTraits", 1)
        ElseIf action == 5
            experience.Mod(credit)
        EndIf
        i += 1
    EndWhile
    Return FinishAward(player, award, experience, credit)
EndFunction

Bool Function PersistGrowth(Actor player, String[] keys, Float delta) Global
    Int count = GrowthWrites(keys)
    Int i = 0
    While i < count
        StorageUtil.AdjustFloatValue(player, keys[i], delta)
        i += 1
    EndWhile
    Return count >= 0
EndFunction
Int Function UtilityPower(Form item) Global Native
Function SyncUtilities(Quest host) Global Native
