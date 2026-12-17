ScriptName SuccubusFamiliarAliasScript Extends ReferenceAlias

SuccubusFamiliarQuestScript Property CFQ Auto

Event OnDeath(Actor akKiller)
  if CFQ.PSQ.UninstallPrepared || CFQ.PSQ.UninstallCleanupBusy
    return
  endif
	CFQ.FamiliarDied(Self.GetActorRef(), Self)
EndEvent

;召喚されている場合一定時間ごとにエナジー消費
Event OnUpdate()
  if CFQ.PSQ.UninstallPrepared || CFQ.PSQ.UninstallCleanupBusy
    UnregisterForUpdate()
    return
  endif
	CFQ.EnergyConsume(Self.GetActorRef())
	RegisterForSingleUpdate(15)
EndEvent
