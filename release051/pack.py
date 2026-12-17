from inputs import *
import re,shutil,concurrent.futures
sys.path.insert(0,str(W.parent/'ritual-tide-1215/release050'))
import pack50 as p
p.w=D
p.t=Path(chr(92)*2+'?'+chr(92)+str(D))
build=read(src/'audit.json')
variants=read(D/'versions.json')
apps={build['PSQAppearance'][fw]:W/fw/'PSQAppearance.dll' for fw in ('sexlab','ostim')}
assert [sha(x) for x in apps.values()]==['8e7ee83ab0cb79d5859ced456f6518298f000c29892ded471d3a9732c716cc91','54812e245730ee5b9bc0ffdd4a442aa7f164d77292a8dbc61c70d70ceeb10368']
def pack(k):
 base=D/('base'+k);stage=D/('add'+k)
 idx=old(k);keys=[];mapping={}
 def put(n,data):
  f=stage/n;f.parent.mkdir(exist_ok=True,parents=True);f.write_bytes(data)
  h=idx[n];idx[n]=sha(f)
  assert mapping.setdefault(h,idx[n])==idx[n]
  keys.append(n)
 for n,h in list(idx.items()):
  if h in apps:put(n,apps[h].read_bytes())
  elif h in variants:
   assert sha(D/'variants'/h)==variants[h]
   put(n,(D/'variants'/h).read_bytes())
  elif n.endswith('VERSION.json') or n.endswith('PSQ-GraphGuard/PACKAGE-MANIFEST.json'):
   j=read(base/n);j['version']='0.51'
   if n.endswith('VERSION.json'):j.update(display_version='v0.51',date='2026-12-17',internalBuild='B06',runtime_acceptance_complete=False)
   put(n,(json.dumps(j,ensure_ascii=False,indent=2)+'\n').encode())
  elif n.endswith('.md') or n.startswith('fomod/') and n.endswith('.xml'):
   b=(base/n).read_bytes()
   new=re.sub(rb'v0\.5(?![0-9])',b'v0.51',b).replace(b'<Version>0.5</Version>',b'<Version>0.51</Version>').replace(b'B04',b'B06')
   if new!=b:put(n,new)
 assert set(apps)<=mapping.keys() and set(variants)<=mapping.keys(),(k,set(variants)-mapping.keys())
 for n,h in list(idx.items()):
  if (n.endswith('PACKAGE-MANIFEST.json') or '/Manifests/' in n) and 'PSQ-GraphGuard' not in n:
   b=(base/n).read_bytes()
   new=re.sub(rb'[0-9a-f]{64}',lambda m:mapping.get(m[0].decode(),m[0].decode()).encode(),b)
   if new!=b:json.loads(new);put(n,new)
 for n in idx:
  assert not any(x in n.lower() for x in ['royalcurve.tri','royaltag.nif','psqground','skee64.ini','outfitgallery.dll','tide_lab'])
 p.exclude_development_gaits(idx)
 listing=D/(k+'.txt');listing.write_text('\n'.join(keys)+'\n','utf8')
 arc=D/(k+'.7z')
 assert not arc.exists()
 shutil.copyfile(original(k),arc)
 print(k,len(keys),'updated',flush=True)
 cmd('u','-scsUTF-8','-mx=5','-md=96m','-ms=1g','-mmt=2',arc,'@'+str(listing),cwd=stage)
 if 'PSQ-v0.5-README.md' in idx:
  cmd('rn',arc,'PSQ-v0.5-README.md','PSQ-v0.51-README.md')
  idx['PSQ-v0.51-README.md']=idx.pop('PSQ-v0.5-README.md')
 (D/(k+'-index.json')).write_text(json.dumps(idx,ensure_ascii=False),'utf8')
 print(k,arc.stat().st_size,'verifying',flush=True)
 p.verify(k)
if __name__=='__main__':
 with concurrent.futures.ThreadPoolExecutor(2) as pool:list(pool.map(pack,sys.argv[1:] or ['FOMOD','Complete']))
