# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

PSQ Reburn 是《上古卷軸 V：無界天際特別版》的魅魔系統模組，基於 PSQ PlayerSuccubusQuest 和既有漢化、整合版本繼續製作。

成為魅魔，在普通形態與魅魔形態之間切換，透過吸取能量成長，並搭配自己喜歡的外觀與服裝。

**目前版本：v0.47**

[下載 PSQ Reburn](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.47)

下載頁面提供完整版和 FOMOD 安裝包。一般玩家推薦使用 FOMOD，在安裝時選擇需要的組件；完整版包含可手動選擇的組件。獨立服裝、飛行或其他可選功能仍需另裝對應模組。

**遊戲語言**：安裝時可選擇簡體中文、英文、日文、繁體中文或韓文。更換語言時，請在 MO2 重新安裝並重新啟動遊戲。

## v0.47 主要變更

本次更新調整了魅魔面板、紋身和能力設定，並改善變身恢復的處理。安裝器現在分別提供 SexLab 1.63、SexLab P+ 和 OStim Standalone 選項。

## 功能介紹

- **成長和學法術。** 透過互動吸取能量，最高升到 10 級。魅魔面板能查看成長、能量，以及毀滅、幻術、變化和恢復四系法術的學習條件。
- **搭配變身外觀。** 上衣、靴子、手套、角、尾巴和翅膀可以分開選。身高、胸部和臀部比例能在面板調整，也可以設定 PSQ 管理的紋身只在變身時顯示。安裝 Body Change NG 後，兩種形態可以分別選擇身形和皮膚。
- **面板裡的常用操作。** 可以為夜視、變身／解除變身和 FHU 消化設定快捷鍵，手動或自動領取藥劑，並合成魅魔汁液和毒液。其餘 PSQ 設定在 MCM 裡調整。
- **按玩法選裝。** 本體有眷屬、使魔、魅魔商人和可選的飽食模式。需要飛行、TRX 外觀或法術特效時，再安裝對應模組與相容組件。

📖 [查看魅魔等級與能力圖表](docs/succubus-ranks.zh-TW.md)（v0.29）

📖 [查看魅魔法術說明圖表](docs/succubus-spells.zh-TW.md)（基於 v0.32；部分能力與法術學習方式在後續版本中已有調整）

## 前置需求

基本玩法需要 Skyrim SE、與遊戲版本相符的 SKSE64 和 Address Library，以及 SkyUI、PapyrusUtil、Heels Sound。SexLab SE 1.63、P+ 2.19.0 或 OStim Standalone 7.5.2a（及相容版本）請擇一安裝，並安裝所選框架需要的動作和前置。

使用慾望相關功能還需要相應的慾望模組，例如 SLO Aroused NG 或 OSL Aroused，以及它們各自的前置。

### 按需安裝

- **身體與服裝**：RaceMenu、CBBE 3BA、XPMSSE、BodySlide，以及服裝要求的 CBPC 或 FSMP。使用 UBE 身體時，請選擇與 UBE 相符的服裝和補丁。
- **動作**：Open Animation Replacer（OAR）。部分獨立動作需另行安裝。
- **身形與皮膚切換**：Body Change NG 1.3.8 及其前置。PSQ 提供對應相容檔案，但仍需單獨安裝 Body Change NG 本體。
- **扶她外觀**：SOS - TRX - Futanari Addon 及其前置。不安裝時，此功能不可用。
- **飛行**：Wingflight 或 OSYRN 及其前置，需單獨安裝並使用其選單和按鍵。
- **魅魔法術外觀相容**：按需安裝 Mysticism 2.4.2 或 Strange Runes 3.7.3；部分特效還需要與遊戲版本相符的 Address Library。
- **能量感知、眷屬眼睛等功能**：powerofthree's Papyrus Extender 及其前置。
- **TDF 連動**：SexLab / P+ 使用者可為 TDF Enhanced Prostitution 選擇相容組件，TDF 本體需另行安裝。
- **其他連動**：FHU、SLSO、EFF／NFF、iNeed、Mannaz 等可按需安裝。

所有前置請選擇與自己遊戲版本相符的版本，並查看各自頁面的安裝要求。

使用 SexLab / P+ 和 Apropos 2 時，依已安裝版本擇一安裝原版或 Patch 1.0023 的相容組件。

## 安裝與升級

