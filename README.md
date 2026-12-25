# PSQ Reburn v0.53

此版以 v0.52 为构建基线，在 G-018 上合入本机的变身、纹身、面部保护及两套外观方案，沿用 v0.53。这里没有玩家可安装的文件。完整构建需要同级私有目录 `assets`、`deps`、`InkV5`，也可设置 `PSQ_ASSETS`、`PSQ_DEPS`、`PSQ_INKV5`。三个 V5 母包的文件名和摘要见 `atelier/inputs.json`。

## 发布版本

v0.53 包含动态法阵、分区重构和首次变身时的纹身高亮交接。输入资源与安装器基线仍为 v0.52，投影到玩家包后按 v0.53 校验。接口版本保留 69。

## 完整变身与换装选项

普通换装与加速换装均保留 SKSE 对 PSQ Appearance 的版本查询。脚本先确认 API 和就绪状态，再选择变身或恢复流程。OStim 的独立依赖由场景适配层处理。不要用固定的版本值或固定关闭装备隐藏来实现框架隔离。外观插件的 OStim 分支与场景队列使用同一份 OSTIM_ROOT 头文件。

`papyrus-check/standard.py` 仅处理普通换装的校验、诊断和失败恢复。`ward.json` 列出的 30 个方法用于验证实际生成的指令。`papyrus-check/appearance_route.py` 在脚本生成后和发布包解压后检查施法、进入、退出、低版本、无插件、取消和过期请求。在更换 API 时先检查入口和门槛，再复核签名清单。不要用打包结果本身重置测试预期。

`lab/atelier/gate.cpp` 测试两种环境下的镜头、场景和飞行条件。`lab/atelier/face.cpp` 使用实际编译的面部保护逻辑检查重复面部、玩家头模与已有纹身。以上检查不能代替游戏内验收。

## 日常入口

在本目录打开 Windows PowerShell，先核验清单。每次构建和测试使用不同的、尚未创建的输出目录。

```powershell
python -X utf8 -B library.py
.\test.cmd ..\tests-052
.\clean_build.cmd ..\build-052
```

完整构建先复制清单列出的文件到干净的工作目录，再编译 SDK、Papyrus、原生插件、双形态适配、面板和特效。输出位于 `build-052/src/out`。两份 7z 归档会分别解压回读。查看 `report-v052.json` 和 `SHA256SUMS-v052.txt` 核对结果。交付时只取需要的归档。校验目录不会被安装到游戏，也不需要启动游戏或模组管理器。

快速检查可用 `clean_build.cmd ..\check-052 --prepare` 导出干净源码。使用 `--sdk` 可明确指定已验证的 CommonLib 静态库，正式空目录验证省略该参数。

### 环境

- Windows x64。自动查找 VS 2022 的 MSVC 14.44 x64 工具。独立工具链可设 `PSQ_MSVC` 到 `VC/Tools/MSVC/14.44.x`，`PSQ_WINDOWS_SDK` 到 Windows Kits/10，`PSQ_SDK_VERSION` 到实际 SDK 版本。此轮使用 14.44.35207 和 10.0.19041.0。测试需 x64 AddressSanitizer，单独布局可将 `PSQ_ASAN_ROOT` 指向含 include、lib/x64 和 bin/Hostx64/x64 的匹配目录。
- 本轮使用 CPython 3.12.1 x64、Pillow 12.3.0、NumPy 2.3.4、pefile 2024.8.26 和 7-Zip 24.09。可在源码树外的虚拟环境执行 `python -m pip install -r requirements.txt`。可设 `SEVENZIP` 指向命令行程序，`PSQ_NUMPY` 指向适配当前 Python 的 site-packages。另支持已安装的 Blender 5.2 中的 NumPy。请保持 Python 断言开启。
- 工具、授权依赖和用于回归的少量测试数据都在本地 `deps`，其中包括 Caprica、Papyrus SDK、CommonLib 及所需 C++ 依赖、Java 和 FFDec、DSR 1.4.1 的适配输入。版本由 `dependencies.json` 核验。
- `lab/atelier` 使用真实发布头文件，检查形态、脸部保护、装备、纹身、提示、资源生命周期与 D3D11 离屏读写。两份个人网格样本只在设置 `PSQ_TEST_ATELIER_FIXTURES` 后参与额外测试，未随工程分发。无样本时仍运行其余测试。
- 为测试图变量保护的特定组合，可将 `PSQ_TEST_OAR` 和 `PSQ_TEST_BDI` 设为两份已知兼容 DLL 的路径，并安装 pefile。测试在输出目录提取临时样本，只读文件，不加载插件。预期测试包含 354 项变量以及正常编译和地址消毒两轮。没有这两个可选样本时会打印跳过提示。

## 两层选择

