from pathlib import Path
import shutil,sys,re,os
root=Path.cwd()
sys.path.insert(0,str(root.parent/'native52'))
os.chdir(root.parent/'native52')
from env52 import *
os.chdir(root)
src=root.parent/'src52'
for folder in ['main','flight']:
 shutil.copytree(src/folder,root/folder,dirs_exist_ok=True)
shutil.copytree(base/'vendor',root/'vendor',dirs_exist_ok=True)
n=root/'main/native'
def edit(name,cb):
 p=n/name;s=p.read_bytes().decode();r=cb(s);assert r!=s,name;p.write_bytes(r.encode())
for f in ['TransformPanel47.inc','ReturnAndBody24.inc','ReceiptB03.inc']:
 edit(f,lambda s:s.replace('"BCNGPSQBridge"','"PSQOSkinRelay"'))
edit('External33.inc',lambda s:s.replace('return PluginVersion(nullptr,"Body Change NG")>=0;', '''return PluginLoaded(nullptr,"OBody.esp") &&
        PluginVersion(nullptr,"OBody")>=0x05030020 &&
        PluginVersion(nullptr,"OSkin")>=0x01030000;''').replace('return BodyBridgeLevel(PluginVersion(nullptr,"Body Change NG"));','return ExternalBodyInstalled(nullptr) ? 4 : 0;'))
edit('MorphPerformance50.inc',lambda s:s.replace('if(!api||external33::BodyCandidate(nullptr)!=4)return "no-morph-provider";','if(!api || external33::BodyCandidate(nullptr)==4)return "obody-direct-preset"; // No BCNG preview morph layer for this provider.'))
def messages(s):
 i=s.index('case 0:',s.index('static const char* BodyReadMessage'))
 j=s.index('} return "";',i)
 return s[:i]+'''case 0: case 1: case 2: return psq::localization::Display("请启用 OBody NG 5.3.2、OSkin NG 1.3.0 或更新版本，并检查 PSQ 外观分支。","Enable OBody NG 5.3.2+ and OSkin NG 1.3.0+. Check the PSQ appearance provider.","OBody NG 5.3.2+ / OSkin NG 1.3.0+ を確認してください。","請確認 OBody NG 5.3.2+ 與 OSkin NG 1.3.0+ 已啟用。","OBody NG 5.3.2+ / OSkin NG 1.3.0+ 확인");
case 3: case 4: return psq::localization::Display("未读取到可用身形，请检查 OBody 的角色预设列表。","No presets available. Check the OBody preset list.","OBody プリセットを確認してください。","請確認 OBody 的預設清單。","OBody 프리셋 확인");
'''+s[j:]
edit('TransformPanel47.inc',messages)
for name in ['TransformDraw51.inc','PanelTransformRows50.inc']:
 edit(name,lambda s:s.replace('p.add("BodySelection","$PSQ_TransformBodySelection",','p.add("BodySelection","OBody NG",').replace('p.add("BCNGTransformSkin","变身皮肤",','p.add("BCNGTransformSkin","OSkin NG",'))
run('python','-B','main/sync.py','--sync')
shutil.copyfile(src/'build.py','build.py')
if len(sys.argv)>1:
 for fw in sys.argv[1:]:
  run('python','-B','build.py','--compile',fw)
  run('link','/nologo','/dll','/machine:x64','/map:appearance.map','/out:PSQAppearance.dll','PSQAppearance.obj','pugixml.obj','PSQAppearance.res',base/'lib52/exact.lib',next(sdk.glob('packages/s/spdlog/*/*/lib/spdlog.lib')),*[s+'.lib' for s in 'advapi32 bcrypt d3d11 d3dcompiler dbghelp dxgi ole32 shell32 user32 version'.split()],cwd=root/fw)


