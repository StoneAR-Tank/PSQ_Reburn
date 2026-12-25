import os,sys,json,hashlib,shutil,re,subprocess as sp
from pathlib import Path
if not __debug__:raise SystemExit("Assertions required")
root=Path(__file__).resolve().parent
os.chdir(root)
deps=Path(os.environ['PSQ_DEPS']).resolve()
out=root/'out'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(p):return json.loads(Path(p).read_bytes())
def run(*args,cwd=root):sp.run(args,cwd=cwd,check=True)
def verify(base,files):
 for k,h in files.items():
  if sha(base/k)!=h:raise RuntimeError(k)
def longpath(p):return Path('\\\\?\\'+str(p.resolve()))
def compile_scripts():
 verify(root,load('SOURCE-SHA256.json'))
 verify(deps,load('dependencies.json'))
 if len(sys.argv)!=1:raise SystemExit('Run without arguments from an empty checkout')
 assert not out.exists()
 run(sys.executable,'-B','papyrus-check/build.py','--settlement','--export-matched')
 run(sys.executable,'-B','scripts.py')
 sys.path.insert(0,str(root/'papyrus-check'))
 from contracts import inspect,digest
 from appearance_route import verify_route
 refs=load('contracts.json')
 fom=load('recipe.json')['scriptIds']
 names={h:k for k,h in fom.items()}
 def checked(folder,expect,required=True):
  result={}
  for key,signature in expect.items():
   p=folder/key
   if not required and not p.exists():continue
   ops={}
   report=inspect(p.read_bytes(),ops)
   assert digest((report['schema'],sorted(report['functions'].items())))==signature,p
   verify_route(names.get(key,key),ops)
   result[key]=p
  return result
 sources=checked(out/'scripts',refs,False)
 gaps={k:h for k,h in fom.items() if h in refs and h not in sources}
 print('PSC',len(sources),'of',len(refs),'gaps',len(gaps),flush=True)
 (out/'missing.json').write_text(json.dumps(gaps,indent=1,ensure_ascii=False),'utf8')
 updated=load(out/'g018/contracts.json')
 assert len(updated)==16 and set(updated)<=set(refs) and updated==load('contracts18.json')
 sources.update(checked(out/'g018',updated))
 providers=load(out/'unified/contracts.json')
 assert providers==load('contracts-unified.json')
 for name,index in providers.items():checked(out/'unified'/name,index)
 return sources,refs,fom,gaps
