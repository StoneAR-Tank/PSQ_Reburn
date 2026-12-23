import subprocess,zlib
from pathlib import Path
import hashlib,json
r=Path(__file__).resolve().parent
out=r.parents[2]/'outputs/PSQ-Reburn-v0.52-OStim-Fix1-FOMOD.7z'
blob=subprocess.check_output([r'C:\Program Files\7-Zip\7z.exe','l','-slt','-sccUTF-8',str(out)]).decode('utf8').replace('\r','')
entries={}
for item in blob.split('----------',1)[1].split('\n\n'):
    d=dict(x.split(' = ',1) for x in item.splitlines() if ' = ' in x)
    if not d.get('Path') or d.get('Attributes','').startswith('D'):continue
    n=d['Path'].replace('\\','/')
    assert n not in entries
    entries[n]=(int(d['Size']),int(d.get('CRC') or '0',16))
pkg=r/'package'
actual={p.relative_to(pkg).as_posix():(p.stat().st_size,zlib.crc32(p.read_bytes())) for p in pkg.rglob('*') if p.is_file()}
assert entries==actual and len(entries)==1664
assert not any(p.lower().endswith(('.inc','.psc','.py','.pdb','.cpp','.h')) for p in entries)
sha=hashlib.file_digest(out.open('rb'),'sha256').hexdigest()
print('All entries match, 1664 files, SHA256',sha)
note="""# PSQ Reburn v0.52 · OStim Fix 1 测试说明

完整 FOMOD，基于原始 v0.52。修订标记只放在安装包名称与安装界面，游戏内仍显示 v0.52。没有改动本机 MO2 配置。

## 本机切换

1. 在人形、非战斗、没有 OStim 场景进行时另存一份游戏存档。保留原档用于回退。
2. 在 MO2 的 TuanTuan V11 - OStim 配置中停用下面五项。不要从磁盘删除共享模组。
   - PSQ-Reburn-v0.44-OStim
   - PSQ-v0.44-OStim-Drain-Fix
   - PSQ-v0.44-OStim-Scene-Roles
   - PSQ-v0.44-OStim-NPC-Drain
   - PSQ-v0.44-OStim-Furniture-Handoff
3. 将完整包作为独立模组安装，选择 OStim Standalone。保留 OSL 的 Detection 与 Only Adapter、3BA-OStim-Only-Physics-Adapter 和现用 OStim 7.5.2a。没有 UBE 时跳过 UBE 服装。不要合并到旧版文件夹。
4. 在 MO2 的数据页确认 PSQOStimBridge.pex、playersuccubusquestscript.pex、psqplayeraliasscript.pex 均由本修订包提供。确认 PSQ PlayerSuccubusQuest.esm 与 PSQ OStim NPC Drain.esp 已启用且没有缺失前置。若旧存档报告意外缺失其他插件，先退出排查，避免覆盖旧档。

## 优先验证

| 场景 | 预期 |
|---|---|
| 诱惑选择后取消或开场失败 | 名单保留，下一次打开仍能选择 |
| 双人、多人诱惑正常开始后切换动作 | 核对请求、人数和实际参与者后才清单。重复回调不重复清单 |
| 睡眠、座椅、起身中的 NPC | 先尝试退出，超时才尝试 IdleStop_Loose，并交给无家具场景。中断后确认 NPC 可以恢复日常行为 |
| 充能与 TRX | 启动失败不写入本次充能。成功后检查站位、装备及结束恢复 |
| NPC 自动吸取 | 在已有 NPC 场景中检查原生结算。无新增手动能力。读档后重复确认 |
| OSL 和 3BA | 确认欲望刷新和物理效果仍正常 |

开启 Papyrus 日志时，可搜索以下内容。

- “native Threads ready” 说明注册函数返回成功。实际结算还应检查 “paid receipt=” 和能量变化。
- “OStim native Threads interface unavailable after 3 attempts” 说明注册仍失败。保留日志并检查 PSQSceneQueue.dll 和 OStim 版本。不会改用第二套结算。
- “furniture timeout” 表示触发退出动作兜底。需要观察实际是否接管。
- “lure confirmed” 表示已调用名单清理。

## 验证范围

已完成脚本编译、原始函数与变量表比对、编译后控制流模拟、五语言三框架安装模拟、UBE 条件组合检查、压缩包完整性与内容比对。未启动游戏。模拟无法验证 DLL 在游戏中的注册、动画图状态或旧存档迁移。

回退时停用本包，重新启用上述五项并读取切换前的存档。

SHA-256  `"""+sha+"""`
"""
out.with_suffix('.md').write_text(note,encoding='utf8')
