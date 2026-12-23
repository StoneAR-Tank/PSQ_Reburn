from pathlib import Path
import zipfile,shutil
r=Path.cwd()
for fw,v in [('ostim','OStim'),('sexlab','PPlus')]:
 src=r if fw=='ostim' else r.parent/'native52'
 d=r/'roster52'/fw/fw
 files=[f.name for f in (d/'native').glob('*') if f.is_file() and f.read_bytes()!=(src/fw/'native'/f.name).read_bytes()]
 assert files==['ScarletPages.inc'],files
 p=d/'PSQAppearance.dll'
 data=p.read_bytes()
 assert ('魅魔等级达到 7 级后解锁眷属功能。'.encode() in data) and (b'PSQOSkinRelay' in data)==(fw=='ostim')
 for sym in [b'SKSEPlugin_Load',b'SKSEPlugin_Query',b'SKSEPlugin_Version',b'PSQ_GetExternalAPI']:assert sym in data
 rel='SKSE/Plugins/PSQAppearance.dll'
 dest=r/'roster-stage'/v/rel;dest.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(p,dest)
 with zipfile.ZipFile(r.parents[3]/'outputs'/f'PSQ-v0.52-{v}-RosterHint.zip','w',zipfile.ZIP_DEFLATED) as z:z.write(p,rel)
 print(v,'only changed',files)
s=Path('../policy52/install.py').read_text('utf-8-sig')
s=s.replace("PSQ-v0.52-OStim-VisualFix2","PSQ-Reburn-v0.52-OStim-OBody-OSkin").replace('PSQ-v0.52-PPlus-VisualFix2','PSQ-v0.52-PPlus-TattooSlotFix1').replace('FutaControl','RosterHint').replace('pre-control','pre-roster').replace("root/'stage'","root/'roster-stage'").replace('len(items)==6','len(items)==1').replace("f.suffix=='.pex'","k=='SKSE/Plugins/PSQAppearance.dll'")
s=s[:s.index('    if f.stem')]+'''    assert oldfile==mods/bases[i]/k,oldfile
    assert digest(oldfile)==digest([root/'ostim',root.parent/'native52/sexlab'][i]/'PSQAppearance.dll')
'''+s[s.index(' old=[p.read_bytes()'):]
Path('roster_install.py').write_text(s,'utf8')
