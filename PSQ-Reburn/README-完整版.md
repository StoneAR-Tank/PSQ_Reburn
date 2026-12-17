# PSQ Reburn v0.51 完整版（手动安装说明）

本压缩包完整收录了 **SexLab 1.63**、**SexLab P+** 与 **OStim Standalone** 三套互动框架路线。

> 绝大多数玩家推荐直接下载同版本的 **FOMOD 安装包**，通过 MO2 向导一键勾选框架、语言、面板分辨率、指定服装与兼容组件。本完整版主要面向习惯手动挑选文件的进阶玩家。

## 绯夜加冕与魅魔面板

启用 PSQ Rose Coronation.esp 和 PSQ Menu Sounds.esp。停用旧版独立 R1、R2、面板与音效补丁，升级时使用「替换」。

第三人称在地面上手动变身时，原衣物亮起并碎散，法阵降到各部位时发出追踪光束。解除时法阵上升，角色收臂合掌并落地。战斗、飞行、互动场景和自动恢复走安全流程。

为龙胸甲、手套和靴子与常规服装在同一列表选择。龙角在恶魔角中，兼容的头饰可分别搭配。已移除额外的玫红图案，保留十级纹样。

- 「绯夜回响」音效已包含在两个框架的基础文件中。请启用轻量插件 PSQ Menu Sounds.esp，并保留 sound/fx/psq/velvet 下的 7 个 WAV。停用旧版单独的 R1、R2 和菜单音效补丁。
- 使用 Outfit Gallery 2.6.0 时，可将 组件/20_Options/94-OutfitGalleryCompat/Group001 中的 SKSE 文件夹合并到 PSQ 模组根目录。变身时显示魅魔服装，解除后恢复原幻化。不需要时跳过这一步。要取消兼容，只需移除 PSQ 模组下的 SKSE/Plugins/PSQ/OutfitGalleryCompat.enabled。
- 三个框架都使用同一个兼容开关，无需替换 OutfitGallery.dll。本包不包含 Outfit Gallery 本体。

## 手动安装步骤

旧档升级前请先结束互动、解除变身并安全落地，另存并备份存档。安装前请确认已备齐对应游戏版本的 **SKSE64**、**Address Library**、**SkyUI**、**PapyrusUtil**、**Heels Sound**，以及所选互动框架与其动作、前置。

1. **选择互动框架路线（三选一）**  
   在 MO2 中新建一个空的模组文件夹：
   - **SexLab 1.63 用户**　将本包根目录下的游戏文件复制到新模组中，**切勿复制** `框架`、`语言`、`组件` 三个文件夹（默认即为简体中文与 `2560 × 1600` 魅魔面板）。
   - **SexLab P+ 用户**　先按 SexLab 1.63 步骤复制根目录文件，再将 `框架/SexLab-PPlus` 内的全部内容覆盖进去。
   - **OStim Standalone 用户**　直接将 `框架/OStim` 内的全部内容复制到新模组根目录，**切勿与 SexLab 本体文件混装**（OStim Standalone 7.5.2a 或兼容版本及其动作需另行安装）。
2. **覆盖游戏语言（非简体中文用户）**  
   若需使用繁體中文、English、日本語或 한국어，进入 `语言/<所选框架>/`，选取对应的 `TW`、`EN`、`JP` 或 `KR` 文件夹，将其中的全部内容复制到新模组根目录并覆盖。简体中文用户可跳过此步。
3. **处理服装与扩展组件**  
   独立服装、飞行模组及其他可选功能需另行安装，并按自身身形在 BodySlide 中构建对应服装（勾选 **Build Morphs**）。如需自由定制面板分辨率、指定服装工程或安装兼容组件，建议改用 FOMOD 安装包。
4. **启用插件并检查排序**  
   停用旧版 PSQ 及旧累积补丁，启用新安装的 PSQ 插件（包括 `PSQ External Resume.esp`、`PSQ Rose Coronation.esp` 和 `PSQ Menu Sounds.esp`），参照推荐排序整理 MO2 后即可启动游戏。

完整前置清单、独立服装下载原址与推荐排序，请访问项目主页 https://github.com/StoneAR-Tank/PSQ_Reburn


### v0.51 · B06
本地构建 B06，尚未完成游戏内验证。请配套安装面板、两个原生插件和音效。法术学习、药剂浓缩、纹身进阶和吸收龙魂各有独立音效。缺少可用的 BODYTRI 时会跳过中间身形插值，仍按原设置切换最终预设。地面动作实验版未包含在内。

Local build B06 awaits in-game testing. Keep the panel, both native plugins and audio together. Learning a spell, concentrating a potion, evolving a tattoo and absorbing souls have distinct cues. Without a usable BODYTRI, the final preset still applies and intermediate body morphs are skipped. Experimental ground movement is excluded.

ローカルビルド B06 はゲーム内での検証前です。パネル、2 つのネイティブプラグイン、効果音は同じビルドのものを使用してください。魔法の習得、薬の濃縮、紋様の進化、ドラゴンソウルの吸収にはそれぞれ専用の効果音があります。使用可能な BODYTRI がない場合、中間の体形補間を省略して最終プリセットを適用します。開発中の地上移動モーションは含まれません。

本機建置 B06 尚未經遊戲內驗證。請一併安裝面板、兩個原生外掛和音效。學習法術、濃縮藥劑、紋身進化及吸收龍魂均有專屬音效。若沒有可用的 BODYTRI，會略過中間的身形變化，仍依照設定套用最終預設。未包含開發中的地面動作。

로컬 빌드 B06는 아직 게임에서 검증하지 않았습니다. 패널, 네이티브 플러그인 두 개와 효과음을 함께 설치하세요. 주문 습득, 물약 농축, 문신 진화, 용의 영혼 흡수에는 각각 전용 효과음이 있습니다. 사용 가능한 BODYTRI가 없으면 중간 체형 변화를 건너뛰고 최종 프리셋을 적용합니다. 개발 중인 지상 이동 동작은 포함하지 않았습니다.


## PSQGraphGuard (H1)

PSQGraphGuard.dll 仅在 Skyrim SE 1.5.97 且 OAR + BDI 版本与挂钩链均匹配本机已验证组合时自动启用。AE 1.6.x 及其他组合自动休眠（inactive）。

PSQGraphGuard.dll only activates on Skyrim SE 1.5.97 with the exact locally verified OAR + BDI builds and hook chain. AE 1.6.x and all other combinations stay inactive.
