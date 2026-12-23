from pathlib import Path
import sys,os,shutil
r=Path.cwd()
os.chdir('../native52')
sys.path.insert(0,str(Path.cwd()))
from env52 import *
for v,src in [('ostim',r),('sexlab',base)]:
 folder=r/'roster52'/v
 folder.mkdir(parents=True,exist_ok=True)
 for d in ['main','flight','vendor']:shutil.copytree(src/d,folder/d,dirs_exist_ok=True)
 shutil.copyfile(src/'build.py',folder/'build.py')
 f=folder/'main/native/ScarletPages.inc'
 data=f.read_bytes()
 marker=b'        if(!rosterDetail()){'
 assert data.count(marker)==1
 msg='''        if(!rosterDetail() && overview("$PSQ_ThrallCapacity")=="0 / 0"){
            c.header(x,139,w,"眷属契约");
            c.divider(x,188,w);
            c.draw("centerSmall",x,284,w,44,psq::localization::Display("魅魔等级达到 7 级后解锁眷属功能。","Thralls unlock at succubus level 7.","魅魔レベル7で眷属が解放されます。","魅魔等級達到 7 級後解鎖眷屬功能。","서큐버스 레벨 7에 권속 기능이 해금됩니다."));
            return;
        }
'''
 f.write_bytes(data.replace(marker,msg.encode()+marker))
 os.chdir(folder)
 run('python','-B','main/sync.py','--sync')
 run('python','-B','build.py','--compile',v)
 run('link','/nologo','/dll','/machine:x64','/out:PSQAppearance.dll','PSQAppearance.obj','pugixml.obj','PSQAppearance.res',base/'lib52/exact.lib',next(sdk.glob('packages/s/spdlog/*/*/lib/spdlog.lib')),*[s+'.lib' for s in 'advapi32 bcrypt d3d11 d3dcompiler dbghelp dxgi ole32 shell32 user32 version'.split()],cwd=folder/v)
