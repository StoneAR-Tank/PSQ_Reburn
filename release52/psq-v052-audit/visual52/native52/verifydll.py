from env52 import *
import re,struct,zipfile
def inspect(p):
 raw=p.read_bytes()
 off=struct.unpack_from('<I',raw,60)[0]
 assert raw[off:off+6]==b'PE\0\0d\x86'
 t=subprocess.check_output(['dumpbin','/nologo','/exports','/dependents',p]).decode('utf8','replace')
 exports=set(re.findall(r'\s+\d+\s+[0-9A-F]+\s+[0-9A-F]{8} (\w+)',t))
 deps=set(re.findall(r'^    ([\w.-]+\.dll)\s*$',t,re.M|re.I))
 print(exports,len(deps)); assert len(exports)==4 and deps
 return exports,deps
root=base.parents[3]/'outputs'
mo=Path('F:/sks/tuantuan-skyrim/mod organizer 2/mods')
rel='SKSE/Plugins/PSQAppearance.dll'
for v,tag,mod in [('ostim','OStim','OStim-Fix1'),('sexlab','PPlus','PPlus')]:
 p=base/v/'PSQAppearance.dll'
 orig=mo/('PSQ-Reburn-v0.52-'+mod)/rel
 a,b=inspect(p);x,y=inspect(orig)
 print(tag,len(b),a^x,b-y,y-b)
 assert a==x and not b-y
 assert b'hkstringptr.obj' not in (base/v/'appearance.map').read_bytes().lower()
 for key in [b'sexlab.esm',b'ostim.esp',b'sexlabframework',b'sslthreadcontroller']:
  print(key,orig.read_bytes().lower().count(key),p.read_bytes().lower().count(key))
  assert not (key in p.read_bytes().lower() and key not in orig.read_bytes().lower())
 assert (base/v/'native/TattooPaint22.inc').read_bytes()==Path('../src52/main/native/TattooPaint22.inc').read_bytes()
 z=root/f'PSQ-v0.52-{tag}-TattooSlotFix1.zip'
 with zipfile.ZipFile(z,'w',zipfile.ZIP_DEFLATED) as f:f.write(p,rel)
 with zipfile.ZipFile(z) as f:assert f.namelist()==[rel] and f.read(rel)==p.read_bytes() and f.testzip()==None
 print(z.name,h(p.read_bytes()))


