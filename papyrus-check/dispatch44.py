"""Lower PSC helper bodies to Gameplay44 calls, retaining the old VM fallback."""
import re
from pathlib import Path
from collections import defaultdict
policy=(Path(__file__).resolve().parent.parent/'main/native/PolicyBodies44.inc').read_text('utf8')
methods=re.findall(r'\{"(\w+)","(PSQ44_\w+)",(\d+),(\w+)\}',policy)
bodies=dict(re.findall(r'int (\w+)\(Context& c,int pc\) \{(.*?)\n\}',policy,re.S))
assert len(methods)==36
def indexed(code):
 labels={};ops=[]
 for row in code:
  if row[0].endswith(':'):labels[row[0][:-1]]=len(ops)
  else:ops.append(row)
 edges={}
 for i,row in enumerate(ops):
  op=row[0]
  edges[i]=([labels[row[-1]]] if op.startswith('JUMP') else [])+([] if op in ('JUMP','RETURN') else [i+1])
 return ops,edges

def lower(public,helper,slots,index):
 script,name,sig,symbol=methods[index]
 body=bodies[symbol]
 entries={int(pc):bool(guard) for pc,guard in re.findall(r'case (\d+): (.*?)goto step',body)}
 nodes=set(map(int,re.findall(r'step(\d+): c.pc=',body)))
 ops,edges=indexed(helper['code'])
 # The hybrid fix folded step 1111 into 1110 in native code only.
 # The VM must still resume at the pre-folding expression.
 if index==9:
  assert ops[1111][0]=='PROPSET' and ops[1111][1].lower()=='allowhybrid'
  nodes.add(1111)
 if index==0:nodes.update(range(268,277))
 assert nodes and max(nodes)<len(ops)
 adj=defaultdict(set)
 for i in nodes:
  for j in edges[i]:
   if j in nodes:adj[i].add(j);adj[j].add(i)
 groups=[];todo=set(nodes)
 while todo:
  group=set();stack=[todo.pop()]
  while stack:
   i=stack.pop();group.add(i);more=adj[i]&todo;todo-=more;stack.extend(more)
  if not group.intersection(entries):raise ValueError('incompatible PSC control flow')
  groups.append(group)
 # The native generator emits connected regions in C++ definition order.
 order={int(k):i for i,k in enumerate(re.findall(r'step(\d+): c.pc=',body))}
 if index==9:order[1111]=order[1110]
 if index==0:
  for n in range(268,277):order[n]=order[267]
 groups.sort(key=lambda g:min(order[i] for i in g))
 at={i:'g'+str(min(g)) for g in groups for i in g}
 public['local']=slots
 ret=public['return'][0].lower()
 dest=next((s for s,t in slots+public.get('param',[]) if t.lower()==ret),None)
 if not dest:dest=next(s for s,t in slots if t in ('int','bool','float','string'))
 method=['CALLSTATIC',script,name] if 'static' in public['header'] else ['CALLMETHOD',name,'self']
 pub=[['JUMP','invoke']]
 for i,row in enumerate(ops):
  if index==9 and i==3077:row=['NOP']
  if i:pub.extend([['old'+str(i)+':'],row[:-1]+['old'+str(edges[i][0])] if row[0].startswith('JUMP') else row])
 pub.extend([['old'+str(len(ops))+':'],['RETURN','None'],['invoke:'],method+[dest]+[x[0] for x in public.get('param',[])],['RETURN',dest if ret!='none' else 'None']])
 public['code']=pub
 cursor='::psq44cursor';test='::psq44test'
 result=[];emit=result.append
 def mark(s):emit([s+':'])
 def jump(s):emit(['JUMP',s])
 empty={'int':'0','bool':'False','string':'""','float':'0.0'}.get(helper['return'][0].lower(),'None')
 def branch(items,path,other):
  if not items:jump(other);return
  m=len(items)//2;k,label=items[m]
  if len(items)>1:
   emit(['COMPARELT',test,cursor,str(k)]);emit(['JUMPT',test,path+'L'])
  emit(['COMPAREEQ',test,cursor,str(k)]);emit(['JUMPT',test,label])
  branch(items[m+1:],path+'R',other)
  if len(items)>1:mark(path+'L');branch(items[:m],path+'L',other)
 emit(['CALLSTATIC','SKSE','GetPluginVersion',cursor,'"PSQ Appearance"'])
 emit(['COMPAREGTE',test,cursor,str(0x0100002c)])
 emit(['JUMPF',test,'old0']);jump('p0')
 def original(i,row,prefix):
  if index==9 and i==3077 and prefix=='old':
   assert row[1].lower()=='setspell'
   emit(['NOP'])
  elif row[0].startswith('JUMP'):emit(row[:-1]+[prefix+str(edges[i][0])])
  elif row[0]=='RETURN' and ret=='none':emit(['RETURN',empty])
  else:emit(row)
 for i,row in enumerate(ops):
  mark('p'+str(i))
  if i in nodes:
   if i in entries:emit(['ASSIGN',cursor,str(i)]);jump(at[i])
  else:original(i,row,'p')
 mark('p'+str(len(ops)));emit(['RETURN',empty])
 for g in groups:
  label=at[min(g)];mark(label)
  game=any(entries.get(i,False) for i in g)
  emit(['CALLSTATIC','PSQGameplay44','Advance' if game else 'AdvancePure',cursor,str(index),cursor,sig])
  emit(['COMPARELT',test,cursor,'0']);emit(['JUMPT',test,'fallback'])
  exits=sorted({j for i in g for j in edges[i] if j not in g})
  if len(exits)==1:jump('p'+str(exits[0]))
  else:branch([(i,'p'+str(i)) for i in exits],label+'D','bad')
 mark('fallback');branch(sorted((-1-i,'old'+str(i)) for i in nodes),'fb','bad')
 mark('bad');emit(['RETURN',empty])
 for i,row in enumerate(ops):
  mark('old'+str(i));original(i,row,'old')
 mark('old'+str(len(ops)));emit(['RETURN',empty])
 from branch_check import verify
 verify(result,nodes,groups,lambda group:{j for i in group for j in edges[i] if j not in group})
 helper['code']=result

