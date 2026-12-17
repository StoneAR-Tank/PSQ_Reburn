"""Source CFG layout for the timer, inventory and visibility APIs."""
from dispatch44 import indexed
ret=['RETURN','None']
none='::nonevar'
b='::temp0';c='::temp1';p='::PlayerRef_var';self_='self'
host='PSQNativeQuestArgument'
def call(mod,fn,dst,*a):return ['CALLSTATIC',mod,fn,dst,*map(str,a)]
def goto(i):return ['JUMP',i]
def jf(a,i):return ['JUMPF',a,i]
def jt(a,i):return ['JUMPT',a,i]
def eq(dst,x,y):return ['COMPAREEQ',dst,x,str(y)]
def C(*a):return call('PSQGameplay54',*a)
def V(*a):return call('PSQVis50',*a)
def F(*a):return call('PSQFlow50',*a)
def graph(f):
 ops,edges=indexed(f['code'])
 return [r[:-1]+[edges[i][0]] if r[0].startswith('JUMP') else r[:] for i,r in enumerate(ops)]
def slide(code,start):
 return [r[:-1]+[r[-1]+start] if r[0].startswith('JUMP') else r for r in code]
def finish(f,code):
 seq=[]
 for i,r in enumerate(code):
  seq.append(['vm'+str(i)+':'])
  if r[0].startswith('JUMP'):
   assert 0<=r[-1]<=len(code)
   r=r[:-1]+['vm'+str(r[-1])]
  seq.append(r[:])
 seq.append(['vm'+str(len(code))+':'])
 f['code']=seq
def redirect(code,i,*block):
 code[i]=goto(len(code));code.extend(block)
def typed(code):
 sites=[i for i,r in enumerate(code) if r[0]=='CALLSTATIC' and r[1]=='PSQVis50' and r[2]!='Available']
 assert sites
 code.append(goto(len(code)+1+3*len(sites)))
 for i in sites:
  r=code[i];assert r[4]=='self'
  redirect(code,i,['CAST',host,'self'],r[:4]+[host]+r[5:],goto(i+1))
def visibility(n,f):
 if 'code' not in f:return
 queued=['/queuebcngtransformskin','/queuebcngfutaskin','/queuetrxfutasize']
 events=['/onpsqbcngtransformskin','/onpsqbcngfutaskin','/onpsqtrxfutasize']
 accessory='/onpsqaccessoryvisibility';apply='/applyoriginalequipmentvisibility';end='/endappearanceedit'
 if n not in queued+events+[accessory,apply,end]:return
 orig=graph(f)
 if n==end:
  clock=orig+[ret]
  i,=[j for j,r in enumerate(orig) if r[0]=='ASSIGN' and r[1].lower()=='::appearanceeditbusy_var' and r[2].lower()=='false']
  redirect(clock,i,orig[i],call('PSQPerf49','Mark',none,'Owner','PSQLoadEpoch',1),goto(i+1))
  orig=clock
 length=len(orig);fast=orig+[ret]
 flag='::temp2' if n==accessory else b if n in (apply,end) else c
 if n==accessory:
  redirect(fast,72,V('Arm',flag,'self','::AppearanceOperationId_var','PSQLoadEpoch','Ticket'),jf(flag,len(fast)+3),ret,orig[72],goto(73))
 elif n==apply:
  pos=len(fast)
  redirect(fast,56,*[orig[j] for j in (70,71,86,87,88,93)],jt(b,pos+8),ret,V('Publish',b,'self','Owner','LoadEpoch','Existing','::temp4'),jf(b,pos+11),ret,orig[56],goto(57))
 elif n==end:
  for kind,method in enumerate(queued):
   i,=[j for j,r in enumerate(orig) if r[0]=='CALLMETHOD' and '/'+r[1].lower()==method]
   redirect(fast,i,V('MergeAtFinish',b,'self',p,kind,'Owner','PSQLoadEpoch'),jt(b,len(fast)+3),orig[i],goto(i+1))
 elif n in queued:
  kind=queued.index(n)
  i,=[j for j,r in enumerate(orig) if r[0]=='CALLMETHOD' and r[1].lower()=='sendmodevent']
  redirect(fast,i,V('Note',none,'self',p if not kind else 'Target',kind,'Ticket',orig[i][-1],0),orig[i],goto(i+1))
 else:
  kind=events.index(n)
  args=['self',p if not kind else 'Target',kind,'Ticket','Number']
  def note(stage):return V('Note',none,*args,stage)
  i=(2,11,9)[kind];pos=len(fast)
  assert orig[i][2].lower()=='wait'
  redirect(fast,i,V('Park',c,*args),jf(c,pos+6),call('Utility','Wait',none,'3.2'),V('Due',c,*args),jt(c,pos+6),ret,V('NeedsDelay',c,*args[:3]),jf(c,pos+9),orig[i],goto(i+1))
  fast[(8,16,11)[kind]]=V('CanRetry',c,'self',kind,'Number','Attempt')
  for i in ((49,),(42,82),(38,55))[kind]:
   if orig[i][0]!='RETURN':redirect(fast,i,note(1),orig[i],goto(i+1))
  i=(154,169,62)[kind];redirect(fast,i,note(2),orig[i],goto(i+1))
  if kind<2:
   i=(166,173)[kind];redirect(fast,i,note(5),orig[i],goto(i+1))
  for i,r in enumerate(orig):
   if r[0]=='RETURN':redirect(fast,i,note(3 if (kind==0 and i in (87,132)) or (kind==2 and i==65) else 4),ret)
  redirect(fast,length,note(6),ret)
 start=length+5
 seq=[goto(length+1),*orig[1:],ret,V('Available',flag),jt(flag,start),orig[0],goto(1)]+slide(fast,start)
 if n==accessory:redirect(seq,length-1,V('Available',flag),jt(flag,start+14),goto(14))
 typed(seq)
 if n==queued[1]:redirect(seq,0,call("PSQRaceCompatibility","IsUBEActor",c,"Target"),jf(c,seq[0][1]),ret)
 if n==events[0]:
  assert len(seq)==446
  seq.append(ret)
  redirect(seq,353,seq[186],seq[187][:-1]+['16777284'],jf(c,354),seq[416],F('ObserveSkin',c,host,p,'Ticket','Number','Wanted'),jf(c,354),ret)
 if n==end:
  assert len(seq)==202
  seq.append(ret)
  redirect(seq,155,seq[193],F('SkipCovered',b,host,p,'::temp4','Owner','PSQLoadEpoch'),jf(b,184),goto(158))
 finish(f,seq)

