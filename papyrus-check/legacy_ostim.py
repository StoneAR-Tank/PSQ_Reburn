"""Legacy frontend policies for standard clothing and standalone scripts."""
from scene_ir import *
from legacy_backend import functions
from standalone import standalone
import copy,json
def standard_effect(key,fn):
 seq=fn.get('code',[])
 ops,_=indexed(seq)
 def branch(i,label,code):
  assert ops[i][0]=='RETURN'
  ops[i][:]=['JUMP',label]
  seq.extend([[label+':'],*code])
 def notice(i,t,v):
  branch(i,'report'+str(i),[['CALLSTATIC','Debug','Trace','::nonevar','"[PSQ-STANDARD] '+t+'"','1'],['RETURN',v]])
 if key=='/captureentryoutfitresult':
  notice(14,'outfit selection failed before snapshot; entering recovery','-1')
  notice(32,'snapshot refused to protect pending equipment','0')
  for i,stage in [(19,'validate.after-selection'),(34,'capture.equipment'),(39,'validate.after-equipment'),(49,'validate.after-hair')]:
   if ops[i]!=['RETURN','-1']:i=next(j for j in range(46,55) if ops[j]==['RETURN','-1'])
   notice(i,'failedAt='+stage,'-1')
 if key=='/oneffectstart':notice(46,'request declined before equipment or appearance','None')
 if key=='/runentryflow':
  fn['local'].append(['StandardActorForm','Form'])
  branch(116,'release',[['CAST','StandardActorForm','Succu'],['CALLSTATIC','StorageUtil','SetIntValue','::temp0','StandardActorForm','"PSQ_SuccubusON"','0'],['CALLMETHOD','EndAppearanceEdit','::PSQ_var','::nonevar','OperationOwner'],['RETURN','False']])
 for row in seq:
  if [a.lower() for a in row[:3]]==['callstatic','skse','getpluginversion'] and row[4:]==['"PSQ Appearance"']:row[:]=['ASSIGN',row[3],'-1']

def legacy_bridge(tree):
 fs=dict(functions(tree))
 def remake(f,offset):
  for r in f['local']:r[0]=temp(int(r[0][6:])+offset)
  for r in f['code']:
   for i,x in enumerate(r):
    if x.startswith('::temp'):r[i]=temp(int(x[6:])+offset)
 remake(fs['/count'],12);remake(fs['/getpsq'],34)
 for n in ['OnBeginState','OnEndState']:
  tree['object'][0]['state'][0]['function'].append(dict(header=[n],userFlags=['0'],docString=['""'],**{'return':['None']},code=[]))

 first=fs['/active'];second=fs['/participants']
 remake(first,4)
 first['local'].append([temp(6),'Bool'])
 x=graph(first)
 for i in [5,9]:
  x[i][3]=temp(6);x[i+1][2]=temp(6)
 for r in x:
  if r[0]=='ASSIGN':r[0]='CAST'
 finish(first,x)
 second['local']=[[temp(i),'Bool' if i<9 else 'Actor[]'] for i in [7,8,10,9]]
 y=graph(second)
 for i,r in enumerate(y):
  for j,t in enumerate(r):
   if t==b:r[j]=temp(8 if i==3 or (i==4 and j==2) else 7)
   if t==c:r[j]=temp(9 if i<9 else 10)
 for r in y:
  if r[0]=='ASSIGN':r[0]='CAST'
 finish(second,y)

def legacy_spell(tree,extension):
 obj=tree['object'][0]
 orig=dict(functions(tree))['/oneffectstart']
 orig['header'][0]='PSQOriginal_OnEffectStart'
 f=dict(functions(extension))['/oneffectstart']
 obj['state'][0]['function'].append(f)
 standalone(tree,{})
 # The original frontend reserves the array element temporary before
 # evaluating its RHS. Keep the disabled framework arm at its old offsets.
 locals_=dict(f['local'])
 locals_.update({temp(5):'actor',temp(6):'bool',temp(7):'form',temp(8):'form',temp(9):'bool'})
 f['local']=[[k,locals_[k]] for k in [b,c,temp(2),'PSQ','Framework',temp(3),temp(4),temp(5),temp(6),'People',temp(7),temp(8),temp(9),none]]
 z=graph(f)
 assert z[13][2].lower()=='getplayer' and z[15][1].lower()=='startpsqostim' and z[17][2:]==['Framework','1']
 z[13][3]=temp(5);z[15][3]=temp(6)
 nop=["NOP"];z[17:]=[nop,goto(z[18][-1])]+[nop]*(len(z)-19)
 finish(f,expand(z,{13:[z[13],assign(temp(4),temp(5))]}))

def standalone_menu(ir,removed):
 obj=ir['object'][0]
 obj['state']=[t for t in obj['state'] if not t['header'] or t['header'][0].lower()!='frameworkswitchinfo']
 fn=dict(header=['SceneFrameworkOptions'],userFlags=['0'],docString=['""'],local=[['Options','String[]']],code=[['ARRAYCREATE','Options','1'],['ARRAYSETELEMENT','Options','0','"OStim Standalone"'],['RETURN','Options']],**{'return':['String[]']})
 obj['state'][0]['function'].append(fn)
 standalone(ir,removed)
 for key,fn in functions(ir):
  for row in fn.get('code',[]):
   if row[0]!='CALLMETHOD' or len(row)<5:continue
   if key=='/drawcompatibilitypage' and row[4] in ('"FrameworkSwitchInfo"','"SexLab Framework"','"SLSO"','"TDF"','"TDF Enhanced"','"Fill Her Up"'):row[:]=['NOP']
   elif key=='/drawbodyfutapage' and row[1].lower()=='addtextoption':
    if row[4]=='"SexLab 当前目标"':row[4]='"当前 NPC"'
    if row[5]=='"先在SexLab选择目标"':row[5]='"当前没有选定的 NPC"'
