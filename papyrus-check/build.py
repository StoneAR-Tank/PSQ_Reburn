"""Clean source build. Never imports a shipped PEX or writes to MO2."""
from pathlib import Path
import sys,subprocess,tempfile,json,hashlib,shutil,os
from legacy_backend import lower_ir,LAYOUT,assemble,parse
from contracts import inspect, calls, resume_contract, verify_frontend
from branch_check import counts as branches
if not __debug__:raise RuntimeError('Validation requires assertions')
here=Path(__file__).resolve().parent
w=here.parent
read=lambda p:json.loads(p.read_bytes())
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
src=w/'main/papyrus'
sdk=Path(os.getenv('PSQ_PAPYRUS_SDK',w/'papyrus-sdk'))
compiler=Path(os.getenv('CAPRICA','Caprica.exe'))
assert sha(compiler)=='389fef19a803c36342fa7f733c96b6e27ef10fcd0b171af10427e29cbe153ec6'
imports=read(here/'sdk.json')
for k,h in imports.items():
 if sha(sdk/k)!=h:raise RuntimeError('Dependency mismatch '+k)
baseline=read(here/'B06.json')
sites=read(here/'sites.json')
frames=read(here/'frames.json')
files=sorted(src.glob('*.psc'))
assert len(files)==len(baseline) and {p.stem.lower()+'.pex' for p in files}==set(baseline)
assert len(files)==110 and len(LAYOUT)==36 and not list(src.glob('**/*/*.psc'))
tools={p.name:sha(p) for p in sorted(here.glob('*.py'))}
for p in [here/'frame-slots.json',here/'registers.json',w/'main/native/PolicyBodies44.inc']:
 tools[p.name]=sha(p)
inputs={p.name.lower():sha(p) for p in files}
build=w/'psc06'/'checks';build.mkdir(exist_ok=True,parents=True)
with tempfile.TemporaryDirectory(dir=build) as tmp:
 root=Path(tmp);work=root/'src';work.mkdir()
 for p in files:shutil.copyfile(p,work/p.name)
 out=root/'compiled';out.mkdir()
 for api in ['legacy','pplus']:
  headers=root/api;headers.mkdir()
  for k in imports:
   if k.startswith('legacy/') or k.startswith(api+'/'):
    shutil.copyfile(sdk/k,headers/Path(k).name)
  assert not ({p.name.lower() for p in headers.iterdir()} & set(inputs))
  targets=[p.name for p in files if (p.stem.lower()=='psqsexlabpplusbridge')==(api=='pplus')]
  r=subprocess.run([compiler,'--dump-asm','--game=skyrim','--flags='+str(sdk/'flags.flg'),'--import='+str(headers),'--output='+str(out),*targets],cwd=work,capture_output=True)
  log=r.stdout+r.stderr
  (build/(api+'.log')).write_bytes(log)
  if r.returncode:raise RuntimeError(log.decode('utf8','replace')[-1600:])
 outputs={p.name.lower():p for p in out.glob('*.pex')}
 assert outputs.keys()==baseline.keys()
 dest=root/'legacy-layout';dest.mkdir()
 for k in sorted(outputs.keys()-set(LAYOUT)):
  p=dest/outputs[k].name
  with p.open('xb') as f:f.write(verify_frontend(outputs[k].with_suffix('.pas')))
  outputs[k]=p
 for k in LAYOUT:
  ir=outputs[k].with_suffix('.pas')
  # Validate unmodified frontend lowering before applying compatibility rules.
  assert inspect(assemble(parse(ir.read_text('utf8'))))==inspect(outputs[k].read_bytes()),k
  path=dest/outputs[k].name
  tree=lower_ir(ir)
  if k=='playersuccubusquestscript.pex':
   from negative import reject_drift
   controls=reject_drift(k,tree)
  with path.open('xb') as f:f.write(assemble(tree))
  outputs[k]=path
 assert all(sha(p)==inputs[p.name.lower()] for p in files)
 from trx import run
 from vm_layout import check
 vm=check(outputs)
 checks=run(outputs)
 settlement=None
 if '--settlement' in sys.argv:
  from settlement import run as test
  settlement=test(outputs['playersuccubusquestscript.pex'].read_bytes())
  assert settlement==read(here/'settlement.json')
 differences={};counts=[0,0,0]
 abi=local=short=retired=0
 for k,ref in baseline.items():
  sample={}
  obj=inspect(outputs[k].read_bytes(),sample)
  moved=sorted(n for n,ops in sample.items() if n in sites[k] and calls(ops)!=sites[k][n])
  layout=resume_contract(outputs[k].read_bytes())
  before=frames[k]
  common=layout.keys() & before.keys()
  signature=sorted(n for n in common if layout[n][0]!=before[n][0])
  frame=sorted(n for n in common if layout[n][1]!=before[n][1])
  shorter=sorted(n for n in common if layout[n][2]<before[n][2])
  revived=sorted(n for n in common if before[n][3] and not layout[n][3])
  abi+=len(signature);local+=len(frame);short+=len(shorter);retired+=len(revived)
  a,b=ref['functions'],obj['functions']
  same=sum(b.get(n)==h for n,h in a.items())
  counts[0]+=obj['schema']==ref['schema'];counts[1]+=same;counts[2]+=len(a)
  if obj!=ref:
   differences[k]=dict(signature=signature,localFrame=frame,shorter=shorter,revived=revived,callChanges=moved,schemaMatch=obj['schema']==ref['schema'],missing=sorted(a.keys()-b.keys()),added=sorted(b.keys()-a.keys()),changed=sorted(n for n in a.keys()&b.keys() if a[n]!=b[n]))
 assert branches['helpers']>0 and branches['resume']>0 and branches['fallback']>0
 assert checks==1664
 blocked=bool(differences or any(vm.values()) or abi or local or short or retired or counts!=[110,2708,2708])
 result=dict(vm=vm,rejected=controls,backend=tools,branches=dict(branches),settlement=settlement,signatureChanges=abi,localChanges=local,shorter=short,retiredReactivated=retired,callChanges=sum(len(x["callChanges"]) for x in differences.values()),trx=checks,target='SexLab B06',source=inputs,compiler=sha(compiler),files=len(files),exact=len(files)-len(differences),schemaMatch=counts[0],functionsMatching=counts[1],referenceFunctions=counts[2],missing=sum(len(x['missing']) for x in differences.values()),status='BLOCKED' if blocked else 'MATCH',differences=differences)
 print({k:v for k,v in result.items() if k not in ['source','differences','vm','backend']})
 (build/'comparison.json').write_text(json.dumps(result,indent=2))
 if '--export-matched' in sys.argv and not blocked:
  assert settlement is not None,'Use --settlement to export a complete build'
  # Only under offline checks. A fresh directory prevents stale outputs.
  export=Path(tempfile.mkdtemp(prefix="verified-",dir=build))
  for k,p in outputs.items():
   if k not in differences and not any(f.startswith(k+'/') for group in vm.values() for f in group):
    assert (src/(k[:-4]+'.psc')).is_file() or any(f.stem.lower()==k[:-4] for f in src.glob('*.psc'))
    shutil.copyfile(p,export/p.name)
  manifest={p.name:sha(p) for p in sorted(export.glob('*.pex'))}
  assert len(manifest)==110 and all(sha(outputs[k.lower()])==v for k,v in manifest.items())
  (export/'SHA256.json').write_text(json.dumps(manifest,indent=2))
  print('Verified offline export:',export,len(manifest))
 print('VM differences:',{k:len(v) for k,v in vm.items()})
 if blocked:sys.exit(2)
 print('All checks passed. This command never deploys.')

