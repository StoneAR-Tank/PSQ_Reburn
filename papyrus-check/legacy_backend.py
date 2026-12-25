"""Skyrim 3.2 compiler backend for Caprica --dump-asm from PSC. No PEX input."""
import os,re,struct,json
from functools import cache
from pathlib import Path
OPS="""NOP IADD FADD ISUBTRACT FSUBTRACT IMULTIPLY FMULTIPLY IDIVIDE FDIVIDE IMOD NOT INEGATE FNEGATE ASSIGN CAST COMPAREEQ COMPARELT COMPARELTE COMPAREGT COMPAREGTE JUMP JUMPT JUMPF CALLMETHOD CALLPARENT CALLSTATIC RETURN STRCAT PROPGET PROPSET ARRAYCREATE ARRAYLENGTH ARRAYGETELEMENT ARRAYSETELEMENT ARRAYFINDELEMENT ARRAYRFINDELEMENT""".split()
ARITY=(0,3,3,3,3,3,3,3,3,3,2,2,2,2,2,3,3,3,3,3,1,2,2,3,2,3,1,3,3,3,2,2,3,3,4,4)
OPCODE={op:i for i,op in enumerate(OPS)}
u=lambda n:struct.pack('>H',n)
i=lambda n:struct.pack('>I',n)
def string(s):
 b=s.encode('utf8')
 return u(len(b))+b
def rows(xs):
 xs=list(xs)
 return u(len(xs))+b''.join(xs)
def tokens(line):
 return re.findall(r'"(?:[^"\\]|\\.)*"|[^\s"]+',line)
def unquote(s):
 return re.sub(r'\\(.)',lambda m:{'n':'\n','t':'\t','r':'\r','"':'"','\\':'\\'}[m[1]],s[1:-1])
def parse(s,source_lines=False):
 root={};stack=[root]
 for line in s.splitlines():
  line=line.strip()
  if not line:continue
  if line=='.code':
   stack[-1]['code']=[];continue
  if line=='.endCode':continue
  if not line.startswith('.'):
   if source_lines:
    loc=re.search(r'\s+;@line ([0-9]+)$',line)
    if loc:stack[-1].setdefault('lines',[]).append(int(loc[1]))
   stack[-1]['code'].append(tokens(re.sub(r'\s+;@line [0-9]+$','',line)))
   continue
  key,*rest=tokens(line[1:])
  if key in ('object','function','state','property','variable'):
   x={'header':rest}
   stack[-1].setdefault(key,[]).append(x)
   stack.append(x)
  elif key in ('endObject','endState','endFunction','endProperty','endVariable'):
   if source_lines and key=='endFunction' and not stack[-1].get('code'):stack[-1]['lines']=[]
   stack.pop()
  elif key in ('param','local','flag'):stack[-1].setdefault(key,[]).append(rest)
  else:stack[-1][key]=rest
 assert len(stack)==1 and len(root['object'])==1
 return root
def assemble(root):
 pool={}
 def ref(s):return u(pool.setdefault(s,len(pool)))
 # Only cache within this file. String indices are private to this assembly.
 @cache
 def val(s):
  if s.lower()=='none':return bytes([0])
  if s.lower() in ('true','false'):return bytes([5,s.lower()=='true'])
  if s.startswith('"'):return bytes([2])+ref(unquote(s))
  if re.fullmatch(r'-?\d+',s):return bytes([3])+struct.pack('>i',int(s))
  if re.fullmatch(r'-?(?:\d+\.\d*|\d+)(?:[eE][+-]?\d+)?',s):return bytes([4])+struct.pack('>f',float(s))
  assert re.fullmatch('[a-zA-Z_:][a-zA-Z0-9_:]*',s),s
  return bytes([1])+ref(s)
 def code(seq):
  labels={};ops=[]
  for row in seq:
   if row[0].endswith(':'):
    assert row[0][:-1] not in labels
    labels[row[0][:-1]]=len(ops)
   else:ops.append(row)
  for pc,(name,*args) in enumerate(ops):
   op=OPCODE[name]
   if 20<=op<=22:args[-1]=str(labels[args[-1]]-pc)
   n=ARITY[op]
   if 23<=op<=25:
    assert len(args)>=n
    args.insert(n,str(len(args)-n))
   else:assert len(args)==n,(name,args)
   yield bytes([op])+b''.join(map(val,args))
 def flags(x):return i(int(x['userFlags'][0]))
 def doc(x):return ref(unquote(x['docString'][0]))
 def decl(f,t):return rows(ref(name)+ref(typ) for name,typ in f.get(t,[]))
 def function(f):
  h=f['header']
  return ref(f['return'][0])+doc(f)+flags(f)+bytes([int('static' in h[1:])+2*int('native' in h[1:])])+decl(f,'param')+decl(f,'local')+rows(code(f.get('code',[])))
 def prop(x):
  h=x['header'];p=ref(h[0])+ref(h[1])+doc(x)+flags(x)
  if 'autoVar' in x:return p+bytes([7])+ref(x['autoVar'][0])
  funcs={f['header'][0]:f for f in x['function']}
  return p+bytes([int('get' in funcs)+2*int('set' in funcs)])+b''.join(function(funcs[k]) for k in ('get','set') if k in funcs)
 def state(x):return ref((x['header'] or [''])[0])+rows(ref(f['header'][0])+function(f) for f in x.get('function',[]))
 def variable(x):
  name,typ=x['header']
  return ref(name)+ref(typ)+flags(x)+val(x['initialValue'][0])
 o=root['object'][0];h=o['header']
 fl=rows(ref(name)+bytes([int(bit)]) for name,bit in root.get('flag',[]))
 key=ref(h[0]);body=ref((h[1:] or [''])[0])+doc(o)+flags(o)+ref((o['autoState'] or [''])[0])
 body+=rows(map(variable,o.get('variable',[])))+rows(map(prop,o.get('property',[])))+rows(map(state,o['state']))
 # Only unmodified compiler IR has a one-to-one line table. Do not infer
 # line numbers for legacy layouts, where lowering changes the instructions.
 debug=[]
 def lines(f,state,identifier,kind):
  if 'lines' not in f:return
  assert len(f['lines'])==sum(not row[0].endswith(':') for row in f.get('code',[]))
  debug.append(key+ref(state)+ref(identifier)+bytes([kind])+rows(u(k) for k in f['lines']))
 for p in o.get('property',[]):
  for f in p.get('function',[]):lines(f,'',p['header'][0],{'get':1,'set':2}[f['header'][0]])
 for block in o.get('state',[]):
  for f in block.get('function',[]):lines(f,(block['header'] or [''])[0],f['header'][0],0)
 db=bytes([1])+struct.pack('>Q',int(root['modifyTime'][0]))+rows(debug) if debug else bytes([0])
 time=int(os.environ.get('PSQ_BUILD_EPOCH',root['compileTime'][0]))
 return bytes.fromhex('fa57c0de03020001')+struct.pack('>Q',time)+string(h[0]+'.psc')+string('')+string('')+rows(map(string,pool))+db+fl+u(1)+key+struct.pack('<I',len(body))+body

