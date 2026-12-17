from pathlib import Path
import shutil
for n,pairs in {
'Accents.inc':[('(cue,"PSQ Menu Sounds.esp")','(0xF000u + (cue - 0x800u),"PSQ PlayerSuccubusQuest.esm")'),('Missing PSQ Menu Sounds.esp','Missing PSQ core menu sound')],
'CoronationView.inc':[('esp="PSQ Rose Coronation.esp"','esp="PSQ PlayerSuccubusQuest.esm"'),('(rc::cues[i].form,esp)','(0xF020u + (rc::cues[i].form - 0x800u),esp)')],
'ExternalFormCompat.inc':[('"PSQ External Resume.esp"','"PSQ PlayerSuccubusQuest.esm"'),('resumeSpell = 0x801;','resumeSpell = 0xF041;')]
}.items():
 f=Path('main/native')/n
 s=f.read_bytes();b=Path('merge051/before');b.mkdir(exist_ok=True)
 assert not (b/n).exists()
 shutil.copy2(f,b/n)
 for a,v in pairs:
  assert s.count(a.encode())==1
  s=s.replace(a.encode(),v.encode())
 f.write_bytes(s)