def npc_trx(fn,enter):
 # Legacy helper needs the original temporary allocation even across this call.
 seq=fn['code']
 start=next(i for i,r in enumerate(seq) if r[0]=='PROPGET' and r[1].lower()=='playersuccubusschlong')
 stop=next(i for i,r in enumerate(seq) if i>start and r[0]=='PROPGET' and r[1].lower()==('henshinboots' if enter else 'psqsuccubusboots'))
 seq[start]=['CALLMETHOD','EnterTRXTargetFuta' if enter else 'ExitTRXTargetFuta','::PSQ_var','::nonevar','Succu']+([] if enter else ['True'])
 for i in range(start+1,stop):
  if not seq[i][0].endswith(':'):seq[i]=['NOP']

def policies(fn,idx):
 for pc,row in enumerate(indexed(fn['code'])[0]):
  if idx==9 and row[0]=='PROPSET' and row[1].lower() in ('enabledrain','extractsemenpotion','enablesoultrap','enablefutanaripower'):
   row[-1]='False' if row[1].lower()=='enablefutanaripower' else 'True'

  if idx==28 and pc==208 and row[0]=='JUMPF':row[:]=['NOP']
  if idx in (28,29) and row[0]=='CALLMETHOD' and row[1].lower()=='setattackactoronsight':
   row[:]=['CALLSTATIC','PSQSettings59','SetSight',row[3],row[2],row[4]]