def source_image(asm):
 """Compile a PSC's unmodified front-end output with portable debug metadata."""
 return assemble(parse(asm.read_text('utf8'),source_lines=True))

def functions(root):
 for state in root['object'][0]['state']:
  prefix=(state['header'] or [''])[0]
  for fn in state.get('function',[]):
   yield (prefix+'/'+fn['header'][0]).lower(),fn

def bind(fn,slots):
 # Only identifiers change; never substitute constants, properties or methods.
 from collections import defaultdict
 locals_=fn.get('local',[])
 before,after=defaultdict(list),defaultdict(list)
 for src,groups in [(locals_,before),(slots,after)]:
  for name,t in src:
   if re.fullmatch('::temp[0-9]+',name.lower()):groups[t.lower()].append(name.lower())
 target=dict(slots)
 remap={}
 for name,typ in locals_:
  key=name.lower()
  if key.startswith('::temp'):continue
  if target.get(key)!=typ.lower():return False
 for typ,names in before.items():
  if len(names)>len(after[typ]):return False
  remap.update(zip(names,sorted(after[typ],key=lambda n:int(n[6:]))))
 fn['local']=slots
 fn['code']=[[remap.get(a.lower(),a) for a in row] for row in fn.get('code',[])]
 return True

def compile_ir(path):
 k=path.stem.lower()+'.pex'
 root=parse(path.read_text('utf8'))
 slots=LAYOUT[k]
 for n,fn in functions(root):
  if n in slots and not k.startswith('psqenergysense'):bind(fn,slots[n])
 return root

HERE=Path(__file__).resolve().parent
LAYOUT=json.loads((HERE/'frame-slots.json').read_bytes())

def lower_ir(path,*,repair_morphs=True,legacy_trx=False):
 from dispatch44 import methods,lower,policies,npc_trx,sense
 from copy import deepcopy
 root=compile_ir(path)
 k=path.stem.lower()+'.pex'
 fs=dict(functions(root))
 for idx,(script,name,_,_) in enumerate(methods):
  if script+'.pex'!=k or idx>=32:continue
  a='/'+name[6:].lower();b='/'+name.lower()
  public=fs[a]
  if 13<=idx<=26:
   helper=deepcopy(public)
   helper['header'][0]=name
   if helper['return'][0].lower()=='none' and not any(t=='none' for s,t in LAYOUT[k][a]):
    helper['return']=[next(t for s,t in LAYOUT[k][a] if t in ('int','bool','float','string'))]
   assert bind(helper,LAYOUT[k][b])
   state=next(st for st in root['object'][0]['state'] if not st['header'])
   state['function'].append(helper)
  else:helper=fs[b]
  if idx in (28,29):npc_trx(helper,idx==28)
  policies(helper,idx)
  lower(public,helper,LAYOUT[k][a],idx)
  if 13<=idx<=26:sense(public,helper,idx)
  if idx in (0,3,6):
   from dispatch44 import quest
   quest(public,helper,idx)
 if k=='playersuccubusmenu.pex':
  from dispatch44 import panel_clones
  panel_clones(fs,LAYOUT[k])
 if k=='psqenergysensecontrollerscript.pex':
  f=fs['/onupdate']
  f['code']=[['JUMPT','Finished','done'],f['code'][0],['done:'],['RETURN','None']]
 from classic import classic
 for n,fn in fs.items():classic(k,n,fn,LAYOUT[k],repair_morphs=repair_morphs)
 if k=='playersuccubusquestscript.pex':
  from adapters import wrappers
  wrappers(fs,LAYOUT[k])
 if k=='playersuccubusmenu.pex':
  from menu_ir import menu
  menu(fs,LAYOUT[k],legacy_trx)
 return root

def emit(path):
 return assemble(lower_ir(path))

