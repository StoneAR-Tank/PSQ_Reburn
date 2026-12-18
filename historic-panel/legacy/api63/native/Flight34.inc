void ResetProbe(Job& j,float next=0.f) {
    auto& generation=j.field("WingflightProbeGeneration");
    generation.SetSInt(static_cast<int>(static_cast<uint32_t>(generation.GetSInt())+1u));
    j.field("WingflightProbeLoadEpoch").SetSInt(j.integer("PSQLoadEpoch"));
    j.field("WingflightProbeAttempts").SetSInt(0);
    j.field("WingflightNextQueryAt").SetFloat(next);
}
void InvalidatePublication(Job& j) {
    j.field("WingflightPublishedPolicy").SetSInt(-1);
    j.field("WingflightPublishedJump").SetFloat(-1.f);
    j.field("WingflightPublishedKey").SetSInt(-1);
}
bool FlightDefinitions(Job& j) {
    bool bdi=external33::PluginVersion(nullptr,"BehaviorDataInjector")>=0;
    std::string defs;
    if (bdi && external33::PluginVersion(nullptr,"Wingflight")>=0) {
        std::ifstream file("Data/SKSE/Plugins/BehaviorDataInjector/Wingflight_BDI.json",std::ios::binary);
        defs.assign(std::istreambuf_iterator<char>(file),{});
    }
    constexpr std::pair<const char*,const char*> fields[]={
        {"WingflightHasFlyingVar","\"Wingflight_IsFlying\""},{"WingflightHasHoverVar","\"Wingflight_GroundHover\""},
        {"WingflightHasTakeoffVar","\"Wingflight_LocalTakeoff\""},{"WingflightHasLandingVar","\"Wingflight_LocalLanding\""}};
    for (auto [field,key]:fields) j.field(field).SetBool(defs.find(key)!=std::string::npos);
    j.field("WingflightHasPSQVar").SetBool(bdi && external33::HasResource("Data/SKSE/Plugins/BehaviorDataInjector/PSQ_Wingflight_BDI.json"));
    return true;
}
bool ResetFlight(Job& j) {ResetProbe(j);return true;}
bool DisconnectFlight(Job& j) {
    j.field("WingflightBridgeReady").SetBool(false);
    InvalidatePublication(j);
    return true;
}
// now is sampled by Utility in the same real-time domain as deadlines already in saves.
bool RefreshFlight(Job& j,int load,int gen,float now) {
    auto* player=j.prop<RE::Actor>("PlayerRef");
    if (!player || j.flag("UninstallPrepared") || j.flag("UninstallCleanupBusy") ||
        external33::PluginVersion(nullptr,"Wingflight")<0) return true;
    if (load!=j.integer("PSQLoadEpoch") || gen!=j.integer("WingflightProbeGeneration")) return true;
    if (j.integer("WingflightProbeLoadEpoch")!=load) {
        ResetProbe(j);
        DisconnectFlight(j);
    }
    auto& deadline=j.field("WingflightNextQueryAt");
    if (now>=deadline.GetFloat()) {
        bool ready=j.flag("WingflightBridgeReady");
        auto& attempts=j.field("WingflightProbeAttempts");
        if (ready || attempts.GetSInt()<4) {
            float delay=1.f;
            if (!ready) {
                int n=attempts.GetSInt()+1;
                attempts.SetSInt(n);
                delay=n==1?6.f:n==2?12.f:24.f;
            }
            deadline.SetFloat(now+delay);
            external33::WingSend(nullptr,player,"query",0.f);
        }
    }
    external33::SyncFlight(nullptr,j.quest);
    return true;
}
bool ReleaseJump(Job& j) {
    auto& owned=j.field("PSQJumpHeightOwned");
    if (owned.GetBool()) {
        auto* settings=RE::GameSettingCollection::GetSingleton();
        auto* height=settings?settings->GetSetting("fJumpHeightMin"):nullptr;
        if (height && std::abs(height->GetFloat()-j.field("PSQAppliedJumpHeight").GetFloat())<0.001f)
            height->SetFloat(j.field("PSQSavedJumpHeight").GetFloat());
    }
    owned.SetBool(false);
    return true;
}
bool UpdateJump(Job& j) {
    ReleaseJump(j);
    j.field("PSQJumpHeightYielded").SetBool(false);
    external33::SyncFlight(nullptr,j.quest);
    return true;
}
bool FlightReply(Job& j,String status,float value,RE::TESForm* sender,int load,int gen,float now) {
    auto* player=j.prop<RE::Actor>("PlayerRef");
    if (!player || sender!=player || load!=j.integer("PSQLoadEpoch") || gen!=j.integer("WingflightProbeGeneration")) return true;
    if (status=="Ready") {
        auto& connected=j.field("WingflightBridgeReady");
        bool was=connected.GetBool(), ready=value>=1.f;
        connected.SetBool(ready);
        if (was && !ready) ResetProbe(j,now+6.f);
        if (!was || !ready) InvalidatePublication(j);
        if (ready) external33::SyncFlight(nullptr,j.quest);
    } else if (status=="wings") {
        if (auto* g=j.prop<RE::TESGlobal>("HasWing")) {
            g->value=value;
            UpdateJump(j);
        }
    } else if (status=="blocked") {
        RE::SendHUDMessage::ShowHUDMessage(value==1.f?psq::localization::Display("未发现已注册的翅膀；请检查 Wingflight 翅膀配置。", "No registered wings are found; check the Wingflight wings configuration.", "登録された翼は見つかりません; Wingflight の翼設定をチェックしてください。", "未發現已註冊的翅膀；請檢查 Wingflight 翅膀配置。"):
            value==2.f?psq::localization::Display("当前 PSQ 飞行能力已暂停，请检查等级或等待外观流程结束。", "The current PSQ flight capacity has been suspended, please check the rating or wait for the outlook process to end.", "PSQ の現在のフライト容量は中止されており、レベルをチェックするか、外観プロセスの終了を待つようにしてください。", "當前 PSQ 飛行能力已暫停，請檢查等級或等待外觀流程結束。"):
            psq::localization::Display("当前状态无法起飞，请确认角色可行动且已正确安装飞行资源。", "Current state is unable to start, check that the character is operational and the flight resource has been properly installed.", "現在の状態は出発できないので、キャラクターが動作可能で、フライトリソースが正しくインストールされていることを確認してください。", "當前狀態無法起飛，請確認角色可行動且已正確安裝飛行資源。"));
    }
    return true;
}