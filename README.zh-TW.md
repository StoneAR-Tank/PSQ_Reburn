# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.51-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**踏入天際的暗夜，喚醒潛藏於血脈中的魅魔之力。**

**PSQ Reburn** 是《上古卷軸 V：無界天際 特別版》的魅魔系統重製模組，承襲自經典原作 *PSQ PlayerSuccubusQuest* 及社群歷代漢化與整合成果，並在底層架構、變身體驗與多框架相容上進行全面翻新。

在凡俗之軀與魅魔真身之間自如切換，汲取生命與慾望之力不斷蛻變，自由混搭專屬於你的暗夜姿容與武裝，以全新姿態主宰天際。

---

## 取得與版本

**目前最新版本：`v0.51`** · 👉 **[前往 Releases 頁面下載 PSQ Reburn](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.51)**

- **FOMOD 安裝包（推薦）**：適合絕大多數玩家。透過 MO2 安裝精靈，依需求勾選語言、互動框架、魅魔面板解析度及相容元件。
- **完整版 ZIP**：收錄全部路線的基礎檔案與選用元件，適合習慣手動整理檔案的進階玩家。

> [!NOTE]
> **多語言支援**：安裝時可自由選擇 **简体中文、繁體中文、English、日本語、한국어**。如需切換語言，於 MO2 中重新安裝並覆蓋，隨後重啟遊戲即可。

### v0.51 更新亮點

- 音效與形態恢復已整合至主檔。升級前請在人形下另存，舊檔可能提示缺少三個外掛。停用舊版獨立 R1、R2、面板與音效補丁，更新時請選擇「取代」。
- 學習法術、濃縮藥劑、紋身進階與吸收龍魂時，各有獨立音效。
- 缺少可用的 BODYTRI 時，變身會略過中間過渡，直接套用目標身形預設。

---

## 核心特色

- **汲取與蛻變：十階魅魔成長體系**  
  透過互動汲取能量，從初生魅魔一路晉升至 10 級「魅魔女神」。場景吸取效果隨等級成長，並可於面板調節效率或保護戀人、配偶與眷屬免受致死傷害。在專屬**魅魔面板**中即可隨時檢視成長進度與能量儲備，並直覺查閱、修習毀滅、幻術、變化、恢復四大學派魅魔法術。
- **千面姿容：高自由度變身訂製**  
  上衣、靴子、手套、犄角、尾巴與雙翼皆可獨立拆選、自由混搭。面板內可直接微調變身後的身高、胸圍與臀部比例，PSQ 管理的魅魔紋身亦可設為「僅於變身時顯現」。搭配 **Body Change NG** 後，更能為普通形態與魅魔形態分別指定專屬身形與皮膚。
- **掌中魔典：直覺化的魅魔面板**  
  告別繁瑣的層層選單——直接在面板中為夜視、變身／解除變身與 FHU 消化綁定快捷鍵；支援手動或自動領取藥劑，並調配魅魔汁液與毒液。其餘細項設定仍可隨時於 MCM 中調整。
- **隨心擴充：豐富的暗夜生態**  
  本體內建魅魔眷屬、使魔契約、魅魔商人與可選的飽食模式。無論你想振翼高飛、啟用 TRX 扶她外觀、切換變身髮型與愛心眼，或為法術換上更華麗的視覺特效，皆可依個人玩法按需選裝。

📖 **[查閱魅魔等級與能力取得圖鑑（v0.48）](docs/succubus-ranks.zh-TW.md)**  
📖 **[查閱魅魔法術與能力指南（v0.48）](docs/succubus-spells.zh-TW.md)**

---

## 前置需求與擴充連動

### 必備核心環境

以下模組為執行 PSQ Reburn 的基礎前提，請務必選擇與目前遊戲版本（SE / AE 執行時期）嚴格匹配的版本：

