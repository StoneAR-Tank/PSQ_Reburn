"""Legacy save-frame calling convention and scene service intrinsic selection.
All positions refer to the unexpanded source CFG, never a binary offset.
"""
from flow_ir import *

def expand(s,edits):
 # Every incoming edge targets the first instruction of the expansion.
 offsets={};out=[]
 for i,r in enumerate(s):
  offsets[i]=len(out);out.extend(edits.get(i,[r]))
 offsets[len(s)]=len(out)
 return [r[:-1]+[offsets[r[-1]]] if r[0].startswith('JUMP') else r[:] for r in out]

def assign(x,y):return ['ASSIGN',x,y]
def method(fn,d,*args):return ['CALLMETHOD',fn,'self',d,*args]
def Q(*a):return call('PSQSceneQueue',*a)
def temp(i):return '::temp'+str(i)
def lower(n,f,slots,late=False):
 if not f.get('code'):return
 s=graph(f)
 if late:
  if n in ('/psqorgasmcore','/psqorgasmseparatecore'):
   s[0:2]=[assign('settlementGeneration044','FastModeCallbackGeneration'),s[0]]
   sep='separate' in n
   s[192 if sep else 189]=eq(b,temp(8),p)
   if sep:s[159]=call('Utility','GetCurrentRealTime',temp(2))
  elif n=='/psqstartsex':s[23]=assign('actors',temp(4))
  elif n=='/quitsuccubus':s[835]=['NOP']
  elif n in ('/oninit','/psqreload'):
   def defaults(**values):return [assign('::'+k+'_var',v) for k,v in values.items()]
   enable=[jt('::UninstallPrepared_var',5),jt('::UninstallCleanupBusy_var',5)]+defaults(EnableDrain='True',EnableSoulTrap='True',ExtractSemenPotion='True')
   energy=defaults(SatiationEffectMode='1',EnableSatiationEffect='True',EnableSatiationNotification='True',EnergyConsumptionPerMax='14.0')
   if n=='/oninit':s=enable+energy+slide(s,9)
   else:
    s=defaults(ContinuousAbilityMode='1',EnableEnergyConsumingBySuccubusSpell='False')+[method('UnregisterForAllKeys',none),goto(46)]+slide(enable,4)+slide(s,9)+energy+[goto(38),goto(49),['CAST',host,'self'],C('SyncUtilities',none,host),goto(4)]
    s[9]=goto(40)
  else:return
 elif n in ('/psqstartsexcompat34','/psqstartsex35'):
  j=23 if 'compat' in n else 57
  changes={j:[method('CopyRoster044','actors',s[j][-1])],j+1:[]}
  if j==23:changes[58]=[jf('IsRape',58),['ARRAYGETELEMENT',temp(7),'actors','Aractor'],assign(b,'False'),goto(58),s[58]]
  else:changes[130]=disabled()
  s=expand(s,changes)
  if j==23:s[57][-1]=s[60][-1]=61
 elif n=='/psqendsex35':s=expand(s,{103:disabled()})
 elif n=='/psqendsexcompat34':s=expand(s,{69:[s[69],assign(b,'False'),s[69]]})
 elif n=='/resetslots35':s=expand(s,{i:[assign(temp(2),'EmptySlots'),['RETURN',temp(2)]] for i,r in enumerate(s) if r[0]=='RETURN'})
 elif n in ('/psqorgasmcore35','/psqorgasmseparatecore35'):
  for i,r in enumerate(s):
   if r[0]=='CALLMETHOD' and r[1].lower() in ('skipscenetarget044','skipseparatetarget044'):pos=i-1
   if r[0]=='CALLMETHOD' and r[1].lower()=='actoralias' and i>210 and r[3].lower()==temp(10):s[i]=assign(temp(10),'Temp35_temp7')
  assert s[pos][0]=='ARRAYGETELEMENT'
  s=expand(s,{pos:[]})
 elif n=='/succubusdrain35':
  assert len(s)==503
  reward,=[i for i,r in enumerate(s) if r[0]=='ARRAYGETELEMENT' and r[2].lower()=='settlement' and r[-1]=='1']
  s.append(ret)
  for site,action,value in [(79,32,119),(173,87,reward)]:
   pay=[s[91],s[94],method('PriceDrain048','Settlement','Target',temp(6),temp(11))] if site==79 else []
   redirect(s,site,*pay,s[114],eq(temp(7),b,2),jf(temp(7),len(s)+len(pay)+10),s[115],s[109],s[110],s[value],s[value+1],assign('Action35',str(action)),goto(33),s[site],goto(site+1))
 elif n=='/psqactivateutilitypower':
  s[107:109]=[['NOP'],method('TakeReserve044','Rate','Rate')]
  s[177]=s[182]=assign(b,'False')
  s[195:198]=[['CALLMETHOD','Remove','::SuccubusNightEyeOutroFXIMOD_var',none],['CALLMETHOD','Apply','::SuccubusNightEyeIMOD_var',none,'::SuccubusNightEyeStrength_var'],['NOP']]
  s[217:229]=[ret]*12
 elif n=='/buildequipmentswapplanlegacy29':
  for i in (45,55,164,189,196):s[i][-1]='7'
  v=temp(6);u=temp(10);d=temp(4);m=temp(8);g='CrownSetting'
  def form(i):return call('Game','GetFormFromFile',u,i,'"PSQ PlayerSuccubusQuest.esm"')
  redirect(s,111,eq(b,'Family',0),jf(b,517),form(52272),['CAST',g,u],['CAST',b,g],jf(b,517),['CALLMETHOD','GetValueInt',g,v],['COMPAREGT',b,v,'0'],jf(b,517),['COMPARELTE',b,v,'12'],jf(b,517),call('Game','GetModByName',m,'"WeiLong.esp"'),['COMPARELT',b,m,'255'],jf(b,517),['IADD',v,'52272',v],form(v),['CAST',d,u],['ARRAYSETELEMENT','Parts','6',d],['CAST',b,d],['ARRAYSETELEMENT','Enabled','6',b],s[111],goto(112))
 elif n=='/registerfish':s[75]=['NOP']
 elif n=='/onfhuactivedigestdone':
  for i in (109,133):s[i]=assign(s[i][3] if s[i][0]=='CALLSTATIC' else temp(6 if i==109 else 4),'FHUTransferAmount')
 elif n=='/isracialuisynccurrent':
  s.append(['RETURN','False'])
  for i in (5,12):redirect(s,i,Q('ContinueCatalog',c,c,'LoadEpoch','SyncEpoch'),s[i])
 elif n in ('/syncracialtraitdisplay','/refreshsatiationattributes','/psqendsex','/finishscene044'):
  i={'/syncracialtraitdisplay':0,'/refreshsatiationattributes':2,'/psqendsex':2,'/finishscene044':96}[n]
  s.append(ret)
  if n=='/psqendsex':s.pop();pre=[Q('MarkEnd',none,'tid','epoch','generation')]
  elif i==96:pre=[Q('EndMetrics','timing','tid','epoch','generation','timing')]
  else:
   flag=temp(1 if not i else 2)
   pre=[Q('HoldCatalog' if not i else 'HoldDrainStats',flag),jf(flag,len(s)+3),ret]
  redirect(s,i,*pre,s[i],goto(i+1))
  if not i:redirect(s,25,jf(c,len(s)+2),s[26],Q('CatalogIdle',none,'LoadEpoch','SyncEpoch'),ret)
  if i==96:
   s.append(ret)
   redirect(s,58,method('FinishTargets048','cleaned','people','tid','epoch','generation'),goto(91))
 elif n=='/drainreceipts044':
  for i,r in enumerate(s):
   if r[0]=='CALLMETHOD' and r[1].lower()=='payreceipt044':s[i]=method('PayBurst048',none,'source','tid','epoch','gen','owner','data','clock')
 elif n=='/migratelegacyplayerfuta':
  redirect(s,15,call('Game','GetFormFromFile',temp(2),52213,'"PSQ PlayerSuccubusQuest.esm"'),eq(c,temp(2),temp(3)),jf(c,len(s)+5),method('QueueTRXFutaClothingIfNeeded',none,p),ret,s[15],ret)
 elif n=='/gettrxfutalabel':
  redirect(s,0,call('PSQRaceCompatibility','IsUBEActor',c,p),jf(c,24),call('PSQUBEAttachment','Resolve',b,p),jf(b,23),['RETURN','"UBE 原生部件"'],['RETURN','"UBE 部件未就绪，请用 BodySlide 构建 UBE 的女性 SoS 或 TNG Addon。"'],s[0],goto(1))
  def read(k):return call('StorageUtil','GetIntValue','b06Flag','b06Form','"PSQ_B06_TRX_'+k+'Off"',0)
  flag='b06Test'
  redirect(s,0,['CAST','b06Form',p],jf('Transformed',30),read('Succubus'),goto(31),read('Human'),eq(flag,'b06Flag',1),jf(flag,36),call('PSQRaceCompatibility','IsUBEActor',flag,p),jt(flag,36),['RETURN','"$PSQ_WingsSwitchOff"'],s[0])
 else:return
 f['local']=slots
 finish(f,s)
def disabled():return [assign(c,'False'),['CAST',b,c],['ARRAYSETELEMENT','b35','0',b]]
