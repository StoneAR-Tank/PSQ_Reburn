ScriptName PSQSceneQueue Hidden Native
Function Open(Int tid, Int epoch, Int gen) Global Native
Int Function Current(Int tid, Int epoch, Int gen) Global Native
Function Forget(Int tid, Int epoch, Int gen) Global Native
Int Function Reserve(Int handle, Int actorID) Global Native
Bool Function Observe(Int ticket, Int count) Global Native
Bool Function StableBefore(Int ticket) Global Native
Function Publish(Int ticket, Int flags, Float elapsed) Global Native
Function Roster(Int handle) Global Native
Int Function Acquire(Int handle) Global Native
Bool Function Pop(Int owner, Int[] data, Float[] clock) Global Native
Bool Function Busy(Int handle) Global Native
Bool Function Close(Int tid, Int epoch, Int gen) Global Native
Bool Function Stop(Int handle) Global Native
Int Function TrackedCount(ReferenceAlias aliasRef) Global Native
Int Function Audit(Int handle, Bool finalCheck) Global Native
Float Function SeparateTime(Int tid, Int epoch, Int gen, Int actorID) Global Native
String Function Timing(Int tid, Int epoch, Int gen) Global Native
Bool Function Offer(Int ticket, Int count, Int paid) Global Native
Float Function Positive(Float value) Global Native
Bool Function BuiltinStore(Spell effectSpell) Global Native
Bool Function CurrentRoster(Int ticket) Global Native
Int Function TrackedActorCount(ReferenceAlias slot,Actor expected) Global Native
Int Function MemberState(Actor target) Global Native
Bool Function HasDigestJob(Quest provider,Actor player,String expected) Global Native
Bool Function FirstRecovery(Int request) Global Native
Int Function Disposition(Int current,Float amount,Float rank,Float roll) Global Native
Actor[] Function UniqueMembers(Actor[] raw) Global Native
Bool Function SameMembers(Actor[] raw,Actor[] saved) Global Native
Actor Function ResolveMember(Int actorID) Global Native
Int[] Function PreviousSlots(Actor[] people,Actor[] previous) Global Native
Int[] Function DepartedSlots(Actor[] previous,Actor[] people,Actor player) Global Native
Float Function Affordable(Float requested,Float available) Global Native
Function RecordCast(Int tid,Int epoch,Int gen,Float ms) Global Native
Bool Function HoldDrainPaint() Global Native
Int Function WornRole(Actor who) Global Native
Function StampRole(Quest thread, Actor other, ReferenceAlias anim, Int slot, Int role) Global Native
Int Function ReadRole(Quest thread, Actor other, ReferenceAlias anim, Int slot, Int phase) Global Native
Function DropRole(Quest thread) Global Native
Bool Function HoldCatalog() Global Native
Int Function BeginPreparation() Global Native
Function EndPreparation(Int token) Global Native
Bool Function HoldDrainStats() Global Native
Float Function SeparateAmount(Float duration, Float rank, Int arousal, Bool aggressor) Global Native
Bool Function NextSame(Int owner,Actor source,Int[] data,Float[] clock) Global Native
Function MarkEnd(Int tid,Int epoch,Int gen) Global Native
String Function EndMetrics(Int tid,Int epoch,Int gen,String timing) Global Native
Bool Function ContinueCatalog(Bool current, Int loadEpoch, Int syncEpoch) Global Native
Function CatalogIdle(Int loadEpoch, Int syncEpoch) Global Native

Int Function CommitNonlethal048(Quest q, Actor[] people, Float[] health, Float[] stamina, Int first, Int stop, Int tid, Int epoch, Int gen, Faction noAttack) Global Native
