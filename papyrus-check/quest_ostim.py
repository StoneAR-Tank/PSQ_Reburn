"""Compile the OStim quest from source modules, linking only declared exports."""
from standalone import standalone
import copy,json

from scene_ir import *
from standalone import LEGACY_ENTRY_POINTS
import re
def build(s,removed):
 n='playersuccubusquestscript'
 LEGACY_ENTRY_POINTS[n]=set('bootstrapsexlab islegacyseparateorgasmmode moannowait getfhuliveinflater waitforcompletedfhuthread countfhuplayerjobs transferfhupooltopsq transferallfhutopsq recoverfhutransfer onfhuactivedigestdone registereff canuseeff'.split())
 v=s.root/'main/papyrus/variants/ostim044'
 modules=json.loads((v/'quest-layers.json').read_bytes())
 def layer(i):
  d=s.root/'out'/('quest-'+str(i));d.mkdir(exist_ok=True)
  if i==43:
   source=v.parent/'ostim043/source'
   text=(source/(n+'.psc.in')).read_text().replace("Event PSQ","Function PSQ").replace("EndEvent","EndFunction").replace(' Native\n','\nEndFunction\n')
   (d/'PSQOStimBridge.psc').write_bytes((source/'PSQOStimBridge.psc.in').read_bytes())
  elif i==42:
   text=(s.root/'main/papyrus'/(n+'.psc')).read_text()
   for part in re.finditer(r'(?ims)^Function (\w+)\(.*?^endfunction',(v/'callbacks.inc').read_text()):
    text,count=re.subn(r'(?ims)^Function '+part[1]+r'\(.*?^endfunction',lambda _:part[0],text)
    assert count==1
  else:
   text=(v/('quest'+str(i)+'.psc.in')).read_text()
   for api in ['OThread','OActor','PSQOStimBridge','OActorUtil']:
    (d/(api+'.psc')).write_bytes((s.root/'out/bridge-src'/(api+'.psc')).read_bytes())
  (d/(n+'.psc')).write_text(text)
  s.compile(d,[n+'.psc'],[s.root/'main/papyrus',s.sdk/'legacy',s.sdk.parent/'ostim-headers',s.root/'out/bridge-src'],d)
  return s.parse((d/(n+'.pas')).read_text('utf8'))

 LEGACY_ENTRY_POINTS[n].update({pre+m+post for m in 'psqstartsex psqendsex psqorgasmcore psqorgasmseparatecore psqpplusorgasm processpplusorgasm tryendexhaustedfastscene'.split() for pre in ('','psqoriginal_') for post in ('','35','compat34')}|{'psqoriginal_'+m for m in 'triggersex fishery registerfish registersuccubusevents getsexlabframeworkstatus'.split()})
 tree=copy.deepcopy(s.lower_ir(s.asm/(n+'.pas')))
 obj=tree['object'][0]
 fs=dict(s.functions(tree))
 for k in ['readsexlabcount044','receiptseparate048','samplesexlab044','separateclock044','skipscenetarget044','skipseparatetarget044']:fs.pop('/'+k)
 frag=(v.parent/'ostim043/fragments/playersuccubusquestscript.inc').read_text()
 def names(f):return set(re.findall(r'(?mi)^(?:\w+(?:\[\])? )?(?:function|event) (\w+)\(',f.lower()))
 for field in layer(43)['object'][0]['variable']:
  if field['header'][0].lower() in ['psqostimowner','psqostimthread','psqostimtoken','psqostimending']:obj['variable'].append(field)
 for k in sorted(set(re.findall('self.psqoriginal_(\\w+)',frag.lower()))|{'onupdate'}):
  old=copy.deepcopy(fs['/'+k]);old['header'][0]='PSQOriginal_'+old['header'][0]
  fs['/psqoriginal_'+k]=old
 def use(i,keys):
  funcs=dict(s.functions(layer(i)))
  for k in keys:fs['/'+k]=funcs['/'+k]
 use(43,names(frag))
 old42=dict(s.functions(layer(42)))
 for k in ['psqorgasm','psqorgasmseparate']:
  for ver in ['35','compat34']:
   fs['/'+k+ver]=old42['/'+k+ver]
 def wrap(key,name):
  old=fs['/'+name+'compat34'];f=fs['/'+key]
  f['local']=copy.deepcopy(old['local'])
  result=f['return'][0].lower()
  dest=next(x for t in ([result] if result!='none' else ['none','bool','int','float','string']) for x,typ in f['local'] if typ.lower()==t)
  z=graph(old)
  z[0]=goto(len(z)+1)
  finish(f,z+[ret,method(name+'35',dest,*[x for x,t in f.get('param',[])]),['RETURN',dest if result!='none' else 'None']])
 for k in ['psqorgasm','psqorgasmseparate','getfastmodependingcallbacks','releasefastmodecallback','isfastmodeclosingscene']:wrap(k,k)
 wrap('psqoriginal_resetpsqsexscenestate','resetpsqsexscenestate')
 for key in ('equiptrxfuta','gettrxfutalabel'):
  f=fs['/'+key];f['local']=[r for r in f['local'] if not r[0].lower().startswith('b06')]
  z=graph(f);z[0]=z[-1];finish(f,z[:-20 if key=='equiptrxfuta' else -11])
 # Classic allocates registers across methods and casts both sides of lazy booleans.
 for name,(slots,temps) in json.loads((v/'quest-registers.json').read_bytes()).items():
  f=fs['/'+name];f['local']=slots
  if name=='registerfish':
   z=graph(f);assert z[107][0]=='ARRAYSETELEMENT'
   finish(f,expand(z,{107:[assign(temp(60),'FishActor'),z[107][:-1]+[temp(60)]]}))
  registers=iter(temps)
  for row in f['code']:
   if row[0]=='ASSIGN' and all(x.startswith('::temp') for x in row[1:]):row[0]='CAST'
   for j,t in enumerate(row):
    if t.lower().startswith('::temp'):row[j]=temp(next(registers))
  assert next(registers,None) is None
  if name=='registersuccubusevents':
   z=graph(f);finish(f,z[:1]+slide(z[7:],-6))
  fs['/'+name]=f

 obj['state'][0]['function']=[v for k,v in fs.items() if k.startswith('/')]
 standalone(tree,removed)
 fs=dict(s.functions(tree))
 for k,f in fs.items():
  m=k[1:]
  for r in f.get('code',[]):
   op=[x.lower() for x in r]
   if m in s.ward and op[:3]==['callstatic','skse','getpluginversion'] and op[4:]==['"psq appearance"']:r[:]=['ASSIGN',r[3],'-1']
   elif (m in s.hide and op[:2]==['callmethod','getoriginalequipmenthideenabled']) or (m=='endappearanceedit' and op[:3]==['callstatic','psqvis50','available']):r[:]=['ASSIGN',r[3],'False']
  s.standard(m,f)
  if m in ('getsceneframeworkmode','setsceneframeworkmode','getvictimrace','issexlabpplus'):
   f['local']=[];f['code']=[['RETURN',{'getsceneframeworkmode':'2','getvictimrace':'"None"'}.get(m,'False')]]
  if m=='getsceneframework':
   f['local']=[['Ready','Bool']];finish(f,[call('PSQOStimBridge','Installed','Ready'),jf('Ready',3),['RETURN','2'],['RETURN','-1']])
  if m in ('getsexlabframeworkstatus','triggersex','registerfish'):
   z=graph(f);idx,=[i for i,r in enumerate(z) if r[0]=='COMPAREEQ' and r[2].lower()=='framework' and r[3]=='1']
   end=z[idx+1][-1];z[idx:end]=[['NOP'],goto(end)]+[['NOP']]*(end-idx-2);finish(f,z)
 for i,keys in modules.items():use(i,keys)
 obj['state'][0]['function']=[v for k,v in fs.items() if k.startswith('/')]
 for k in ['/finishscene044','/psqostimend','/drainreceipts044']:
  f=fs[k];z=graph(f)
  if k=='/finishscene044':
   z.append(ret)
   redirect(z,58,method('FinishTargets048','cleaned','people','tid','epoch','generation'),goto(90))
   redirect(z,95,Q('EndMetrics','timing','tid','epoch','generation','timing'),z[95],goto(96))
  elif k=='/psqostimend':
   z.append(ret);redirect(z,132,z[132],Q('MarkEnd',none,'owner','epoch','generation'),goto(133))
  else:z[44]=method('PayBurst048',none,'source','tid','epoch','gen','owner','data','clock')
  finish(f,z)
 for k,f in fs.items():
  for r in f.get('code',[]):
   for j,x in enumerate(r):
    if x in ('"; SexLab="','"[PSQ SLCompat] P+ orgasm: tid="'):r[j]={'"; SexLab="':'"OStim active="','"[PSQ SLCompat] P+ orgasm: tid="':'"[PSQ OStim] settlement: tid="'}[x]
    if x=='"Data/SKSE/Plugins/BodyChangeNG.dll"':r[j]=x.replace('.dll','distribution-README.txt')
 f=fs['/registerfish'];z=graph(f)
 guard=next(r[1] for r in reversed(z[:108]) if r[0]=='JUMPF')
 z[108:111]=[method('RegisterCandidate044',guard,'FishActor'),jf(guard,len(z)),['NOP']]
 finish(f,z)

 assert s.emit(s.A['11_OStim/scripts/'+n+'.pex'],s.assemble(tree))
 extra=json.loads((v/'ui-terms.json').read_bytes())
 for i in range(4):
  h=next(v for k,v in s.A.items() if k.lower()=='20_options/ostim/group00'+str(i+1)+'/scripts/'+n+'.pex')
  cat=[c for name,t,c in s.rows.values() if name==n+'.pex' and t=='locale'][-i-1]
  ir=copy.deepcopy(tree)
  for key,fn in s.functions(ir):
   terms=cat.get(key,{})|{a:b[i] for a,b in extra.items()}
   for r in fn.get('code',[]):
    for j,x in enumerate(r):
     if x.startswith('"') and s.unquote(x) in terms:r[j]=json.dumps(terms[s.unquote(x)],ensure_ascii=False)

  assert s.emit(h,s.assemble(ir)),i
 print('verified OStim quest x5')
