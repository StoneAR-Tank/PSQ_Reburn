from pathlib import Path
import hashlib,struct,json
def digest(v):return hashlib.sha256(repr(v).encode()).hexdigest()
def inspect(data, sample=None, frames=None):
 pos=0
 def take(n):
  nonlocal pos
  pos+=n
  return data[pos-n:pos]
 def n():return int.from_bytes(take(2),'big')
 def b():return take(1)[0]
 def ref():return strings[n()].lower()
 def value():
  t=b()
  return (t,ref() if t==1 else strings[n()] if t==2 else take((0,0,0,4,4,1)[t]))
 def function(key=None):
  typ=ref();ref()
  flags=take(5)
  args=[(ref(),ref()) for _ in range(n())]
  loc=[(ref(),ref()) for _ in range(n())]
  ops=[]
  for _ in range(n()):
   k=b()
   vals=[value() for i in range((0,3,3,3,3,3,3,3,3,3,2,2,2,2,2,3,3,3,3,3,1,2,2,3,2,3,1,3,3,3,2,2,3,3,4,4)[k])]
   if k in (23,24,25):
    t,c=value();assert t==3
    vals.extend(value() for _ in range(int.from_bytes(c,'big')))
   ops.append((k,vals))
  if frames is not None and key:frames[key]=(typ,flags,args,loc)
  if sample is not None and key:sample[key]=ops
  return digest((typ,flags,args,loc,ops))
 assert take(4)==bytes.fromhex("fa57c0de")
 take(12)
 for _ in range(3):take(n())
 strings=[take(n()) for _ in range(n())]
 if b():
  take(8)
  for _ in range(n()):take(7);take(2*n())
 flags=[(ref(),b()) for _ in range(n())]
 assert n()==1
 name=ref();take(4);parent=ref();ref();flagsobj=take(4);autostate=ref()
 fields=[(ref(),ref(),take(4),value()) for _ in range(n())]
 props=[]
 for _ in range(n()):
  key=ref();t=ref();ref();u=take(4);bits=b()
  props.append((key,t,u,bits,ref() if bits&4 else [function() for mask in (1,2) if mask&bits]))
 fns={}
 states=[]
 for _ in range(n()):
  state=ref();states.append(state)
  for _ in range(n()):
   k=(state+b'/'+ref()).decode()
   assert k not in fns
   fns[k]=function(k)
 assert pos==len(data)
 return {'schema':digest((name,parent,flagsobj,autostate,sorted(fields),sorted(props),sorted(states))), 'functions':fns}
def calls(ops):
 return digest([(pc,k,a[:1 if k==24 else 2]) for pc,(k,a) in enumerate(ops) if k in (23,24,25)])


def resume_contract(data):
    sample={};frames={}
    inspect(data,sample,frames)
    result={}
    for key,(ret,flags,args,loc) in frames.items():
        ops=sample[key]
        result[key]=[digest((ret,flags,args)),digest(loc),len(ops),
                     bool(ops) and all(o==26 for o,_ in ops)]
    return result

def debug_lines(data):
    """Normalize string-pool indices solely for verifying line mappings."""
    import io
    f=io.BytesIO(data)
    f.seek(16)
    def size(n=2):
        return int.from_bytes(f.read(n),'big')
    def entry():
        return f.read(size())
    for _ in range(3):entry()
    table=[entry()for _ in range(size())]
    if not size(1):return []
    f.read(8)
    rows=[]
    for _ in range(size()):
        key=tuple(table[size()] for _ in range(3))
        rows.append((key,size(1),tuple(size() for _ in range(size()))))
    return sorted(rows)

def verify_frontend(asm):
    """Emit from this build's PSC intermediate representation. The reference
    executable is a compiler cross-check only. No existing PEX is transformed."""
    from legacy_backend import source_image
    emitted=source_image(asm)
    reference=asm.with_suffix('.pex').read_bytes()
    assert inspect(emitted)==inspect(reference),asm
    assert resume_contract(emitted)==resume_contract(reference),asm
    assert debug_lines(emitted)==debug_lines(reference),asm
    return emitted
