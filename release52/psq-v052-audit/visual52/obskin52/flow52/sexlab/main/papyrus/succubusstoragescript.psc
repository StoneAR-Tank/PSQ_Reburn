Scriptname SuccubusStorageScript Extends ActivemagicEffect

ObjectReference Property SuccubusStorage Auto

Event OnEffectStart(Actor akTarget, Actor akCaster)
	SuccubusStorage.Activate(Game.GetPlayer())
EndEvent
