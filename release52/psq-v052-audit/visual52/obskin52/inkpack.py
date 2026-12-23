from pathlib import Path
import shutil,zipfile,hashlib
r=Path.cwd()
d=Path('E:/G018-InkV5')
assets={}
for p in d.glob('*.zip'):
 if 'Art' in p.name:continue
 assert hashlib.sha256(p.read_bytes()).hexdigest() in (d/'SHA256SUMS.txt').read_text().lower()
 with zipfile.ZipFile(p) as z:
  for n in z.namelist():
   file=Path(n).name
   if not file.endswith('.dds') or file.endswith(('All.dds','Arms.dds')):continue
   rel='textures/PSQ/'+('Aura51' if file.startswith('N_') else 'Overlays')+'/InkV5/'+file
   assets[rel]=z.read(n)
assert len(assets)==29 and len(set(assets.values()))==29
for i in range(1,11):
 for k in [f'Overlays/InkV5/Rank{i:02}.dds',f'Aura51/InkV5/N_Rank{i:02}.dds']+([f'Overlays/InkV5/Hand{2 if i<4 else 4:02}.dds'] if i>=2 else [])+([f'Overlays/InkV5/Face{3 if i<5 else i:02}.dds'] if i>=3 else []):
  assert assets['textures/PSQ/'+k][:4]==b'DDS '
for fw,v in [('ostim','OStim'),('sexlab','PPlus')]:
 dest=r/'ink-stage'/v; build=r/'ink52'/fw/fw
 prev=r/'roster52'/fw/fw
 diff={p.name for p in (build/'native').glob('*') if p.is_file() and p.read_bytes()!=(prev/'native'/p.name).read_bytes()}
 assert diff==set('ScarletPolicy.h GameplayFlow.inc TattooPaint22.inc SatietyPaint039.inc Aura51.inc ScarletInk.inc ScarletRender.inc'.split()),diff
 dll=(build/'PSQAppearance.dll').read_bytes()
 for key in ['SKSEPlugin_Load','SKSEPlugin_Query','SKSEPlugin_Version','PSQ_GetExternalAPI','V5 · 全身进化','眷属功能','_InkPath','_InkNext']:
  assert key.encode() in dll,key
 assert (b'PSQOSkinRelay' in dll)==(fw=='ostim')
 pack=r.parents[3]/'outputs'/f'PSQ-v0.52-{v}-InkV5.zip'
 with zipfile.ZipFile(pack,'w',8) as z:
  for path,raw in {**assets,'SKSE/Plugins/PSQAppearance.dll':dll}.items():
   target=dest/path;target.parent.mkdir(parents=True,exist_ok=True);target.write_bytes(raw);z.write(target,path)
 with zipfile.ZipFile(pack) as z:assert z.testzip()==None and len(z.namelist())==30
 print(pack,hashlib.sha256(dll).hexdigest())
s=Path('roster_install.py').read_text('utf8')
s=s.replace("'-RosterHint'","'-InkV5'").replace("PSQ-Reburn-v0.52-OStim-OBody-OSkin","PSQ-v0.52-OStim-RosterHint").replace("PSQ-v0.52-PPlus-TattooSlotFix1","PSQ-v0.52-PPlus-RosterHint").replace("pre-roster","pre-ink").replace("roster-stage","ink-stage").replace('len(items)==1','len(items)==30').replace("assert k=='SKSE/Plugins/PSQAppearance.dll' and","assert").replace("    assert oldfile==","    if k.startswith('textures/'):\n     assert oldfile is None,oldfile\n     continue\n    assert oldfile==").replace("digest([root/'ostim',root.parent/'native52/sexlab'][i]/'PSQAppearance.dll')","digest(root/'roster-stage'/variants[i]/k)").replace('    print(profiles[i],rel,winner.relative_to(mods).parts[0])','   print(profiles[i],names[j],"verified 30 files")')
Path('ink_install.py').write_text(s,'utf8')