- 互动框架有 SexLab 1.63、SexLab P+、OStim Standalone。前两者使用同一套原生实现，框架适配脚本不同。外观方案独立二选一。四套原生输出由 `main/sync.py` 展开，再由 `native.py` 编译。
- `main/papyrus` 保留与原始脚本对应的输入。`provider_ir.py` 在源代码降级后的指令树上替换调用，验证保存布局和续执行位置，随后汇编。原始 593 号分支的文本不代表发布 PEX 的最终调用。入口 35 的正常恢复流程已在 `Flows35.inc` 调整，原续点只恢复 PSQ 纹身。旧 DLL 的 34 兼容分支独立保留。
- `main/variants/obskin` 内两个外部接口文件仅供编译，发行时只带 PSQ 自有的桥接脚本。OBody 与 OSkin 本体、预设及皮肤包需另装。Body Change NG 选项保留原包的接口 DLL 与许可。
- 先还原 G-018 预布局，再在 `release52.py` 生成最终安装器和手动版。原 FOMOD.json 和 Complete.json 描述中间布局。分支后的文件以输出的 `*-v052.files.json` 为准。两条发布路线均解压、逐项校验、重新模拟选项。将安装项转为条件文件时保留来源页面的框架和语言限制。`lab/wizard_replay.py` 额外模拟返回上一步重选时残留的标记，分别检查 60 组直接选择和 1,740 次跨选项切换后的文件来源及优先级。临时压缩目录与解压目录由本次构建自动释放。
- 使用完整私有工程时，`python -B transfer.py pack ..\handoff-out` 只收录索引中的源码、素材、依赖和指定交接文件。校验使用 `python -B transfer.py check 路径`，可在末尾加 `--extract 全新目录`。私有包只限授权的本地交接。校验后编辑源码，请重新生成索引和交接包。

## 哪些文件需要编辑

| 用途 | 位置 |
| --- | --- |
| 双框架原生实现、队列和共享脚本 | `main/native`、`main/queue`、`main/papyrus`、`main/variants` |
| 旧存档布局、调用分派、不同框架的脚本生成 | `papyrus-check`、`compile_psc.py`、`scripts.py` |
| DSR 双形态和原配身形兼容 | `dsr52`，另见 `dsr52/GUIDE.md` |
| 翅膀、纹身发光和变身音效 | `main/native/atelier`、`atelier` 与 `aura51`，固定音效由本地素材库读取，V5 单独生成 |
| 主文件记录合并 | `records` 和素材库的 `records` |
| 主面板布局和绘制 | `ui/as`、`ui/panel.py`、`ui/layout.json` |
| 面板图形 | 素材库的 `ui/panel/art`，按图标、标题、纹样、法术、成长、变身、吸取和材质分类 |
| 运行控件和字体 | 素材库的 `ui/panel/runtime` 与 `ui/panel/type` |
| 独立 HUD 能量条 | 素材库的 `ui/hud` |
| 安装与分发 | `recipe.json`、`FOMOD.json`、`Complete.json`、`rebuild.py`、`release52.py`、`selection.py`、`verify.py`、`release_audit.py` |
| 离线回归 | `lab`、`aura51`、`dsr52`、`test.cmd` |

面板从 152 张 PNG 生成全部五语四尺寸版本。韩文另有 13 张标题。显示层由当前 AS 源码编译，保留的 43 个 AVM1 控件及语言块、嵌入字库和两个 HUD 组件是固定二进制输入。主面板不读取旧 SWF、旧演示网页、旧项目路径或已安装的目录。不要仅因图片名较旧就删除它，有些图形由嵌入控件在运行时引用。

## 修改与验证

- `SOURCE-SHA256.json` 锁定本目录，`assets.json` 和 `dependencies.json` 锁定私有输入。构建拒绝缺项、路径跳转、重复映射及额外素材。只读快照不能自动采纳不明改动。
- 确认源码编辑内容后，用 `python -B source_index.py` 预览差异，再加 `--write` 更新源码索引。新文件应先加入版本控制。该命令不会改动资源、脚本 ABI、交付路径或界面样本的验收值。
- 更换素材需要评审对应的素材哈希及输出清单。不要靠跳过断言或把旧包塞回构建目录通过验收。
- `ui/panel.py` 独立重制全部界面，可运行 `python -X utf8 -B ui/panel.py ../assets ../deps ../ui-check`。输出位置应为空。
- BHUNP 2K 的专项本地修正工具为 `dsr52/PSQ-DSR52-BHUNP-2K.py`，可对原始种族安装包加 `--check` 执行只读验证。此工具单独使用。
- 代码仓库仅保存项目自有源码、校验清单和说明。请将本地美术、游戏文件、第三方依赖、私有参数、测试现场和构建产品留在仓库外。