def sense(pub,fn,id):
 # Keep old resume positions by routing new calls through labelled continuation blocks.
 def tail(f,at,rows,tag,guard=False):
  seq=f['code']=[r[:] for r in f['code']];ops,_=indexed(seq)
  if guard:seq.append(['RETURN','None'])
  for i,r in enumerate(rows):
   if isinstance(r,int):rows[i]=ops[r][:]
  for pc in sorted({int(x[-1][1:]) for x in rows if len(x)>1 and x[-1].startswith('@')},reverse=True):
   if ['@'+str(pc)+':'] in seq:continue
   seq.insert(next(j for j,x in enumerate(seq) if x is ops[pc]),['@'+str(pc)+':'])
  ops[at][:]=['JUMP',tag]
  seq.append([tag+':']);seq.extend(rows)
 def call(n,d,*a):return ['CALLSTATIC','PSQGameplay54',n,d,*a]
 def method(n,d,*a):return ['CALLMETHOD',n,'self',d,*a]
 t='::temp0';ret=['RETURN','None'];x='::temp1'
 if id==13:
  for f in (pub,fn):
   ops,_=indexed(f['code'])
   for j,row in enumerate(ops):
    if row[0]=='CALLSTATIC' and row[2].lower()=='formlistadd':
     assert ops[j+1][1].lower()=='iscurrent'
     ext=str(j)
     tail(f,j+1,[j+1,['JUMPF',t,'drop'+ext],method('Eligible',t,'Target'),['JUMPT',t,'ok'+ext],['drop'+ext+':'],['CALLSTATIC','StorageUtil','FormListRemove','::temp4','::temp6','VisibleKey','::temp7','True'],ret,['ok'+ext+':'],['JUMP','@'+str(j+2)]],'post'+ext)
 if id==14:tail(pub,0,[call('ReleaseSlot','Tier','Slot'),['COMPAREGT','::temp2','Tier','-1'],['JUMPF','::temp2','@58'],2,3,['JUMP','@6']],'release',True)
 if id==15:tail(pub,0,[call('InsertCandidate',t,'Target'),['JUMPF',t,'@27'],ret],'insert',True)
 if id==16:
  tail(pub,0,[call('Scan',x,'Player','HumanKeyword'),['JUMP','@2']],'scan',True)
  ops,_=indexed(pub['code']);ops[17][:]=['NOP'];ops[18][:]=['NOP']
  current=[method('IsCurrent','::temp2'),['JUMPF','::temp2','fail']]
  tail(pub,23,current+[['CALLSTATIC','PSQSenseScene039','Current','::temp4','ScanCell','Player'],['JUMPF','::temp4','fail'],['CALLSTATIC','PSQSenseScene039','ScanNew',x,'Player','HumanKeyword','Targets']]+current+[['ASSIGN','ScanCell','::temp4'],['JUMP','@2'],['fail:'],ret],'safeScan')
 if id==17:tail(pub,0,[call('Eligible',x,'Target','Player','HumanKeyword'),['RETURN',x]],'eligible',True)
 if id==21:tail(pub,31,[['JUMPF',t,'endcheck'],['CALLSTATIC','PSQSenseScene039','Current','observedCell','ScanCell','Player'],['CAST',t,'observedCell'],['endcheck:'],31],'check')
 if id==22:tail(pub,84,[['JUMPF','akTarget','run'],['CALLMETHOD','GetParentCell','akTarget','ScanCell'],['run:'],84,ret],'init')
 if id==25:
  tail(pub,0,[['JUMPF','Target','invalid'],['JUMPF','Config','invalid'],8,9,['JUMPT',x,'invalid'],32,33,41,['CALLSTATIC','StorageUtil','GetFloatValue','Energy','::temp4','"PSQ_EnergyOfActor"','0.0'],['JUMP','tier'],['invalid:'],['RETURN','0'],['tier:'],['CALLSTATIC','PSQSenseScene039','HumanEnergyTier','::temp2','Target','Config','Thralls','::temp2','Now','::temp3','Energy'],['RETURN','::temp2']],'entry')
 if id==26:tail(pub,0,[call('Append','i','Source','Targets','Count'),['COMPAREGT',t,'i','-1'],['JUMPF',t,'@42'],['RETURN','i']],'append',True)




