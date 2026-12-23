from bundle import *
from functools import lru_cache
x=ET.parse(new/'fomod/ModuleConfig.xml')
files=original.copy();files.pop(stub)
files.update({p.relative_to(new).as_posix():p for p in new.rglob('*') if p.is_file()})
@lru_cache(None)
def items(src,file):
 if file:
  assert src in files,src
  return [('',src)]
 arr=[(k[len(src)+1:],k) for k in files if k.startswith(src+'/')]
 assert arr,src
 return arr
def sim(lang,version,provider,fast,myst,tdf):
 fw='OStim' if version=='ostim' else 'SexLab'
 flags={'Lang':lang,'Framework':fw,'SexLabVersion':version,'PSQBodyProvider':provider}
 suf=dict(CN='sc',EN='en',JP='ja',TW='tw',KR='ko')[lang]
 flags['PSQ_BCNG138_'+suf]='yes' if provider=='BC' else 'no'
 if fast:flags['PSQ_FasterOutfits_'+suf]='yes'
 if myst:flags['PSQ_Myst_'+suf]='yes'
 if tdf:flags['PSQ_TDF_Optimization']='yes'
 def matches(e):
  if e.tag=='flagDependency':return flags.get(e.get('flag'))==e.get('value')
  if e.tag=='fileDependency':return False
  return (any if e.get('operator')=='Or' else all)(matches(a) for a in e)
 out={}
 def add(folder):
  if folder is None:return
  for f in folder:
   for rel,path in items(f.get('source').strip('/'),f.tag=='file'):
    dst=(f.get('destination','')+'/'+rel).strip('/').lower()
    pr=int(f.get('priority','0'))
    if dst not in out or pr>=out[dst][0]:out[dst]=(pr,path)
 add(x.find('requiredInstallFiles'))
 for step in x.findall('./installSteps/installStep'):
  vis=step.find('visible')
  if vis is not None and not matches(vis):continue
  for pl in step.findall('.//plugin'):
   fl=pl.findall('conditionFlags/flag')
   if fl and all(flags.get(t.get('name'))==t.text for t in fl):add(pl.find('files'))
 for p in x.findall('./conditionalFileInstalls/patterns/pattern'):
  if matches(p.find('dependencies')):add(p.find('files'))
 dest={k:files[path] for k,(_,path) in out.items()}
 check=(lang,version,provider,fast,myst,tdf)
 assert ('skse/plugins/bodychangeng.dll' in dest)==(provider=='BC'),check
 assert ('scripts/psqoskinrelay.pex' in dest)==(provider=='O'),check
 assert ('scripts/bcngpsqbridge.pex' in dest)==(provider=='BC'),check
 for k in ['scripts/playersuccubusmenu.pex','scripts/playersuccubusquestscript.pex','skse/plugins/psqappearance.dll']:
  p=dest[k]
  data=p.read_bytes().lower()
  assert (b'psqoskinrelay' in data)==(provider=='O'),(check,k,p)
  assert (b'bcngpsqbridge' in data)==(provider=='BC'),(check,k,p)
  if provider=='O' and k.endswith('dll'):assert p==new/base/fw/'SKSE/Plugins/PSQAppearance.dll'
  if provider=='O' and k.endswith('pex'):assert data==patchfile(pkg/p.relative_to(new/base/'Scripts')).lower()
  man={a.lower():v for a,v in json.loads(dest['package-manifest.json'].read_text('utf-8-sig')).items()}
  assert man[k]==digest(p),(check,k,p,dest['package-manifest.json'])
 return dest
if __name__=='__main__':
 total=0
 for lang,version,provider in itertools.product(['CN','EN','JP','TW','KR'],['legacy','pplus','ostim'],['BC','O']):
  for fast,myst,tdf in itertools.product([0,1],[0,1],[0,1]):
   if version=='ostim' and (fast or tdf):continue
   sim(lang,version,provider,fast,myst,tdf);total+=1
 print('PASS FOMOD',total)
