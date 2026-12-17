String[] Function SceneFrameworkOptions()
    String[] Options = new String[3]
    Options[0] = "自动检测"
    Options[1] = "SexLab P+ / SE"
    Options[2] = "OStim Standalone"
    return Options
EndFunction

State FrameworkSwitchInfo
    Event OnMenuOpenST()
        Self.SetMenuDialogOptions(Self.SceneFrameworkOptions())
        Self.SetMenuDialogStartIndex(PSQ.GetSceneFrameworkMode())
        Self.SetMenuDialogDefaultIndex(0)
    EndEvent

    Event OnMenuAcceptST(Int Index)
        if PSQ.SetSceneFrameworkMode(Index)
            Self.ForcePageReset()
        else
            Self.ShowMessage("请结束当前场景，再切换互动框架。", False, "$PSQ_Accept", "$PSQ_Cancel")
        endif
    EndEvent

    Event OnDefaultST()
        if PSQ.SetSceneFrameworkMode(0)
            Self.ForcePageReset()
        endif
    EndEvent

    Event OnHighlightST()
        Self.SetInfoText("此选项控制 PSQ 启动和结算的互动框架。欲望框架在下一项独立选择。")
    EndEvent
EndState
