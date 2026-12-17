# PSQ Reburn v0.5 B06 · 统一 PSC 编译

2026-12-17 检查结果为 MATCH。范围为「PSQ 变身测速 - NPC物理0」当前生效的 SexLab 脚本集合，含 P+ 桥。未评估 OStim。

## 重建与验证

在 work/shape-speed050 执行以下命令。

    python -B papyrus-check/build.py --settlement --export-matched
    python -B papyrus-check/verify_live.py --settlement

第一条在空临时目录内编译 110 份 main/papyrus/*.psc，109 份使用 legacy 声明，P+ 桥单独使用对应声明。依赖本机固定哈希的 Caprica、papyrus-sdk 和 MSVC 2022。可用 CAPRICA 与 PSQ_PAPYRUS_SDK 指定依赖路径。任何差异都会阻止导出。输出位于 psc06/checks/verified-*，包含 SHA256.json。每次构建写入新目录。

第二条独立只读复核 MO2 胜出文件和相同的模拟用例。实装来自 v0.48 的 107 份、B04 的 1 份和 B06 的 2 份。两条命令都不启动游戏或 MO2，不修改配置。构建本身不需要实装 PEX、反编译器、旧补丁程序或 psc06 下的临时分析文件。

## 编译约定

- 74 份直接采用 Caprica 产物。另 36 份由 legacy_backend.py 使用本轮 PSC 编译的 Caprica 文本中间表示，生成全新的 Skyrim 3.2 PEX。原始编译结果只用来交叉校验前端解析，不改写文件。不要单独安装 Caprica 的中间产物。
- frame-slots.json 记录旧栈的局部变量名与类型，registers.json 提供临时寄存器分配约束。classic.py 处理旧表达式顺序，adapters.py 和 flow_ir.py 处理入口与续接。scene_ir.py、menu_ir.py 负责旧栈与新入口共存、TRX、场景结算和菜单分派。兼容代码是固定版本的源码编译规则，部分规则依赖语句位置。涉及这些函数时需同步审查 PSC 与编译规则。
- dispatch44.py 从 main/native/PolicyBodies44.inc 取得原生分派表和控制流，后者由 main/policy44/source 生成。branch_check.py 检查生成的决策树和负游标回退。面板包装器额外带 request47，保留原 VM 回退行为。不得强制其进入不匹配的原生栈。
- B06.json、frames.json、sites.json 和 vm-layout.json 仅用于比对。没有替换或放宽原有基准。B06-audit.json 和 B06-current.json 为历史报告，本次结果见 B06-backend.json。

## 离线验收

- 110 份脚本的规范化结构、2,708 个函数的签名、局部布局和指令全部一致。无新增持久化字段、无缺失、无缩短、无停用入口复活。比较忽略声明排列、标识符大小写与非执行元数据，不表示 PEX 文件逐字节相同。
- 1,876 个函数的 23,453 处调用及后继指令一致。36 个函数的 615 个分派点和 302 项局部槽引用一致。32 个生成分派树的辅助函数通过 6,258 个回退、1,638 个返回和 64 个非法游标测试。negative.py 在隔离的编译中间表示中注入续接点偏移、签名错误和局部槽换序，三者均被检测。
- 实装和重编分别通过 1,664 个 TRX 用例、2,160 个计价用例和 48 个伤害与保护用例。结算摘要为 c1de03094e7ea50d8391c83cae8308fe59412c508509444757c3a61168aa4537。
- 这是离线脚本与 VM 兼容性验证，没有在 Skyrim 内读档、恢复真实挂起线程或测试穿戴表现。没有部署。
