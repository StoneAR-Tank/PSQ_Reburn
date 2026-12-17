"""Legacy expression evaluation order and VM register allocation."""
import json
from pathlib import Path
REG=json.loads(Path(__file__).with_name('registers.json').read_bytes())
def classic(k,n,f,slots,*,repair_morphs=True):
 script=k[:-4]
 if n not in slots:return
 ops=[r for r in f.get('code',[]) if not r[0].endswith(':')]
 code=f.get('code',[])
 def order(i,*perm):
  group=ops[i:i+len(perm)]
  p=next(j for j,r in enumerate(code) if r is group[0])
  assert code[p:p+len(perm)]==group
  code[p:p+len(perm)]=[group[j] for j in perm]
 def defaults(i,count):
  for r in ops[i:i+count]:
   assert r[0]=='CAST' and r[2].lower()=='none'
   call=ops[i+count]
   assert call[0] in ('CALLMETHOD','CALLSTATIC')
   call[call.index(r[1],4)]='None'
   code.pop(next(j for j,x in enumerate(code) if x is r))
 def array(i,temp):
  r=ops[i];assert r[0]=='ARRAYSETELEMENT'
  code.insert(next(j for j,x in enumerate(code) if x is r),['ASSIGN',temp,r[-1]])
  r[-1]=temp
 if script=='psqarousalsla' and n=='/modifyarousal':order(18,1,2,0)
 if script=='psqarousalng' and n=='/modifyarousal':
  assert ops[5][2].lower()=='modarousal'
  ops[5][3]='::temp5'
 if script=='psqlurecastscript' and n=='/onupdate':
  order(7,1,0);order(10,4,0,2,1,3);order(20,1,2,0)
 if script=='psqsemenpotioneffectscript' and n=='/oneffectstart':order(12,2,0,1)
 if script=='succubusdrainstaminaspellscript' and n=='/oneffectstart':defaults(7,1)
 if script=='succubusmasturbationspellscript' and n=='/oneffectstart':defaults(8,2);array(7,'::temp0')
 if script=='psqsuccubusnpcaliasscript':
  if n=='/rapeincidentoccurrence':order(1,1,0)
  if n=='/onhit':
   order(25,1,0);defaults(38,1);array(31,'::temp5');array(32,'::temp5')
 route54(k,n,f)
 hud50(k,n,f)
 if k=="psqplayeraliasscript.pex":alias54(n,f,slots)
 if k=="succubusheshinnscript.pex" and n=="/oneffectstart":timeline(f)
 if k=="psqaproposrepairscript.pex" and n=="/oneffectstart":apropos(f,repair_morphs)
 if script=="bb_pimpingandplayerquestutil":tdf(n,f,slots)
 if script not in REG or n not in REG[script]:return
 f['local']=slots[n]
 types=dict(slots[n])
 for pc,r in enumerate(x for x in f['code'] if not x[0].endswith(':')):
  for j,a in enumerate(r):
   idx=REG[script][n].get(str(pc),{}).get(str(j))
   if idx is not None:
    assert a.lower().startswith('::temp') and '::temp'+str(idx) in types,(n,pc,a,idx)
    r[j]='::temp'+str(idx)
  if r[0]=='ASSIGN' and r[1].startswith('::temp') and types[r[1]]=='bool':r[0]='CAST'