1. 舊存檔更新前，先結束互動、解除變身並降落。另存並備份 .ess 和對應的 .skse，再退出遊戲。
2. 安裝前置後，用 MO2 安裝 v0.47，停用舊 PSQ 和舊累積補丁。在 FOMOD 選擇語言，以及自己使用的 SexLab 1.63、SexLab P+ 或 OStim，再選擇面板與服裝專案。啟用隨本體安裝的 PSQ External Resume.esp。手動安裝請參閱完整版 ZIP 裡的說明。
3. 安裝想用的服裝原作，在 BodySlide 依自己的身形預設建置。使用身形切換時勾選 Build Morphs，啟動遊戲後在 PSQ 的 MCM 相容頁確認辨識狀況。

解除安裝前請先退出變身和互動，取回個人儲物，並在 MCM 開關頁執行解除安裝準備。建議保留清理前的存檔。

## 服裝下載

以下服裝可按喜好選擇，不需要全部安裝。部分頁面可能需要登入或開啟成人內容顯示。

| 服裝 | 下載頁面 | 安裝提示 |
| --- | --- | --- |
| DX Succubus | [SE 原版](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | 原版提供基礎資源；CBBE 或 UBE 使用者請按頁面要求安裝相應身形版本。 |
| Helena Succubus | [服裝頁面](https://rektas.wixsite.com/website/post/helena-succubus) | 選擇適合自己身體的 SE 版本。 |
| SucubusSister Shinano | [lilyrim 發布頁面](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | 按頁面說明安裝所需身體及物理前置。 |
| TERA Succubus Armor（Harry TERA） | [作者頁面](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 移植頁面](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | 按頁面要求安裝對應版本及前置。 |

PSQ 本體已包含 Hiroshi／X 魅魔的變身資源。

裝好服裝後，可在 PSQ 的 MCM 相容頁面查看是否識別。使用 BodySlide 時，選擇與身體相同的預設，構建對應的 PSQ 服裝，並勾選 **Build Morphs（建立變形）**。

## MO2 推薦排序

**左側模組清單**依下列順序由上往下排列。同名檔案有衝突時，通常是位置較下方的模組生效。

1. 基本前置、身形、骨架和物理模組。
2. 所選的 SexLab、P+ 或 OStim，以及使用的動作和慾望模組。
3. 用到的 Body Change NG、TRX 和獨立服裝。
4. **PSQ Reburn**，讓 PSQ 的相容檔案覆蓋對應原作。
5. 目前版本的專用補丁與新建置的 BodySlide 輸出。
6. 使用 Wingflight 或 OSYRN 時，放在 PSQ 下方，讓飛行模組的 Wingflight.dll 覆蓋 PSQ 的相容橋接檔。

**右側插件清單**要啟用實際安裝的插件，並檢查有沒有缺少主檔。可以在 MO2 的衝突頁確認實際生效的檔案。

## 更多說明

v0.47 的 C++ 原生組件隨本體安裝，用於魅魔面板、變身和獨立服裝接入。請安裝與遊戲版本相符的 SKSE64 和 Address Library。

## 致謝

- **ojanen** — [PSQ PlayerSuccubusQuest for SexLab](https://www.loverslab.com/files/file/667-psq-playersuccubusquest-for-sexlab/) 原作。
- **PSQ 漢化與整合版本的作者及貢獻者** — 感謝原有漢化與整合工作。
- **零式** — 早期 PSQ 中文翻譯。
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 的作者與貢獻者** — 身形和皮膚管理。
- **TRX Futanari SOS Addon 的作者與貢獻者** — 扶她裝備和貼圖資源。
- **服裝、動作、模型、貼圖、音效、框架和其他相容模組的作者與貢獻者** — 感謝各位的創作。
- **[yuboge](https://github.com/yuboge) 與 [DouerGan](https://github.com/DouerGan)** — 感謝回報問題、提供分析與修復建議。也感謝所有回報問題、協助改進模組的玩家。
- **StoneAR-Tank** — PSQ Reburn 的修改、整合與發布。進化紋樣採用 AI 輔助設計。

各資源的權利和許可歸其原作者所有。

## 支持專案

PSQ Reburn 免費發布。如果你喜歡這個專案，歡迎透過 [Patreon](https://www.patreon.com/c/StoneAS) 或 [愛發電](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) 贊助支持，感謝！
