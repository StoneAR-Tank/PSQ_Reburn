# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.51-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**踏入天际的暗夜，唤醒潜藏于血脉中的魅魔之力。**

**PSQ Reburn** 是《上古卷轴 V：天际特别版》的魅魔系统重制模组，承袭自经典原作 *PSQ PlayerSuccubusQuest* 及社区历代汉化与整合成果，并在底层架构、变身体验与多框架兼容上进行了全面焕新。

在凡俗之躯与魅魔真身之间自如切换，汲取生命与欲望之力不断蜕变，自由混搭属于你的暗夜姿容与武装，以全新的方式主宰天际。

---

## 获取与版本

**当前最新版本：`v0.51`** · 👉 **[前往 Releases 页面下载 PSQ Reburn](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.51)**

- **FOMOD 安装包（推荐）**：适合绝大多数玩家。通过 MO2 安装向导，按需勾选语言、互动框架、魅魔面板分辨率及兼容组件。
- **完整版 ZIP**：包含全部路线的基础文件与可选组件，适合习惯手动整理文件的进阶玩家。

> [!NOTE]
> **多语言支持**：安装时可自由选择 **简体中文、繁體中文、English、日本語、한국어**。如需切换语言，在 MO2 中重新安装并选择覆盖，随后重启游戏即可。

### v0.51 更新亮点

- 音效和外部形态恢复已并入主文件。升级前请在正常人形下另存，旧档可能提示缺少三个旧插件。停用旧版独立 R1、R2、面板与音效补丁，升级时使用「替换」。
- 学习法术、浓缩药剂、进阶纹身和吸收龙魂时，各有独立音效。
- 缺少可用的 BODYTRI 时，变身会跳过中间过渡，直接应用目标身形预设。

---

## 核心特色

- **汲取与蜕变：十阶魅魔成长体系**  
  通过互动汲取能量，从初生的魅魔一路晋升至 10 级「魅魔女神」。场景吸取效果随等级成长，并可在面板调节效率或保护恋人、配偶与眷属免受致死伤害。在专属**魅魔面板**中即可随时检视成长进度与能量储备，并直观查阅、修习毁灭、幻术、变化、恢复四大学派的魅魔法术。
- **千面姿容：高自由度变身定制**  
  上衣、靴子、手套、犄角、尾巴与双翼均可独立拆选、自由混搭。面板内可直接微调变身后的身高、胸围与臀部比例，PSQ 管理的魅魔纹身亦可设为「仅在变身时显现」。搭配 **Body Change NG** 后，更能为普通形态与魅魔形态分别指定专属身形与皮肤。
- **掌中魔典：直觉化的魅魔面板**  
  告别繁琐的层层菜单——直接在面板中为夜视、变身／解除变身与 FHU 消化绑定快捷键；支持手动或自动领取药剂，并调配魅魔汁液与毒液。其余细项设置仍可随时在 MCM 中调整。
- **随心扩展：丰富的暗夜生态**  
  本体内置魅魔眷属、使魔契约、魅魔商人与可选的饱食模式。无论你想振翼高飞、启用 TRX 扶她外观、切换变身发型与爱心眼，还是为法术换上更华丽的视觉特效，皆可按个人玩法按需选装。

📖 **[查阅魅魔等级与能力获取图鉴（v0.48）](docs/succubus-ranks.md)**  
📖 **[查阅魅魔法术与能力指南（v0.48）](docs/succubus-spells.md)**

---

## 前置需求与扩展联动

### 必备核心环境

以下模组为运行 PSQ Reburn 的基础前提，请务必选择与当前游戏版本（SE / AE 运行时）严格匹配的版本：

