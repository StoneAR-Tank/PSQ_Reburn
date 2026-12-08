# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.47-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**踏入天际的暗夜，唤醒潜藏于血脉中的魅魔之力。**

**PSQ Reburn** 是《上古卷轴 V：天际特别版》的魅魔系统重制模组，承袭自经典原作 *PSQ PlayerSuccubusQuest* 及社区历代汉化与整合成果，并在底层架构、变身体验与多框架兼容上进行了全面焕新。

在凡俗之躯与魅魔真身之间自如切换，汲取生命与欲望之力不断蜕变，自由混搭属于你的暗夜姿容与武装，以全新的方式主宰天际。

---

## 获取与版本

**当前最新版本：`v0.47`** · 👉 **[前往 Releases 页面下载 PSQ Reburn](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.47)**

- **FOMOD 安装包（推荐）**：适合绝大多数玩家。通过 MO2 安装向导，按需勾选语言、互动框架、魅魔面板分辨率及兼容组件。
- **完整版 ZIP**：包含全部路线的基础文件与可选组件，适合习惯手动整理文件的进阶玩家。

> [!NOTE]
> **多语言支持**：安装时可自由选择 **简体中文、繁體中文、English、日本語、한국어**。如需切换语言，在 MO2 中重新安装并选择覆盖，随后重启游戏即可。

### v0.47 更新亮点

- **三框架独立路线**：FOMOD 安装器现已分别提供 **SexLab 1.63**、**SexLab P+** 与 **OStim Standalone** 独立选项，安装路线更清晰。
- **魅魔面板与纹身优化**：微调面板显示、纹身规则与能力设置，日常操作更顺手。
- **变身恢复更稳健**：进一步改善了变身切回原形时的状态与外观恢复处理。

---

## 核心特色

- **汲取与蜕变：十阶魅魔成长体系**  
  通过互动汲取能量，从初生的魅魔一路晋升至 10 级「魅魔女神」。在专属**魅魔面板**中即可随时检视成长进度与能量储备，并直观查阅毁灭、幻术、变化、恢复四大学派魅魔法术的习得条件。
- **千面姿容：高自由度变身定制**  
  上衣、靴子、手套、犄角、尾巴与双翼均可独立拆选、自由混搭。面板内可直接微调变身后的身高、胸围与臀部比例，PSQ 管理的魅魔纹身亦可设为「仅在变身时显现」。搭配 **Body Change NG** 后，更能为普通形态与魅魔形态分别指定专属身形与皮肤。
- **掌中魔典：直觉化的魅魔面板**  
  告别繁琐的层层菜单——直接在面板中为夜视、变身／解除变身与 FHU 消化绑定快捷键；支持手动或自动领取药剂，并调配魅魔汁液与毒液。其余细项设置仍可随时在 MCM 中调整。
- **随心扩展：丰富的暗夜生态**  
  本体内置魅魔眷属、使魔契约、魅魔商人与可选的饱食模式。无论你想振翼高飞、启用 TRX 扶她外观，还是为法术换上更华丽的视觉特效，皆可按个人玩法按需选装。

📖 **[查阅魅魔等级与能力图鉴](docs/succubus-ranks.md)**（基准版本：v0.29）  
📖 **[查阅魅魔法术与能力指南](docs/succubus-spells.md)**（基准版本：v0.32，部分能力与习得方式已在后续版本中微调）

---

## 前置需求

### 必备环境

- **游戏与底层**：Skyrim SE、与游戏版本严格匹配的 **SKSE64** 与 **Address Library**、**SkyUI**、**PapyrusUtil**、**Heels Sound**。
- **互动框架（三选一）**：**SexLab SE 1.63**、**SexLab P+ 2.19.0**，或 **OStim Standalone 7.5.2a**（及兼容版本），并另行安装所选框架所需的动作包与前置。
- **欲望系统（启用欲望相关功能时必备）**：如 **SLO Aroused NG** 或 **OSL Aroused** 及其各自前置。

> [!IMPORTANT]
> `v0.47` 随本体内置了 C++ 原生组件（用于驱动魅魔面板、变身流程与独立服装接入），请务必确认已安装与你当前游戏版本匹配的 **SKSE64** 和 **Address Library**。

### 按需选装（独立扩展与联动）

独立服装、飞行及其他扩展功能需另行安装对应模组本体，具体请核对各模组原址的版本要求：

