# 0.52 本地原生版 · Atelier-52.4 实装记录

[52.4 安装记录](../local/runtime/revisions/20261223T120814Z/update.json) · [测试与回退](Live52.md)

[纹身布局](../live/main/atelier/InkPanel.inc)区分全身进化、腹部进化和固定图案。保留原有存档与覆盖范围。[按钮说明](../live/main/atelier/PanelHelp.inc)复用当前界面的移入和移出事件，沿用悬停提示开关。菜单运行时移除 F1 键帽，PSQ 输入监听器忽略 F1，手柄帮助和点击说明保留。音效和适配屏幕按钮从顶栏移除。其他设置页的音效设置仍可使用。

[布局测试](../live/tests/panel.cpp)在两种面板宽度下检查 52 种图案状态与部位组合，核对有效按钮、重叠和提示。离线测试未覆盖游戏内字体、鼠标和焦点。核验命令为 `C:\Python312\python.exe -B live/tools/update52.py verify 20261223T120814Z`。

## 52.3 历史记录

[52.3 安装记录](../local/runtime/revisions/20261223T114209Z/update.json) · [纹身选项映射](../live/main/atelier/InkChoice.h)

52.3 将旧档中保存的 0 视为自动方案，适用时解析为 V5。独立 UI 主图案、实际覆层和变身高亮使用同一规则。玩家选回旧版后，SKSE 随存档以独立的 V5AB 记录保存选择，不扩展原有 SG50 结构。固定编号 1–18 保持不变，19 保留废弃，20 为显式 V5。没有修改眷属目录。两边都已验证 29 张实际纹身贴图及 19 张高亮遮罩。核验命令为 `C:\Python312\python.exe -B live/tools/update52.py verify 20261223T114209Z`。

## 52.2 历史记录

2026-12-23 · Skyrim SE 1.5.97.0 · 分支 `integration/ritual-v052` · 前版 `5fc365b` · 本次源码校验值见安装清单

[玩家测试说明](Live52.md) · [52.2 清单](../local/runtime/revisions/20261223T113221Z/update.json) · [52.2 实装校验](../local/runtime/revisions/20261223T113221Z/installed.json)

### 本次视频和旧日志

| 视频 | 观察 |
| --- | --- |
| IMG_2242 | 解除前已经有眼睑、嘴形异常，录像未覆盖首次出现的时刻。约 1.7–2.9 秒躯干发白，脸部偏黑，随后脸部也明显发白。 |
| IMG_2243 | 正向变身约 2.1–2.8 秒手脚和脸泛白。原装消散到目标装备出现之间纹路不易辨认。 |
| IMG_2244 | 解除前五官较正常，约 2.3–2.9 秒仍能看到面部、躯干和脚部泛白或偏色。 |

同次 OStim 日志使用高模吸血鬼头，首次可见换发耗时约 157 毫秒，第二次约 78 毫秒。日志记录的是头发部件，无法据此认定眼睛或表情被改写。首次 OSkin 申请晚于演出结束约 0.46 秒。记录的 PSQ 纹身为原版等级 1 的 Rank01，位于 `Body [Ovl11]`。没有改选 V5。短促的蓝白全屏闪光另需实机区分场景光、后处理与游戏已有特效。本次没有改动其他模组、画面设置或全局光照。

### 本次修订

