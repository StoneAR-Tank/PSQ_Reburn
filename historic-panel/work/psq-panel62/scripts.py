from probe import *
from lower import reachable
import subprocess
tool=Path.home()/'TOOLS_ROOT/2026-09-29/ch/work'
jsonsrc=next(p for p in (v.live.parent).glob('*PapyrusUtil*/Source/Scripts/JsonUtil.psc'))
shutil.copy2(jsonsrc,d/'headers/JsonUtil.psc')
subprocess.run([str(tool/'papyrus-tools/Caprica/Caprica.exe'),'--game=skyrim','--flags='+str(tool/'ahegao-fix/flags.flg'),'--import='+';'.join(map(str,[d/'src',d/'headers',tool/'ahegao-fix/imports'])),'--output='+str(d/'payload/scripts'),str(d/'src/PSQPanel62.psc')],cwd=d/'src',check=True)
base=(d.parent/'psq-panel48/build_settings.py').read_text('utf8')
exec(base[base.index('def rebuild('):base.index('def guarded(')])
for file in ['playersuccubusmenu','succubusfortifymsgboxscript','playersuccubusquestscript']:
 p=parse((v.live/'scripts'/(file+'.pex')).read_bytes());sym=Symbols(p['strings']);functions_cache=functions(p)
 def edits(st,n,ops):
  if file=='playersuccubusquestscript':
   retired={}
   for i,(op,a,raw) in enumerate(ops):
    if op=='method' and a[0][1].lower()=='addspell' and str(a[3][1]).lower()=='::fortifymsgboxspell_var':
     retired[i]=[b'\x0d'+sym.ref(a[2][1])+b'\x05\x00']
    if n=='getmanagedabilityspell' and op=='ret' and a[0][1]=='::FortifyMSGBoxSpell_var':
     retired[i]=[b'\x1a\0']
   return [],retired
  if n=='onpagereset':
   return [],{i:[b'\0'] for i,(op,a,_) in enumerate(ops) if op=='method' and a[0][1].lower()=='addtoggleoptionst' and str(a[3][1]).lower()=='fortifymsgboxspell'}
  if n=='panel47_succubuseyematerial_onmenuopenst':
   assert ops[3][1][0][1]=='GetSuccubusEyeMaterialCount'
   call=b'\x19'+sym.ref('PSQPanel62')+sym.ref('OpenEyes')+sym.ref('::temp1')+N(2)+sym.ref('request47')+sym.ref('::PSQ_var')
   # Unusual custom catalogs keep the original provider fallback.
   return [],{3:[call,b'\x16'+sym.ref('::temp1')+N(2),b'\x1a\0',ops[3][2]]}
  if file=='succubusfortifymsgboxscript' and n in ('oneffectstart','mainmenu','showpurchasemenu','psq44_showpurchasemenu'):
   return [b'\x1a\0'],{}
  return [],{}
 edits.symbols=sym
 b=rebuild(p,edits,[]);q=parse(b)
 assert functions_cache.keys()==functions(q).keys()
 (d/'payload/scripts'/(file+'.pex')).write_bytes(b)


