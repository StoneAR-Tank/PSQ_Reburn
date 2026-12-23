from build_visual import *
import zipfile
base=b.pex.MODS
mo=base.parent
ini=Path('SKSE/Plugins/skee64.ini')
orig=base/'捏脸插件-RaceMenu Special Edition'/ini
data=orig.read_bytes()
for title,before,after in [('Body',6,12),('Hands',3,5),('Feet',3,5),('Face',3,5)]:
 key=b'[Overlays/'+title.encode()+b']'
 start=data.index(key);end=data.index(b'\n[',start)
 section=data[start:end];s=section.replace(f'iNumOverlays={before} '.encode(),f'iNumOverlays={after} '.encode())
 assert section!=s
 data=data[:start]+s+data[end:]
dest=out/'Local'/ini;dest.parent.mkdir(exist_ok=True,parents=True)
dest.write_bytes(data)
print('INI delta:',[(a,b) for a,b in zip(orig.read_bytes().splitlines(),data.splitlines()) if a!=b])
for idx,n in enumerate(('OStim','PPlus')):
 root=out/n/'scripts'
 for name in ['onmenuclose','oninit','onplayerloadgame']:
  f=fs(root/alias)[name]
  print(n,name,len(code(f)))
  for op,args in code(f):
   if op==23 and args[1]=='::psq_var':
    assert len(fs(root/qn)[args[0]]['params'])==len(args)-3,args
 for name in ['oneffectstart','runentryflow','performtransformstages']:
  print(name,[(args[0],args[1]) for op,args in code(fs(root/hn)[name]) if op==25 and args[1] in ['startstages31','getpluginversion','opentransformdirection']])
 old=fs(mods[idx]/qn)
 new=fs(root/qn)
 for k in ['changebodypaint','getenergyRatio'.lower(),'invalidatetattoopresentation']+(['fishery','confirmlure052','psqostimstart'] if not idx else []):
  assert code(old[k])==code(new[k])
 for k in ward:
  if k not in ('tryrecoverinterruptedappearance','beginappearanceedit') or idx:assert code(new[k])==code(fs(fast)[k])
 if idx==0:
  assert any('psqostimbridge' in args for op,args in code(new['tryrecoverinterruptedappearance']))
  for file in root.glob('*.pex'):
   assert not any(re.match(r'^(sexlabframework|sslthreadcontroller|sslbaseanimation|sexlab\.esm)$',v,re.I) for v in read(file)[1])
 path=H.parents[2]/'outputs'/f'PSQ-v0.52-{n}-VisualFix2.zip'
 with zipfile.ZipFile(path,'w',zipfile.ZIP_DEFLATED) as z:
  for file in root.glob('*.pex'):z.write(file,'scripts/'+file.name)
 with zipfile.ZipFile(path) as z:assert z.testzip()==None and len(z.namelist())==3
 print(path)