| 类别 | 必备模组 | 作用与说明 |
| --- | --- | --- |
| **游戏与脚本底层** | **[SKSE64](https://skse.silverlock.org/)** + **[Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)** | 驱动 `v0.51` 内置的 C++ 原生 DLL（负责魅魔面板、变身流程与独立服装接入）。 |
| **菜单与脚本框架** | **[SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604)** + **[PapyrusUtil](https://www.nexusmods.com/skyrimspecialedition/mods/13048)** | 提供 MCM 配置菜单、魅魔面板脚本通信与存档数据读写（卸载清理亦依赖 PapyrusUtil）。 |
| **高跟音效** | **[Heels Sound](https://www.nexusmods.com/skyrimspecialedition/mods/62502)** | 魅魔变身靴子与高跟装备所需的音效前置。 |
| **互动框架（三选一）** | **[SexLab SE 1.63](https://www.loverslab.com/topic/91861-sexlab-framework-se/)** / **[SexLab P+ 2.19.0](https://www.loverslab.com/files/file/25318-sexlab-p/)** / **[OStim Standalone 7.5.2a](https://www.nexusmods.com/skyrimspecialedition/mods/98163)**（及兼容版） | 驱动核心吸取互动；请**三选一**并在 FOMOD 中对应勾选，同时另行安装所选框架的动作包与前置。 |
| **欲望系统** | **[SLO Aroused NG](https://www.nexusmods.com/skyrimspecialedition/mods/151502)** 或 **[OSL Aroused](https://www.nexusmods.com/skyrimspecialedition/mods/65454)**（及其前置） | 启用欲望吸取加成、欲毒／欲瘴等欲望相关功能时必备。 |

### 按需选装（独立扩展与生态联动）

独立服装、飞行及其他扩展功能需另行安装对应模组本体，且仅在检测到对应插件或接口时自动生效（具体版本要求以各模组原址为准）：

| 扩展方向 | 对应模组 | 详细说明与配置要点 |
| --- | --- | --- |
| **身体、骨骼与物理** | **[RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080)**、**[CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174)**（或 **[UBE](https://www.nexusmods.com/skyrimspecialedition/mods/92989)**）、**[XPMSSE](https://www.nexusmods.com/skyrimspecialedition/mods/1988)**、**[BodySlide](https://www.nexusmods.com/skyrimspecialedition/mods/201)**、**[CBPC](https://www.nexusmods.com/skyrimspecialedition/mods/21224)** / **[FSMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339)** | 变身服装、纹身叠加层与物理摆动的基础环境。使用 **UBE** 身形时，需安装 UBE 本体、对应皮肤/预设，并在 FOMOD 中勾选 UBE 服装选项。 |
| **动作与行为生成** | **[Open Animation Replacer（OAR）](https://www.nexusmods.com/skyrimspecialedition/mods/92109)**、**[Nemesis](https://www.nexusmods.com/skyrimspecialedition/mods/60033)** / **[Pandora](https://www.nexusmods.com/skyrimspecialedition/mods/133232)** | 运行变身动作与框架动作所需；部分独立动作（如接吻动画包）需另行安装并重新生成行为。 |
| **双形态身形与皮肤切换** | **[Body Change NG 1.3.8](https://github.com/compilecraftworks/Body-Change-NG)**（及其前置） | 实现普通形态与魅魔形态分别指定身形预设与皮肤。PSQ 内含 `1.3.8.1 / API4` 接口兼容文件，需独立安装本体并让 PSQ 覆盖；要求匹配的 RaceMenu、Address Library、`iBodyMorphMode = 0`，且身体与服装需在 BodySlide 中使用 `Zeroed Sliders` 并勾选 **Build Morphs**。 |
| **变身发型与眼睛外观** | **[BDOR Hairstyles](https://www.patreon.com/dint999/posts/wip-bdor-hair-se-67159749)**、**[Tullius Eyes](https://gall.dcinside.com/mgallery/board/view/?id=tullius&no=454007)** | 分别提供变身发型库与爱心眼材质（玩家变身与眷属眼睛共用；眷属眼睛需同时安装 Papyrus Extender）。 |
| **翅膀与恶魔角扩展** | **[Animated Wings Ultimate（AWU）](https://www.nexusmods.com/skyrimspecialedition/mods/34571)**、**[Pei Style Horns](https://www.loverslab.com/files/file/19056-daedric-peisexybono-style-horn-pack/)**（`DPstylehorn.esp`） | AWU 提供 80+ 款动态翅膀可选；Pei Style Horns 提供额外恶魔角（完整／断角）选项。 |
| **振翼飞行** | **[Wingflight](https://www.nexusmods.com/skyrimspecialedition/mods/194587)** 或 **[OSYRN](https://www.nexusmods.com/skyrimspecialedition/mods/196155)**（及其前置） | 独立安装并使用其自带菜单与按键；MO2 左侧需排在 **PSQ Reburn 之后**，确保其 `Wingflight.dll` 覆盖 PSQ 兼容桥。 |
| **扶她外观** | **[SOS - TRX - Futanari Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455)**（及其前置） | 仅适用于女性角色；未安装时相关功能不可用。UBE 角色请使用 UBE 自身身体附件。 |
| **法术视觉特效** | **[Mysticism 2.4.2](https://www.nexusmods.com/skyrimspecialedition/mods/27839)**、**[Strange Runes 3.7.3](https://www.nexusmods.com/skyrimspecialedition/mods/19456)** | 按需安装并在 FOMOD 中勾选对应兼容组件，为魅魔元素法术提供特效与奇异符文支持（部分特效同样依赖对应版本的 Address Library）。 |
| **感知与界面扩展** | **[powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854)**、**[UIExtensions](https://www.nexusmods.com/skyrimspecialedition/mods/17561)** | Papyrus Extender 为「能量感知」「眷属眼睛」等功能必备；UIExtensions 为部分传统弹窗菜单（如旧版学习/强体界面）依赖。 |
| **Apropos 2 损伤修复** | **[Apropos 2](https://www.loverslab.com/files/file/7289-apropos-2/)**（原版 / Patch 1.0023） | 仅限 SexLab / P+；在 FOMOD 中按已装版本**二选一**。使用 `Patch 1.0023` 时，损伤修复还会同步清除损伤造成的身体变形。 |
| **TDF 联动** | **[TDF Enhanced Prostitution](https://www.loverslab.com/files/file/19593-tdf-enhanced-prostitution/)** | 仅限 SexLab / P+；已安装 TDF 本体时，可在 FOMOD 中勾选兼容组件优化其后台扫描处理。 |
| **生理与膨胀联动** | **[FHU（Fill Her Up）](https://www.loverslab.com/files/file/14920-fill-her-up-baka-edition/)**、**[SLIF](https://www.loverslab.com/files/file/6938-sexlab-inflation-framework-se/)**、**[Fertility Mode Reloaded](https://www.nexusmods.com/skyrimspecialedition/mods/165569)** | FHU 支持精液储量转入 PSQ 与自动／热键主动消化；SLIF 可统一管理腹部膨胀变形；Fertility Mode 仅只读联动公开状态。 |
| **其他生态兼容** | **[SLSO](https://www.loverslab.com/files/file/5929-sexlab-separate-orgasm-se/)**、**[EFF](https://www.nexusmods.com/skyrimspecialedition/mods/7003)** / **[NFF](https://www.nexusmods.com/skyrimspecialedition/mods/55653)**、**[iNeed](https://www.nexusmods.com/skyrimspecialedition/mods/645)**、**[Mannaz](https://www.nexusmods.com/skyrimspecialedition/mods/87219)**、**[GT Softbody](https://www.nexusmods.com/skyrimspecialedition/mods/152103)**、**[Alternate Start（LAL）](https://www.nexusmods.com/skyrimspecialedition/mods/272)** | Mannaz 支持种族特性吸取；GT Softbody 自动保留 59/60 号槽辅助装备；LAL 在捏脸与初始牢房期自动暂缓消耗与变身，避免开局冲突。 |

---

## 安装、升级与卸载

> [!WARNING]
> **旧档升级前务必做好存档安全准备**：在游戏中结束所有互动、解除变身并安全落地 → 另存新档 → 备份该存档的 `.ess` 与配套 `.skse` 文件 → 退出游戏。

### 安装与升级步骤

1. **准备前置**：装好必备核心环境及你需要的独立服装、扩展模组。
2. **通过 MO2 安装**：安装 `v0.51`，并**停用旧版 PSQ 及旧累积补丁**。在 FOMOD 向导中依次选择语言、互动框架（SexLab 1.63 / SexLab P+ / OStim）、魅魔面板布局与服装工程。
3. **启用插件**：确保启用随本体安装的 `PSQ PlayerSuccubusQuest.esm`。使用完整版 ZIP 手动安装的玩家，请查阅压缩包内的《完整版手动安装说明》。
4. **构建身形与验收**：若安装了独立变身服装，在 BodySlide 中选择与角色一致的身体预设构建对应 PSQ 服装；**启用身形切换功能时请务必勾选 `Build Morphs（建立变形）`**。进游戏后，在 PSQ 的 MCM 兼容页确认各项模组已正确识别。

### 安全卸载

卸载前请先退出变身与互动状态、取回个人储物空间内的物品，并在 MCM「开关」页执行**卸载准备**。建议保留清理前的历史存档以防万一。

---

## 变身服装获取

PSQ 本体已内置 **[Hiroshi／X 魅魔](https://arca.live/b/tullius/90058800)** 的变身资源，无需另行下载。以下外部服装均可按喜好自由选装，无需全部安装（部分页面需登录账号或开启成人内容显示）：

### 有公开原址的支持服装

| 服装名称 | 下载原址 | 安装提示 |
| --- | --- | --- |
| **DX Succubus** | [SE 原版](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | 原版提供基础资源；CBBE 或 UBE 用户请按页面说明加装对应身形版。 |
| **Helena Succubus（海伦娜魅魔）** | [服装发布页](https://rektas.wixsite.com/website/post/helena-succubus) | 下载与你身形匹配的 SE 版本。 |
| **SucubusSister Shinano（信浓魅魔姐妹）** | [lilyrim 发布页](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | 按页面说明安装所需身体与物理前置。 |
| **TERA Succubus Armor（Harry TERA）** | [作者原址](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 移植页](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | 按页面说明安装对应版本及前置。 |

### 其他支持服装

以下服装同样在 PSQ 变身服装支持列表中：

- **[龙之公主（Dragon Princess）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L47)** · [检索](https://www.google.com/search?q=Skyrim+%22BBP_Dragon_Princess.esp%22+OR+%22Dragon+Princess%22) `BBP_Dragon_Princess.esp`
- **[凤蝶深渊（Ageha Abyss）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L70)** · [检索](https://www.google.com/search?q=Skyrim+%22C5Kev%27s+Ageha+Abyss+Armor.esp%22+OR+%22C5Kev+Ageha+Abyss%22) `C5Kev's Ageha Abyss Armor.esp`
- **[TERA 魅魔 2（TERA 9DM）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L93)** · [检索](https://www.google.com/search?q=Skyrim+%22TR9DmRxSS_HR.esp%22+OR+%22TERA+%E9%AD%85%E9%AD%94+2%22) `TR9DmRxSS_HR.esp`
- **[吸血鬼（SW Vampire）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L138)** · [检索](https://www.google.com/search?q=Skyrim+%22%28SSE%29+SW+vampire.esp%22+OR+%22SW+Vampire%22) `(SSE) SW vampire.esp`
- **[为龙（WeiLong）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/WeiLong.inc#L6)** · [检索](https://www.google.com/search?q=Skyrim+%22WeiLong.esp%22+OR+%22%E4%B8%BA%E9%BE%99%22) `WeiLong.esp`

安装好对应服装后，可在 PSQ 的 MCM 兼容页检查识别状态，并在 BodySlide 中匹配身体预设构建对应 PSQ 服装（勾选 **Build Morphs**）。

---

## MO2 推荐排序

**左侧模组列表**请按以下顺序从上至下排列（同名文件冲突时，位置靠下者覆盖生效）：

1. 基础前置、身体模型、骨骼与物理引擎
2. 所选框架（SexLab / P+ / OStim）、对应动作包及欲望模组
3. 使用的 Body Change NG、TRX 及独立变身服装原作
4. **PSQ Reburn**（让 PSQ 的兼容文件覆盖对应原作）
5. 当前版本的专用补丁及新生成的 BodySlide 输出
6. **Wingflight 或 OSYRN**（若启用飞行，请置于 PSQ 之后，确保飞行模组的 `Wingflight.dll` 覆盖 PSQ 内置兼容桥）

**右侧插件列表**仅启用你实际安装组件对应的插件，并留意是否存在缺失前置。实际生效的覆盖关系可在 MO2 的「冲突」标签页中核对。

---

## 致谢（Credits）

- **ojanen** — 经典原作 [PSQ PlayerSuccubusQuest for SexLab](https://www.loverslab.com/files/file/667-psq-playersuccubusquest-for-sexlab/)。
- **PSQ 历代汉化与整合版本的作者及贡献者** — 感谢前人打下的坚实基础。
- **零式** — 早期 PSQ 中文翻译。
- **[Gunslicer · Patreon](https://www.patreon.com/Gunslicer)** — PSQ 双手施法与毁灭系跳跃动作 · [Destruction](https://www.patreon.com/Gunslicer/posts/destruction-74472339)
- **[meppel](https://www.nexusmods.com/skyrimspecialedition/mods/69697)** — Immersive Lap Sitting (动作由 i77 与 [Billyy](https://www.loverslab.com/files/file/3999-billyys-slal-animations/) 制作)
- **[YY](https://www.nexusmods.com/skyrimspecialedition/mods/28463)** — YY Anim Replacer · Lovely Shout.
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 作者与贡献者** — 双形态身形与皮肤切换框架。
- **[TRX Futanari SOS Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455) 作者与贡献者** — 扶她装备与贴图资源。
- **所有服装、动作、模型、贴图、音效、框架及兼容模组的创作者** — 感谢各位的精彩作品。
- **[yuboge](https://github.com/yuboge) 与 [DouerGan](https://github.com/DouerGan)** — 感谢持续反馈问题、提供深度分析与修复建议；同样感谢每一位提交报错、助力模组完善的玩家。
- **StoneAR-Tank** — PSQ Reburn 的重制开发、整合与发布（进化纹样采用 AI 辅助设计）。

*各引用资源的版权与许可均归其原作者所有。*

### 模组与资源指路

下表也收录可选联动。只需安装所选功能的前置。部分原帖需登录或开启成人内容显示。

| 类别 | 项目与发布页 |
| --- | --- |
| 运行环境 | [SKSE64](https://skse.silverlock.org/) · [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444) · [SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604) · [PapyrusUtil](https://www.nexusmods.com/skyrimspecialedition/mods/13048) · [Heels Sound](https://www.nexusmods.com/skyrimspecialedition/mods/62502) · [Mod Organizer 2](https://www.nexusmods.com/skyrimspecialedition/mods/6194) |
| 互动框架 | [SexLab SE](https://www.loverslab.com/files/file/20058-sexlab-se-sex-animation-framework-v166b-01182024/) · [SexLab 1.63](https://www.loverslab.com/topic/91861-sexlab-framework-se/) · [SexLab P+](https://www.loverslab.com/files/file/25318-sexlab-p/) · [SexLab P+ Docs](https://slp-community.github.io/SexLab-Wiki/slp/installation/) · [OStim Standalone](https://www.nexusmods.com/skyrimspecialedition/mods/98163) |
| 动作与行为 | [Open Animation Replacer](https://www.nexusmods.com/skyrimspecialedition/mods/92109) · [Behavior Data Injector](https://www.nexusmods.com/skyrimspecialedition/mods/78146) · [Nemesis](https://www.nexusmods.com/skyrimspecialedition/mods/60033) · [Pandora](https://www.nexusmods.com/skyrimspecialedition/mods/133232) · [YY Lovely Shout](https://www.nexusmods.com/skyrimspecialedition/mods/28463) · [Immersive Lap Sitting](https://www.nexusmods.com/skyrimspecialedition/mods/69697) |
| 身形与皮肤 | [Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) · [OBody NG](https://www.nexusmods.com/skyrimspecialedition/mods/77016) · [OSkin NG](https://www.nexusmods.com/skyrimspecialedition/mods/199146) · [RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080) · [BodySlide](https://www.nexusmods.com/skyrimspecialedition/mods/201) · [CBBE](https://www.nexusmods.com/skyrimspecialedition/mods/198) · [CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174) · [UBE](https://www.nexusmods.com/skyrimspecialedition/mods/92989) · [BHUNP](https://www.nexusmods.com/skyrimspecialedition/mods/31126) · [HIMBO](https://www.nexusmods.com/skyrimspecialedition/mods/46311) |
| 骨骼与物理 | [XPMSSE](https://www.nexusmods.com/skyrimspecialedition/mods/1988) · [CBPC](https://www.nexusmods.com/skyrimspecialedition/mods/21224) · [FSMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339) · [GT Softbody](https://www.nexusmods.com/skyrimspecialedition/mods/152103) |
| 外观与种族 | [BDOR Hairstyles](https://www.patreon.com/dint999/posts/wip-bdor-hair-se-67159749) · [Tullius Eyes](https://gall.dcinside.com/mgallery/board/view/?id=tullius&no=454007) · [Pei Style Horns](https://www.loverslab.com/files/file/19056-daedric-peisexybono-style-horn-pack/) · [Daedra Seducers Redux](https://www.nexusmods.com/skyrimspecialedition/mods/117278) · [RaceCompatibility](https://www.nexusmods.com/skyrimspecialedition/mods/2853) · [Mannaz](https://www.nexusmods.com/skyrimspecialedition/mods/87219) · [SlaveTats](https://www.loverslab.com/files/file/619-slavetats/) |
| 翅膀与飞行 | [Animated Wings Ultimate](https://www.nexusmods.com/skyrimspecialedition/mods/34571) · [Animated Fairy Wings](https://www.nexusmods.com/skyrimspecialedition/mods/5942) · [Wingflight](https://www.nexusmods.com/skyrimspecialedition/mods/194587) · [OSYRN](https://www.nexusmods.com/skyrimspecialedition/mods/196155) |
| 服装与幻化 | [X Succubus Set](https://arca.live/b/tullius/90058800) · [DX Succubus](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [Helena Succubus](https://rektas.wixsite.com/website/post/helena-succubus) · [SucubusSister Shinano](https://www.patreon.com/u11199437/posts/free-shinano-117275572) · [TERA Succubus Armor](https://www.patreon.com/posts/tera-succubus-18130754) · [Cosplay Pack](https://www.patreon.com/Caenarvon/posts/skyrim-mod-pack-117110958) · [Outfit Gallery](https://www.nexusmods.com/skyrimspecialedition/mods/193410) |
| 法术与界面 | [Mysticism](https://www.nexusmods.com/skyrimspecialedition/mods/27839) · [Strange Runes](https://www.nexusmods.com/skyrimspecialedition/mods/19456) · [powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854) · [UIExtensions](https://www.nexusmods.com/skyrimspecialedition/mods/17561) |
| 欲望与互动 | [SLO Aroused NG](https://www.nexusmods.com/skyrimspecialedition/mods/151502) · [OSL Aroused](https://www.nexusmods.com/skyrimspecialedition/mods/65454) · [SLSO](https://www.loverslab.com/files/file/5929-sexlab-separate-orgasm-se/) · [TDF Enhanced Prostitution](https://www.loverslab.com/files/file/19593-tdf-enhanced-prostitution/) · [Apropos 2](https://www.loverslab.com/files/file/7289-apropos-2/) · [Apropos 2 SE](https://www.loverslab.com/topic/136768-apropos-2-for-sse/) · [Apropos patches](https://www.loverslab.com/files/file/41804-crajjjj-patches-hub/) |
| 身体联动 | [SOS](https://www.loverslab.com/files/file/5355-schlongs-of-skyrim-se/) · [TRX Futanari SOS Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455) · [FHU](https://www.loverslab.com/files/file/14920-fill-her-up-baka-edition/) · [SLIF](https://www.loverslab.com/files/file/6938-sexlab-inflation-framework-se/) · [Fertility Mode Reloaded](https://www.nexusmods.com/skyrimspecialedition/mods/165569) |
| 随从与玩法 | [EFF](https://www.nexusmods.com/skyrimspecialedition/mods/7003) · [NFF](https://www.nexusmods.com/skyrimspecialedition/mods/55653) · [iNeed](https://www.nexusmods.com/skyrimspecialedition/mods/645) · [Alternate Start](https://www.nexusmods.com/skyrimspecialedition/mods/272) |

以下旧服装尚未核实原帖，链接按插件名检索。

[Dragon Princess](https://www.google.com/search?q=Skyrim+%22BBP_Dragon_Princess.esp%22+OR+%22Dragon+Princess%22) · [Ageha Abyss](https://www.google.com/search?q=Skyrim+%22C5Kev%27s+Ageha+Abyss+Armor.esp%22+OR+%22C5Kev+Ageha+Abyss%22) · [TERA 9DM](https://www.google.com/search?q=Skyrim+%22TR9DmRxSS_HR.esp%22+OR+%22TERA+%E9%AD%85%E9%AD%94+2%22) · [SW Vampire](https://www.google.com/search?q=Skyrim+%22%28SSE%29+SW+vampire.esp%22+OR+%22SW+Vampire%22) · [WeiLong](https://www.google.com/search?q=Skyrim+%22WeiLong.esp%22+OR+%22%E4%B8%BA%E9%BE%99%22)

---

## 支持项目

PSQ Reburn 永久免费发布。如果你喜欢这场暗夜之旅，欢迎通过 [Patreon](https://www.patreon.com/c/StoneAS) 或 [爱发电](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) 请作者喝杯咖啡，感谢每一份支持！