def panel_clones(fs,layout):
 for key in layout:
  if not key.startswith(('/panel47_','/panel48_','/panel57_')):continue
  if key.startswith(('/panel48_drainvaluemultipliers_', '/panel48_expgainedmultipliers_')):continue
  if key.startswith('/panel48_checked_'):
   fn=fs[key];calls=[r for r in fn['code'] if r[0].startswith('CALL')]
   valid,slot,member,matches,action=calls
   assert [r[2 if r[0]=='CALLSTATIC' else 1].lower() for r in calls[:4]]==['valid','expectedslot','getsuccubusthrall','matches']
   fn['local']=layout[key]
   fn['code']=[valid[:3]+['valid48','request47'],['JUMPT','valid48','verify'],['RETURN','None'],['verify:'],slot[:3]+['slot48','request47'],member[:3]+['target48','slot48'],matches[:3]+['valid48','request47','target48'],['JUMPT','valid48','execute'],['RETURN','None'],['execute:'],action,['RETURN','None']]
   continue
  name='/'+key[9:]
  if name not in fs:name=key[9:].replace('_','/',1)
  if name not in fs:continue
  if not fs[name].get('code'):continue
  if fs[key].get('param',[])[1:]!=fs[name].get('param',[]):continue
  plain=fs[name];clone=fs[key]
  ops,edges=indexed(plain['code'])
  keep=set();todo=[0]
  while todo:
   i=todo.pop()
   if i==len(ops) or i in keep:continue
   keep.add(i);todo.extend(edges[i])
  def transform(row):
   if name in ('/onoptionmenuopen','/onoptionmenuaccept','/onoptionhighlight'):
    if row[0]=='CALLPARENT':return ['NOP']
    ids={'bodyselectionoption':'701','transformbuffmodeoption':'702','digestionmodeoption':'703'}
    if row[0]=='COMPAREEQ' and row[-1].lower() in ids:return row[:-1]+[ids[row[-1].lower()]]
   if row[0]!='CALLMETHOD' or row[2].lower()!='self':return row
   n=row[1].lower();dest=row[3];args=row[4:]
   for method,svc,count in [('getstate','Key',0),('showmessage','Message',1),('setinfotext','Info',1)]:
    if n==method:return ['CALLSTATIC','PSQPanel47',svc,dest if svc!='Info' else '::nonevar','request47',*args[:count]]
   def send(service,*vals):return ['CALLSTATIC','PSQPanel47',service,'::nonevar','request47',*vals]
   if n=='setmenudialogoptions':return send('Choices',args[0])
   if n=='setsliderdialogrange':return send('Range',*args)
   if n in ('setmenudialogdefaultindex','setmenudialogstartindex','setcolordialogdefaultcolor','setcolordialogstartcolor'):
    return send('DialogInt','"default"' if 'default' in n else '"start"',args[0])
   if n in ('setsliderdialogdefaultvalue','setsliderdialogstartvalue','setsliderdialoginterval'):
    return send('DialogFloat','"start"' if 'start' in n else '"default"' if 'default' in n else '"step"',args[0])
   if n in ('addtextoptionst','addmenuoptionst'):return send('TextRow',*args,'"menu"' if 'menu' in n else '"text"')
   for kind in ('Slider','Toggle','Color'):
    if n=='add'+kind.lower()+'optionst':return send(kind+'Row',*args)
   if n.startswith(('setmenu','setslider','setcolor','settoggleoptionvalue','settextoptionvalue','forcepagereset')):return ['NOP']
   for prefix in (['panel48_','panel47_','panel57_'] if key.startswith('/panel57_') else ['panel48_','panel47_'] if key.startswith('/panel48_') else ['panel47_']):
    if '/'+prefix+n in fs:return ['CALLMETHOD',prefix+n,'self',dest,'request47',*args]
   return row
  default={'none':'None','bool':'False'}.get(clone['return'][0].lower(),'0')
  seq=[['CALLSTATIC','PSQPanel47','Valid','active47','request47'],['JUMPT','active47','L0'],['RETURN',default]]
  for j in sorted(keep):
   seq.append(['L'+str(j)+':'])
   row=ops[j]
   seq.append(row[:-1]+['L'+str(edges[j][0])] if row[0].startswith('JUMP') else transform(row))
  seq.append(['L'+str(len(ops))+':'])
  clone['code']=seq;clone['local']=layout[key]

