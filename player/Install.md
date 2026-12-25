# PSQ Reburn v0.53

在 MO2 里用这个版本全新安装。保留旧版本供回退，停用旧版 PSQ 和已经并入新版的测试补丁。升级前请先结束互动、解除变身、安全落地，等身形和皮肤恢复后另存。备份同名的游戏存档和 SKSE 存档。

1. 选择语言和已安装的互动框架。SexLab 1.63、SexLab P+ 和 OStim Standalone 三选一。需要各自的前置和动作包。
2. 选择变身用的身形和皮肤。Body Change NG 1.3.8 需要另装本体，PSQ 的接口文件应优先。使用 OBody NG 5.3.2 和 OSkin NG 1.3.0 时请另装两者，并停用 Body Change NG。请在普通形态下更换方案，之后在魅魔面板重新选择预设和皮肤。
3. 按实际身形选择服装项目，在 BodySlide 用匹配的预设构建服装，勾选 Build Morphs。原服装、飞行模组和其余可选前置需自行安装。只有使用 Daedra Seducers Redux 1.4.1 时才选择相应兼容选项，详见 Docs/PSQ-DSR52.md。

请准备与游戏版本匹配的 SKSE64、Address Library、SkyUI、PapyrusUtil、Heels Sound。纹身需 RaceMenu 的覆盖层功能。请勿让旧版 PSQ、旧版纹身包、旧版面板或单独的外观补丁覆盖这个版本。

在「变身设置 → 纹身」选择全身进化。启用后会覆盖其他所有 PSQ 纹身，关闭可恢复原来的选择。1 级有身体纹身，2 级起增加手纹，3 级起增加面纹。全身图案按 3BA 制作，保留原有腹部进化和分部位图案。无需 SlaveTats。

## 变身与解除

在地面、非战斗状态下用第三人称手动变身。原装备消散后，身形、身高和皮肤按所选方案切换，光环自上而下重构服装。全身进化纹身在变身时高亮，结束后恢复日常显示。服装和纹身等级由当前角色决定。其他效果占用相同部位时，该处临时高亮可能跳过。

## Installation

Install into a fresh MO2 mod. Back up both save files after reverting and leaving any active scene. Disable previous PSQ releases and their separate fixes. Choose one scene framework and one appearance provider. Install the selected prerequisites separately. With Body Change NG 1.3.8, let PSQ's interface override it. For OBody NG 5.3.2 with OSkin NG 1.3.0, disable Body Change NG. Use a separate save for a different scene framework.

Full-body progression (3BA) temporarily replaces all other PSQ tattoos. Hands unlock at level 2 and face markings at level 3. RaceMenu overlays are required. SlaveTats is optional.
