"""Read-only, optional comparison with the selected B06 MO2 profile."""
import sys, json, hashlib
from pathlib import Path
from collections import Counter
from contracts import inspect, calls, resume_contract
from trx import run
if not __debug__: raise RuntimeError("Assertions required")
sys.path.insert(0,str(Path.home()/'Documents/Codex/Tools/Skyrim-Codex-Adapter'))
import skyrim
c=skyrim.context()
assert c['profile']=='PSQ 变身测速 - NPC物理0'
root=Path(__file__).resolve().parent
def read(name):return json.loads((root/name).read_bytes())
ref=read('B06.json')
expected=read('baseline.json')
dirs=[Path(c['overwrite'])]+[Path(c['mods_root'])/x for x in c['enabled_mods_highest_first']]+[Path(c['game_root'])/'Data']
files={}
for d in dirs:
 for p in (d/'scripts').glob('*.pex'):
  k=p.name.lower()
  if k in ref or k.startswith('psq') or d.name.startswith(('PSQ Reburn','PSQ - GT')):files.setdefault(k,p)
assert files.keys()==ref.keys()==expected.keys()
sites={};resume={}
for k,p in sorted(files.items()):
 data=p.read_bytes()
 assert hashlib.sha256(data).hexdigest()==expected[k],p
 resume[k]=resume_contract(data)
 sample={}
 assert inspect(data,sample)==ref[k],p
 sites[k]={name:calls(ops) for name,ops in sample.items()}
print(Counter(p.parent.parent.name for p in files.values()))
print('B06 TRX',run(files))
if '--pin-sites' in sys.argv:
 with (root/'sites.json').open('x') as f:json.dump(sites,f,indent=1)
assert sites==read('sites.json')

if '--pin-frames' in sys.argv:
 with (root/'frames.json').open('x') as f:json.dump(resume,f,indent=1)
assert resume==read('frames.json')
from vm_layout import check
assert not any(check(files).values())
print('Live VM layout verified')
if '--settlement' in sys.argv:
 from settlement import run as test
 result=test(files['playersuccubusquestscript.pex'].read_bytes())
 assert result==read('settlement.json')
 print(result)
