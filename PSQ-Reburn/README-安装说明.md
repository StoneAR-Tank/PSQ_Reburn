# PSQ Reburn v0.51 安装说明

启用 PSQ Rose Coronation.esp 和 PSQ Menu Sounds.esp。停用旧版独立 R1、R2、面板与音效补丁，升级时使用「替换」。

第三人称在地面上手动变身时，原衣物亮起并碎散，法阵降到各部位时发出追踪光束。解除时法阵上升，角色收臂合掌并落地。战斗、飞行、互动场景和自动恢复走安全流程。

为龙胸甲、手套和靴子与常规服装在同一列表选择。龙角在恶魔角中，兼容的头饰可分别搭配。已移除额外的玫红图案，保留十级纹样。

变身开场提前至脱衣前，优化首次动态出翼。请启用 PSQ Menu Sounds.esp，使用「绯夜回响」的十一种原创面板音效。

**Outfit Gallery 幻化兼容（可选补丁）**  适用于 Outfit Gallery 2.6.0。变身时显示魅魔服装，解除后恢复原幻化。检测到 OutfitGallery.dll 时推荐勾选，也可手动选择。未安装 Outfit Gallery 可跳过。 如需取消兼容，重装时选择「替换」，避免保留旧的开关文件。

**PSQ Reburn** 是《上古卷轴 V：天际特别版》的魅魔系统重制模组。完整特色介绍、前置清单、独立服装下载原址、MO2 排序建议与致谢名单，请前往 [GitHub 项目主页](https://github.com/StoneAR-Tank/PSQ_Reburn) 查看。

## 安装与升级步骤

1. **升级前备份存档**  
   旧档升级前，请先在游戏中结束所有互动、解除变身并安全落地，于安全地点另存新档，备份 `.ess` 与配套 `.skse` 文件后再退出游戏。
2. **准备必备前置**  
   安装与当前游戏版本匹配的 **SKSE64**、**Address Library**，以及 **SkyUI**、**PapyrusUtil**、**Heels Sound**；在 **SexLab SE 1.63**、**SexLab P+** 或 **OStim Standalone** 中三选一并装好其所需动作。若启用欲望相关功能，请另装兼容的欲望模组。
3. **通过 MO2 安装本模组**  
   在 MO2 中安装 `PSQ Reburn`，并**停用旧版 PSQ 及旧的 PSQ 累积补丁**。在 FOMOD 安装向导中依次勾选游戏语言、互动框架、魅魔面板布局、身形服装及所需兼容组件。
4. **按需选装独立服装与联动**  
   独立服装、飞行及其他可选模组需另行安装（原址与要求见项目主页）：
   - **信浓（Shinano）与 TERA（Harry）**：3BA 版本直接使用已安装的原版 BodySlide 工程；UBE 工程可在安装器中勾选。
   - **WeiLong 服装**：需同时安装原版服装并启用 `WeiLong.esp`。
   - **TDF 兼容组件**：仅限已安装 **TDF Enhanced Prostitution** 的 SexLab / P+ 玩家选择。
5. **构建 BodySlide 身形**  
   使用 BodySlide 时，请选择与角色一致的身体预设，为所需 PSQ 服装生成身形并勾选 **Build Morphs（建立变形）**。若旧的 PSQ 专用服装输出覆盖了新版，请清理后重新生成。
6. **检查排序并进游戏确认**  
   参照项目主页的建议整理 MO2 排序，启用随本体安装的 `PSQ External Resume.esp`，重启游戏后在 PSQ 的 MCM 菜单中核对识别状态与各项设置。

> **语言切换提示**：安装器内置简体中文、繁體中文、English、日本語、한국어五种游戏文字。如需更换语言，请在 MO2 中重新安装并重启游戏。

## 支持作者

PSQ Reburn 免费发布。如果你喜欢这场暗夜之旅，欢迎通过 [Patreon](https://www.patreon.com/c/StoneAS) 或 [爱发电](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) 赞助支持！
