from inputs import *
sys.path.insert(0,'papyrus-check')
from legacy_backend import lower_ir,functions,unquote,assemble
from contracts import inspect
import shutil,copy
sdk=W/'papyrus-sdk'
work=D/'frontend';work.mkdir(exist_ok=True)
out=D/'asm';out.mkdir(exist_ok=True)
for p in (W/'main/papyrus').glob('*.psc'):shutil.copyfile(p,work/p.name)
compiler=Path.home()/'Documents/Codex/Tools/Skyrim-AI-Toolkit/tools/Caprica/Caprica.exe'
names=['playersuccubusmenu','playersuccubusquestscript']
subprocess.run([compiler,'--dump-asm','--game=skyrim','--flags='+str(sdk/'flags.flg'),'--import='+str(sdk/'legacy'),'--output='+str(out),*[n+'.psc' for n in names]],cwd=work,check=True)
rules=(W.parent/'psq-release-v033/outfit_mode.py').read_text('utf8')
ward=set(rules.split('WARDROBE = frozenset("""')[1].split('"""')[0].split())
hide={'striptransformaccessories','buildequipmentswapplanlegacy29','applyoriginalequipmentvisibility'}
def get(blob):
 a={};f={};r=inspect(blob,a,f)
 return a,f,r
F=D/'baseFOMOD'
changes={}
for name in names[::-1]:
 paths=[F/x for x in old('FOMOD') if x.lower().endswith('/'+name+'.pex') and 'OStim' not in x]
 base=next(p for p in paths if '/10_SexLab' in p.as_posix())
 root=lower_ir(out/(name+'.pas'))
 a,af,ar=get(base.read_bytes())
 b,bf,br=get(assemble(root))
 assert br==get((W/'psc06/checks/verified-ntddogw1'/(name+'.pex')).read_bytes())[2]
 delta={n for n in a if a[n]!=b[n]}
 print(name,delta)
 assert len(delta)==(8 if name.endswith('menu') else 2)
 for path in paths:
  x,xf,xr=get(path.read_bytes())
  mode='92-OutfitMode' in str(path)
  catalog={}; catalogs={n:{} for n in a}
  for n in a:
   for (_,args),(_,args2) in zip(a[n],x[n]):
    for (i,v),(j,w) in zip(args,args2):
     if i==j==2 and v!=w:
      catalog[v.decode()]=w.decode()
      assert catalogs[n].setdefault(v.decode(),w.decode())==w.decode()
  ir=copy.deepcopy(root)
  for n,fn in functions(ir):
   m=n.split('/')[-1]
   for row in fn.get('code',[]):
    if mode:
     op=[s.lower() for s in row]
     if m in ward and op[:3]==['callstatic','skse','getpluginversion'] and op[4:]==['"psq appearance"']:row[:]=['ASSIGN',row[3],'-1']
     elif (m in hide and op[:2]==['callmethod','getoriginalequipmenthideenabled']) or (m=='endappearanceedit' and op[:3]==['callstatic','psqvis50','available']):row[:]=['ASSIGN',row[3],'False']
    for j,s in enumerate(row):
     if s.startswith('"') and unquote(s) in catalogs[n]:row[j]=json.dumps(catalogs[n][unquote(s)],ensure_ascii=False)
   if mode:
    from standard import standard
    standard(m,fn)
  blob=assemble(ir)
  y,yf,yr=get(blob)
  diff={n for n in x if x[n]!=y[n]}
  if diff!=delta:print([(n,[(v,w) for v,w in zip(x[n],y[n]) if v!=w][:1]) for n in list(diff^delta)[:1]])
  assert diff==delta and xr['schema']==yr['schema'] and all(yf[n]==(bf if n in delta else xf)[n] for n in yf),(path,diff^delta)
  target=D/'variants'/sha(path);target.parent.mkdir(exist_ok=True)
  target.write_bytes(blob)
  changes[sha(path)]=sha(target)
  print(path.parts[-3],mode,len(catalog),sha(target)[:10],flush=True)
assert len(changes)==15
(D/'versions.json').write_text(json.dumps(changes))
