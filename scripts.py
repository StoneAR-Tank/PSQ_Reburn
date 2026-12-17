import json,sys,os,shutil,subprocess,copy
from pathlib import Path
root=Path(__file__).resolve().parent
sys.path[:0]=[str(root/'papyrus-check'),str(root/'release051')]
from legacy_backend import lower_ir,functions,assemble,parse,LAYOUT,unquote
from contracts import inspect,digest
def sign(v):return digest((v["schema"],sorted(v["functions"].items())))
from standard import standard
def read(n):return json.loads((root/n).read_bytes())
A=read('FOMOD.json');C=read('contracts.json');rows=read('catalog.json')
ward=set(read('ward.json'))
hide={'striptransformaccessories','buildequipmentswapplanlegacy29','applyoriginalequipmentvisibility'}
out=root/'out/scripts';out.mkdir(parents=True,exist_ok=True)
asm=root/'out/frontend';asm.mkdir(exist_ok=True)
sdk=Path(os.environ['PSQ_PAPYRUS_SDK'])
compiler=os.environ['CAPRICA']
base={p.name.lower():p for p in next((root/'psc06/checks').glob('verified-*')).glob('*.pex')}
assert len(base)==110
def compile(d,files,imports,loc,extra=[]):
 loc.mkdir(exist_ok=True)
 cmd=[compiler,'--dump-asm','--game=skyrim','--flags='+str(sdk/'flags.flg'),'--import='+';'.join(map(str,imports)),'--output='+str(loc),*extra,*files]
 subprocess.run(cmd,cwd=d,check=True)
def emit(v,blob):
 if sign(inspect(blob))!=C[v]:return False
 (out/v).write_bytes(blob);return True
def run():
 names=sorted({base[n].stem+'.psc' for n,t,cat in rows.values() if t!='default'})
 compile(root/'main/papyrus',names,[sdk/'legacy'],asm)
 cache={}
 for v,(n,t,cat) in rows.items():
  if t=='default':assert emit(v,base[n].read_bytes()),n;continue
  if n not in cache:
   p=asm/(base[n].stem+'.pas')
   cache[n]=lower_ir(p) if n in LAYOUT else parse(p.read_text('utf8'))
  ir=copy.deepcopy(cache[n])
  for key,fn in functions(ir):
   m=key.split('/')[-1]
   for row in fn.get('code',[]):
    if t=='standard':
     op=[s.lower() for s in row]
     if m in ward and op[:3]==['callstatic','skse','getpluginversion'] and op[4:]==['"psq appearance"']:row[:]=['ASSIGN',row[3],'-1']
     elif (m in hide and op[:2]==['callmethod','getoriginalequipmenthideenabled']) or (m=='endappearanceedit' and op[:3]==['callstatic','psqvis50','available']):row[:]=['ASSIGN',row[3],'False']
    for j,s in enumerate(row):
     if s.startswith('"') and unquote(s) in cat.get(key,{}):row[j]=json.dumps(cat[key][unquote(s)],ensure_ascii=False)
   if t=='standard':standard(m,fn)
  if not emit(v,assemble(ir)):print('not matched',n,t,v[:8])
 print('confirmed',len(list(out.iterdir())))
def plus():
 dest=root/'out/plus'
 d=root/'alternate/pplus'
 files=[p.name for p in d.glob('*.psc')]
 compile(d,files,[sdk/'pplus',sdk/'legacy',root/'main/papyrus'],dest,['--optimize'])
 for p in dest.glob('*.pex'):
  v=next(v for k,v in A.items() if k.lower()=='21_sexlab_version/pplus/scripts/'+p.name.lower())
  print(p.name,emit(v,p.read_bytes()))
if __name__=='__main__':run();plus()
def optional():
 for key in ['ostim','tdf']:
  d=root/'alternate'/key
  for flag in ['plain','opt']:
   dest=root/'out'/(key+flag)
   compile(d,[p.name for p in d.glob('*.psc')],[sdk.parent/'ostim-headers',sdk/'legacy',root/'main/papyrus'],dest,[] if flag=='plain' else ['--optimize'])
   for p in dest.glob('*.pex'):
    for k,v in A.items():
     if Path(k).name.lower()==p.name.lower() and emit(v,p.read_bytes()):print('verified',k,flag)
if __name__=='__main__':optional()
