from check import *
import subprocess,shutil,os
sdk=Path('sdk').resolve()
base=Path.cwd()
ms=next(Path('ms/VC/Tools/MSVC').resolve().iterdir())
kit=Path('C:/Program Files (x86)/Windows Kits/10')
vers='10.0.19041.0'
os.environ.update(PATH=os.pathsep.join(map(str,[ms/'bin/Hostx64/x64',kit/'bin'/vers/'x64',os.environ['PATH']])),INCLUDE=os.pathsep.join(map(str,[ms/'include']+[kit/'Include'/vers/x for x in ['ucrt','shared','um','winrt']])),LIB=os.pathsep.join(map(str,[ms/'lib/x64',kit/'Lib'/vers/'ucrt/x64',kit/'Lib'/vers/'um/x64'])),COMMONLIB_ROOT=str(sdk),PSQ_COMMON_SRC=str(sdk/'source/third_party/CommonLibSSE-NG/src'),PSQ_HDE_SRC=str(base/'hde/src/hde'),PSQ_COMMONLIB52=str(base/'lib52/commonlibsse-ng.lib'),VSLANG='1033')
def norm(b):return b.replace(b'\r\n',b'\n').replace(b'\n',b'\r\n')
def install(file,b):
 for t in (b,norm(b),b.replace(b'\r\n',b'\n')):
  if h(t)==d[file]:break
 else:return False
 p=Path(file.replace('common/','sdk/',1));p.parent.mkdir(exist_ok=True,parents=True);p.write_bytes(t);return True
def run(*args,**kw):subprocess.run(args,check=True,**kw)
if __name__=='__main__':
 k=next(k for k in d if k.endswith('hkStringPtr.cpp'))
 raw=subprocess.check_output(['git','-C','history','show','4a70b088:src/RE/H/hkStringPtr.cpp'])
 print('hk match',install(k,raw))
 for k in d:
  if not k.startswith('common/packages/') or '/include/' not in k:continue
  sub=k.split('/include/')[1]; src={'d/directxm':'dxm/Inc','d/directxt':'dxt/Inc','s/spdlog/v':'spd/include','x/xbyak/v7':'xbyak'}[k[16:26]]
  p=Path(src)/sub.removeprefix('directxmath/').removeprefix('directxtk/')
  if not p.exists() or not install(k,p.read_bytes()):print('MISMATCH',p)
 for k,src in [('json.hpp','v3.12.0.hpp'),('bcdec.h','bc/bcdec.h')]:assert install('vendor/'+k,Path(src).read_bytes())
 for k in ['pugixml.hpp','pugixml.cpp','pugiconfig.hpp']:
  b=Path('pugim/src',k).read_bytes()
  if not install('vendor/'+k,b):Path('vendor',k).write_bytes(b)
 shutil.copytree('../src52/main','main',dirs_exist_ok=True)
 run('python','-B','main/sync.py','--sync')
 run('cl')