def route54(k,n,f):
 seq=f.get('code',[])
 def native(name,dest,*args):return ['CALLSTATIC','PSQGameplay54',name,dest,*args]
 def divert(pc,expected,*tail):
  ops=[r for r in seq if not r[0].endswith(':')]
  assert ops[pc][0]==expected
  if n=='/oneffectstart':
   seq.insert(next(i for i,r in enumerate(seq) if r is ops[16]),['damage:'])
  ops[pc][:]=['JUMP','native54']
  seq.extend([['RETURN','None'],['native54:'],*tail])
 if k=='psqsettlement50.pex':
  if n=='/award':divert(34,'CAST',native('PersistAward','recorded','player','award','experience'),['RETURN','recorded'])
  if n=='/writegrowth':divert(7,'NOT',native('PersistGrowth','::temp1','player','keys','actual'),['RETURN','::temp1'])
 if k=='psqpinkchainrouter.pex':
  factions=['::CurrentFollowerFaction_var','::ThrallFaction_var']
  if n=='/isfriendlyrecipient':divert(0,'COMPAREEQ',native('Friendly','::temp0','Recipient','Caster',*factions),['RETURN','::temp0'])
  if n=='/oneffectstart':divert(0,'NOT',native('HealChain','::temp0','akTarget','akCaster',*factions),['JUMPF','::temp0','damage'],['RETURN','None'])

def hud50(k,n,f):
 routes={
 ('succubusfeedscript.pex','/choosesex'):(0,'::temp2','TryStartFeed','::SexLab_var','SexActor'),
 ('succubusenergybarupdate.pex','/updateenergybar'):(0,'::temp1','PSQ50ApplyHud','Manpukudo','False'),
 ('succubusenergybarupdate.pex','/updateenergybarposition'):(0,'Ratio','PSQ50ApplyPosition'),
 ('succubusenergybarupdate.pex','/setenergybardisplaymode'):(0,'::temp0','PSQ50ApplyMode','Mode'),
 ('psqthralleyesaliasscript.pex','/startskillmonitor'):(15,'::temp1','TryStart','Target'),
 ('psqthralleyesaliasscript.pex','/onupdate'):(2,'::temp3','TryStart','Target')}
 if (k,n) not in routes:return
 pc,status,name,*args=routes[k,n]
 call=['CALLSTATIC','PSQThrall50',name] if name=='TryStart' else ['CALLMETHOD',name,'self']
 if name=='TryStartFeed':call=['CALLSTATIC','PSQSceneRoles042',name]
 seq=f['code']
 index=[j for j,r in enumerate(seq) if not r[0].endswith(':')][pc]
 first=seq[index]
 seq[index:index+1]=[['JUMP','fast50'],['resume50:']]
 seq.extend([['RETURN','None'],['fast50:'],call+[status,*args],['JUMPF',status,'vm50'],['RETURN','None'],['vm50:'],first,['JUMP','resume50']])

def apropos(f,repair_morphs):
 # Preserve the authored event's old save positions for 1.0023 and optional config.
 from dispatch44 import indexed
 ops,edges=indexed(f['code'])
 assert len(ops)==119 and ops[18][1].lower()=='hasaproposrepairintegration'
 assert ops[43][1].lower()=='getaproposactor' and ops[115][1].lower()=='updateabusetextures'
 def notice(msg):return ['CALLSTATIC','Debug','Notification','::nonevar','"'+msg+'"']
 def label(i):return 'repair'+str(i)
 seq=[]
 for j,row in enumerate(ops):
  seq.append(row[:-1]+[label(edges[j][0])] if row[0].startswith('JUMP') else row)
 ret=['RETURN','None']
 seq[30:40]=[ops[18],['JUMPT','::temp2',label(36)],ops[21],ret,['NOP'],['NOP'],
  ['PROPGET','Config','Registry','RepairConfig'],['JUMPF','RepairConfig','fallback'],['PROPGET','WearAndTearEnabled','RepairConfig','::temp2'],['JUMPT','::temp2',label(43)]]
 seq[40]=notice('Apropos 2 的损伤功能已关闭。请在其菜单中开启后再试。')
 seq[18:24]=[['CALLSTATIC','Quest','GetQuest','RegistryQuest','"Apropos2Actors"'],['CAST','Registry','RegistryQuest'],['JUMPT','Registry',label(24)],notice('未找到 Apropos 2 的损伤追踪任务，无法修复损伤。'),ret,['NOP']]
 if repair_morphs:seq[116:118]=[['JUMP','clearMorphs'],ret]
 f['code']=[x for j,r in enumerate(seq+[ret]) for x in ([label(j)+':'],r)]
 if repair_morphs:f['code'].extend([['clearMorphs:'],['CALLMETHOD','ClearWTMorphs','Patient','::nonevar'],ops[116],ret,ret])
 f['code'].extend([['fallback:'],ops[43],['JUMPF','::temp6','unready'],['PROPGET','Config','::temp6','RepairConfig'],['JUMPT','RepairConfig',label(38)],
  ['unready:'],notice('暂时读不到 Apropos 2 的损伤设置，请打开其菜单确认设置后再试。'),ret])

