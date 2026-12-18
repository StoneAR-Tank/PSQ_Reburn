from pathlib import Path
import sys,json,struct
d=Path(__file__).resolve().parent
prior=d.parent/'psq-panel48'
sys.path.insert(0,str(prior))
import generate as g
from lower import reachable
from generate import sym,fs,p,body,U,N,draw,ops,enc
# Use the exact winning page instruction streams, including current item labels and provider setters.
def section(label):
 i=next(i for i,(op,a,_) in enumerate(ops) if op=='eq' and a[-1]==(2,label))
 end=i+1+ops[i+1][1][-1][1]
 assert ops[end-1][0]=='jmp'
 return ops[i+2:end-1]
bodyrows=section('$PSQ_Page6')
other=section('$PSQ_Page3')
# TRX settings on older menu versions belong with the rest of body morphology.
a=next(i for i,(_,args,_) in enumerate(other) if (2,'$PSQ_SchlongSettings') in args)
b=next(i for i,(_,args,_) in enumerate(other) if (2,'$PSQ_PSQSuccubusEye') in args)
bodyrows+=other[a:b];other=other[:a]+other[b:]
pages={'Other':other,'Shape':bodyrows}
events=g.events
bindings={}; graph={}; taps=set()
def visit(k):
 if k in graph:return
 graph[k]=set()
 for op,args,_ in body(k)[-1]:
  if op=='method' and args[1]==(1,'self'):
   n=args[0][1].lower()
   if g.tap(n):taps.add(n);graph[k].add(n)
   elif ('',n) in fs:graph[k].add(('',n));visit(('',n))
for page in pages.values():
 for op,args,_ in page:
  if op!='method' or args[1]!=(1,'self'):continue
  name=args[0][1].lower()
  if g.tap(name):taps.add(name)
  if not name.endswith('optionst'):continue
  kind=name[3:-8];key=args[3][1]
  if kind not in events:continue
  dispatch={}
  for typ,event in zip(['commit'] if len(events[kind])==1 else ['open','commit'],events[kind]):
   k=g.keyfor(key.lower(),event.lower());assert k in fs,(key,k);dispatch[typ]=k
  k=g.keyfor(key.lower(),'onhighlightst')
  if k in fs:dispatch['info']=k
  bindings[key]=dispatch
  for k in dispatch.values():visit(k)
clones={k for actions in bindings.values() for k in actions.values()}
while True:
 old=len(clones)
 clones.update(k for k,children in graph.items() if any(isinstance(child,str) or child in clones for child in children))
 if len(clones)==old:break
def target(k):
 for prefix in ('Panel48_','Panel47_'):
  name=prefix+(k[0]+'_' if k[0] else '')+k[1]
  if ('',name.lower()) in fs:return name
 return 'Panel57_'+(k[0]+'_' if k[0] else '')+k[1]
g.clones=clones;g.taps=taps;g.cname=target;g.target_name=target
extra=[g.function(k) for k in sorted(clones) if ('',target(k).lower()) not in fs]
for name,page in pages.items():
 g.cname=lambda k:'Panel57_'+name if k==draw else target(k)
 g.page=page+[('ret',[(0,None)],b'\x1a\x00')]
 extra.append(g.function(draw))
routes=[]
for key,dispatch in sorted(bindings.items()):
 routes.append('{'+','.join(json.dumps(x) for x in [key,*[target(dispatch[t]) if t in dispatch else '' for t in ('open','commit','info')]])+'}')
(d/'native/PanelRoutes57.inc').write_text(',\n'.join(routes),'utf8')
src=(prior/'build_settings.py').read_text('utf8')
from generate import decode, functions, v, parse
from lower import reachable
exec(src[src.index('def rebuild('):src.index('def guarded(')])
functions_cache=fs
keep=['$PSQ_Page9','$PSQ_Page4','$PSQ_CompatibilityPage','$PSQ_Page10']
def edits(st,name,ops):
 e={}
 if not st and name=='onconfiginit':
  for i,(op,a,raw) in enumerate(ops):
   if op=='create':e[i]=[raw[:-5]+N(len(keep))]
   if op=='set':e[i]=[raw[:4]+N(keep.index(a[-1][1]))+raw[9:]] if a[-1][1] in keep else []
 if not st and name=='getversion':e[0]=[b'\x1a'+N(155)]
 if not st and name=='onpagereset':
  for i,(op,a,raw) in enumerate(ops):
   if op=='eq' and a[1]==(1,'Page') and a[-1][1] in {'$PSQ_Page1','$PSQ_Page2','$PSQ_Page3','$PSQ_Page5','$PSQ_Page6','$PSQ_Page7','$PSQ_Page8','$PSQ_GrowthPage','$PSQ_ThrallPage'}:
    e[i]=[b'\x0d'+sym.ref(a[0][1])+enc((5,False))]
 return [],e
edits.symbols=sym
out=rebuild(p,edits,extra)
(d/'payload/scripts/playersuccubusmenu.pex').write_bytes(out)
new=parse(out); funcs=functions(new)
for key,acts in bindings.items():
 for k in acts.values():assert ('',target(k).lower()) in funcs
print('New callbacks',len(extra),'wired controls',len(bindings))
