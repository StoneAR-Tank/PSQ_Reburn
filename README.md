# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

PSQ Reburn 是《上古卷轴 V：天际特别版》的魅魔系统模组，基于 PSQ PlayerSuccubusQuest 和已有汉化、整合版本继续制作。

成为魅魔，在普通形态与魅魔形态之间切换，通过吸取能量成长，并搭配自己喜欢的外观与服装。

**当前版本：v0.43**

[下载 PSQ Reburn](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.43)

下载页面提供完整版和 FOMOD 安装包。普通玩家推荐使用 FOMOD，在安装时选择自己需要的组件；完整版包含可手动选择的组件。独立服装、飞行或其他可选功能仍需另装对应模组。

**游戏语言**：安装时可选择简体中文、英文、日文或繁体中文，PSQ 的安装界面和游戏内文字会使用所选语言。更换语言时，在 MO2 中重新安装并重启游戏。其他模组仍使用各自的语言。

## v0.43 主要变化

可以在魅魔面板领取药剂、开启自动领取，也能合成魅魔汁液和毒液。PSQ 管理的纹身可以设为只在变身时显示，吸取互动中的角色位置也可以选择。

## 功能介绍

- **魅魔成长**：吸取能量，提升等级，解锁魅魔能力和属性加成。
- **魅魔面板**：在游戏中查看成长与状态，管理部分魅魔设置；安装时可选择适合屏幕的布局，包括 4K。可在面板中直接选择能量条样式。
- **药剂制作**：在魅魔面板中提取精液药剂，并调配魅魔汁液和毒液。
- **法术学习**：在魅魔面板中查看四系法术、学习条件和已掌握的法术。
- **魅魔热键**：可在面板中为夜视、变身／解除变身和精液消化设置快捷键。
- **常用能力**：消化精液和夜视可从游戏的能力栏使用；精液消化需要对应的 FHU 功能。
- **变身换装**：变身时更换服装，恢复原形后换回原来的装备。安装时可选择开启换装加速，默认使用原来的换装方式。
- **自由变身**：切换普通形态与魅魔形态，在面板中调整身高、胸部和臀部比例，自定义肤色、发色、纹样和变身特效。
- **服装搭配**：上衣、靴子、手套、角、尾巴和翅膀可以分别选择、自由混搭。
- **身形与皮肤切换**：配合 Body Change NG，为不同形态选择身形和皮肤。
- **扶她外观**：配合 TRX 扶她模组，为不同形态选择外观。
- **魅魔法术外观**：可按需使用元素法术粉色特效，并安装 Mysticism 和 Strange Runes 兼容组件。
- **其他功能**：包含魅魔纹身、法阵、眷属和使魔等内容，并支持部分其他模组的联动。
- **魅魔商人与饱食模式**：使用魅魔商人购买物品，也可以根据需要开启饱食模式，让能量状态影响成长。

游戏内可通过 MCM 菜单调整设置。可用的外观和联动功能取决于已安装的模组。

📖 [查看魅魔等级与能力图表](docs/succubus-ranks.md)（v0.29）

📖 [查看魅魔法术说明图表](docs/succubus-spells.md)（基于 v0.32；部分能力和法术学习方式在后续版本中已有调整）

## 前置需求

### 必需

- 《上古卷轴 V：天际特别版》
- 与游戏版本匹配的 **SKSE64**
- 与游戏版本匹配的 **Address Library for SKSE Plugins**
- **SkyUI**
- **PapyrusUtil**
- **Heels Sound**
- **SexLab SE 1.63** 或 **P+ 2.19.0**：两者选择一个安装。

使用欲望相关功能还需要相应的欲望模组，例如 SLO Aroused NG 或 OSL Aroused，以及它们各自的前置。

### 按需要安装

- **身体与服装**：RaceMenu、CBBE 3BA、XPMSSE、BodySlide，以及服装要求的 CBPC 或 FSMP。使用 UBE 身体时，请选择与 UBE 匹配的服装和补丁。
- **动作**：Open Animation Replacer（OAR）。部分独立动作需另外安装。
- **身形和皮肤切换**：Body Change NG 1.3.8 及其前置。PSQ 提供对应的兼容文件，但仍需单独安装 Body Change NG 本体。
- **扶她外观**：SOS - TRX - Futanari Addon 及其前置。不安装时，扶她外观功能不可用。
- **飞行**：Wingflight 或 OSYRN 及其前置，需单独安装并使用其菜单和按键。
- **魅魔法术外观兼容**：按需安装 Mysticism 2.4.2 或 Strange Runes 3.7.3；部分特效还需要与游戏版本匹配的 Address Library。
- **能量感知、眷属眼睛等功能**：powerofthree's Papyrus Extender 及其前置。
- **TDF 联动**：使用 TDF Enhanced Prostitution 时，可在安装器中选择对应的兼容组件。TDF 本体需另行安装。
- **其他联动**：FHU、SLSO、EFF／NFF、iNeed、Mannaz 等可根据需要安装。

