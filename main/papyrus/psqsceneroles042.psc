Scriptname PSQSceneRoles042 Hidden Native

; Framework calls stay on serializable Papyrus frames.
Int Function WantedSlot(Int partnerSex, Int firstGender, Int secondGender) Global Native
Bool Function Enabled() Global Native
Bool Function ClaimGear(Quest thread) Global Native
Bool Function ClaimStage(Quest thread) Global Native

Bool Function TryStartFeed(SexLabFramework framework, Actor partner) Global
    If !Enabled()
        Return False
    EndIf
    Actor player = Game.GetPlayer()
    If !framework || !partner || !player || partner == player || partner.IsChild() || player.IsChild()
        Return True
    EndIf
    If !PSQRoleGate046.IsHumanPairActor(partner)
        Return False
    EndIf
    Actor[] pair = new Actor[2]
    pair[0] = player
    pair[1] = partner
    sslBaseAnimation[] emptyAnims
    Int tid = PSQRoleGate046.StartPair(framework, pair, emptyAnims, partner)
    If tid < 0
        NotifyDeclined(framework, partner)
    EndIf
    Return True
EndFunction

Function Handle(Quest sender, Int phase) Global
    PlayerSuccubusQuestScript psq = Game.GetFormFromFile(0xD62, "PSQ PlayerSuccubusQuest.esm") as PlayerSuccubusQuestScript
    Actor player = Game.GetPlayer()
    If !psq || !player
        Return
    EndIf
    sslThreadController thread = sender as sslThreadController
    Form owner = StorageUtil.GetFormValue(player, "PSQ_RoleGearOwner042")
    If phase >= 2
        If phase == 2
            If thread
                PSQSceneQueue.DropRole(thread)
            EndIf
        EndIf
        If owner
            ReleaseOwned048(psq,player,owner,thread,phase)
        EndIf
        Return
    EndIf
    If !Enabled() || !thread || !psq.PlayerIsSuccubus || psq.PlayerIsSuccubus.GetValueInt() != 1
        Return
    EndIf
    Actor[] pair = thread.Positions
    If pair.Length != 2
        Return
    EndIf
    Int current = pair.Find(player)
    If current < 0
        Return
    EndIf
    Actor other = pair[1-current]
    If !other || other == player || !PSQRoleGate046.IsHumanPairActor(other) || other.IsChild() || player.IsChild()
        Return
    EndIf
    sslBaseAnimation bound = thread.Animation
    If phase == 0 && !bound
        sslBaseAnimation[] forced = thread.GetForcedAnimations()
        If forced && forced.Length == 1
            bound = forced[0]
        EndIf
    EndIf
    Int sex = PSQSceneQueue.ReadRole(thread, other, bound, current, phase)
    If sex < 0
        sex = PSQRoleGate046.PartnerRole(psq.SexLab, other)
    EndIf
    If sex < 0
        If phase == 1
            thread.EndAnimation(True)
        EndIf
        Return
    EndIf
    If phase == 0 || phase == 1
        If sex == 1 && !owner
            EquipRole048(psq,player,thread)
        EndIf
        If phase == 0
            Return
        EndIf
    EndIf
    sslBaseAnimation anim = thread.Animation
    If !anim
        Return
    EndIf
    If !ClaimStage(thread) || !Enabled()
        Return
    EndIf
    If !PSQRoleGate046.Mixed(anim)
        sslBaseAnimation replacement = PSQRoleGate046.Pick(psq.SexLab.GetAnimationsByDefault(1, 1, thread.IsAggressive, False, True), sex)
        If replacement
            sslBaseAnimation[] allowed = new sslBaseAnimation[1]
            allowed[0] = replacement
            thread.SetAnimations(allowed)
            thread.SetAnimation(0)
            anim = thread.Animation
        EndIf
        If !PSQRoleGate046.Mixed(anim)
            thread.EndAnimation(True)
            Return
        EndIf
    EndIf
    Int wanted = WantedSlot(sex, anim.GetGender(0), anim.GetGender(1))
    If wanted >= 0 && Enabled() && thread.GetPlayerPosition() != wanted
        thread.ChangePositions(False)
    EndIf
    Debug.Trace("[PSQ roles] partner sex=" + sex + " requested=" + wanted + " actual=" + thread.GetPlayerPosition())
EndFunction


Bool Function LethalAllowed(Bool enabled, Bool marked) Global
    Return enabled && marked
EndFunction

