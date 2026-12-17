"""Lower source compatibility adapters as out-of-line entry blocks."""
from dispatch44 import indexed
from copy import deepcopy

def wrappers(fs,slots):
 from scene_ir import lower
 for k in slots:
  if k in fs:lower(k,fs[k],slots[k])
 for key,fn in fs.items():
  if key in slots and key!='/quitsuccubuscompat34':features(key,fn,slots[key],fs)
 for key,fn in sorted(fs.items(),key=lambda pair:-len(pair[0])):
  if key not in slots:continue
  core=key.split('compat')[0]
  for ver in (35,38,39,40,41):
   body=core+'compat'+str(ver-1)
   if body not in fs or body==key:continue
   ops,_=indexed(fn.get('code',[]))
   if len(ops) not in (1,2) or ops[0][0]!='CALLMETHOD' or '/'+ops[0][1].lower()!=core+str(ver):continue
   old=fs[body]
   local=slots[key]
   if key not in ('/quitsuccubus','/psqreload','/queuedeferreddraindamage','/resetpsqsexscenestate','/psqstartsex') and sorted([a.lower(),t.lower()] for a,t in old.get('local',[]))!=sorted(local):continue
   result=fn['return'][0].lower()
   types=[result] if result!='none' else (['none','bool','int','float','string'] if ver==35 else ['none','int','bool','float','string'])
   dest=next((a for t in types for a,typ in local+fn.get('param',[]) if typ.lower()==t),local[0][0] if local else '::nonevar')
   seq=deepcopy(old['code'])
   if key=='/getcachedoutfitpart':seq=seq[:-9]


   first=next(r for r in seq if not r[0].endswith(':'))
   first[:]=['JUMP','adapter'+str(ver)]
   seq.extend([['RETURN','None'],['adapter'+str(ver)+':'],ops[0][:3]+[dest]+ops[0][4:],['RETURN',dest if result!='none' else 'None']])
   if key in ('/applypsqoutfitbodymodels','/applysuccubusoutfitselectioncore'):
    saved,_=indexed(seq)
    saved[930 if key=='/applypsqoutfitbodymodels' else 152][:]=old['preserved']
   if key=='/beginpsqloadsession':
    flag='::EnableRankShoutCooldownBonus_var'
    update,*_=[r for r in fs['/resetrankshoutcooldownbonus']['code'] if r[0]=='CALLMETHOD' and r[1].lower()=='updaterankshoutcooldownbonus']
    ops2,_=indexed(seq)
    for r,entry in zip(ops2,[['JUMPT',v,'adapter35'] for v in (flag,'::UninstallPrepared_var','::UninstallCleanupBusy_var')]+[['ASSIGN',flag,'True'],update,['JUMP','adapter35']]):r[:]=entry
   fn['local']=local;fn['code']=seq
   break

 features('/quitsuccubuscompat34',fs['/quitsuccubuscompat34'],slots['/quitsuccubuscompat34'],fs)

 for k in slots:
  if k in fs:lower(k,fs[k],slots[k],True)
 for k in ('/psqorgasmcorecompat34','/psqorgasmseparatecorecompat34'):
  ops,_=indexed(fs[k]['code'])
  ops[206 if 'separate' in k else 203][:]=['ASSIGN','::temp7','::temp7']

def features(n,f,slots,fs):
 from flow_ir import visibility,gameplay,settlement,inventory
 settlement(n,f);inventory(n,f)
 gameplay(n,f)
 visibility(n,f)
 seq=f.get('code',[]);ops,_=indexed(seq)
 def label(pc):
  i=next(i for i,r in enumerate(seq) if r is ops[pc])
  seq.insert(i,['slot'+str(pc)+':'])
  return 'slot'+str(pc)
 ret=['RETURN','None']
 if n=='/acquireappearanceeditticket':ops[131][-1]='vm135'
 if n=='/getselectedsuccubustattootexture':
  ops[9][:]=['ASSIGN','::temp0','0'];ops[10][:]=['ASSIGN','::temp2','""']
 if n in ('/becomesuccubus','/quitsuccubuscompat34'):
  for row in ops:
   if row[0]=='CALLMETHOD' and (n=='/becomesuccubus' or '::detectarousalcloakspell_var' in [a.lower() for a in row]) and any(x.lower() in ('::detectarousalcloakspell_var','::succubusspelllearningmsgboxspell_var','::fortifymsgboxspell_var') for x in row):row[:]=['NOP']
 if n=='/gettransformprotectedarmor':
  f['local']=slots
  f['code']=[['JUMP','lookup'] for _ in range(99)]+[['lookup:'],['CALLMETHOD','GetProtectedArmor42','self','Expanded'],['RETURN','Expanded']]
 if n=='/invalidatetransformappearancecache':
  assert ops[2][1].lower()=='transformprotectedarmorcache'
  ops[2][:]=['JUMP',label(3)]
 if n=='/getcachedoutfitpartcompat38':
  first=ops[0][:];ops[0][:]=['JUMP','tail']
  seq.extend([['tail:'],['COMPAREEQ','::temp0','Selection','2'],['JUMPF','::temp0','pass'],['COMPAREEQ','::temp0','Part','4'],['JUMPF','::temp0','pass'],ret,['pass:'],first,['JUMP',label(1)]])
 if n=='/applypsqoutfitbodymodelscompat37':
  assert ops[930][1].lower()=='setpsqoutfitbodymodel'
  f['preserved']=ops[930][:]
  ops[930][:]=['JUMP',label(931)]
 if n=='/applysuccubusoutfitselectioncorecompat39':
  assert ops[152][0]=='COMPAREEQ'
  f['preserved']=ops[152][:]
  ops[152][:]=['CALLMETHOD','MissingRequiredTail42','self','::temp0','Next4']
 if n=='/psqactivateutilitypower':
  assert len(ops)==406
  for i in [*range(16,22),*range(131,174),*range(201,217)]:ops[i][:]=['NOP']
  for i,v in [(22,1),(26,1),(174,2)]:ops[i][-1]=str(v)
  ops[63][:]=['ASSIGN','::temp0','True']
  for r in ops[229:]:r[:]=ret
 if n=='/getmanagedabilityspell':
  for r in ops:
   if r[0]=='RETURN' and r[1].lower() in ('::fortifymsgboxspell_var','::succubusspelllearningmsgboxspell_var'):r[:]=ret
  seq[:0]=[['COMPAREEQ','::temp1','Index','13'],['JUMPF','::temp1','ability'],ret,['ability:']]
 if n=='/hasaproposrepairintegration':
  ops[16][:]=['CALLSTATIC','Quest','GetQuest','Registry','"Apropos2Actors"']
  for r in ops[17:19]:r[:]=['NOP']
 if n=='/quitsuccubuscompat34':
  assert ops[761][1].lower()=='removespell'
  ops[761][:]=['JUMP','sync']
  seq.extend([['syncQuest:'],['JUMP','syncExit'],['sync:'],['CAST','psqNativeQuestArgument','self'],['CALLSTATIC','PSQGameplay54','SyncUtilities','::nonevar','psqNativeQuestArgument'],['JUMP',label(762)],['syncExit:']])
 if n in ('/succubuslevelup35','/succubuslevelupcompat34','/setsuccubuslevel'):
  r=ops[{'/succubuslevelup35':290,'/succubuslevelupcompat34':159,'/setsuccubuslevel':49}[n]]
  assert r[1].lower()=='addspell'
  r[:]=['ASSIGN',r[3],'False']
