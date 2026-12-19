from records import *
import hashlib
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
core='PSQ PlayerSuccubusQuest.esm'
retired=['PSQ Menu Sounds.esp','PSQ Rose Coronation.esp','PSQ External Resume.esp']
P=lambda i:struct.pack('<I',i)
def set32(b,i,v):return b[:i]+P(v)+b[i+4:]
def clean_intro(b):
 """Drop only the empty duplicate on PSQ's three-second intro. Preserve
 the fully bound image-space script and all saved PSQ script layouts."""
 header=next(rec(b))[1]
 own=sum(t==b'MAST' for t,_ in fields(header))<<24
 target=own+0xa501
 empty=struct.pack('<H',21)+b'magicimodbeginloopend\0\0\0'
 retained=struct.pack('<H',15)+b'magicImodScript\0\x04\0'
 def attachment(vm):
  assert struct.unpack_from('<HHH',vm)==(5,2,2) and vm[6:].startswith(empty+retained)
  return vm[:4]+b'\x01\0'+vm[6+len(empty):]
 def update(r):
  assert r[:4]==b'MGEF' and not u(r,8)&0x40000
  parts=list(fields(r))
  assert dict(parts)[b'EDID']==b'VoiceMakeEtherealPSQ\0' and sum(k==b'VMAD' for k,_ in parts)==1
  def encode(k,v):return k+struct.pack('<H',len(v))+v
  data=b''.join(encode(k,attachment(v) if k==b'VMAD' else v) for k,v in parts)
  result=set32(r[:24],4,len(data))+data
  vm=dict(fields(result))[b'VMAD']
  assert vm[6:].startswith(retained) and empty not in vm
  restored=vm[:4]+b'\x02\0'+empty+vm[6:]
  assert set32(result.replace(encode(b'VMAD',vm),encode(b'VMAD',restored)),4,len(r)-24)==r
  return result
 out=[]
 for t,r in rec(b):
  if t==b'GRUP' and r[8:12]==b'MGEF':
   group=r[:24]+b''.join(update(x) if k==b'MGEF' and u(x,12)==target else x for k,x in rec(r[24:]))
   r=set32(group,4,len(group))
  out.append(r)
 result=b''.join(out)
 a=list(flatten(b));z=list(flatten(result))
 assert len(a)==len(z) and len(result)==len(b)-len(empty)
 assert [(u(x,12),u(y,12)) for (_,x),(_,y) in zip(a,z) if x!=y]==[(target,target)]
 return result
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