def gameplay(n,f):
 if 'code' not in f:return
 o=graph(f)
 seq=o+[ret]
 if n=='/acquireappearanceeditticket':
  assert len(o)==118
  start=len(seq)
  known=F('KnownSafe',b,'::temp3',p,'InitialEpoch')
  fast=[o[0],o[48],known,o[78],jf(b,22),o[1],o[2],jf(b,10),o[4],o[5],o[7],o[8],*o[10:14],jf(b,18),o[15],o[17],jf(b,22),*o[19:21],*o[22:]]
  redirect(seq,0,*slide(fast,start))
 elif n=='/refreshequipmentbodymorphs':
  redirect(seq,44,o[44],C('LocalRefresh',none,'Owner','PSQLoadEpoch'),goto(45))
  seq.append(ret)
  redirect(seq,44,F('CanReuseWeight',c,p,'Owner','PSQLoadEpoch'),jf(c,47),goto(45))
 elif n=='/refreshequipmentbodymorphsforequipment':
  redirect(seq,63,C('Polled','Status','Owner','Load','PSQEquipmentMorphTicket','::temp2'),goto(64))
  redirect(seq,86,C('SubmissionAction','Status','Owner','Load'),eq(c,'Status',2),jt(c,78),eq(c,'Status',0),jt(c,82),o[86],goto(87))
  redirect(seq,87,C('Submitted','PSQEquipmentMorphTicket','Owner','Load','::temp2'),goto(88))
 elif n=='/preparesuccubusmerchanttrade':
  redirect(seq,51,C('StockPlan','::temp6','Initialized','Now','Last'),['COMPAREGT',b,'::temp6','0'],jt(b,58),goto(93))
  redirect(seq,63,C('Stock',b,'Chest','Gold','::SuccubusRank_var'),jt(b,87),o[63],goto(64))
  redirect(seq,99,C('StockHours','Hours','Now','Last'),goto(107))
 elif n=='/syncthrallskillgrowth':
  assert o[51][2].lower()=='floatlistcopy'
  redirect(seq,51,call('PSQThrall50','ShouldCopy',c,'Target','OldLevels','NewLevels'),jf(c,52),o[51],goto(52))
 elif n=='/queuetrxfutaclothingifneeded':
  seq=o[:35]+o[37:39]+[eq(c,'Covered',c)]+[['NOP']]*3+o[41:]
 elif n=='/synctrxfutaclothing':
  seq=o[:74]+[jf(c,46),o[74]]
 elif n=='/becomesuccubus':
  redirect(seq,76,['CAST',host,'self'],C('SyncUtilities',none,host),goto(77))
  seq[len(o)]=goto(len(seq))
 else:return
 finish(f,seq)

