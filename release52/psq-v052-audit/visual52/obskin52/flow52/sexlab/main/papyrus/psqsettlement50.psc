Scriptname PSQSettlement50 Hidden Native
; @B06 Legacy resume body. Use papyrus-check/build.py for saved frames and native routes.

Bool Function CatalogReady(String catalog) Global Native
Bool Function PrimeCatalog(String catalog, String[] owners, Int[] primary, Int[] secondary, Int[] grant) Global Native
Form[] Function GrantRace(Actor player, Actor target, String catalog, Form[] owned, Int seed) Global Native
Int Function GrantRow(String catalog, Form sourceSpell) Global Native
Float Function SettleSkill(Actor player, Actor target, Int skill, Float before, Int limit) Global Native
Float[] Function SettleAmounts(Actor player, Actor target, Int skill, Float before, Int limit) Global Native
String Function SkillAmountText(Float amount) Global Native
String[] Function GrowthKeys(Form holder, Actor player, String category, String valueName, Float actual) Global Native
Float Function TraitCredit(Actor player, Form[] award, Int acquiredIndex) Global Native
Int Function CheckReceipt(Quest psq, Form target, Float vaginal, Float anal, Int request, Int epoch) Global Native
Float Function CommitCredit(Quest psq, Int request, Int epoch, Float removed) Global Native
Int Function Await(Quest psq, Quest provider, Int slot, Int request, Int owner, Int phase) Global Native
Float Function Tick(Int stack, Int token, Quest psq, Int request, Int owner, Int phase) Global Native
Function Signal(Quest psq) Global Native
Function ProviderStarted(Quest psq) Global Native

Function Subscribe(Quest psq) Global
    psq.RegisterForModEvent("sr.inflater.start","OnPSQFHUQueuePulse50")
    psq.RegisterForModEvent("sr.inflater.absorb","OnPSQFHUQueuePulse50")
EndFunction

Function Closed(Quest psq, Int request) Global
    ; The quest's existing PrepareForUninstall removes these registrations.
    ; ProviderStarted is inert between transfers. Closing never cancels a
    ; listener that a different, newer transfer has just registered.
    Signal(psq)
EndFunction

; This wrapper makes a saved, suspended stack uniquely identifiable on reload.
Int Function SuspendedWait(Quest psq, Quest provider, Int slot, Int request, Int owner, Int phase) Global
    Return Await(psq, provider, slot, request, owner, phase)
EndFunction

; The game saves this watchdog just like the existing provider wait. The first
; check runs on the next VM slice, after Await has yielded its caller.
Function Watchdog(Int stack, Int token, Quest psq, Int request, Int owner, Int phase) Global
    Float delay = Tick(stack, token, psq, request, owner, phase)
    While delay > 0
        Utility.Wait(delay)
        delay = Tick(stack, token, psq, request, owner, phase)
    EndWhile
EndFunction

Bool Function WriteGrowth(Form holder, Actor player, String category, String valueName, Float actual) Global
    If SKSE.GetPluginVersion("PSQ Appearance") < 16777266
        Return False
    EndIf
    String[] keys = GrowthKeys(holder,player,category,valueName,actual)
    If !keys || keys.Length != 2
        Return False
    EndIf
    If keys[0] != ""
        StorageUtil.AdjustFloatValue(player,keys[0],actual)
        StorageUtil.AdjustFloatValue(player,keys[1],actual)
    EndIf
    Return True
EndFunction

Form[] Function Award(Actor player, Actor target, String catalog, GlobalVariable experience) Global
    If !experience
        Return None
    EndIf
    If !CatalogReady(catalog)
        If !PrimeCatalog(catalog, JsonUtil.StringListToArray(catalog, "Owner"), JsonUtil.IntListToArray(catalog, "primary"), JsonUtil.IntListToArray(catalog, "secondary"), JsonUtil.IntListToArray(catalog, "Grant"))
            Return None
        EndIf
    EndIf
    Form[] award = GrantRace(player, target, catalog, StorageUtil.FormListToArray(player, "PSQ_RacialDrainAcquiredTraits"), Utility.RandomInt(0,2147483646))
    If !award || award.Length != 4
        Return award
    EndIf
    StorageUtil.FormListAdd(player,"PSQ_RacialDrainOwnedSpells",award[2],False)
    If award[3]
        StorageUtil.FormListAdd(player,"PSQ_RacialDrainOwnedSpells",award[3],False)
    EndIf
    Int index = StorageUtil.FormListAdd(player,"PSQ_RacialDrainAcquiredTraits",award[1],False)
    Float credit = TraitCredit(player,award,index)
    If credit <= 0
        Form[] skipped = New Form[1]
        skipped[0] = player
        Return skipped
    EndIf
    StorageUtil.AdjustIntValue(player,"PSQ_Growth_RacialTraits",1)
    experience.Mod(credit)
    Form[] recorded = New Form[5]
    recorded[0] = player
    recorded[1] = award[1]
    recorded[2] = award[2]
    recorded[3] = award[3]
    recorded[4] = player
    Return recorded
EndFunction