Function NotifyDeclined(SexLabFramework sl, Actor partner) Global
    Bool bothMale = False
    If PSQRoleGate046.EffectiveSex(sl, Game.GetPlayer()) == 0
        bothMale = PSQRoleGate046.EffectiveSex(sl, partner) == 0
    EndIf
    String code = MiscUtil.ReadFromFile("Data/SKSE/Plugins/PSQ/Language.txt")
    code = StringUtil.Substring(code, 0, 2)
    String msg
    If code == "en"
        If bothMale
            msg = "PSQ: Both actors have male roles. Check SexLab gender overrides or equipped attachments."
        Else
            msg = "PSQ: SexLab could not start the scene. Check available animations and busy actors."
        EndIf
    ElseIf code == "ja"
        If bothMale
            msg = "PSQ：両者が男性役です。SexLabの性別設定と装備を確認してください。"
        Else
            msg = "PSQ：シーンを開始できません。対応アニメーションと参加者の状態を確認してください。"
        EndIf
    ElseIf code == "tw"
        If bothMale
            msg = "PSQ：雙方均為男性位，請檢查 SexLab 性別覆寫與已裝備的掛件。"
        Else
            msg = "PSQ：場景未能啟動，請檢查可用動畫及角色是否忙碌。"
        EndIf
    ElseIf code == "ko"
        If bothMale
            msg = "PSQ: 두 배우 모두 남성 역할입니다. SexLab 성별 설정과 장착물을 확인하세요."
        Else
            msg = "PSQ: 장면을 시작할 수 없습니다. 사용 가능한 애니메이션과 배우 상태를 확인하세요."
        EndIf
    Else
        If bothMale
            msg = "PSQ：双方均为男性位，请检查 SexLab 性别覆盖与已装备的挂件。"
        Else
            msg = "PSQ：场景未能启动，请检查可用动画及角色是否忙碌。"
        EndIf
    EndIf
    Debug.Notification(msg)
EndFunction

Function ReleaseOwned048(PlayerSuccubusQuestScript psq, Actor player, Form owner, sslThreadController thread, Int phase) Global
    If phase == 2
        If owner != thread
            Return
        EndIf
    ElseIf phase == 3
        If Enabled()
            Return
        EndIf
    ElseIf phase == 4
        If Enabled() && psq.SexLab
            If psq.SexLab.GetActorController(player) == owner
                Return
            EndIf
        EndIf
    Else
        Return
    EndIf
    If StorageUtil.GetFormValue(player, "PSQ_RoleGearOwner042") != owner
        Return
    EndIf
    StorageUtil.UnsetFormValue(player,"PSQ_RoleGearOwner042")
    Form issued = StorageUtil.GetFormValue(player,"PSQ_RoleGearItem046")
    StorageUtil.UnsetFormValue(player,"PSQ_RoleGearItem046")
    If issued && issued != StorageUtil.GetFormValue(player,"PSQ_TRXFutaItem")
        Return
    EndIf
    If StorageUtil.GetIntValue(player,"PSQ_HasPenis") != 0
        psq.RemoveTRXFuta(player,True)
    EndIf
EndFunction

Function EquipRole048(PlayerSuccubusQuestScript psq,Actor player,sslThreadController thread) Global
    If PSQRoleGate046.EffectiveSex(psq.SexLab,player) != 1 || !ClaimGear(thread)
        Return
    EndIf
    If StorageUtil.GetIntValue(player,"PSQ_HasPenis") != 0 || StorageUtil.GetFormValue(player,"PSQ_TRXFutaItem")
        Return
    EndIf
    Armor worn = player.GetWornForm(4194304) as Armor
    If worn
        If worn == psq.GetSelectedTRXFuta(psq.IsHenshined) || worn == Game.GetFormFromFile(0xCBF5, "PSQ PlayerSuccubusQuest.esm")
            Return
        EndIf
    EndIf
    StorageUtil.SetFormValue(player,"PSQ_RoleGearOwner042",thread)
    Bool equipped = psq.EquipTRXFuta(player,psq.IsHenshined)
    Form owner = StorageUtil.GetFormValue(player,"PSQ_RoleGearOwner042")
    If owner == thread
        If equipped
            StorageUtil.SetFormValue(player,"PSQ_RoleGearItem046",StorageUtil.GetFormValue(player,"PSQ_TRXFutaItem"))
        Else
            StorageUtil.UnsetFormValue(player,"PSQ_RoleGearOwner042")
        EndIf
    ElseIf !owner && equipped
        psq.RemoveTRXFuta(player,True)
    EndIf
EndFunction
