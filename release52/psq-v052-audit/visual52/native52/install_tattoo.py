from pathlib import Path
import hashlib,os,subprocess,tempfile,shutil,json,sys,zipfile
root=Path(__file__).resolve().parent
mo=Path('F:/sks/tuantuan-skyrim/mod organizer 2').resolve(strict=True)
mods=mo/'mods'
profiles=['TuanTuan V11 - OStim','团娜娜 V11']
bases=['PSQ-Reburn-v0.52-OStim-Fix1','PSQ-Reburn-v0.52-PPlus']
variants=['OStim','PPlus']
names=['PSQ-v0.52-'+v+'-TattooSlotFix1' for v in variants]
visual=['PSQ-v0.52-'+v+'-VisualFix2' for v in variants]
relpath='SKSE/Plugins/PSQAppearance.dll'
hashes=['734fbacc99319696b445197b467aeb2c4ca1b07a545d15571b08d0394c29b10d','900cb3286897eb7f66a4b96e5d3d76f50c4af5601cdcb52f46ba032c6cf4e6f4']
backup=root/'pre-tattoo1'
files=[mo/'profiles'/p/'modlist.txt' for p in profiles]
sources=[root/'stage'/n for n in variants]
ini='SKSE/Plugins/skee64.ini'
def idle():
 subprocess.run(['powershell.exe','-NoProfile','-NonInteractive','-Command',"""if(Get-Process -Name SkyrimSE,skse64_loader,ModOrganizer,usvfs_proxy_x64 -ErrorAction SilentlyContinue){throw 'Game or MO2 open'}; exit 0"""],check=True,creationflags=subprocess.CREATE_NO_WINDOW)
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def snapshot():
 return {str(p):digest(p) for p in [mods/bases[0]/relpath,mods/bases[1]/relpath,mo/'ModOrganizer.ini',mods/'捏脸插件-RaceMenu Special Edition'/ini]+[p for k in ('modlist.txt','plugins.txt','loadorder.txt','lockedorder.txt') for p in (mo/'profiles').glob('*/'+k) if p not in files]}
def change(i,raw):
 sep=b'\r\r\n' if b'\r\r\n' in raw else b'\r\n'
 lines=raw.split(sep)
 assert not any(line[1:] in [x.encode() for x in names] for line in lines)
 j=lines.index(b'+'+visual[i].encode())
 lines[j:j]=[b'+'+names[i].encode(),b'-'+names[1-i].encode()]
 return sep.join(lines)
def verify():
 assert snapshot()==json.loads((backup/'state.json').read_text(encoding='utf8'))
 for i,p in enumerate(files):
  assert p.read_bytes()==change(i,(backup/profiles[i]/'modlist.txt').read_bytes())
  active=[s[1:] for s in p.read_text('utf-8-sig').splitlines() if s.startswith('+')]
  assert names[1-i] not in active
  for j in [i]:
   for f in sources[j].rglob('*'):
    if not f.is_file():continue
    rel=f.relative_to(sources[j])
    winner=next(x/rel for x in [mo/'overwrite']+[mods/n for n in active] if (x/rel).is_file())
    assert winner==mods/names[j]/rel and digest(winner)==digest(f)==hashes[j],winner
    print(profiles[i],rel,winner.relative_to(mods).parts[0])
def install():
 idle()
 assert not any((mods/n).exists() for n in names)
 before=snapshot()
 for i,src in enumerate(sources):
  active=[line[1:] for line in files[i].read_text('utf-8-sig').splitlines() if line.startswith('+')]
  assert visual[i] in active and bases[i] in active
  winner=next(x for x in [mo/'overwrite']+[mods/n for n in active] if (x/relpath).is_file())
  assert winner==mods/bases[i],winner
  assert digest(root/['ostim','sexlab'][i]/'PSQAppearance.dll')==hashes[i]
  with zipfile.ZipFile(root.parents[3]/'outputs'/(names[i]+'.zip')) as z:
   assert z.namelist()==[relpath] and z.testzip() is None
   data=z.read(relpath)
   assert hashlib.sha256(data).hexdigest()==hashes[i]
   (src/relpath).parent.mkdir(parents=True,exist_ok=True)
   (src/relpath).write_bytes(data)
   assert [x for x in src.rglob('*') if x.is_file()]==[src/relpath]
 old=[p.read_bytes() for p in files]
 new=[change(i,r) for i,r in enumerate(old)]
 backup.mkdir(exist_ok=True)
 for i,p in enumerate(files):
  target=backup/profiles[i]/'modlist.txt'
  target.parent.mkdir(exist_ok=True)
  if target.exists():assert target.read_bytes()==old[i]
  else:target.write_bytes(old[i])
 (backup/'state.json').write_text(json.dumps(before,ensure_ascii=False,indent=1),encoding='utf8')
 with tempfile.TemporaryDirectory(dir=mo,prefix='psq-tattoo52-') as tmp:
  t=Path(tmp)
  assert t.resolve().parent==mo
  for i,n in enumerate(names):
   shutil.copytree(sources[i],t/n)
   (t/n/'meta.ini').write_text('[General]\ngameName=SkyrimSE\nmodid=0\nversion=0.52.1\nnotes='+n+'\n',encoding='utf8')
  idle()
  moved=[];written=[]
  try:
   for i,n in enumerate(names):
    (t/n).rename(mods/n);moved.append(n)
   for i,p in enumerate(files):
    assert p.read_bytes()==old[i]
    (t/'pending').write_bytes(new[i]);os.replace(t/'pending',p);written.append(i)
   verify()
  except BaseException:
   for i in written:
    if files[i].read_bytes()==new[i]:
     (t/'rollback').write_bytes(old[i]);os.replace(t/'rollback',files[i])
   for n in moved:(mods/n).rename(t/n)
   raise
if sys.argv[1]=='install':install()
else:verify()
