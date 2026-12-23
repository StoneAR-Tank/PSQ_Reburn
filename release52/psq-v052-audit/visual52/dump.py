from pathlib import Path
import sys,re
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
import audit as a
for idx,mod in enumerate(['PSQ-Reburn-v0.52-OStim-Fix1','PSQ-Reburn-v0.52-PPlus']):
 for name,short in [('playersuccubusquestscript','q'),('succubusheshinnscript','h'),('psqplayeraliasscript','al'),('PSQAppearance','app')]:
  o=a.obj(a.MODS/mod/f'scripts/{name}.pex')
  with open(f'{short}{idx}.txt','w',encoding='utf8') as out:
   for f in a.functions(o):
    print('###',f['name'],f['byte_sha256'][:8],','.join(p['name'] for p in f['params']),file=out)
    for line in a.pex.render_function(f,0):
     if not line.strip().startswith('.'):print(line.strip().replace('_recovered_label','L'),file=out)
