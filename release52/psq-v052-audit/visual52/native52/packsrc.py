from env52 import *
import zipfile
r=Path('../src52')
root=base.parents[3]/'outputs'
files=subprocess.check_output(['git','-C',str(r),'diff','--name-only']).decode().splitlines()
assert len(files)==5
zpath=root/'PSQ-v0.52-TattooSlotFix-Source.zip'
with zipfile.ZipFile(zpath,'w',zipfile.ZIP_DEFLATED) as z:
 for f in files:z.write(r/f,'src/'+f)
 z.write('tests.log','overlay-test.log')
 z.writestr('README.txt','''PSQ v0.52 TattooSlotFix1 · 源码增量包，不能通过 MO2 安装。
StoneAR-Tank/PSQ_Reburn source/v0.51-rebuild 79599558ec3ac0ad1820238d5c6e7c1c0daa63b9
src 下的文件覆盖同提交工作副本。python -B source_index.py 校验。按原仓库 README 构建。
实测构建 MSVC 19.44.35230 / Windows SDK 10.0.19041.0。外观 DLL 只用 main、flight、vendor 的原生部分。
alandtse/CommonLibVR 94faaed0c60eddd8347767f2d4d29a97c93bde8c，按 dependencies.json 恢复行尾。唯一不一致的 hkStringPtr.cpp 已排除出最终链接库。MinHook hde v1.3.4，DirectXMath 与 DirectXTK feb2024 头文件，xbyak v7.06，spdlog v1.16.0 本地编译，pugixml v1.16，nlohmann json v3.12.0，bcdec。未链接 DirectXTK.lib，无未解析符号。
两包均保持 DLL 版本资源 1.0.0.69，核对 SHA256。只安装匹配版本，覆盖 PSQ 本体，保留已有 VisualFix2。未实机测试。
测试请备份存档，分别检查 RaceMenu 单个纹身、SlaveTats 多个、两者共存、24 槽全满和局部区域满，变身、解除、读档后核对原图与颜色。失败保留 PSQ Appearance.log 的 slot search failed 行。
'''+'\n'.join(v+' DLL SHA256 '+h(Path(v,'PSQAppearance.dll').read_bytes()) for v in ['ostim','sexlab']))
with zipfile.ZipFile(zpath) as z:assert z.testzip()==None and all(z.read('src/'+f)==(r/f).read_bytes() for f in files)
print('source OK')