所有前置请选择与自己的游戏版本相匹配的版本，并查看各自页面的安装要求。

## 安装与升级

1. 结束互动、退出变身和飞行，在安全地点保存游戏，并备份存档。
2. 安装所需前置和 PSQ Reburn v0.43，停用旧版 PSQ 及旧的 PSQ 累积补丁。在 FOMOD 第一页选择语言，按需开启换装加速、选择兼容组件，并按游戏分辨率选择魅魔面板。在 FOMOD 安装时可预览并选择需要的 PSQ 服装 BodySlide 工程。
3. 根据需要安装服装、Body Change NG、TRX 或飞行模组，并按下方建议检查 MO2 排序。
4. 重新启动游戏，在 PSQ 的 MCM 菜单中检查设置和兼容状态，然后即可变身。

卸载前请先退出变身和互动，取回个人储物，并在 MCM 开关页执行卸载准备。建议保留清理前的存档。

## 服装下载

以下服装可以按喜好选择，不需要全部安装。部分页面可能需要登录或开启成人内容显示。

| 服装 | 下载页面 | 安装提示 |
| --- | --- | --- |
| DX Succubus | [SE 原版](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | 原版提供基础资源；CBBE 或 UBE 用户请按页面要求安装对应的身形版本。 |
| Helena Succubus | [服装页面](https://rektas.wixsite.com/website/post/helena-succubus) | 选择适合自己身体的 SE 版本。 |
| SucubusSister Shinano | [lilyrim 发布页面](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | 按页面说明安装所需身体及物理前置。 |
| TERA Succubus Armor（Harry TERA） | [作者页面](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 移植页面](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | 按页面要求安装对应版本及前置。 |

PSQ 本体已经包含 Hiroshi／X 魅魔的变身资源。

装好服装后，可以在 PSQ 的 MCM 兼容页面查看是否识别。使用 BodySlide 时，选择与身体相同的预设，构建对应的 PSQ 服装，并勾选 **Build Morphs（建立变形）**。

## MO2 推荐排序

下面是 MO2 **左侧模组列表**的参考顺序，从上到下排列。只安装自己需要的可选内容：

1. 游戏前置、身体、骨骼和物理模组。
2. SexLab 或 P+，以及需要的欲望模组。
3. Body Change NG、TRX 等可选模组及其前置。
4. 想使用的独立服装。
5. **PSQ Reburn 本体**。
6. 适用于当前 PSQ 版本的专用补丁和新建的 BodySlide 服装输出。
7. 单独安装的 Wingflight 或 OSYRN 飞行模组及其汉化。

让 PSQ 覆盖 Body Change NG 和服装原作的相关文件；使用单独飞行模组时，让飞行模组的 `Wingflight.dll` 生效。请在 MO2 中查看文件冲突，避免旧版 PSQ 补丁或旧 BodySlide 输出覆盖新版文件。

MO2 **右侧插件列表**需要另外检查：启用所需的服装插件，并确保没有缺少前置。不要直接照搬左侧的顺序。

## 更多说明

v0.43 的 C++ 原生组件随本体安装，用于魅魔面板、变身和独立服装接入。请安装与游戏版本匹配的 SKSE64 和 Address Library。

## Credit

- **ojanen** — [PSQ PlayerSuccubusQuest for SexLab](https://www.loverslab.com/files/file/667-psq-playersuccubusquest-for-sexlab/) 原作。
- **PSQ 汉化与整合版本的作者及贡献者** — 感谢原有汉化与整合工作。
- **零式** — 早期 PSQ 中文翻译。
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 的作者与贡献者** — 身形和皮肤管理。
- **TRX Futanari SOS Addon 的作者与贡献者** — 扶她装备和贴图资源。
- **服装、动作、模型、贴图、音效、框架和其他兼容模组的作者与贡献者** — 感谢各位的创作。
- **[yuboge](https://github.com/yuboge) 和 [DouerGan](https://github.com/DouerGan)** — 感谢反馈问题、提供分析和修复建议。也感谢所有报告问题、帮助改进模组的玩家。
- **StoneAR-Tank** — PSQ Reburn 的修改、整合与发布。进化纹样采用 AI 辅助设计。

各资源的权利和许可归其原作者所有。

## 支持项目

PSQ Reburn 免费发布。如果你喜欢这个项目，欢迎通过 [Patreon](https://www.patreon.com/c/StoneAS) 或 [爱发电](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) 赞助支持，感谢！
