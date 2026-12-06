# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

PSQ Reburn 是《上古卷轴 V：天际特别版》的魅魔系统模组，基于 PSQ PlayerSuccubusQuest 和已有汉化、整合版本继续制作。

成为魅魔，在普通形态与魅魔形态之间切换，通过吸取能量成长，并搭配自己喜欢的外观与服装。

**当前版本：v0.47**

[下载 PSQ Reburn](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.47)

下载页面提供完整版和 FOMOD 安装包。普通玩家推荐使用 FOMOD，在安装时选择自己需要的组件；完整版包含可手动选择的组件。独立服装、飞行或其他可选功能仍需另装对应模组。

**游戏语言**：安装时可选择简体中文、英文、日文、繁体中文或韩文。更换语言时，在 MO2 中重新安装并重启游戏。

## v0.47 主要变化

本次更新调整了魅魔面板、纹身和能力设置，并改善变身恢复的处理。安装器现在分别提供 SexLab 1.63、SexLab P+ 和 OStim Standalone 选项。

## 功能介绍

- **成长和学法术。** 通过互动吸取能量，最高升到 10 级。魅魔面板能查看成长和能量，也能查看毁灭、幻术、变化和恢复四系法术的学习条件。
- **搭配变身外观。** 上衣、靴子、手套、角、尾巴和翅膀可以分开选。身高、胸部和臀部比例可以在面板里调，PSQ 管理的纹身也可以设为只在变身时显示。装了 Body Change NG 后，两种形态还能分别选身形和皮肤。
- **面板里的常用操作。** 可以给夜视、变身／解除变身和 FHU 消化绑快捷键，也能手动或自动领取药剂，合成魅魔汁液和毒液。其余 PSQ 设置在 MCM 里调。
- **按自己的玩法选装。** 本体有眷属、使魔、魅魔商人和可选的饱食模式。想用飞行、TRX 外观或法术特效时，再装对应模组和兼容组件。

📖 [查看魅魔等级与能力图表](docs/succubus-ranks.md)（v0.29）

📖 [查看魅魔法术说明图表](docs/succubus-spells.md)（基于 v0.32；部分能力和法术学习方式在后续版本中已有调整）

## 前置需求

基础玩法需要 Skyrim SE、与游戏版本匹配的 SKSE64 和 Address Library，以及 SkyUI、PapyrusUtil、Heels Sound。SexLab SE 1.63、P+ 2.19.0 或 OStim Standalone 7.5.2a（及兼容版本）请选择一套，并安装所选框架需要的动作和前置。

使用欲望相关功能还需要相应的欲望模组，例如 SLO Aroused NG 或 OSL Aroused，以及它们各自的前置。

### 按需要安装

- **身体与服装**：RaceMenu、CBBE 3BA、XPMSSE、BodySlide，以及服装要求的 CBPC 或 FSMP。使用 UBE 身体时，请选择与 UBE 匹配的服装和补丁。
- **动作**：Open Animation Replacer（OAR）。部分独立动作需另外安装。
- **身形和皮肤切换**：Body Change NG 1.3.8 及其前置。PSQ 提供对应的兼容文件，但仍需单独安装 Body Change NG 本体。
- **扶她外观**：SOS - TRX - Futanari Addon 及其前置。不安装时，扶她外观功能不可用。
- **飞行**：Wingflight 或 OSYRN 及其前置，需单独安装并使用其菜单和按键。
- **魅魔法术外观兼容**：按需安装 Mysticism 2.4.2 或 Strange Runes 3.7.3；部分特效还需要与游戏版本匹配的 Address Library。
- **能量感知、眷属眼睛等功能**：powerofthree's Papyrus Extender 及其前置。
- **TDF 联动**：SexLab / P+ 用户可为 TDF Enhanced Prostitution 选择兼容组件，TDF 本体需另行安装。
- **其他联动**：FHU、SLSO、EFF／NFF、iNeed、Mannaz 等可根据需要安装。

所有前置请选择与自己的游戏版本相匹配的版本，并查看各自页面的安装要求。

使用 SexLab / P+ 和 Apropos 2 时，按已安装版本选择原版或 Patch 1.0023 的兼容组件，二选一。

## 安装与升级

1. 旧档升级前结束互动、解除变身并落地。另存，备份 .ess 和配套的 .skse，再退出游戏。
2. 装好前置，用 MO2 安装 v0.47，停用旧 PSQ 和旧累积补丁。在 FOMOD 中选择语言，以及自己使用的 SexLab 1.63、SexLab P+ 或 OStim，再选择面板和服装工程。启用随本体安装的 PSQ External Resume.esp。手动安装请看完整版 ZIP 内的说明。
3. 安装想用的原作服装，在 BodySlide 里按自己的身体预设构建。用身形切换时勾选 Build Morphs。启动游戏后，在 PSQ 的 MCM 兼容页检查模组是否识别。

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

**左侧模组列表**按下列顺序从上往下排。同名文件有冲突时，一般是位置靠下的模组生效。

1. 基础前置、身体、骨骼和物理。
2. 所选的 SexLab、P+ 或 OStim，以及使用的动作和欲望模组。
3. 用到的 Body Change NG、TRX 和独立服装。
4. **PSQ Reburn**，让 PSQ 的兼容文件覆盖对应原作。
5. 当前版本的专用补丁和新生成的 BodySlide 输出。
6. 如果使用 Wingflight 或 OSYRN，放在 PSQ 之后，让飞行模组的 Wingflight.dll 覆盖 PSQ 内的兼容桥。

**右侧插件列表**启用实际装了的组件对应的插件，检查有没有缺少前置插件。哪个模组的文件实际生效，可以在 MO2 的冲突页确认。

## 更多说明

v0.47 的 C++ 原生组件随本体安装，用于魅魔面板、变身和独立服装接入。请安装与游戏版本匹配的 SKSE64 和 Address Library。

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