def timeline(f):
 from dispatch44 import indexed
 seq=f['code']
 ops,_=indexed(seq)
 assert ops[-1][1].lower()=='endappearanceedit'
 epoch=['ARRAYGETELEMENT','::temp2','Claim','1']
 def tick(name,*args):return ['CALLSTATIC','PSQPerf49',name,'::nonevar','OperationOwner','::temp2',*args]
 def finish(label,stage):
  seq.extend([[label+':'],['JUMPF','Direction',label+'End'],epoch,tick('Mark',stage),[label+'End:'],['RETURN','None']])
 finish('complete','2');finish('abort','3')
 active=False
 for j,r in enumerate(ops):
  if r[0]=='CALLMETHOD' and r[1].lower()=='runentryflow':active=True
  if r[0]=='RETURN' and active:r[:]=['JUMP','abort']
 def inline(r,label,block):
  pos=next(i for i,row in enumerate(seq) if row is r)
  seq[pos:pos+1]=[['JUMP',label],[label+'End:']]
  seq.extend([[label+':'],*block,['JUMP',label+'End']])
 acquire,=[r for r in ops if r[0]=='CALLMETHOD' and r[1].lower()=='acquiretransformafterload']
 assign,=[ops[j+1] for j,r in enumerate(ops) if r[0]=='CALLSTATIC' and r[2].lower()=='opentransformdirection']
 inline(acquire,'clock',[['CALLSTATIC','PSQPerf49','CastClock','AppearanceStarted'],acquire])
 inline(assign,'align',[assign,epoch,tick('Align','AppearanceStarted')])

def alias54(name,f,layout):
 from dispatch44 import indexed
 ops,edges=indexed(f.get('code',[]))
 def L(i):return 'slot'+str(i)
 def jump(i):return ['JUMP',L(i)]
 def call(method,result,*args):return ['CALLSTATIC','PSQGameplay54',method,result,*args]
 v='::nonevar';b='::temp1';q='::PSQ_var';ret=['RETURN','None']
 if name=='/onspellcast':
  assert ops[0][2].lower()=='utilitypower' and ops[4][1].lower()=='psqactivateutilitypower'
  f['local']=layout[name]
  f['code']=[call('UtilityPower','::temp4','akSpell'),['CAST','::temp0','::temp4'],['JUMPF','::temp0','end'],ops[4][:4]+['::temp4'],['end:']]+[ret]*42
  return
 if not ops:return
 seq=[r[:-1]+[L(edges[j][0])] if r[0].startswith('JUMP') else r for j,r in enumerate(ops)]+[ret]
 def block(i,kind,*rows):
  assert seq[i][0]==kind
  seq[i]=jump(len(seq));seq.extend(rows)
 if name=='/queueequipmentbodymorphrefreshcore':
  block(4,'ASSIGN',jump(15),jump(5))
  seq.extend([jump(len(seq)+4),['CAST','psqNativeQuestArgument',q],call('QueueRefresh',b,'psqNativeQuestArgument','BodyMorphRefreshQueued'),jump(13)])
 elif name=='/deferswapequipmentreactions':
  block(0,'CAST',jump(26),['JUMPF',b,L(15)],call('NeedsSubscription',b),['JUMPF',b,L(13)],jump(12))
  block(12,'CALLMETHOD',ops[12],call('Registered',v),jump(13))
  seq.extend([jump(len(seq)+4),['CAST','psqNativeQuestArgument',q],call('Busy',b,'psqNativeQuestArgument'),jump(18)])
 elif name=='/onpsqequipmentswapcomplete':
  block(25,'CALLMETHOD',call('Arm',v,'::temp4','Number'),ops[25],ret)
 elif name=='/onninodeupdate':
  block(11,'CALLSTATIC',call('Node',v),ops[11],jump(12))
 elif name=='/onupdate':
  block(19,'NOT',call('RefreshNext','::temp3','Complete','BodyMorphRefreshRetries','BodyMorphRefreshForce'),['COMPAREEQ','::temp0','::temp3','1'],['JUMPT','::temp0',L(25)],['COMPAREEQ','::temp0','::temp3','2'],['JUMPT','::temp0',L(36)],jump(38))
  block(38,'ASSIGN',call('Done',v),ops[38],jump(39))
 else:return
 f['code']=[x for i,r in enumerate(seq) for x in ([L(i)+':'],r)]+[[L(len(seq))+':']]

