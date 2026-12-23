# PSQ Reburn v0.52 · 正式版源码

本分支长期保存各版本源码。v0.52 正式版的增量代码和最终编译输入在 [release52](release52/)，根目录保留原构建工程和纹身槽位修复。仅执行根目录旧构建流程不会包含后续全部更新。

- [最终编译输入](release52/compiled-inputs/) 含 ostim 和 sexlab（P+）两套原生源码，build-proof.json 记录源码及 DLL 的 SHA-256。
- [外观与变身](release52/psq-atelier/live/) 包含差异实现、测试及构建工具。另见 [实机验证说明](release52/psq-atelier/docs/Live52.md)。
- [脚本与适配](release52/psq-v052-audit/) 保留 Papyrus 修复、OBody / OSkin 适配、V5 纹身生成和构建脚本。历史部署工具含本机路径，使用前须先调整。源码分发仅校验上游源码指纹，不依赖旧 DLL。
- [打包脚本](release52/package.py) 从 MO2 当前两个配置生成 FOMOD，需自行准备素材、已编译的模组、对应配置及 outputs 目录。两个 JSON 清单记录各安装选项的文件散列。SDK、私人素材库和游戏本体不随源码分发。
- 在根目录运行 `python -B source_index.py` 校验源码。正式安装包通过逐文件验证，尚未完成游戏内验收。

## 基础工程


本目录保存当前可编译源码和构建清单。将私有的 `assets` 与 `deps` 放到和 `src` 同级的位置。使用自定义路径时，设置 `PSQ_ASSETS` 和 `PSQ_DEPS` 即可。只需要一份命名素材库，两种安装包根据清单引用同一份内容。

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

- Windows x64，Visual Studio 2022 Build Tools，MSVC 14.44 和 Windows SDK。
- 验证使用 CPython 3.13、Pillow 12.3、NumPy 2.3.4 和 7-Zip 26.01。可设 `SEVENZIP` 指向命令行程序，`PSQ_NUMPY` 指向适配当前 Python 的 site-packages。另支持已安装的 Blender 5.2 中的 NumPy。请保持 Python 断言开启。
- 工具、授权依赖和用于回归的少量测试数据都在本地 `deps`，其中包括 Caprica、Papyrus SDK、CommonLib 及所需 C++ 依赖、Java 和 FFDec、DSR 1.4.1 的适配输入。版本由 `dependencies.json` 核验。
- 为测试图变量保护的特定组合，可将 `PSQ_TEST_OAR` 和 `PSQ_TEST_BDI` 设为两份已知兼容 DLL 的路径，并安装 pefile。测试在输出目录提取临时样本，只读文件，不加载插件。预期测试包含 354 项变量以及正常编译和地址消毒两轮。没有这两个可选样本时会打印跳过提示。

## 哪些文件需要编辑

| 用途 | 位置 |
| --- | --- |
| 双框架原生实现、队列和共享脚本 | `main/native`、`main/queue`、`main/papyrus`、`main/variants` |
| 旧存档布局、调用分派、不同框架的脚本生成 | `papyrus-check`、`compile_psc.py`、`scripts.py` |
| DSR 双形态和原配身形兼容 | `dsr52`，另见 `dsr52/GUIDE.md` |
| 翅膀、纹身发光和变身音效 | `aura51` 与 `main/native`，共用当前覆层贴图 |
| 主文件记录合并 | `records` 和素材库的 `records` |
| 主面板布局和绘制 | `ui/as`、`ui/panel.py`、`ui/layout.json` |
| 面板图形 | 素材库的 `ui/panel/art`，按图标、标题、纹样、法术、成长、变身、吸取和材质分类 |
| 运行控件和字体 | 素材库的 `ui/panel/runtime` 与 `ui/panel/type` |
| 独立 HUD 能量条 | 素材库的 `ui/hud` |
| 安装与分发 | `recipe.json`、`FOMOD.json`、`Complete.json`、`rebuild.py`、`selection.py`、`verify.py` |
| 离线回归 | `lab`、`aura51`、`dsr52`、`test.cmd` |

面板从 152 张 PNG 生成全部五语四尺寸版本。韩文另有 13 张标题。显示层由当前 AS 源码编译，保留的 43 个 AVM1 控件及语言块、嵌入字库和两个 HUD 组件是固定二进制输入。主面板不读取旧 SWF、旧演示网页、旧项目路径或已安装的目录。不要仅因图片名较旧就删除它，有些图形由嵌入控件在运行时引用。

## 修改与验证

- `SOURCE-SHA256.json` 锁定本目录，`assets.json` 和 `dependencies.json` 锁定私有输入。构建拒绝缺项、路径跳转、重复映射及额外素材。只读快照不能自动采纳不明改动。
- 确认源码编辑内容后，用 `python -B source_index.py` 预览差异，再加 `--write` 更新源码索引。新文件应先加入版本控制。该命令不会改动资源、脚本 ABI、交付路径或界面样本的验收值。
- 更换素材需要评审对应的素材哈希及输出清单。不要靠跳过断言或把旧包塞回构建目录通过验收。
- `ui/panel.py` 独立重制全部界面，可运行 `python -X utf8 -B ui/panel.py ../assets ../deps ../ui-check`。输出位置应为空。
- BHUNP 2K 的专项本地修正工具为 `dsr52/PSQ-DSR52-BHUNP-2K.py`，可对原始种族安装包加 `--check` 执行只读验证。此工具单独使用。
- 代码仓库仅保存项目自有源码、校验清单和说明。请将本地美术、游戏文件、第三方依赖、私有参数、测试现场和构建产品留在仓库外。
