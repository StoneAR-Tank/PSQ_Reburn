# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.47-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**踏入天際的暗夜，喚醒潛藏於血脈中的魅魔之力。**

**PSQ Reburn** 是《上古卷軸 V：無界天際 特別版》的魅魔系統重製模組，承襲自經典原作 *PSQ PlayerSuccubusQuest* 及社群歷代漢化與整合成果，並在底層架構、變身體驗與多框架相容上進行全面翻新。

在凡俗之軀與魅魔真身之間自如切換，汲取生命與慾望之力不斷蛻變，自由混搭專屬於你的暗夜姿容與武裝，以全新姿態主宰天際。

---

## 取得與版本

**目前最新版本：`v0.47`** · 👉 **[前往 Releases 頁面下載 PSQ Reburn](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.47)**

- **FOMOD 安裝包（推薦）**：適合絕大多數玩家。透過 MO2 安裝精靈，依需求勾選語言、互動框架、魅魔面板解析度及相容元件。
- **完整版 ZIP**：收錄全部路線的基礎檔案與選用元件，適合習慣手動整理檔案的進階玩家。

> [!NOTE]
> **多語言支援**：安裝時可自由選擇 **简体中文、繁體中文、English、日本語、한국어**。如需切換語言，於 MO2 中重新安裝並覆蓋，隨後重啟遊戲即可。

### v0.47 更新亮點

- **三框架獨立路線**：FOMOD 安裝器現已分別提供 **SexLab 1.63**、**SexLab P+** 與 **OStim Standalone** 獨立選項，安裝路線更明確。
- **魅魔面板與紋身最佳化**：微調面板顯示、紋身規則與能力設定，日常操作更順手。
- **變身恢復更穩健**：進一步改善變身切回原形時的狀態與外觀恢復處理。

---

## 核心特色

- **汲取與蛻變：十階魅魔成長體系**  
  透過互動汲取能量，從初生魅魔一路晉升至 10 級「魅魔女神」。在專屬**魅魔面板**中即可隨時檢視成長進度與能量儲備，並直覺查閱毀滅、幻術、變化、恢復四大學派魅魔法術的習得條件。
- **千面姿容：高自由度變身訂製**  
  上衣、靴子、手套、犄角、尾巴與雙翼皆可獨立拆選、自由混搭。面板內可直接微調變身後的身高、胸圍與臀部比例，PSQ 管理的魅魔紋身亦可設為「僅於變身時顯現」。搭配 **Body Change NG** 後，更能為普通形態與魅魔形態分別指定專屬身形與皮膚。
- **掌中魔典：直覺化的魅魔面板**  
  告別繁瑣的層層選單——直接在面板中為夜視、變身／解除變身與 FHU 消化綁定快捷鍵；支援手動或自動領取藥劑，並調配魅魔汁液與毒液。其餘細項設定仍可隨時於 MCM 中調整。
- **隨心擴充：豐富的暗夜生態**  
  本體內建魅魔眷屬、使魔契約、魅魔商人與可選的飽食模式。無論你想振翼高飛、啟用 TRX 扶她外觀，或為法術換上更華麗的視覺特效，皆可依個人玩法按需選裝。

📖 **[查閱魅魔等級與能力圖鑑](docs/succubus-ranks.zh-TW.md)**（基準版本：v0.29）  
📖 **[查閱魅魔法術與能力指南](docs/succubus-spells.zh-TW.md)**（基準版本：v0.32，部分能力與習得方式已於後續版本微調）

---

## 前置需求

### 必備環境

- **遊戲與底層**：Skyrim SE、與遊戲版本嚴格匹配的 **SKSE64** 與 **Address Library**、**SkyUI**、**PapyrusUtil**、**Heels Sound**。
- **互動框架（三選一）**：**SexLab SE 1.63**、**SexLab P+ 2.19.0**，或 **OStim Standalone 7.5.2a**（及相容版本），並另行安裝所選框架所需的動作包與前置。
- **慾望系統（啟用慾望相關功能時必備）**：如 **SLO Aroused NG** 或 **OSL Aroused** 及其各自前置。

> [!IMPORTANT]
> `v0.47` 隨本體內建 C++ 原生元件（用於驅動魅魔面板、變身流程與獨立服裝接入），請務必確認已安裝與你目前遊戲版本匹配的 **SKSE64** 與 **Address Library**。

### 按需選裝（獨立擴充與連動）

獨立服裝、飛行及其他擴充功能需另行安裝對應模組本體，具體請核對各模組原址的版本要求：

| 擴充方向 | 對應模組與說明 |
| --- | --- |
| **身體與服裝** | RaceMenu、CBBE 3BA、XPMSSE、BodySlide，以及服裝要求的 CBPC 或 FSMP；UBE 用戶請選用匹配 UBE 的服裝與補丁。 |
| **動作擴充** | Open Animation Replacer（OAR）；部分獨立動作需另行安裝。 |
| **雙形態身形與皮膚** | **Body Change NG 1.3.8** 及其前置。PSQ 內含相容檔案，本體需單獨安裝。 |
| **扶她外觀** | **SOS - TRX - Futanari Addon** 及其前置（未安裝則該功能不可用）。 |
| **振翼飛行** | **Wingflight** 或 **OSYRN** 及其前置，需單獨安裝並使用其內建選單與按鍵。 |
| **法術特效相容** | 按需安裝 **Mysticism 2.4.2** 或 **Strange Runes 3.7.3**（部分特效同樣依賴對應版本的 Address Library）。 |
| **感知與眷屬外觀** | **powerofthree's Papyrus Extender** 及其前置（用於能量感知、眷屬眼睛等功能）。 |
| **Apropos 2 連動** | SexLab / P+ 用戶請依實際安裝版本，在「原版」或「Patch 1.0023」相容元件中**二選一**。 |
| **TDF 連動** | SexLab / P+ 用戶可選裝 **TDF Enhanced Prostitution** 相容元件（TDF 本體另裝）。 |
| **其他生態連動** | FHU、SLSO、EFF／NFF、iNeed、Mannaz 等，依個人整合需求選裝。 |

