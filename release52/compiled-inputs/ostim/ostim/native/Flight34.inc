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
    // Keep the saved fields for older scripts. Current decisions read the live graph.
    const auto backend=psq::flight::installed.load().backend;
    auto* actor=j.prop<RE::Actor>("PlayerRef");
    auto has=[actor](const char* key) {
        bool value{};
        return actor && actor->Is3DLoaded() && actor->GetGraphVariableBool(key,value);
    };
    const bool loaded=backend!=psq::flight::FlightBackend::None;
    const bool fork=backend==psq::flight::FlightBackend::OSYRN;
    j.field("WingflightHasFlyingVar").SetBool(loaded && has("Wingflight_IsFlying"));
    j.field("WingflightHasHoverVar").SetBool(fork && has("Wingflight_GroundHover"));
    j.field("WingflightHasTakeoffVar").SetBool(fork && has("Wingflight_LocalTakeoff"));
    j.field("WingflightHasLandingVar").SetBool(fork && has("Wingflight_LocalLanding"));
    j.field("WingflightHasPSQVar").SetBool(loaded && has("PSQ_WingflightAirborne"));
    return true;
}
bool ResetFlight(Job& j) {ResetProbe(j);return true;}
bool DisconnectFlight(Job& j) {
    j.field("WingflightBridgeReady").SetBool(false);
    InvalidatePublication(j);
    return true;
}
// Existing saves can still call this ABI. Only a bridge that announced Ready receives policy updates.
bool RefreshFlight(Job& j,int load,int gen,float now) {
    auto* player=j.prop<RE::Actor>("PlayerRef");
    if (!player || j.flag("UninstallPrepared") || j.flag("UninstallCleanupBusy") ||
        external33::PluginVersion(nullptr,"Wingflight")<0) return true;
    if (load!=j.integer("PSQLoadEpoch") || gen!=j.integer("WingflightProbeGeneration")) return true;
    if (j.integer("WingflightProbeLoadEpoch")!=load) {
        ResetProbe(j);
        DisconnectFlight(j);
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
        if (was && !ready) ResetProbe(j);
        if (!was || !ready) InvalidatePublication(j);
        if (ready) external33::SyncFlight(nullptr,j.quest);
    } else if (status=="wings") {
        if (auto* g=j.prop<RE::TESGlobal>("HasWing")) {
            g->value=value;
            UpdateJump(j);
        }
    } else if (status=="blocked") {
        RE::SendHUDMessage::ShowHUDMessage(value==1.f?psq::localization::Display("未发现已注册的翅膀；请检查 Wingflight 翅膀配置。", "No registered wings are found; check the Wingflight wings configuration.", "登録された翼は見つかりません; Wingflight の翼設定をチェックしてください。", "未發現已註冊的翅膀；請檢查 Wingflight 翅膀配置。", "등록된 날개는 찾을 수 없습니다; Wingflight 날개 설정 확인하십시오."):
            value==2.f?psq::localization::Display("当前 PSQ 飞行能力已暂停，请检查等级或等待外观流程结束。", "The current PSQ flight capacity has been suspended, please check the rating or wait for the outlook process to end.", "PSQ の現在のフライト容量は中止されており、レベルをチェックするか、外観プロセスの終了を待つようにしてください。", "當前 PSQ 飛行能力已暫停，請檢查等級或等待外觀流程結束。", "현재 PSQ 비행 능력이 중단되었으므로 등급을 확인하거나 외관 과정이 끝날 때까지 기다리십시오."):
            psq::localization::Display("当前状态无法起飞，请确认角色可行动且已正确安装飞行资源。", "Current state is unable to start, check that the character is operational and the flight resource has been properly installed.", "現在の状態は出発できないので、キャラクターが動作可能で、フライトリソースが正しくインストールされていることを確認してください。", "當前狀態無法起飛，請確認角色可行動且已正確安裝飛行資源。", "현재 상태는 출발할 수 없으며, 캐릭터가 작동 가능하고 비행 자원이 올바르게 설치되어 있는지 확인하십시오."));
    }
    return true;
}