| 類別 | 必備模組 | 作用與說明 |
| --- | --- | --- |
| **遊戲與腳本底層** | **[SKSE64](https://skse.silverlock.org/)** + **[Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)** | 驅動 `v0.51` 內建的 C++ 原生 DLL（負責魅魔面板、變身流程與獨立服裝接入）。 |
| **選單與腳本框架** | **[SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604)** + **[PapyrusUtil](https://www.nexusmods.com/skyrimspecialedition/mods/13048)** | 提供 MCM 設定選單、魅魔面板腳本通訊與存檔資料讀寫（卸載清理亦依賴 PapyrusUtil）。 |
| **高跟音效** | **[Heels Sound](https://www.nexusmods.com/skyrimspecialedition/mods/62502)** | 魅魔變身靴子與高跟裝備所需的音效前置。 |
| **互動框架（三選一）** | **[SexLab SE 1.63](https://www.loverslab.com/topic/91861-sexlab-framework-se/)** / **[SexLab P+ 2.19.0](https://www.loverslab.com/files/file/25318-sexlab-p/)** / **[OStim Standalone 7.5.2a](https://www.nexusmods.com/skyrimspecialedition/mods/98163)**（及相容版） | 驅動核心吸取互動；請**三選一**並於 FOMOD 中對應勾選，同時另行安裝所選框架的動作包與前置。 |
| **慾望系統** | **[SLO Aroused NG](https://www.nexusmods.com/skyrimspecialedition/mods/151502)** 或 **[OSL Aroused](https://www.nexusmods.com/skyrimspecialedition/mods/65454)**（及其前置） | 啟用慾望吸取加成、慾毒／欲瘴等慾望相關功能時必備。 |

### 按需選裝（獨立擴充與生態連動）

獨立服裝、飛行及其他擴充功能需另行安裝對應模組本體，且僅在偵測到對應外掛或介面時自動生效（具體版本要求以各模組原址為準）：

| 擴充方向 | 對應模組 | 詳細說明與設定要點 |
| --- | --- | --- |
| **身體、骨骼與物理** | **[RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080)**、**[CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174)**（或 **[UBE](https://www.nexusmods.com/skyrimspecialedition/mods/92989)**）、**[XPMSSE](https://www.nexusmods.com/skyrimspecialedition/mods/1988)**、**[BodySlide](https://www.nexusmods.com/skyrimspecialedition/mods/201)**、**[CBPC](https://www.nexusmods.com/skyrimspecialedition/mods/21224)** / **[FSMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339)** | 變身服裝、紋身疊加層與物理擺動的基礎環境。使用 **UBE** 身形時，需安裝 UBE 本體、對應皮膚／預設，並在 FOMOD 中勾選 UBE 服裝選項。 |
| **動作與行為生成** | **[Open Animation Replacer（OAR）](https://www.nexusmods.com/skyrimspecialedition/mods/92109)**、**[Nemesis](https://www.nexusmods.com/skyrimspecialedition/mods/60033)** / **[Pandora](https://www.nexusmods.com/skyrimspecialedition/mods/133232)** | 執行變身動作與框架動作所需；部分獨立動作（如接吻動畫包）需另行安裝並重新生成行為。 |
| **雙形態身形與皮膚切換** | **[Body Change NG 1.3.8](https://github.com/compilecraftworks/Body-Change-NG)**（及其前置） | 實現普通形態與魅魔形態分別指定身形預設與皮膚。PSQ 內含 `1.3.8.1 / API4` 介面相容檔案，需獨立安裝本體並讓 PSQ 覆蓋；要求匹配的 RaceMenu、Address Library、`iBodyMorphMode = 0`，且身體與服裝需於 BodySlide 中使用 `Zeroed Sliders` 並勾選 **Build Morphs**。 |
| **變身髮型與眼睛外觀** | **[BDOR Hairstyles](https://www.patreon.com/dint999/posts/wip-bdor-hair-se-67159749)**、**[Tullius Eyes](https://gall.dcinside.com/mgallery/board/view/?id=tullius&no=454007)** | 分別提供變身髮型庫與愛心眼材質（玩家變身與眷屬眼睛共用；眷屬眼睛需同時安裝 Papyrus Extender）。 |
| **翅膀與惡魔角擴充** | **[Animated Wings Ultimate（AWU）](https://www.nexusmods.com/skyrimspecialedition/mods/34571)**、**[Pei Style Horns](https://www.loverslab.com/files/file/19056-daedric-peisexybono-style-horn-pack/)**（`DPstylehorn.esp`） | AWU 提供 80+ 款動態翅膀可選；Pei Style Horns 提供額外惡魔角（完整／斷角）選項。 |
| **振翼飛行** | **[Wingflight](https://www.nexusmods.com/skyrimspecialedition/mods/194587)** 或 **[OSYRN](https://www.nexusmods.com/skyrimspecialedition/mods/196155)**（及其前置） | 獨立安裝並使用其內建選單與按鍵；MO2 左側需排於 **PSQ Reburn 之後**，確保其 `Wingflight.dll` 覆蓋 PSQ 相容橋。 |
| **扶她外觀** | **[SOS - TRX - Futanari Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455)**（及其前置） | 僅適用於女性角色；未安裝時相關功能不可用。UBE 角色請使用 UBE 自身身體附件。 |
| **法術視覺特效** | **[Mysticism 2.4.2](https://www.nexusmods.com/skyrimspecialedition/mods/27839)**、**[Strange Runes 3.7.3](https://www.nexusmods.com/skyrimspecialedition/mods/19456)** | 按需安裝並於 FOMOD 中勾選對應相容元件，為魅魔元素法術提供特效與奇異符文支援（部分特效同樣依賴對應版本的 Address Library）。 |
| **感知與介面擴充** | **[powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854)**、**[UIExtensions](https://www.nexusmods.com/skyrimspecialedition/mods/17561)** | Papyrus Extender 為「能量感知」「眷屬眼睛」等功能必備；UIExtensions 為部分傳統彈窗選單（如舊版學習／強體介面）依賴。 |
| **Apropos 2 損傷修復** | **[Apropos 2](https://www.loverslab.com/files/file/7289-apropos-2/)**（原版 / Patch 1.0023） | 僅限 SexLab / P+；在 FOMOD 中依已裝版本**二選一**。使用 `Patch 1.0023` 時，損傷修復還會同步清除損傷造成的身體變形。 |
| **TDF 連動** | **[TDF Enhanced Prostitution](https://www.loverslab.com/files/file/19593-tdf-enhanced-prostitution/)** | 僅限 SexLab / P+；已安裝 TDF 本體時，可於 FOMOD 中勾選相容元件最佳化其背景掃描處理。 |
| **生理與膨脹連動** | **[FHU（Fill Her Up）](https://www.loverslab.com/files/file/14920-fill-her-up-baka-edition/)**、**[SLIF](https://www.loverslab.com/files/file/6938-sexlab-inflation-framework-se/)**、**[Fertility Mode Reloaded](https://www.nexusmods.com/skyrimspecialedition/mods/165569)** | FHU 支援精液儲量轉入 PSQ 與自動／熱鍵主動消化；SLIF 可統一管理腹部膨脹變形；Fertility Mode 僅唯讀連動公開狀態。 |
| **其他生態相容** | **[SLSO](https://www.loverslab.com/files/file/5929-sexlab-separate-orgasm-se/)**、**[EFF](https://www.nexusmods.com/skyrimspecialedition/mods/7003)** / **[NFF](https://www.nexusmods.com/skyrimspecialedition/mods/55653)**、**[iNeed](https://www.nexusmods.com/skyrimspecialedition/mods/645)**、**[Mannaz](https://www.nexusmods.com/skyrimspecialedition/mods/87219)**、**[GT Softbody](https://www.nexusmods.com/skyrimspecialedition/mods/152103)**、**[Alternate Start（LAL）](https://www.nexusmods.com/skyrimspecialedition/mods/272)** | Mannaz 支援種族特性吸取；GT Softbody 自動保留 59/60 號槽輔助裝備；LAL 在捏臉與初始牢房期自動暫緩消耗與變身，避免開局衝突。 |

---

## 安裝、升級與卸載

> [!WARNING]
> **舊檔升級前務必做好存檔安全準備**：於遊戲中結束所有互動、解除變身並安全落地 → 另存新檔 → 備份該存檔的 `.ess` 與配套 `.skse` 檔案 → 結束遊戲。

### 安裝與升級步驟

1. **準備前置**：裝好必備核心環境及你需要的獨立服裝、擴充模組。
2. **透過 MO2 安裝**：安裝 `v0.51`，並**停用舊版 PSQ 及舊累積補丁**。在 FOMOD 精靈中依序選擇語言、互動框架（SexLab 1.63 / SexLab P+ / OStim）、魅魔面板版面與服裝工程。
3. **啟用外掛**：確保啟用隨本體安裝的 `PSQ PlayerSuccubusQuest.esm`。使用完整版 ZIP 手動安裝的玩家，請查閱壓縮包內的《完整版手動安裝說明》。
4. **建置身形與驗收**：若安裝了獨立變身服裝，在 BodySlide 中選擇與角色一致的身體預設建置對應 PSQ 服裝；**啟用身形切換功能時請務必勾選 `Build Morphs（建立變形）`**。進遊戲後，於 PSQ 的 MCM 相容頁確認各項模組已正確辨識。

### 安全卸載

卸載前請先退出變身與互動狀態、取回個人儲物空間內的物品，並在 MCM「開關」頁執行**卸載準備**。建議保留清理前的歷史存檔以防萬一。

---

## 變身服裝取得

PSQ 本體已內建 **[Hiroshi／X 魅魔](https://arca.live/b/tullius/90058800)** 的變身資源，無須另行下載。以下外部服裝皆可依喜好自由選裝，無須全部安裝（部分頁面需登入帳號或開啟成人內容顯示）：

### 有公開原址的支援服裝

| 服裝名稱 | 下載原址 | 安裝提示 |
| --- | --- | --- |
| **DX Succubus** | [SE 原版](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | 原版提供基礎資源；CBBE 或 UBE 用戶請依頁面說明加裝對應身形版。 |
| **Helena Succubus（海倫娜魅魔）** | [服裝發布頁](https://rektas.wixsite.com/website/post/helena-succubus) | 下載與你身形匹配的 SE 版本。 |
| **SucubusSister Shinano（信濃魅魔姐妹）** | [lilyrim 發布頁](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | 依頁面說明安裝所需身體與物理前置。 |
| **TERA Succubus Armor（Harry TERA）** | [作者原址](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 移植頁](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | 依頁面說明安裝對應版本及前置。 |

### 其他支援服裝

以下服裝同樣在 PSQ 變身服裝支援清單中：

- **[龍之公主（Dragon Princess）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L47)** · [搜尋](https://www.google.com/search?q=Skyrim+%22BBP_Dragon_Princess.esp%22+OR+%22Dragon+Princess%22) `BBP_Dragon_Princess.esp`
- **[鳳蝶深淵（Ageha Abyss）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L70)** · [搜尋](https://www.google.com/search?q=Skyrim+%22C5Kev%27s+Ageha+Abyss+Armor.esp%22+OR+%22C5Kev+Ageha+Abyss%22) `C5Kev's Ageha Abyss Armor.esp`
- **[TERA 魅魔 2（TERA 9DM）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L93)** · [搜尋](https://www.google.com/search?q=Skyrim+%22TR9DmRxSS_HR.esp%22+OR+%22TERA+%E9%AD%85%E9%AD%94+2%22) `TR9DmRxSS_HR.esp`
- **[吸血鬼（SW Vampire）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L138)** · [搜尋](https://www.google.com/search?q=Skyrim+%22%28SSE%29+SW+vampire.esp%22+OR+%22SW+Vampire%22) `(SSE) SW vampire.esp`
- **[為龍（WeiLong）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/WeiLong.inc#L6)** · [搜尋](https://www.google.com/search?q=Skyrim+%22WeiLong.esp%22+OR+%22%E4%B8%BA%E9%BE%99%22) `WeiLong.esp`

安裝好對應服裝後，可於 PSQ 的 MCM 相容頁檢查辨識狀態，並在 BodySlide 中匹配身體預設建置對應 PSQ 服裝（勾選 **Build Morphs**）。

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
- **[Gunslicer · Patreon](https://www.patreon.com/Gunslicer)** — PSQ 雙手施法與毀滅系跳躍動作 · [Destruction](https://www.patreon.com/Gunslicer/posts/destruction-74472339)
- **[meppel](https://www.nexusmods.com/skyrimspecialedition/mods/69697)** — Immersive Lap Sitting (動作由 i77 與 [Billyy](https://www.loverslab.com/files/file/3999-billyys-slal-animations/) 製作)
- **[YY](https://www.nexusmods.com/skyrimspecialedition/mods/28463)** — YY Anim Replacer · Lovely Shout.
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 作者與貢獻者** — 雙形態身形與皮膚切換框架。
- **[TRX Futanari SOS Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455) 作者與貢獻者** — 扶她裝備與貼圖資源。
- **所有服裝、動作、模型、貼圖、音效、框架及相容模組的創作者** — 感謝各位的精彩作品。
- **[yuboge](https://github.com/yuboge) 與 [DouerGan](https://github.com/DouerGan)** — 感謝持續回報問題、提供深度分析與修復建議；同樣感謝每一位回報錯誤、協助模組完善的玩家。
- **StoneAR-Tank** — PSQ Reburn 的重製開發、整合與發布（進化紋樣採用 AI 輔助設計）。

*各引用資源的版權與授權均歸其原作者所有。*

### 模組與資源指引

下表也收錄選用的相容模組。只需安裝所選功能的前置。部分原文需登入或開啟成人內容顯示。

| 類別 | 專案與發布頁 |
| --- | --- |
| 執行環境 | [SKSE64](https://skse.silverlock.org/) · [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444) · [SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604) · [PapyrusUtil](https://www.nexusmods.com/skyrimspecialedition/mods/13048) · [Heels Sound](https://www.nexusmods.com/skyrimspecialedition/mods/62502) · [Mod Organizer 2](https://www.nexusmods.com/skyrimspecialedition/mods/6194) |
| 互動框架 | [SexLab SE](https://www.loverslab.com/files/file/20058-sexlab-se-sex-animation-framework-v166b-01182024/) · [SexLab 1.63](https://www.loverslab.com/topic/91861-sexlab-framework-se/) · [SexLab P+](https://www.loverslab.com/files/file/25318-sexlab-p/) · [SexLab P+ Docs](https://slp-community.github.io/SexLab-Wiki/slp/installation/) · [OStim Standalone](https://www.nexusmods.com/skyrimspecialedition/mods/98163) |
| 動作與行為 | [Open Animation Replacer](https://www.nexusmods.com/skyrimspecialedition/mods/92109) · [Behavior Data Injector](https://www.nexusmods.com/skyrimspecialedition/mods/78146) · [Nemesis](https://www.nexusmods.com/skyrimspecialedition/mods/60033) · [Pandora](https://www.nexusmods.com/skyrimspecialedition/mods/133232) · [YY Lovely Shout](https://www.nexusmods.com/skyrimspecialedition/mods/28463) · [Immersive Lap Sitting](https://www.nexusmods.com/skyrimspecialedition/mods/69697) |
| 身形與皮膚 | [Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) · [OBody NG](https://www.nexusmods.com/skyrimspecialedition/mods/77016) · [OSkin NG](https://www.nexusmods.com/skyrimspecialedition/mods/199146) · [RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080) · [BodySlide](https://www.nexusmods.com/skyrimspecialedition/mods/201) · [CBBE](https://www.nexusmods.com/skyrimspecialedition/mods/198) · [CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174) · [UBE](https://www.nexusmods.com/skyrimspecialedition/mods/92989) · [BHUNP](https://www.nexusmods.com/skyrimspecialedition/mods/31126) · [HIMBO](https://www.nexusmods.com/skyrimspecialedition/mods/46311) |
| 骨架與物理 | [XPMSSE](https://www.nexusmods.com/skyrimspecialedition/mods/1988) · [CBPC](https://www.nexusmods.com/skyrimspecialedition/mods/21224) · [FSMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339) · [GT Softbody](https://www.nexusmods.com/skyrimspecialedition/mods/152103) |
| 外觀與種族 | [BDOR Hairstyles](https://www.patreon.com/dint999/posts/wip-bdor-hair-se-67159749) · [Tullius Eyes](https://gall.dcinside.com/mgallery/board/view/?id=tullius&no=454007) · [Pei Style Horns](https://www.loverslab.com/files/file/19056-daedric-peisexybono-style-horn-pack/) · [Daedra Seducers Redux](https://www.nexusmods.com/skyrimspecialedition/mods/117278) · [RaceCompatibility](https://www.nexusmods.com/skyrimspecialedition/mods/2853) · [Mannaz](https://www.nexusmods.com/skyrimspecialedition/mods/87219) · [SlaveTats](https://www.loverslab.com/files/file/619-slavetats/) |
| 翅膀與飛行 | [Animated Wings Ultimate](https://www.nexusmods.com/skyrimspecialedition/mods/34571) · [Animated Fairy Wings](https://www.nexusmods.com/skyrimspecialedition/mods/5942) · [Wingflight](https://www.nexusmods.com/skyrimspecialedition/mods/194587) · [OSYRN](https://www.nexusmods.com/skyrimspecialedition/mods/196155) |
| 服裝與幻化 | [X Succubus Set](https://arca.live/b/tullius/90058800) · [DX Succubus](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [Helena Succubus](https://rektas.wixsite.com/website/post/helena-succubus) · [SucubusSister Shinano](https://www.patreon.com/u11199437/posts/free-shinano-117275572) · [TERA Succubus Armor](https://www.patreon.com/posts/tera-succubus-18130754) · [Cosplay Pack](https://www.patreon.com/Caenarvon/posts/skyrim-mod-pack-117110958) · [Outfit Gallery](https://www.nexusmods.com/skyrimspecialedition/mods/193410) |
| 法術與介面 | [Mysticism](https://www.nexusmods.com/skyrimspecialedition/mods/27839) · [Strange Runes](https://www.nexusmods.com/skyrimspecialedition/mods/19456) · [powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854) · [UIExtensions](https://www.nexusmods.com/skyrimspecialedition/mods/17561) |
| 慾望與互動 | [SLO Aroused NG](https://www.nexusmods.com/skyrimspecialedition/mods/151502) · [OSL Aroused](https://www.nexusmods.com/skyrimspecialedition/mods/65454) · [SLSO](https://www.loverslab.com/files/file/5929-sexlab-separate-orgasm-se/) · [TDF Enhanced Prostitution](https://www.loverslab.com/files/file/19593-tdf-enhanced-prostitution/) · [Apropos 2](https://www.loverslab.com/files/file/7289-apropos-2/) · [Apropos 2 SE](https://www.loverslab.com/topic/136768-apropos-2-for-sse/) · [Apropos patches](https://www.loverslab.com/files/file/41804-crajjjj-patches-hub/) |
| 身體連動 | [SOS](https://www.loverslab.com/files/file/5355-schlongs-of-skyrim-se/) · [TRX Futanari SOS Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455) · [FHU](https://www.loverslab.com/files/file/14920-fill-her-up-baka-edition/) · [SLIF](https://www.loverslab.com/files/file/6938-sexlab-inflation-framework-se/) · [Fertility Mode Reloaded](https://www.nexusmods.com/skyrimspecialedition/mods/165569) |
| 隨從與玩法 | [EFF](https://www.nexusmods.com/skyrimspecialedition/mods/7003) · [NFF](https://www.nexusmods.com/skyrimspecialedition/mods/55653) · [iNeed](https://www.nexusmods.com/skyrimspecialedition/mods/645) · [Alternate Start](https://www.nexusmods.com/skyrimspecialedition/mods/272) |

以下舊服裝尚未核實原文，連結依外掛檔名搜尋。

[Dragon Princess](https://www.google.com/search?q=Skyrim+%22BBP_Dragon_Princess.esp%22+OR+%22Dragon+Princess%22) · [Ageha Abyss](https://www.google.com/search?q=Skyrim+%22C5Kev%27s+Ageha+Abyss+Armor.esp%22+OR+%22C5Kev+Ageha+Abyss%22) · [TERA 9DM](https://www.google.com/search?q=Skyrim+%22TR9DmRxSS_HR.esp%22+OR+%22TERA+%E9%AD%85%E9%AD%94+2%22) · [SW Vampire](https://www.google.com/search?q=Skyrim+%22%28SSE%29+SW+vampire.esp%22+OR+%22SW+Vampire%22) · [WeiLong](https://www.google.com/search?q=Skyrim+%22WeiLong.esp%22+OR+%22%E4%B8%BA%E9%BE%99%22)

---

## 支持專案

PSQ Reburn 永久免費發布。如果你喜歡這場暗夜之旅，歡迎透過 [Patreon](https://www.patreon.com/c/StoneAS) 或 [愛發電](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) 請作者喝杯咖啡，感謝每一份支持！