- [面部边界](../live/main/atelier/FaceBoundary.inc)在换发时记录原有 FaceGen 基础顶点，检查换发返回时和约 90 毫秒后同一角色的对应部位。只在身份、种族、性别、体重、部件、顶点数和捏脸状态均吻合，且基础数据私有、可写、确有偏差时才修复。重挂或修复后请求引擎刷新。保留实时表情、RaceMenu 滑杆、妆容与其他插件图层。进入捏脸界面即丢弃旧快照。接口参照 [SKSE 2.0.20](https://github.com/ianpatt/skse64/blob/v2.0.20/skse64/GameData.cpp)、[SKSE 2.2.6](https://github.com/ianpatt/skse64/blob/v2.2.6/skse64/GameData.cpp)及 [RaceMenu](https://github.com/expired6978/SKSE64Plugins/blob/master/skee64/FaceMorphInterface.cpp)。本机实装目标为 SE 1.5.97。
- [皮肤请求](../live/main/atelier/SkinCue.inc)在原来的中段窗口调用已有任务。只允许当次角色、方向、存档代次和请求对应的短时提前处理。保留原有的最终核对与恢复逻辑。收到回执并不能证明当帧已渲染。
- 衣服裁掉的身体部分使用真实种族皮肤网格与原有光照材质，临时网格关闭自发光。不能安全补面时保留对应衣片至实际换装。取消整身发光和皮肤投射。翅膀和衣物效果排除皮肤材质。只有 PSQ 已占用且贴图匹配的等级纹身进入高亮。结束后释放高亮，饱食度流光沿用原控制。
- 只更新两个生效的 DLL。[安装器](../live/tools/update52.py)先核对原文件，在备份后再次确认进程与文件状态。通过了第二个目标变动、写入后验证失败的[双目标回退测试](../live/tools/test_update52.py)。已逐一对比生效文件、备份、构建件和两边配置。没有运行游戏。

### 沿用的 52.1 资源和配置

- OStim 和 P+ 基于各自锁定的 0.52 InkV5 原生基线构建。每套本体替换 1 个 `SKSE/Plugins/PSQAppearance.dll`，新增 1 个 `meshes/PSQ/FX/Coronation/Atelier52.nif` 和 19 个 `textures/PSQ/Coronation/AtelierV5` 静态遮罩。没有新 ESP、ESM、PEX、常驻任务、编译工具或源码进入 MO2。
- OStim 的 InkV5、RosterHint 与 P+ 的 InkV5、RosterHint、TattooSlotFix1 仅将该 DLL 改为 `.dll.mohidden`。这些旧库原本排在本体之上。本体已包含其功能。保留原有的 3BA、OSL、独立界面、Helena BootFit1、OverlayCapacity、P+ VisualFix2 和 WingFlight 配置。
- 其他已启用的 PSQ 运行文件及三个配置的模组、插件和加载顺序清单校验一致。另一个低配配置没有启用这 7 个写入目标。双向 HKX、18 条音效、必要材质和开关的实际来源已复核。
- 两个 DLL 均为 x64，保留原有四个导出接口与导入库。没有增加另一场景框架的引用。OBody 过渡与 PSQOSkinRelay 只编入 OStim。

| 模块 | 职责 |
| --- | --- |
| [Handoff31](../live/main/Handoff31.inc)、[CoronationRun](../live/main/CoronationRun.inc) | 复用装备清单、独立界面选择、所有者和读档代次。手动演出正向 6.20 秒，反向 2.50 秒。 |
| [时间表](../core/CueSheet.h)、[姿态和外观](../live/main/SmoothMorph50.h) | 旧衣 0.595–1.235 秒，身高、体型、皮肤窗口 1.24–1.76 秒，解除复原窗口 1.445–1.795 秒。异步后端实际完成时刻还受游戏调度影响。 |
| [动态装备](../live/main/CoronationCloth.inc)、[设备保护](../live/main/atelier/Reserved.inc) | 从实际穿戴、显示模型和已确认的选择读取。保留原有 SMP、UBE 规则，额外识别常用 DD 关键字和连锁槽位冲突。未识别的第三方自定义锁定规则须分别实测。 |
| [读取骨骼与网格](../live/main/atelier/MeshRead.inc)、[裁切](../live/main/atelier/Fabric.h)、[分区](../live/main/atelier/Panels.h) | 解码 SSE 顶点与分区骨骼索引，沿真实表面切分并插值 UV 和透明度。连体衣按几何分开显示，装备账本仍只有一件。 |
| [局部补面](../live/main/atelier/BodyLight.inc)、[纹身](../live/main/atelier/SkinLight.inc) | 对 BodySlide 裁掉的区域，使用角色种族皮肤、实际 UV 和正常光照。仅高亮实际归属 PSQ、贴图与当前等级匹配的原版等级纹身或 V5 区域。收尾按实际持有的效果释放，不占用纹身槽。 |
| [法阵和光束](../live/main/atelier/Corona.h)、[绘制](../live/main/atelier/Canvas.inc)、[显卡缓冲](../live/main/atelier/Gpu.h) | 12 个发射点、成对光束和碎片。命中时刻为 1.96、2.36、2.76、3.16、3.56、4.00 秒。晚到时仅补一次命中。固定绘制页，按需分配动态缓冲。 |
| [OBody](../live/main/atelier/OBody.inc)、[分支接入](../live/tools/variants.py) | 由原后端完成持久预设和皮肤变更。OBody 对比切换前后本次预设的变化，在支持的网格上补间。保护外部形变写入。P+ 继续使用 Body Change NG。 |

### 验证结果

1. 原预演规则测试包含 1,792 个组合、519 次中断和 103 档裁切。核对两条动作、音效节拍、42 个服装网格的几何、UV 和材质。[测试记录](../local/runtime/preview-contract.log)
2. 使用法师装和海伦娜实物网格离线测试，65,394 个顶点，蒙皮误差最大 0.00000251。胸衣上部 11,076 面，腰部 3,952 面，合计等于源网格 15,028 面。额外测试了 126,003 个稀疏顶点跨页分配、错误输入和索引顺序。[网格测试](../local/runtime/verify-fabric.log)
3. 64 种部件组合，24、60、144 Hz 三档，66,048 次时间轴采样，6,210 个进化纹身样本，49,680 组原版和 V5 高亮比较，21 组延迟与缺件情形。另测面部数据边界、捏脸代次、皮肤请求归属和取消。测试了取消、多槽保护、外部形变以及装配变化。[时间轴测试](../local/runtime/verify-stage.log)
4. Windows SDK 与实际 CommonLib 两套接口分别使用 D3D11 硬件设备离屏测试，每套 420 次更新、105 次完整回读，校验缓冲区恢复及超限拒绝。网格、时间轴、D3D 测试程序另通过 MSVC AddressSanitizer 检查。[CommonLib 记录](../local/runtime/verify-driver_rex.log) · [内存检查](../local/runtime/check-52.2.log)
5. 在 52.1 的模拟安装目录对 47 次变更插入 7 个故障点，测试成功回退和拒绝覆盖后续编辑。真实写入后使用部署器与独立 PowerShell SHA-256 核对两套共 42 个成品，7 个原始文件和 5 个隐藏副本。两边的 NIF 和 V5 静态遮罩均重新生成比对，原图案透明区域无新增笔画。
6. 离线单轮 CPU 第 95 百分位耗时，正向裁切约 0.78 毫秒，反向约 1.08 毫秒，法阵与碎片约 0.18 毫秒。这些是分开测量的算法耗时，未包含游戏渲染、SKSE 调度、物理和预设后端，不能推算游戏帧率。
7. 19 个带 mipmap 的 BC3 遮罩共 66,412,752 字节，每个等级至多选 3 个，最大一组约 7 MiB。35 页动态顶点和索引缓冲的标称容量合计 7,899,344 字节，按需创建。NIF 文件为 9,778,764 字节。资源文件大小、驱动缓存、游戏原始缓冲和整机显存不能直接等同。原有饱食度序列继续由原模块管理。

### 运行时观察

- `[PSQ-ROSE] director=Atelier-52.2` 和 `private drawing graph=Atelier52` 表示找到了演出入口和专用模型。完整绘制池为 `pages=35/35 rejected=000000000`。
- `[PSQ-ATELIER] samples=` 行记录网格和绘制提交。应结合已选择的部件及实际穿着看 `cropped`、`pins` 和 `impacts`。没有换衣时允许裁切数为零。无对应部件时不要求满掩码，反向没有正向光束命中。
- `faceCheck` 的 neutral、compared、reattached、delta、restored、skipped 分别表示有缓存、已比对、重挂、检测到差异、已恢复和跳过。按位读取 01 面部、02 眼、04 眉、08 嘴部。数值 00 没有相应记录，不能推断五官一定正常。出现 unavailable 表示缺少可安全比对的面部数据。
- `skinQueue` 记录提前请求，`skinCue` 记录请求编号、已到阶段与是否取消。`skinContinuity` 依次记录身体、手、脚的正常补面和保留原件次数。
- `steadyInk` 只确认高亮素材加载情况，`inkResult` 的 verified 表示匹配的真实图层，highlighted 表示已提交的高亮。按位读取 01 身体、02 手、04 脸，07 为三处。catalog 0 是原版等级纹身，20 是 V5。运行中如有蓝紫色缺图、闪现、旧装未恢复、读档后仍发光，请留存当次日志。
- 读不到顶点、设备忙、原材质被其他效果占用或超限时，按部件保留原模型或使用原有着色。皮肤贴图仍由对应后端在中段切换。特殊骨架、物理衣服、动态翅膀、第三方锁具以及镜头与光照差异须由实机检查。没有运行 Skyrim，尚无实机截图或游戏 FPS 数据。

### 重建与回退

当前工作目录是 `work/psq-atelier`。构建入口为 [build.py](../live/tools/build.py)，使用相邻工作区中锁定的原始源码和 MSVC 工具链。运行 `python -B live/tools/build.py ostim sexlab` 可重建两套。资源由 [canvas.py](../live/tools/canvas.py) 和 [inkplates.py](../live/tools/inkplates.py) 生成。导入路径须包含 `local/lib`、`../psq-v052-audit/visual52/obskin52/fitlib` 和工程根目录。

本轮核验命令为 `C:\Python312\python.exe -B live/tools/update52.py verify 20261223T113221Z`。此前的首次安装程序只适合安装前的干净基线。后续更换其他模组时，清单检查会如实报告差异。回退命令见[玩家测试说明](Live52.md)。