| 扩展方向 | 对应模组与说明 |
| --- | --- |
| **身体与服装** | RaceMenu、CBBE 3BA、XPMSSE、BodySlide，以及服装要求的 CBPC 或 FSMP；UBE 用户请选用匹配 UBE 的服装与补丁。 |
| **动作扩展** | Open Animation Replacer（OAR）；部分独立动作需另行安装。 |
| **双形态身形与皮肤** | **Body Change NG 1.3.8** 及其前置。PSQ 内含兼容文件，本体需单独安装。 |
| **扶她外观** | **SOS - TRX - Futanari Addon** 及其前置（未安装则该功能不可用）。 |
| **振翼飞行** | **Wingflight** 或 **OSYRN** 及其前置，需单独安装并使用其自带菜单与按键。 |
| **法术特效兼容** | 按需安装 **Mysticism 2.4.2** 或 **Strange Runes 3.7.3**（部分特效同样依赖对应版本的 Address Library）。 |
| **感知与眷属外观** | **powerofthree's Papyrus Extender** 及其前置（用于能量感知、眷属眼睛等功能）。 |
| **Apropos 2 联动** | SexLab / P+ 用户请按实际安装版本，在「原版」或「Patch 1.0023」兼容组件中**二选一**。 |
| **TDF 联动** | SexLab / P+ 用户可选装 **TDF Enhanced Prostitution** 兼容组件（TDF 本体另装）。 |
| **其他生态联动** | FHU、SLSO、EFF／NFF、iNeed、Mannaz 等，按个人整合需求选装。 |

---

## 安装、升级与卸载

> [!WARNING]
> **旧档升级前务必做好存档安全准备**：在游戏中结束所有互动、解除变身并安全落地 → 另存新档 → 备份该存档的 `.ess` 与配套 `.skse` 文件 → 退出游戏。

### 安装与升级步骤

1. **准备前置**：装好必备环境及你需要的独立服装、扩展模组。
2. **通过 MO2 安装**：安装 `v0.47`，并**停用旧版 PSQ 及旧累积补丁**。在 FOMOD 向导中依次选择语言、互动框架（SexLab 1.63 / SexLab P+ / OStim）、魅魔面板布局与服装工程。
3. **启用插件**：确保启用随本体安装的 `PSQ External Resume.esp`。使用完整版 ZIP 手动安装的玩家，请查阅压缩包内的《完整版手动安装说明》。
4. **构建身形与验收**：若安装了独立变身服装，在 BodySlide 中选择与角色一致的身体预设构建对应 PSQ 服装；**启用身形切换功能时请务必勾选 `Build Morphs（建立变形）`**。进游戏后，在 PSQ 的 MCM 兼容页确认各项模组已正确识别。

### 安全卸载

卸载前请先退出变身与互动状态、取回个人储物空间内的物品，并在 MCM「开关」页执行**卸载准备**。建议保留清理前的历史存档以防万一。

---

## 变身服装获取

PSQ 本体已内置 **Hiroshi／X 魅魔** 的变身资源。以下独立服装均可按喜好自由选装，无需全部下载（部分页面需登录账号或开启成人内容显示）：

| 服装名称 | 下载原址 | 安装提示 |
| --- | --- | --- |
| **DX Succubus** | [SE 原版](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | 原版提供基础资源；CBBE 或 UBE 用户请按页面说明加装对应身形版。 |
| **Helena Succubus** | [服装发布页](https://rektas.wixsite.com/website/post/helena-succubus) | 下载与你身形匹配的 SE 版本。 |
| **SucubusSister Shinano** | [lilyrim 发布页](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | 按页面说明安装所需身体与物理前置。 |
| **TERA Succubus Armor（Harry TERA）** | [作者原址](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 移植页](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | 按页面说明安装对应版本及前置。 |

安装完成后，可在 PSQ 的 MCM 兼容页检查识别状态，并在 BodySlide 中匹配身体预设构建服装（勾选 **Build Morphs**）。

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
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 作者与贡献者** — 双形态身形与皮肤切换框架。
- **TRX Futanari SOS Addon 作者与贡献者** — 扶她装备与贴图资源。
- **所有服装、动作、模型、贴图、音效、框架及兼容模组的创作者** — 感谢各位的精彩作品。
- **[yuboge](https://github.com/yuboge) 与 [DouerGan](https://github.com/DouerGan)** — 感谢持续反馈问题、提供深度分析与修复建议；同样感谢每一位提交报错、助力模组完善的玩家。
- **StoneAR-Tank** — PSQ Reburn 的重制开发、整合与发布（进化纹样采用 AI 辅助设计）。

*各引用资源的版权与许可均归其原作者所有。*

---

## 支持项目

PSQ Reburn 永久免费发布。如果你喜欢这场暗夜之旅，欢迎通过 [Patreon](https://www.patreon.com/c/StoneAS) 或 [爱发电](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) 请作者喝杯咖啡，感谢每一份支持！
