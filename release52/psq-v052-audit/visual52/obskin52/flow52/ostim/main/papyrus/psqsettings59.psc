Scriptname PSQSettings59 Hidden Native

bool Function PermitSight(Actor target, bool apply) global native
bool Function SightIsSet(Actor target) global native
Function FinishSight(Actor target, bool apply) global native
Function SetSight(Actor target, bool apply) global
    If target && target != Game.GetPlayer()
        bool current = SightIsSet(target)
        string key = "PSQ_TransformSightOwned59"
        If apply && !current
            target.SetAttackActorOnSight(True)
            If SightIsSet(target)
                StorageUtil.SetIntValue(target, key, 1)
            EndIf
        ElseIf !apply && StorageUtil.GetIntValue(target, key, 0) == 1
            If current
                target.SetAttackActorOnSight(False)
            EndIf
            If !SightIsSet(target)
                StorageUtil.UnsetIntValue(target, key)
            EndIf
        EndIf
        Return
    EndIf
    If target && PermitSight(target, apply)
        target.SetAttackActorOnSight(apply)
        FinishSight(target, apply)
    EndIf
EndFunction

bool Function CanBuy(Quest owner, int choice, int session) global native
bool Function ApplyPool63(Quest owner, int choice, int session) global native
int Function Purchase(Quest host, int choice, int session) global
    PlayerSuccubusQuestScript owner = host as PlayerSuccubusQuestScript
    If !CanBuy(owner, choice, session)
        Return 0
    EndIf
    int ticket = owner.BeginStrongBodyMenu()
    If ticket <= 0
        Return 0
    EndIf
    owner.Satiety(0.0)
    int result = 0
    If owner.IsStrongBodyMenuCurrent(ticket) && CanBuy(owner, choice, session)
        float price = 1000.0
        If choice == 3
            price = 3000.0
        EndIf
        string poolKey = "PSQ_Growth_StrongBody_Health"
        If choice == 5
            poolKey = "PSQ_Growth_StrongBody_Stamina"
        EndIf
        If choice >= 4 && StorageUtil.GetIntValue(owner.PlayerRef, poolKey, 0) > 2147483637
            result = 0
        ElseIf choice == 2 && (!Game.GetFormFromFile(47377, "PSQ PlayerSuccubusQuest.esm") || StorageUtil.GetIntValue(owner.PlayerRef, "PSQ_Growth_StrongBody_CarryWeight", 0) > 2147483597)
            result = -3
        ElseIf choice == 3 && Game.GetPerkPoints() >= 255
            result = -2
        ElseIf owner.SuccubusEnergy.GetValue() < price
            result = -1
        ElseIf owner.SuccubusEnergy.Mod(-price) < 0.0
            owner.SuccubusEnergy.Mod(price)
            result = -1
        ElseIf choice >= 4 && !ApplyPool63(owner, choice, session)
            owner.SuccubusEnergy.Mod(price)
        Else
            If choice == 1
                owner.PlayerRef.SetActorValue("Magicka", owner.PlayerRef.GetBaseActorValue("Magicka") + 10.0)
            ElseIf choice == 3
                Game.AddPerkPoints(1)
            EndIf
            If choice >= 4
                StorageUtil.AdjustIntValue(owner.PlayerRef, poolKey, 10)
            Else
                owner.RecordStrongBodyPurchase(choice)
            EndIf
            owner.Satiety(0.0)
            owner.SatietyNotification(-price, False)
            result = choice
        EndIf
    EndIf
    owner.EndStrongBodyMenu(ticket)
    Return result
EndFunction