def settlement(n,f):
 receipts={'/drainnpcracialtrait':1,'/drainhighestnpcskill':3,'/onfhuactivedigestdone':2,'/transferfhupooltopsq':1,'/waitforcompletedfhuthread':3,'/endfhutransfer':1,'/recordgrowthabsorption':0}
 if n not in receipts:return
 o=graph(f);s=o+[ret]
 flag=c if n=='/waitforcompletedfhuthread' else b
 t='::temp'+str(receipts[n])
 def S(*args):return call('PSQSettlement50',*args)
 def guard(pc,*body):
  fallback=len(s)+3+len(body)
  redirect(s,pc,call('SKSE','GetPluginVersion',t,'"PSQ Appearance"'),['COMPAREGTE',flag,t,'16777266'],jf(flag,fallback),*body,o[pc],goto(pc+1))
 def outcomes(*pairs):
  return [r for status,target in pairs for r in (eq(flag,t,status),jt(flag,target))]
 def cast(reg):return ['CAST','::temp'+str(reg),'self']
 if n=='/recordgrowthabsorption':
  redirect(s,0,cast(3),S('WriteGrowth',b,'::temp3',p,'Category','ValueName','Actual'),jt(b,len(o)),o[0],goto(1))
 elif n=='/endfhutransfer':guard(36,cast(2),S('Closed',none,'::temp2','Request'))
 elif n=='/waitforcompletedfhuthread':guard(27,cast(7),S('SuspendedWait',t,'::temp7','Inflater','Slot','Request','Owner',1),*outcomes((1,133),(2,72),(3,77),(5,130)))
 elif n=='/transferfhupooltopsq':
  guard(59,cast(4),S('Subscribe',none,'::temp4'))
  guard(80,['ASSIGN','Attempts','0'],cast(4),S('SuspendedWait',t,'::temp4','Inflater','Slot','Request','Owner',0),['COMPARELT',b,t,'1'],jt(b,81),eq(b,t,3),jf(b,len(s)+11),o[91],goto(95))
 elif n=='/onfhuactivedigestdone':
  guard(45,eq(b,'Claim',1),jf(b,len(s)+14),S('CheckReceipt',t,'::temp3','Target','StartingVaginal','StartingAnal','ReceiptRequest','ReceiptEpoch'),*outcomes((0,84),(1,55),(2,73),(-1,146)))
  guard(153,eq(b,'Claim',1),jf(b,len(s)+11),S('CommitCredit','Credit','::temp3','ReceiptRequest','ReceiptEpoch','Removed'),eq(b,'Credit','-2.0'),jt(b,150),['COMPARELT',b,'Credit','0.0'],jt(b,146),goto(166))
 elif n=='/drainnpcracialtrait':
  guard(51,S('Award','Award',p,'Target','Catalog','::SuccubusEXP_var'),goto(60))
  redirect(s,69,eq(b,t,5),jt(b,71),o[69],goto(70))
  for i,target in ((80,94),(99,102)):
   redirect(s,i,['ARRAYLENGTH',t,'Award'],eq(b,t,5),jt(b,target),o[i],goto(i+1))
  guard(104,['CAST','::temp8','SourceAward'],S('GrantRow','AwardRow','Catalog','::temp8'),['COMPARELT',b,'AwardRow','0'],jt(b,len(s)+15),*o[120:127],goto(133))
 else:
  for r in s:
   if r[0] in ('COMPAREEQ','CALLSTATIC'):r[:]=['2' if a.lower()=='::skilldrainmode_var' else a for a in r]
  guard(129,S('SettleAmounts','::temp5',p,'Target','ChosenSkill','PlayerLevel','Amount'),['ARRAYGETELEMENT','ActualGain','::temp5','0'],['ARRAYGETELEMENT','NewLevel','::temp5','1'],['COMPAREGT',b,'ActualGain','0.0'],jf(b,162),*o[143:151],S('SkillAmountText','::temp8','NewLevel'),*o[153:155],S('SkillAmountText','::temp10','ActualGain'),*o[157:159],goto(162))
 finish(f,s)

def inventory(n,f):
 if n not in ('/restoreoriginalwithreceipt','/restoreoriginalitemcore','/tryrestoreoriginalforload','/restoretransformequipment','/runnativeequipmentrestore'):return
 s=graph(f);types=dict(f['local'])
 for i,r in enumerate(s[:]):
  if n=='/restoreoriginalwithreceipt':
   if r[0]=='CAST' and r[2].lower()=='timing':
    redirect(s,i,r,jf(r[1],len(s)+4),['ARRAYLENGTH','ReceiptTimingLength','Timing'],['COMPAREGTE',r[1],'ReceiptTimingLength','3'],goto(i+1))
  elif r[0]=='CALLMETHOD' and r[1].lower() in ('restoreoriginalitemcore','restoreoriginalwithreceipt'):
   for j in (i-1,i-2):
    if j<0 or s[j][0]!='CAST' or s[j][2].lower()!='none' or s[j][1] not in r:break
    dest=s[j][1]
    s[j]=['ARRAYCREATE',dest,{'float[]':'1','armor[]':'2'}[types[dest.lower()]]]
 finish(f,s)
