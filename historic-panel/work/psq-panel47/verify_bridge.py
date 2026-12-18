"""Check the final script ABI and exercise the generated equipment write paths."""
from bridge import *
from lower import reachable
q=parse((d/'payload/scripts/playersuccubusmenu.pex').read_bytes());qf=functions(q)
api=parse((d/'legacy/PSQPanel47.pex').read_bytes());af=functions(api)
for k,fn in qf.items():
 if not k[1].startswith('panel47_'):continue
 _,_,_,args,locals_,_,_,ops=decode(q,fn)
 assert args[0]==('request47','int')
 for op,a,_ in ops:
  if op=='static' and a[0]==(1,'PSQPanel47'):
   signature=decode(api,af['',a[1][1].lower()])[3];assert len(signature)==len(a)-3,(k,a)
  if op=='method' and a[0][1].lower().startswith('panel47_'):
   signature=decode(q,qf['',a[0][1].lower()])[3];assert len(signature)==len(a)-3,(k,a)
def run(key,arguments,valid,matches,table,writes):
 fn=qf['',key.lower()]
 _,_,_,args,locals_,_,_,ops=decode(q,fn);env=dict(zip([n for n,t in args],arguments));types=dict(args+locals_)
 def val(x):return env.get(x[1],x[1]) if x[0]==1 else x[1]
 i=0
 while i<len(ops):
  op,a,_=ops[i];n=[x[1] for x in a];vls=[val(x) for x in a];advance=1
  if op in ('jmp','jmpf','jmpt'):
   if op=='jmp' or bool(vls[0])==(op=='jmpt'):advance=vls[-1]
  elif op=='ret':return
  elif op=='nop':pass
  elif op=='propget':env[n[2]]=7
  elif op in ('cast','assign','not','strcat','gt','gte','lt','eq'):
   x=vls[1];y=vls[2] if len(a)>2 else None
   if op=='cast':value=str(x) if types.get(n[0])=='string' else x
   elif op=='not':value=not x
   elif op=='assign':value=x
   elif op=='strcat':value=str(x)+str(y)
   elif op=='gt':value=x>y
   elif op=='gte':value=x>=y
   elif op=='lt':value=x<y
   else:value=x==y
   env[n[0]]=value
  elif op in ('static','method'):
   name=(n[1] if op=='static' else n[0]).lower();params=vls[3:];value=None
   if name.startswith('panel47_') and name!='panel47_applyplayerwingchoice':
    run(name,params,valid,matches,table,writes)
   elif name=='valid':value=valid
   elif name=='isoutfitmenuidentitycurrent':value=matches
   elif name=='intlistcount':value=len(table)
   elif name=='intlistget':value=table[params[-1]]
   elif name=='setindependenttransformpart':writes.append(tuple(params));value=True
   elif name in ('applyplayerwingchoice','panel47_applyplayerwingchoice'):writes.append((5,params[1] if name.startswith('panel47_') else params[0]))
   elif name in ('beginappearanceedit','isappearanceoperationcurrent'):value=True
   elif name in ('message','endappearanceedit','getindependentpartlabel'):pass
   else:raise AssertionError((op,name))
   env[n[2]]=value
  else:raise AssertionError(op)
  i+=advance
for part,key in enumerate(('TransformPart0','TransformPart1','TransformPart2','TransformPart3','TransformPart4','SwitchWings')):
 impl=cname(bindings[key]['commit'])
 for source in (2,105):
  for valid,identity,idx,expected in [(True,True,1,source),(True,False,1,None),(False,True,1,None),(True,True,3,None),(True,True,0,0)]:
   writes=[];run(impl,[77,idx],valid,identity,[0,source],writes);assert writes==([] if expected is None else [(part,expected)]),(key,writes)
print('All adapter call signatures match. All six slots preserved filtered IDs, stale-list rejection and independent clearing.')
