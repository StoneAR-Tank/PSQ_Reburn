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
def stage(name,files):
 d=longpath(out/'stage'/name)
 d.mkdir(parents=True)
 expected={}
 for k,p in files.items():
  assert not Path(k).is_absolute() and '..' not in Path(k).parts
  target=d/k
  target.parent.mkdir(parents=True,exist_ok=True)
  try:os.link(p,target)
  except OSError:shutil.copyfile(p,target)
  expected[k]=sha(p)
 file=out/(name+'.7z')
 assert not file.exists()
 z=os.environ['SEVENZIP']
 run(z,'a','-t7z','-mx=1','-mmt=2','-bso0',file,'.',cwd=d)
 run(z,'t','-bso0',file)
 listing=sp.check_output([z,'l','-slt','-sccUTF-8',file]).decode('utf8').replace('\r','').split('----------\n')[-1]
 paths={s.replace(chr(92),'/') for s in re.findall(r'^Path = (.+?)\r?$',listing,re.M) if (d/s).is_file()}
 assert paths==set(expected),(len(paths),len(expected),list(paths^set(expected))[:3])
 verify(d,expected)
 print(file.name,len(files),sha(file),flush=True)
def compile_scripts():
 verify(root,load('SOURCE-SHA256.json'))
 verify(deps,load('dependencies.json'))
 if len(sys.argv)!=1:raise SystemExit('Run without arguments from an empty checkout')
 assert not out.exists()
 run(sys.executable,'-B','papyrus-check/build.py','--settlement','--export-matched')
 run(sys.executable,'-B','scripts.py')
 sys.path.insert(0,str(root/'papyrus-check'))
 from contracts import inspect,digest
 refs=load('contracts.json')
 sources={}
 for h,sig in refs.items():
  p=out/'scripts'/h
  if not p.exists():continue
  v=inspect(p.read_bytes())
  assert digest((v['schema'],sorted(v['functions'].items())))==sig
  sources[h]=p
 fom=load('FOMOD.json')
 gaps={k:h for k,h in fom.items() if h in refs and h not in sources}
 print('PSC',len(sources),'of',len(refs),'gaps',len(gaps),flush=True)
 (out/'missing.json').write_text(json.dumps(gaps,indent=1,ensure_ascii=False),'utf8')
 return sources,refs,fom,gaps
def main():
 sources,refs,fom,gaps=compile_scripts()
 run(sys.executable,'-B','native.py')
 run('cmd','/c','extra.cmd')
 if not Path('inputs').exists():shutil.copytree(deps/'inputs','inputs')
 verify(root,{k:h for k,h in load('dependencies.json').items() if k.startswith('inputs/')})
 sys.path.insert(0,str(root/'merge051'))
 from merge import merge
 for f in Path('inputs/records').rglob('*.esm'):
  blob=merge(f.read_bytes());h=hashlib.sha256(blob).hexdigest()
  assert h in fom.values()
  sources[h]=out/h
  (out/h).write_bytes(blob)
 for k,h in fom.items():
  n=Path(k).name
  if n.startswith('PSQ') and n.endswith('.dll'):
   p=out/'core'/('ostim' if k.startswith('11_') else 'sexlab')/n
   if n=='PSQGraphGuard.dll':p=root/'lab/h1auto/build'/n
   elif not p.is_file():p=out/'extras'/n
   assert p.read_bytes()[:2]==b'MZ'
   sources[h]=p
 locked=set(load('dependencies.json').values())
 for p in (deps/'assets').iterdir():
  if p.name in locked:
   assert p.name not in sources
   sources[p.name]=p
 hashes={h:sha(p) for h,p in sources.items()}
 for h,p in list(sources.items()):
  if p.suffix or p.stat().st_size>5000000:continue
  b=p.read_bytes()
  if not b.lstrip().startswith((b'{',b'[')):continue
  new=re.sub(rb'[a-fA-F0-9]{64}',lambda m:hashes.get(m[0].decode().lower(),m[0].decode()).encode(),b)
  if b!=new:
   sources[h]=out/('meta-'+h)
   sources[h].write_bytes(new)
 for script in ['audio.py','masks.py']:run(sys.executable,'-B',script,cwd=root/'aura51')
 aura=load('aura51/files.json')
 data=root/'aura51/Data'
 verify(data,{k:h for k,h in aura.items() if not k.endswith('.dll')})
 from routes051 import audit
 complete=load('Complete.json')
 assert len(refs)==225 and {v for k,v in fom.items() if k.lower().endswith('.pex')}==set(refs)
 assert {v for k,v in complete.items() if k.lower().endswith('.pex')}<=set(refs)
 assert (set(complete.values())|set(fom.values()))-sources.keys()==set(gaps.values())
 report=audit(fom,complete,deps/'assets',gaps)
 (out/'routes.json').write_text(json.dumps(report,indent=1))
 if gaps:raise RuntimeError('Missing PSC sources. See out/missing.json. Both packages blocked.')
 for framework in ['sexlab','ostim']:
  stage('Aura51-'+framework,{k:(out/'aura'/framework/'PSQAppearance.dll' if k.endswith('.dll') else data/k) for k in aura})
 for name in ['FOMOD','Complete']:
  spec=load(name+'.json')
  assert not any(re.search('royalcurve.tri|royaltag.nif|groundgaits',k,re.I) for k in spec)
  stage(name,{k:sources[h] for k,h in spec.items()})
if __name__=='__main__':main()
