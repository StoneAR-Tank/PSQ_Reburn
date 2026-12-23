#pragma once
namespace psq::flight {
inline const char* title(FlightBackend backend) {
    using psq::localization::Display;
    switch (backend) {
    case FlightBackend::WingFlight045: return "WingFlight 0.4.5+";
    case FlightBackend::OSYRN: return "OSYRN Female Flight 0.2.3";
    case FlightBackend::WingFlightLegacy: return Display("WingFlight 旧版","WingFlight (legacy)","WingFlight 旧版","WingFlight 舊版","WingFlight 이전 버전");
    default: return Display("未检测到飞行插件","No flight plugin loaded","飛行プラグイン未検出","未偵測到飛行插件","비행 플러그인 없음");
    }
}
inline const char* status(FlightBackend backend, bool ready, bool awu) {
    using psq::localization::Display;
    if (backend == FlightBackend::None) return title(backend);
    if (!ready) return Display("飞行行为图未就绪，请检查 BDI","Flight graph unavailable. Check BDI.","飛行グラフ未準備。BDI を確認してください","飛行行為圖未就緒，請檢查 BDI","비행 그래프 미준비. BDI를 확인하세요");
    if (backend == FlightBackend::WingFlight045) return Display("已就绪 · 静态／UBE 翅膀、AWU 和吸血鬼大君","Ready · static/UBE wings, AWU and Vampire Lord","準備完了 · 静的翼／UBE、AWU、吸血鬼の王","已就緒 · 靜態／UBE 翅膀、AWU 和吸血鬼大君","준비됨 · 일반/UBE 날개, AWU, 뱀파이어 로드");
    if (backend == FlightBackend::OSYRN && !awu) return Display("静态翅膀无法起飞，请在变身设置中选择 AWU 动态翅膀","For takeoff, select AWU wings in Transformation Settings","離陸には変身設定で AWU の可動翼を選択してください","靜態翅膀無法起飛，請在變身設定中選擇 AWU 動態翅膀","이륙하려면 변신 설정에서 AWU 날개를 선택하세요");
    if (backend == FlightBackend::OSYRN) return Display("已就绪 · 已选择 AWU 动态翅膀","Ready · AWU wings selected","準備完了 · AWU の可動翼を選択中","已就緒 · 已選擇 AWU 動態翅膀","준비됨 · AWU 날개 선택됨");
    return Display("旧版飞行行为图已就绪","Legacy flight graph ready","旧版飛行グラフ準備完了","舊版飛行行為圖已就緒","이전 비행 그래프 준비됨");
}
inline const char* controls() {
    return psq::localization::Display("飞行开关和按键由飞行模组管理","Set flight controls in the flight mod menu","飛行の有効化とキー設定は飛行 Mod 側で行います","飛行開關和按鍵由飛行模組管理","비행 기능과 단축키는 비행 모드에서 설정하세요");
}
inline const char* warning() {
    return psq::localization::Display("检测到混装的飞行文件，请检查 MO2 覆盖顺序","Mixed flight files detected. Check mod priority.","飛行ファイルの混在を検出。優先順位を確認してください","偵測到混裝的飛行檔案，請檢查 MO2 覆蓋順序","비행 파일 혼용 감지. 모드 우선순위를 확인하세요");
}
}
