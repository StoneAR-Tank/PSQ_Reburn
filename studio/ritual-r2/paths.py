"""PSQ staged tools only. No MO2 or game process."""
from pathlib import Path
import sys,math,json,shutil,struct,hashlib
here=Path(__file__).resolve().parent
project=here.parents[1]
labroot=Path.home()/'Documents/Codex/PSQ-Animation'
lab=labroot/'tools/ritual-v1'
play=labroot/'work/ritual-v1'
out=labroot/'outputs/PSQ-Rose-Coronation'
base=here.parent/'panel-audio048'
data=here/'Data'
mesh=data/'meshes/PSQ/FX/Coronation'
sound=data/'sound/fx/psq/coronation'
code=here/'source'
qa=here/'validation'
for f in [code,qa,mesh,sound]:f.mkdir(parents=True,exist_ok=True)
def save(f,s):
 f.write_text(s.strip()+'\n',encoding='utf8',newline='\n')
def read(f):return f.read_text(encoding='utf-8-sig')
def digest(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def report(f,d):save(f,json.dumps(d,ensure_ascii=False,indent=2))
mix=json.loads(read(play/'mix.json'))
