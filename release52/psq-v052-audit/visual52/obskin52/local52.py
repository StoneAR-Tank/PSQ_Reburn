from verify import *
from collections import Counter
mo=b.pex.MODS.parent
md=mo/'mods'
plans=json.loads(Path('../../deploy52/plan.json').read_text('utf8'))
profiles=[mo/'profiles'/p['profile'] for p in plans]
archive=root.parents[3]/'outputs/PSQ-Reburn-v0.52-BodyProviders-FOMOD.zip'
name='PSQ-Reburn-v0.52-OStim-OBody-OSkin'
old=mods[0].parent.name
visual='PSQ-v0.52-OStim-VisualFix2'
tattoo='PSQ-v0.52-OStim-TattooSlotFix1'
extra=['scripts/'+k for k in (qn,hn,'psqplayeraliasscript.pex')]
def select(i):
 flags={};ops=[];chosen=[]
 selection=set(plans[i]['selection'])-{'已安装 Body Change 本体'}|{['OBody NG + OSkin NG','Body Change NG 1.3.8'][i]}
 plugins={s.lstrip('*').lower():('Active' if s.startswith('*') else 'Inactive') for s in (profiles[i]/'plugins.txt').read_text('utf-8-sig').splitlines() if s}
 def dep(e):
  if e is None:return True
  if e.tag=='flagDependency':return flags.get(e.get('flag'))==e.get('value')
  if e.tag=='fileDependency':return plugins.get(e.get('file').lower(),'Missing')==e.get('state')
  assert e.tag in ('dependencies','visible')
  return (any if e.get('operator')=='Or' else all)(dep(a) for a in e)
 ops.extend(x.find('requiredInstallFiles'))
 for step in x.findall('./installSteps/installStep'):
  if not dep(step.find('visible')) or step.get('name')=='变身服装 · UBE BodySlide':continue
  for group in step.findall('optionalFileGroups/group'):
   picked=[p for p in group.findall('plugins/plugin') if p.get('name') in selection]
   assert group.get('type')=='SelectAny' or len(picked)==1,step.get('name')
   for p in picked:
    chosen.append(p.get('name'))
    for f in p.findall('conditionFlags/flag'):flags[f.get('name')]=f.text
    if p.find('files') is not None:ops.extend(p.find('files'))
 assert set(chosen)==selection
 for pat in x.findall('./conditionalFileInstalls/patterns/pattern'):
  if dep(pat.find('dependencies')):ops.extend(pat.find('files'))
 dest={}
 for f in sorted(ops,key=lambda f:int(f.get('priority',0))):
  for rel,k in items(f.get('source').strip('/'),f.tag=='file'):
   d=(f.get('destination','')+'/'+rel).strip('/')
   assert d and '..' not in d and ':' not in d and '\\' not in d
   dest[d.lower()]=(d,k)
 return dest
if __name__=='__main__':
 for i in (0,1):
  sel=select(i)
  prev={k.lower():v for k,v in plans[i]['files'].items()}
  print(i,len(sel),prev.keys()-sel.keys(),sel.keys()-prev.keys())
  print('different sources',[(k,s)for k,(d,s) in sel.items() if k in prev and prev[k][0]!=s][:12])
  print('changed installed',[k for k in prev if not (mods[i].parent/k).exists() or digest(mods[i].parent/k)!=prev[k][1]][:15])
 print('zip',hashlib.file_digest(archive.open('rb'),'sha256').hexdigest())
