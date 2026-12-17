from records import *
import hashlib
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
core='PSQ PlayerSuccubusQuest.esm'
retired=['PSQ Menu Sounds.esp','PSQ Rose Coronation.esp','PSQ External Resume.esp']
P=lambda i:struct.pack('<I',i)
def set32(b,i,v):return b[:i]+P(v)+b[i+4:]
def merge(b):
 h=next(rec(b))[1];masters=[x for t,x in fields(h) if t==b'MAST']
 assert masters[0]==b'Skyrim.esm\0' and len(masters) in (2,3)
 own=len(masters)<<24
 before={u(r,12):(t,r) for t,r in flatten(b)}
 assert all(before[own+i][0]==t for i,t in [(0xd62,b'QUST'),(0xa500,b'IDLE'),(0xa503,b'IDLE')])
 assert u(h,38)<=0xf000
 add={b'MGEF':[],b'SPEL':[],b'SNDR':[]}
 for file,base,count in zip(retired,[0xf000,0xf020,0xf040],[11,18,2]):
  rs=list(flatten((F/'00_Core'/file).read_bytes()))[1:]
  assert len(rs)==count
  for i,(t,r) in enumerate(rs):
   assert u(r,12)==(0x2000800 if count==2 else 0x1000800)+i
   r=set32(r,12,own+base+i)
   if t==b'MGEF':
    vm=dict(fields(r))[b'VMAD']
    assert len(vm)==94 or vm.count(b'\xff\xff')==3
    new=vm
    for local in [0xd62,0xa500,0xa503]:
     ref=b'\xff\xff'+P(0x1000000+local)
     assert vm.count(ref)==1
     new=new.replace(ref,b'\xff\xff'+P(own+local))
    r=r.replace(vm,new)
   elif t==b'SPEL':
    assert dict(fields(r))[b'EFID']==P(0x2000800)
    r=r.replace(b'EFID\x04\0'+P(0x2000800),b'EFID\x04\0'+P(own+0xf040))
    assert dict(fields(r))[b'EFID']==P(own+0xf040)
   else:
    assert t==b'SNDR'
    for n,v in fields(r):
     if n in [b'GNAM',b'ONAM']:assert u(v,0)<0x1000000
   add[t].append(r)
 out=[]
 for t,r in rec(b):
  if t==b'TES4':r=set32(set32(r,34,u(h,34)+31),38,0xf042)
  elif r[8:12] in add:
   g=r[8:12];r+=b''.join(add.pop(g));r=set32(r,4,len(r))
  out.append(r)
 merged=b''.join(out)
 after={u(r,12):(t,r) for t,r in flatten(merged)}
 assert not add and len(after)==len(before)+31 and all(after[i]==old for i,old in before.items() if i)
 return merged
if __name__=='__main__':
 for f in F.rglob('*.esm'):
  path=Path('merge051')/sha(f)
  path.write_bytes(merge(f.read_bytes()))
 print('verified',len(list(F.rglob('*.esm'))))
