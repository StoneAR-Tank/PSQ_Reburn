from pathlib import Path
import sys,os,shutil,subprocess,re,hashlib,zipfile,json
root=Path.cwd()
os.chdir('..')
sys.path.insert(0,str(Path.cwd()))
from study import *
os.chdir(root)
relay='PSQOSkinRelay'
orig='BCNGPSQBridge'
api=fs(mods[0]/(orig+'.pex'))
build=root/'api'
build.mkdir(exist_ok=True)
new=root/'added'
target=new/'30_OSuite/Common/scripts'
target.mkdir(parents=True,exist_ok=True)
def save(n,s):(build/(n+'.psc')).write_text(s+'\n','utf8')
providers={'OBodyNative':'OBody NG 5.3.2','OSkin':'OSkin NG 1.3.0'}
def compile_relay():
 for f in (root.parents[1]/'fix52/compile').glob('*.psc'):shutil.copyfile(f,build/f.name)
 for cls,mod in providers.items():
  src=(b.pex.MODS/mod/'Source/Scripts'/(cls+'.psc')).read_text('utf-8-sig')
  save(cls,'Scriptname '+cls+' Hidden\n'+'\n'.join(line for line in src.splitlines() if 'global native' in line.lower() and not line.startswith(';')))
 save('SKSE','Scriptname SKSE Hidden\nint Function GetPluginVersion(String name) Global Native')
 with (build/'Game.psc').open('a') as f:f.write('\nInt Function GetModByName(String name) global native\n')
 with (build/'StorageUtil.psc').open('a') as f:f.write('\nint function SetIntValue(Form ObjKey,string keyname,int value) global native\n')
 code=(root/(relay+'.psc')).read_text('utf-8-sig')
 for n,f in api.items():
  if 'futa' not in n:continue
  val={'string[]':'None','string':'""','int':'-1'}[f['return_type'].lower()]
  code+='\n'+b.pex.signature(f).replace(' Native',' Global')+'\n    Return '+val+'\nEndFunction\n'
 save(relay,code)
 subprocess.run([str(b.COMPILER),'--game','skyrim','-o',str(target),'-f',str(b.HEADERS/'tesv_papyrus_flags.flg'),relay+'.psc'],cwd=build,check=True)
 out=fs(target/(relay+'.pex'))
 def sig(f):return (f['return_type'].lower(),[p['type'].lower() for p in f['params']],f['flags']&1)
 for k in api:assert sig(api[k])==sig(out[k]),k
 for cls,mod in providers.items():
  real=fs(b.pex.MODS/mod/'Scripts'/(cls+'.pex'))
  for f in out.values():
   for ins in f['instructions']:
    a=ins['args']
    if ins['opcode']==25 and a[0]['value'].lower()==cls.lower():
     call=real[a[1]['value'].lower()]
     assert len(a)-3==len(call['params']) and call['flags']&1
 print('Original protocol and installed provider calls verified')
if __name__=='__main__':compile_relay()