def tdf(n,f,slots):
 from dispatch44 import indexed
 if n not in ('/beginclientplayersex','/beginclientplayeraggressivesex','/checkifhookerdied'):return
 code=f['code']
 f['local']=slots[n]
 if n=='/checkifhookerdied':
  for r in code:r[:]=['::mangled_x_2' if a=='::mangled_x_0' else a for a in r]
  return
 regular=n=='/beginclientplayersex'
 # Evaluate receivers before implicit argument conversions. Stage array writes.
 arg='::temp21' if regular else '::temp40'
 rows=[]
 for r in code:
  if r[0]=='ARRAYSETELEMENT':
   rows.append(['ASSIGN',arg,r[-1]])
   r[-1]=arg
  if r[0] in ('CALLMETHOD','CALLSTATIC') and (r[1].lower() in ('addactor','getanimationsbytags') or r[2].lower()=='startpair') and rows[-1][0]=='CAST' and rows[-1][-1].lower()=='none':
   t=rows.pop()[1];r[r.index(t,4)]='None'
  if r[0]=='CALLSTATIC' and r[2].lower()=='getplayer' and rows and rows[-1][0]=='CAST':
   rows.insert(-1,r)
  elif r[0]=='CALLMETHOD' and r[1].lower()=='getactorref' and rows and rows[-1][0]=='CAST':rows.insert(-1,r)
  else:rows.append(r)
 f['code']=rows
 if not regular:return
 ops,edges=indexed(rows)
 assert len(ops)==398,len(ops)
 assert ops[390][0]=='CAST'
 ops[389],ops[390]=ops[390],ops[389]
 def label(i):return 'base'+str(i)
 def goto(i):return ['JUMP',label(i)]
 def at(i):return ops[i][:-1]+[label(edges[i][0])] if ops[i][0].startswith('JUMP') else ops[i]
 strict='psqDeferClientPayment046';success='::temp23'
 seq=[at(i) for i in range(len(ops))]+[['RETURN','None']]
 seq[0]=goto(len(seq))
 seq.extend([['CALLSTATIC','PSQSceneRoles042','Enabled',strict],['JUMPT',strict,label(63)],ops[0],goto(1)])
 for pc in (159,270,381):
  assert ops[pc][2].lower()=='startprepared'
  seq[pc+1]=goto(len(seq))
  seq.extend([['JUMPF',strict,label(len(seq)+3)],['CAST',success,ops[pc][3]],['JUMPF',success,label(392)],ops[pc+1],goto(pc+2)])
 seq[388]=goto(len(seq))
 seq.extend([['JUMPF',strict,label(len(seq)+66)],['CAST',success,'::temp35'],['JUMPF',success,label(392)]])
 start=len(seq)
 for i in range(63):
  seq.append(ops[i][:-1]+[label(start+edges[i][0])] if ops[i][0].startswith('JUMP') else ops[i])
 seq.extend([ops[388],goto(389)])
 f['code']=[x for i,row in enumerate(seq) for x in ([label(i)+':'],row)]
