from pathlib import Path
import zipfile,os,shutil,sys,subprocess,hashlib,tempfile,json
root=Path.cwd()
mo=Path('F:/sks/tuantuan-skyrim/mod organizer 2').resolve(strict=True)
md=mo/'mods'
cases=[('ostim','OStim','TuanTuan V11 - OStim'),('sexlab','PPlus','团娜娜 V11')]
dll=Path('SKSE/Plugins/PSQAppearance.dll')
sub=Path('textures/PSQ/InkV5Flow')
assets={sub/f.relative_to('flowdata'):f for f in Path('flowdata').glob('*/*.dds')}
assert len(assets)==950
backup=root/'pre-flow'
def digest(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def idle():
 subprocess.run(['powershell.exe','-NoProfile','-NonInteractive','-Command',"if(Get-Process -Name SkyrimSE,skse64_loader,ModOrganizer,usvfs_proxy_x64 -ErrorAction SilentlyContinue){throw 'Game or MO2 open'}; exit 0"],check=True,creationflags=subprocess.CREATE_NO_WINDOW)
def snapshot():
 return {str(f):digest(f) for k in ['modlist.txt','plugins.txt','loadorder.txt','lockedorder.txt'] for f in (mo/'profiles').glob('*/'+k)}
def check(after):
 for fw,v,profile in cases:
  p=mo/'profiles'/profile/'modlist.txt'
  active=[s[1:] for s in p.read_text('utf-8-sig').splitlines() if s.startswith('+')]
  name='PSQ-v0.52-'+v+'-InkV5'
  assert [k for k in active if k.endswith('-InkV5')]==[name]
  m=md/name
  prior=[mo/'overwrite']+[md/k for k in active[:active.index(name)]]
  for f in (root/'ink-stage'/v).rglob('*'):
   if not f.is_file():continue
   rel=f.relative_to(root/'ink-stage'/v)
   assert not any((x/rel).is_file() for x in prior),rel
   assert digest(m/rel)==digest(root/'flow52'/fw/fw/dll.name if after and rel==dll else f)
  assert not any((x/sub).exists() for x in prior)
  if after:
   assert len(list((m/sub).rglob('*.dds')))==950
   for k,f in assets.items():assert digest(m/k)==digest(f)
  else:assert not (m/sub).exists()
  print(profile,'verified',after, digest(m/dll))
def install():
 idle();check(False)
 state=snapshot()
 backup.mkdir(exist_ok=False)
 (backup/'state.json').write_text(json.dumps(state),'utf8')
 with tempfile.TemporaryDirectory(dir=mo,prefix='psq-flow-') as tmp:
  t=Path(tmp);assert t.resolve().parent==mo
  for fw,v,_ in cases:
   m=md/('PSQ-v0.52-'+v+'-InkV5')
   shutil.copy2(m/dll,backup/(v+'.dll'))
   shutil.copytree(root/'flowdata',t/v)
   shutil.copy2(root/'flow52'/fw/fw/dll.name,t/(v+'.dll'))
  idle();moved=[]
  try:
   for fw,v,_ in cases:
    m=md/('PSQ-v0.52-'+v+'-InkV5')
    assert digest(m/dll)==digest(backup/(v+'.dll'))
    (t/v).rename(m/sub);moved.append((m,v))
    os.replace(t/(v+'.dll'),m/dll)
   check(True)
   assert snapshot()==state
  except BaseException:
   for m,v in moved:
    shutil.copy2(backup/(v+'.dll'),t/(v+'.restore'))
    os.replace(t/(v+'.restore'),m/dll)
    (m/sub).rename(t/v)
   raise
def pack():
 for fw,v,_ in cases:
  cur=root/'flow52'/fw/fw
  old=root/'ink52'/fw/fw
  diff={p.name for p in (cur/'native').glob('*') if p.is_file() and p.read_bytes()!=(old/'native'/p.name).read_bytes()}
  assert diff==set('PSQAppearance.cpp InkPulse.inc Daily51.inc Aura51.inc TattooPaint22.inc ScarletInk.inc PotionPanel42.inc'.split()),diff
  raw=(cur/dll.name).read_bytes()
  for k in ['SKSEPlugin_Load','SKSEPlugin_Query','SKSEPlugin_Version','PSQ_GetExternalAPI','逐纹流光','V5 · 全身进化','[PSQ-InkFlow] active','_InkNext']:
   assert k.encode() in raw,k
  assert (b'PSQOSkinRelay' in raw)==(fw=='ostim')
  orig=root/'ink-stage'/v
  items={**assets,**{p.relative_to(orig):p for p in orig.rglob('*') if p.is_file()},dll:cur/dll.name}
  path=root.parents[3]/'outputs'/f'PSQ-v0.52-{v}-InkV5-Flow.zip'
  with zipfile.ZipFile(path,'w',8,compresslevel=3) as z:
   for rel,p in items.items():z.write(p,rel.as_posix())
  with zipfile.ZipFile(path) as z:
   assert len(z.namelist())==980 and z.testzip() is None
  print(path,path.stat().st_size)
if __name__=='__main__':
 if sys.argv[1]=='install':install()
 elif sys.argv[1]=='pack':pack()
 else:check(sys.argv[1]=='after')
