from boots52 import *
import zipfile,shutil,tempfile,os
root=Path.cwd()
stage=root/'helena-stage'
name='PSQ-v0.52-OStim-Helena-BootFit1'
mod=md/name
profile=MO/'profiles/TuanTuan V11 - OStim/modlist.txt'
base=ps.parents[3]
files=[p.relative_to(stage) for p in stage.rglob('*') if p.is_file()]
assert len(files)==3 and {p.name for p in files}=={'boots_0.nif','boots_1.nif','boots.tri'}
def verify():
 paths=[MO/'overwrite']+[md/l[1:] for l in profile.read_text('utf-8-sig').splitlines() if l.startswith('+')]
 for f in files:
  win=next(p/f for p in paths if (p/f).is_file())
  assert win==mod/f and win.read_bytes()==(stage/f).read_bytes()
  print(win.name,'OK')
 for q in profile.parents[1].glob('*/modlist.txt'):
  if q!=profile:assert b'+'+name.encode() not in q.read_bytes()
if sys.argv[1]=='pack':
 print(base)
 with zipfile.ZipFile(root.parents[3]/'outputs'/(name+'.zip'),'w',8) as z:
  for f in files:z.write(stage/f,f.as_posix())
elif sys.argv[1]=='install':
 old=profile.read_bytes();key=b'+'+base.name.encode()
 assert old.splitlines().count(key)==1 and not mod.exists() and name.encode() not in old
 assert not any((base/f).exists() for f in files if f.suffix=='.nif')
 assert not any((MO/'overwrite'/f).exists() for f in files)
 before={p:p.read_bytes() for p in profile.parents[1].glob('*/modlist.txt') if p!=profile}
 (root/'pre-helena-modlist.txt').write_bytes(old)
 new=old.replace(key+b'\r\n',b'+'+name.encode()+b'\r\n'+key+b'\r\n')
 assert new.count(name.encode())==1
 with tempfile.TemporaryDirectory(dir=MO,prefix='psq-boot-stage-') as tmp:
  t=Path(tmp);shutil.copytree(stage,t/name)
  (t/name/'meta.ini').write_text('[General]\ngameName=SkyrimSE\nmodid=0\nversion=0.52.1\n')
  (t/'pending').write_bytes(new)
  assert profile.read_bytes()==old
  (t/name).rename(mod)
  try:
   os.replace(t/'pending',profile);verify()
   assert all(p.read_bytes()==d for p,d in before.items())
  except BaseException:
   if profile.read_bytes()==new:
    (t/'restore').write_bytes(old);os.replace(t/'restore',profile)
   mod.rename(t/name);raise
else:verify()
