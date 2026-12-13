# PSQ Reburn v0.49 完整版（手动安装说明）

本压缩包完整收录了 **SexLab 1.63**、**SexLab P+** 与 **OStim Standalone** 三套互动框架路线。

> **安装建议**：绝大多数玩家推荐直接下载同版本的 **FOMOD 安装包**，通过 MO2 向导一键勾选框架、语言、面板分辨率、指定服装与兼容组件；本完整版主要面向习惯手动挑选文件的进阶玩家。

## 本版新增内容

- 「绯夜回响」音效已包含在两个框架的基础文件中。请启用轻量插件 PSQ Menu Sounds.esp，并保留 sound/fx/psq/velvet 下的 7 个 WAV。停用旧版单独的 R1、R2 和菜单音效补丁。
- 使用 Outfit Gallery 2.6.0 时，可将 组件/20_Options/94-OutfitGalleryCompat/Group001 中的 SKSE 文件夹合并到 PSQ 模组根目录。变身时显示魅魔服装，解除后恢复原幻化。不需要时跳过这一步。要取消兼容，只需移除 PSQ 模组下的 SKSE/Plugins/PSQ/OutfitGalleryCompat.enabled。
- 三个框架都使用同一个兼容开关，无需替换 OutfitGallery.dll。本包不包含 Outfit Gallery 本体。

## 手动安装步骤

**准备工作**：旧档升级前请先结束互动、解除变身并安全落地，另存并备份存档。安装前请确认已备齐对应游戏版本的 **SKSE64**、**Address Library**、**SkyUI**、**PapyrusUtil**、**Heels Sound**，以及所选互动框架与其动作、前置。

1. **选择互动框架路线（三选一）**  
   在 MO2 中新建一个空的模组文件夹：
   - **SexLab 1.63 用户**：将本包根目录下的游戏文件复制到新模组中，**切勿复制** `框架`、`语言`、`组件` 三个文件夹（默认即为简体中文与 `2560 × 1600` 魅魔面板）。
   - **SexLab P+ 用户**：先按 SexLab 1.63 步骤复制根目录文件，再将 `框架/SexLab-PPlus` 内的全部内容覆盖进去。
   - **OStim Standalone 用户**：直接将 `框架/OStim` 内的全部内容复制到新模组根目录，**切勿与 SexLab 本体文件混装**（OStim Standalone 7.5.2a 或兼容版本及其动作需另行安装）。
2. **覆盖游戏语言（非简体中文用户）**  
   若需使用繁體中文、English、日本語或 한국어，进入 `语言/<所选框架>/`，选取对应的 `TW`、`EN`、`JP` 或 `KR` 文件夹，将其中的全部内容复制到新模组根目录并覆盖。简体中文用户可跳过此步。
3. **处理服装与扩展组件**  
   独立服装、飞行模组及其他可选功能需另行安装，并按自身身形在 BodySlide 中构建对应服装（勾选 **Build Morphs**）。如需自由定制面板分辨率、指定服装工程或安装兼容组件，建议改用 FOMOD 安装包。
4. **启用插件并检查排序**  
   停用旧版 PSQ 及旧累积补丁，启用新安装的 PSQ 插件（包括 `PSQ External Resume.esp`），参照推荐排序整理 MO2 后即可启动游戏。

完整前置清单、独立服装下载原址与推荐排序，请访问项目主页：https://github.com/StoneAR-Tank/PSQ_Reburn