---

## 安裝、升級與卸載

> [!WARNING]
> **舊檔升級前務必做好存檔安全準備**：於遊戲中結束所有互動、解除變身並安全落地 → 另存新檔 → 備份該存檔的 `.ess` 與配套 `.skse` 檔案 → 結束遊戲。

### 安裝與升級步驟

1. **準備前置**：裝好必備環境及你需要的獨立服裝、擴充模組。
2. **透過 MO2 安裝**：安裝 `v0.47`，並**停用舊版 PSQ 及舊累積補丁**。在 FOMOD 精靈中依序選擇語言、互動框架（SexLab 1.63 / SexLab P+ / OStim）、魅魔面板版面與服裝工程。
3. **啟用外掛**：確保啟用隨本體安裝的 `PSQ External Resume.esp`。使用完整版 ZIP 手動安裝的玩家，請查閱壓縮包內的《完整版手動安裝說明》。
4. **建置身形與驗收**：若安裝了獨立變身服裝，在 BodySlide 中選擇與角色一致的身體預設建置對應 PSQ 服裝；**啟用身形切換功能時請務必勾選 `Build Morphs（建立變形）`**。進遊戲後，於 PSQ 的 MCM 相容頁確認各項模組已正確辨識。

### 安全卸載

卸載前請先退出變身與互動狀態、取回個人儲物空間內的物品，並在 MCM「開關」頁執行**卸載準備**。建議保留清理前的歷史存檔以防萬一。

---

## 變身服裝取得

PSQ 本體已內建 **Hiroshi／X 魅魔** 的變身資源。以下獨立服裝皆可依喜好自由選裝，無須全部下載（部分頁面需登入帳號或開啟成人內容顯示）：

| 服裝名稱 | 下載原址 | 安裝提示 |
| --- | --- | --- |
| **DX Succubus** | [SE 原版](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | 原版提供基礎資源；CBBE 或 UBE 用戶請依頁面說明加裝對應身形版。 |
| **Helena Succubus** | [服裝發布頁](https://rektas.wixsite.com/website/post/helena-succubus) | 下載與你身形匹配的 SE 版本。 |
| **SucubusSister Shinano** | [lilyrim 發布頁](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | 依頁面說明安裝所需身體與物理前置。 |
| **TERA Succubus Armor（Harry TERA）** | [作者原址](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 移植頁](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | 依頁面說明安裝對應版本及前置。 |

安裝完成後，可於 PSQ 的 MCM 相容頁檢查辨識狀態，並在 BodySlide 中匹配身體預設建置服裝（勾選 **Build Morphs**）。

---

## MO2 推薦排序

**左側模組清單**請依下列順序由上至下排列（同名檔案衝突時，位置靠下者覆蓋生效）：

1. 基礎前置、身體模型、骨骼與物理引擎
2. 所選框架（SexLab / P+ / OStim）、對應動作包及慾望模組
3. 使用的 Body Change NG、TRX 及獨立變身服裝原作
4. **PSQ Reburn**（讓 PSQ 的相容檔案覆蓋對應原作）
5. 目前版本的專用補丁及新生成的 BodySlide 輸出
6. **Wingflight 或 OSYRN**（若啟用飛行，請置於 PSQ 之後，確保飛行模組的 `Wingflight.dll` 覆蓋 PSQ 內建相容橋）

**右側外掛清單**僅啟用實際安裝元件對應的外掛，並留意是否存在缺失前置。實際生效的覆蓋關係可於 MO2 的「衝突」分頁中核對。

---

## 致謝（Credits）

- **ojanen** — 經典原作 [PSQ PlayerSuccubusQuest for SexLab](https://www.loverslab.com/files/file/667-psq-playersuccubusquest-for-sexlab/)。
- **PSQ 歷代漢化與整合版本的作者及貢獻者** — 感謝前人打下的堅實基礎。
- **零式** — 早期 PSQ 中文翻譯。
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 作者與貢獻者** — 雙形態身形與皮膚切換框架。
- **TRX Futanari SOS Addon 作者與貢獻者** — 扶她裝備與貼圖資源。
- **所有服裝、動作、模型、貼圖、音效、框架及相容模組的創作者** — 感謝各位的精彩作品。
- **[yuboge](https://github.com/yuboge) 與 [DouerGan](https://github.com/DouerGan)** — 感謝持續回報問題、提供深度分析與修復建議；同樣感謝每一位回報錯誤、協助模組完善的玩家。
- **StoneAR-Tank** — PSQ Reburn 的重製開發、整合與發布（進化紋樣採用 AI 輔助設計）。

*各引用資源的版權與授權均歸其原作者所有。*

---

## 支持專案

PSQ Reburn 永久免費發布。如果你喜歡這場暗夜之旅，歡迎透過 [Patreon](https://www.patreon.com/c/StoneAS) 或 [愛發電](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) 請作者喝杯咖啡，感謝每一份支持！
