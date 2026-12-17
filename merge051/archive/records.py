from pathlib import Path
import struct,re,json
from collections import Counter
F=Path('release051/install051')
u=lambda b,i:struct.unpack_from('<I',b,i)[0]
def rec(b):
 i=0
 while i<len(b):
  tag=b[i:i+4];size=u(b,i+4);j=i+(size if tag==b'GRUP' else size+24);assert i<j<=len(b)
  yield tag,b[i:j]
  i=j
def fields(b):
 i=24
 while i<len(b):
  end=i+6+int.from_bytes(b[i+4:i+6],'little');assert end<=len(b)
  yield b[i:i+4],b[i+6:end];i=end
def flatten(b):
 for t,r in rec(b):
  if t==b'GRUP':yield from flatten(r[24:])
  else:yield t,r
if __name__=='__main__':
 for f in list(F.rglob('*.esm'))+list(F.rglob('PSQ *.esp')):
  b=f.read_bytes();h=next(rec(b))[1]
  if f.suffix=='.esm':
   print(f.parts[-2],hex(u(h,34)),[s for t,s in fields(h) if t==b'MAST'],hex(max(u(r,12)&0xffffff for t,r in flatten(b))),[r[8:12] for t,r in rec(b) if r[8:12] in (b'SNDR',b'SPEL',b'MGEF')])
  elif f.name.lower() in ['psq menu sounds.esp','psq rose coronation.esp','psq external resume.esp']:
   print(f)
   for t,r in flatten(b):
    if t!=b'TES4' and (t!=b'SNDR' or u(r,12)&4095==2048):print(t,hex(u(r,12)),[(n,v[:48])for n,v in fields(r)])
