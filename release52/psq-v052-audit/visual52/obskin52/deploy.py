from local52 import *
import tempfile
backup=root/'before-providers'
ml=[p/'modlist.txt' for p in profiles]
def active(data):return [s[1:] for s in data.decode('utf-8-sig').splitlines() if s.startswith('+')]
def changed(i,data):
 sep=b'\r\r\n' if b'\r\r\n' in data else b'\r\n'
 lines=data.split(sep)
 assert not any(l[1:]==name.encode() for l in lines)
 if i==0:
  for n in [old,visual,tattoo]:
   j=lines.index(('+'+n).encode());lines[j]=('-'+n).encode()
 j=lines.index(('-'+old).encode())
 lines.insert(j,(('-' if i else '+')+name).encode())
 return sep.join(lines)
def idle():
 subprocess.run(['powershell.exe','-NoProfile','-NonInteractive','-Command',"""if(Get-Process -Name SkyrimSE,skse64_loader,ModOrganizer,usvfs_proxy_x64 -ErrorAction SilentlyContinue){throw 'Game or MO2 open'}; exit 0"""],check=True,creationflags=subprocess.CREATE_NO_WINDOW)
def snap():
 return {str(p):digest(p) for p in [mo/'ModOrganizer.ini']+[p for key in ('modlist.txt','plugins.txt','loadorder.txt','lockedorder.txt') for p in (mo/'profiles').glob('*/'+key) if p not in ml]}
def wins(i,data):
 paths=[mo/'overwrite']+[md/k for k in active(data)]
 def winner(k):return next((p for p in paths if (p/k).is_file()),None)
 expected=md/name if not i else mods[1].parent
 for rel in extra+['scripts/playersuccubusmenu.pex','SKSE/Plugins/PSQAppearance.dll','SKSE/Plugins/PSQSceneQueue.dll','PSQ PlayerSuccubusQuest.esm']:
  p=winner(rel)
  want=expected
  if i and rel in extra:want=md/'PSQ-v0.52-PPlus-VisualFix2'
  if i and rel.endswith('PSQAppearance.dll'):want=md/'PSQ-v0.52-PPlus-TattooSlotFix1'
  assert p==want,(rel,p,want)
  if i and rel in extra:assert digest(p/rel)==digest(root.parent/'stage/PPlus'/rel)
  if i and rel.endswith('PSQAppearance.dll'):assert digest(p/rel)==digest(root.parent/'native52/sexlab/PSQAppearance.dll')
 for path in ['SKSE/Plugins/BodyChangeNG.dll','scripts/BCNGPSQBridge.pex']:
  assert winner(path)==(expected if i else None),(path,winner(path))
 for path in ['SKSE/Plugins/OBody.dll','SKSE/Plugins/OSkin.dll','scripts/OBodyNative.pex','scripts/OSkin.pex','OBody.esp','scripts/PSQOSkinRelay.pex']:
  p=winner(path)
  assert (p is None)==bool(i),(path,p)
  if not i:
   assert p==(expected if 'Relay' in path else md/providers['OBodyNative' if 'OBody' in path else 'OSkin']),p
 assert winner('SKSE/Plugins/skee64.ini')==md/['OBody NG - RaceMenu OStim','PSQ-v0.52-RaceMenu-OverlayCapacity-Local'][i]
 assert ('*OBody.esp' in (profiles[i]/'plugins.txt').read_text('utf-8-sig').splitlines())==bool(not i)
 print('Verified effective providers',profiles[i].name)
def verifyall():
 assert snap()==json.loads((backup/'state.json').read_text('utf8'))
 for i,p in enumerate(ml):
  before=(backup/profiles[i].name/'modlist.txt').read_bytes()
  assert p.read_bytes()==changed(i,before)
  if i:assert active(before)==active(p.read_bytes())
  wins(i,p.read_bytes())
 for k,v in json.loads((backup/'installed.json').read_text('utf8')).items():assert digest(md/name/k)==v,k
 print('Verified installed files and both profiles.')
def deploy():
 idle()
 assert not (md/name).exists()
 before=[p.read_bytes() for p in ml]
 updated=[changed(i,d) for i,d in enumerate(before)]
 state0=snap()
 backup.mkdir(exist_ok=True)
 for p in ml:
  t=backup/p.parent.name/p.name;t.parent.mkdir(exist_ok=True)
  if t.exists():assert t.read_bytes()==p.read_bytes()
  else:shutil.copyfile(p,t)
 (backup/'state.json').write_text(json.dumps(state0,ensure_ascii=False),'utf8')
 assert hashlib.file_digest(archive.open('rb'),'sha256').hexdigest()=='ce2b9ad9a4ca0603d60778236bb166fef171d01821d5a3dd10e87f8397644c8e'
 with tempfile.TemporaryDirectory(dir=mo,prefix='psq-provider-') as tmp:
  t=Path(tmp);assert t.resolve().parent==mo.resolve()
  out=t/name
  with zipfile.ZipFile(archive) as z:
   assert z.read('fomod/ModuleConfig.xml')==(new/'fomod/ModuleConfig.xml').read_bytes()
   for d,k in select(1).values():assert digest(mods[1].parent/d)==hashlib.sha256(z.read(k)).hexdigest(),d
   sel=select(0)
   for d,k in sel.values():
    dest=out/d;dest.parent.mkdir(parents=True,exist_ok=True)
    dest.write_bytes(z.read(k))
  for k in extra:
   saved=md/visual/k
   assert digest(saved)==digest(root.parent/'stage/OStim'/k)
   dest=out/k
   if k.endswith(qn):
    assert dest.read_bytes()==patchfile(mods[0]/qn)
    dest.write_bytes(patchfile(saved))
    assert b'bcngpsqbridge' not in dest.read_bytes().lower()
    assert fs(dest).keys()==fs(saved).keys()
   else:shutil.copyfile(saved,dest)
  assert digest(out/'SKSE/Plugins/PSQAppearance.dll')==digest(root/'ostim/PSQAppearance.dll')
  assert digest(out/'scripts/PSQOSkinRelay.pex')==digest(target/(relay+'.pex'))
  man=out/'PACKAGE-MANIFEST.json'
  obj=json.loads(man.read_text('utf8'))
  for k in obj:
   if k.lower() in extra:obj[k]=digest(out/k)
  man.write_text(json.dumps(obj,indent=1,ensure_ascii=False),'utf8')
  (out/'meta.ini').write_text('[General]\ngameName=SkyrimSE\nmodid=0\nversion=0.52\nnotes=OStim + OBody NG + OSkin NG, VisualFix2 and TattooSlotFix1 included\n','utf8')
  hashes={d:digest(out/d) for d,k in sel.values()}
  (backup/'installed.json').write_text(json.dumps(hashes,ensure_ascii=False),'utf8')
  idle()
  assert all(p.read_bytes()==before[i] for i,p in enumerate(ml)) and state0==snap()
  out.rename(md/name)
  wrote=[]
  try:
   for i,p in enumerate(ml):
    assert p.read_bytes()==before[i]
    (t/'pending').write_bytes(updated[i]);os.replace(t/'pending',p);wrote.append(i)
   verifyall()
  except BaseException:
   for i in wrote:
    if ml[i].read_bytes()==updated[i]:
     (t/'undo').write_bytes(before[i]);os.replace(t/'undo',ml[i])
   (md/name).rename(out)
   raise
if __name__=='__main__':
 if sys.argv[1]=='install':deploy()
 else:verifyall()