def quest(pub,fn,idx):
 for f in (pub,fn):
  seq=f['code']=[r[:] for r in f['code']]
  ops,_=indexed(seq)
  def mark(j):
   name='pc'+str(j)
   if [name+':'] not in seq:
    seq.insert(next(m for m,r in enumerate(seq) if r is ops[j]),[name+':'])
   return name
  def after(j,rows):
   ops[j][:]=['JUMP','extra'+str(j)]
   seq.append(['extra'+str(j)+':']);seq.extend(rows)
  if idx==6:
   seq.append(['RETURN','False'])
   for j,r in enumerate(ops):
    if r[0]=='CALLMETHOD' and r[1].lower()=='getwornform' and r[-1]=='4':
     nxt=next(m for m in range(j+1,len(ops)) if ops[m][0]=='CALLMETHOD' and ops[m][1].lower()=='getwornform')
     assert ops[nxt][-1]=='524288'
     lab='wear'+str(j)
     after(j+1,[['JUMPF',r[3],lab],['CALLMETHOD','IsGTSoftbodySpecialBody','self','::temp1',r[3]],['JUMPT','::temp1',mark(nxt)],[lab+':'],ops[j+1][:],['JUMP',mark(j+2)]])
  if idx==3:
   for j,r in enumerate(ops):
    if r[0]=='CALLSTATIC' and r[2].lower()=='isubeactor':
     assert ops[j+5][1].lower()=='getselectedtrxfuta'
     after(j+2,[['CALLSTATIC','PSQUBEAttachment','Resolve','::temp4','Target'],['JUMPT','::temp4',mark(j+6)],['CALLSTATIC','Debug','Notification','::nonevar','"UBE 部件未就绪，请用 BodySlide 构建 UBE 的女性 SoS 或 TNG Addon。"'],['RETURN','False']])
    if r[0]=='CALLMETHOD' and r[1].lower()=='addspell' and r[4].lower()=='::poweroffutanari_var':r[:]=['ASSIGN',r[3],'False']
   if f is pub:
    b='b06Test';x='b06Form';n='b06Flag';player='::PlayerRef_var'
    def read(k):return ['CALLSTATIC','StorageUtil','GetIntValue',n,x,'"PSQ_B06_TRX_'+k+'Off"','0']
    after(0,[['COMPAREEQ',b,'Target',player],['JUMPF',b,'resume'],['CAST',x,player],['JUMPF','Transformed','human'],read('Succubus'),['JUMP','test'],['human:'],read('Human'),['test:'],['COMPAREEQ',b,n,'1'],['JUMPF',b,'resume'],['CALLSTATIC','PSQRaceCompatibility','IsUBEActor',b,player],['JUMPT',b,'resume'],['CALLSTATIC','StorageUtil','GetIntValue',n,x,'"PSQ_HasPenis"','0'],['COMPAREEQ',b,n,'1'],['JUMPF',b,'done'],['CAST','::temp6','None'],['CALLSTATIC','StorageUtil','GetFormValue','::temp6',x,'"PSQ_TRXFutaItem"','::temp6'],['JUMPF','::temp6','done'],['CALLMETHOD','RemoveTRXFuta','self','::nonevar','Target','True'],['done:'],['RETURN','False'],['resume:'],['JUMP','invoke']])
  if idx==0:
   for j,r in enumerate(ops):
    if r[0]=='CALLSTATIC' and r[2].lower()=='setfloatvalue' and r[-2]=='"PSQ_InternalSemen"':
     assert ops[j-1][0]=='FSUBTRACT' and ops[j-2][2].lower()=='getfloatvalue'
     ops[j-2][:]=['NOP'];ops[j-1][:]=['NOP']
     r[:]=['CALLMETHOD','TakeReserve044','self','Decrement','Decrement']
