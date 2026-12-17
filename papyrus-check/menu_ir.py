"""Compile MCM and ticket-based panel variants from shared PSC control flow."""
from scene_ir import *
from copy import deepcopy
nop=['NOP']
q='::PSQ_var'
def P(fn,*args):return call('PSQPanel47',fn,*args)
def panel(fn,*args):return P(fn,none,'request47',*args)
def ticket():return [P('Valid','active47','request47'),jt('active47',3),ret]

def trx(n,s):
 t='succubus' in n
 player='UBEPlayer';ube='UBEFamily';form='b06Form';flag='b06Test';off='"$PSQ_WingsSwitchOff"'
 probe=[call('Game','GetPlayer',player),call('PSQRaceCompatibility','IsUBEActor',ube,player)]
 s=s+[ret]
 if n.endswith('onmenuopenst'):
  i=len(s)-9
  redirect(s,i,*probe,jf(ube,i+15),['ARRAYCREATE','Options','1'],['ARRAYSETELEMENT','Options','0','"UBE 原生部件"'],goto(i+5),goto(i+17),goto(i+1),['ARRAYCREATE',b,'4'],['ARRAYSETELEMENT',b,'3',off],goto(i+16))
  return s
 i=7 if n.startswith('/panel') else 5
 assert len(s)==36 and s[i][1].lower()=='gettrxfutachoice'
 choice=s[i]
 redirect(s,i,*probe,jf(ube,40),ret,goto(50),goto(i+1))
 def save(value):
  key='"PSQ_B06_TRX_'+('Succubus' if t else 'Human')+'Off"'
  return [['CAST',form,player],call('StorageUtil','SetIntValue','b06Flag',form,key,value)]
 for j,r in enumerate(s[:36]):
  if r[0]=='CALLMETHOD' and r[1].lower()=='gettrxfutalabel':redirect(s,j,*save(0),r,goto(j+1))
 assert len(s)==50
 s.extend([eq(flag,'i',3),jf(flag,53),goto(55),choice,goto(41),*save(1),['PROPGET','IsHenshined',q,flag],(jf if t else jt)(flag,66),call('StorageUtil','GetIntValue','b06Flag',form,'"PSQ_HasPenis"',0),eq(flag,'b06Flag',1),jf(flag,66),['CAST',temp(4),'None'],call('StorageUtil','GetFormValue',temp(4),form,'"PSQ_TRXFutaItem"',temp(4)),jf(temp(4),66),['CALLMETHOD','RemoveTRXFuta',q,none,player,'True']])
 if i==5:s.append(method('SetMenuOptionValueST',none,off,'False','""'))
 return s+[ret]

def routes(n,s):
 s.append(ret)
 if n=='/panel50_thralls':
  redirect(s,14,C('SkillNames','names','skills'),goto(27))
  redirect(s,41,C('Roster','members'),goto(43))
  redirect(s,65,['ARRAYGETELEMENT',temp(3),'settings','0'],['COMPAREGT',b,temp(3),'0'],jf(b,67),s[65],goto(66))
  redirect(s,70,['ARRAYGETELEMENT','subject','members','i'],goto(73))
  redirect(s,5,P('Key',temp(4),'ticket'),assign('detailSlot','-1'))
  for slot in range(4):
   s.extend([eq(b,temp(4),f'"ThrallSkillDetails{slot}"'),jf(b,len(s)+3),assign('detailSlot',str(slot))])
  s.extend([assign('ThrallSkillDetailSlot','detailSlot'),goto(6)])
 else:
  def label(x,y):return C('Label',x,y,'wingID' if y=='True' else 'eyeIndex')
  def save(x,y):return C('Remember',x,y,'wingID' if y=='True' else 'eyeIndex',temp(2))
  redirect(s,35,label('awuLabel','True'),eq(b,'awuLabel','""'),jf(b,39),s[35],save('awuLabel','True'),goto(39))
  redirect(s,45,label('eyeLabel','False'),eq(b,'eyeLabel','""'),jf(b,56),s[45],goto(46))
  redirect(s,53,save('eyeLabel','False'),goto(54))
  for i,key,end in [(5,'Gear',24),(24,'Look',39),(39,'Gear',56),(5,'WingRow',28),(39,'WingRow',56)]:
   redirect(s,i,P('Key',temp(2),'ticket'),eq(b,temp(2),'"'+key+'"'),jt(b,end),s[i],goto(i+1))
 return s

def pre_off(n,s):
 i=next(j for j,r in enumerate(s) if r[0]=='ARRAYCREATE' or (r[0]=='CALLMETHOD' and r[1].lower()=='gettrxfutachoice'))
 s=s+[ret]
 j=len(s)
 probe=[call('Game','GetPlayer','UBEPlayer'),call('PSQRaceCompatibility','IsUBEActor','UBEFamily','UBEPlayer')]
 if n.endswith('onmenuopenst'):
  probe+=[jf('UBEFamily',j+6),['ARRAYCREATE','Options','1'],['ARRAYSETELEMENT','Options','0','"UBE 原生部件"'],goto(i+5)]
 else:probe+=[jf('UBEFamily',j+4),ret]
 redirect(s,i,*probe,s[i],goto(i+1))
 return s

def menu(fs,layout,legacy_trx=False):
 page=graph(fs['/onpagereset'])
 for n in layout:
  f=fs[n]
  if not f.get('code'):continue
  s=graph(f)
  if n in ('/getconditionalstring','/getskilldrainmodename','/getdragonsoulmodename','/getsatiationmodename','/getdigestionmodename','/gettattooglowmodename','/getenergybardisplayname','/getnextexp'):
   xp=n=='/getnextexp'
   s=[call('SKSE','GetPluginVersion',b,'"PSQ Appearance"'),['COMPAREGTE',c,b,'16777250'],jf(c,6),call('PSQAppearance','NextXP34' if xp else n[1:]+'34',temp(2),'::SuccubusRank_var' if xp else f['param'][0][0]),['RETURN',temp(2)],goto(6)]+slide(s,6)
  elif n in ('/panel50_thralls','/panel51_transform'):s=routes(n,s)
  elif n=='/applyplayerwingchoice':
   body=graph(fs['/applyplayerwingchoicecompat39'])
   s=[goto(405)]+body[1:404]+[ret]+s+[ret]
  elif n=='/panel47_applyplayerwingchoice':s=ticket()+[goto(4),s[3],ret]
  elif n.endswith(('applyplayerhumanschlongchoice','applyplayersuccubusschlongchoice')) or ('schlong' in n and n.endswith('onmenuopenst')):s=(pre_off if legacy_trx else trx)(n,s)
  elif n.endswith('applyplayertattoochoice'):
   for r in s[:75]:
    if r[0]=='CALLSTATIC' and r[2].lower()=='writemenusetting' and r[5]=='141':r[6]='0'
    if r[0]=='PROPSET' and r[1].lower()=='succubustattooselection':r[3]='0'
  elif n=='/onconfiginit':
   s=s[:3]+[nop]*4+[['ARRAYSETELEMENT','::Pages_var',str(i),v] for i,v in enumerate(['"$PSQ_CompatibilityPage"','"$PSQ_Page10"'])]
   s[1][-1]='2'
  elif n=='/ongamereload':s.insert(1,method('OnConfigInit',none))
  elif n=='/onkeymapchangest':s[254:275]=[goto(275)]+[nop]*20
  elif n in ('/onoptiondefault','/onoptionhighlight','/onoptionmenuopen','/onoptionmenuaccept'):
   for r in s:
    if r[0]=='COMPAREEQ' and r[-1].lower()=='dragonsoulmodeoption':r[:]=assign(b,'False')
  elif n in ('/onslideropenst','/panel47_onslideropenst'):s[261 if n=='/onslideropenst' else 257][-1]='1.0'
  elif n in ('/panel48_attributedrainmode_onmenuacceptst','/panel48_skilldrainmode_onmenuacceptst','attributedrainmode/onmenuacceptst','skilldrainmode/onmenuacceptst'):
   for r in s:
    if r[0]=='PROPSET' and r[1].lower() in ('attributedrainmode','skilldrainmode'):r[-1]='2' if 'skill' in n else '1'
  elif n=='/drawbodyfutapage':
   s[22]=goto(23)
   for j in (45,47,49):s[j]=nop
  elif n.startswith(('/panel47_onoption','/panel48_onoption')) and n.split('_')[1] in ('onoptionmenuopen','onoptionmenuaccept','onoptionhighlight'):
   i=next(i for i,r in enumerate(s) if r[0]=='COMPAREEQ' and r[-1]=='703')
   if n.startswith('/panel47'):s[i][-1]='DigestionModeOption'
   else:s=ticket()+slide(s[i+2:s[i+1][-1]-1],1-i)
  elif n=='/panel47_succubuseyematerial_onmenuopenst':
   s=ticket()+[goto(58),jf(c,6),ret]+slide(s[3:],3)+[goto(61),['CAST',host,q],call('PSQPanel62','OpenEyes',c,'request47',host),goto(4)]
  elif n in ('/panel48_drawthrallskilldetails','/panel48_drawsuccubusthrallpage'):
   for i,r in enumerate(s):
    if r[0]!='CALLMETHOD':continue
    a=r[4:]
    if r[1].lower()=='addheaderoption':s[i]=panel('TextRow','"Header"',a[0],'""',1,'"read"')
    if r[1].lower()=='addtextoption':s[i]=panel('TextRow','"Read"',*a,'"read"')
    if r[1].lower().startswith('setcursor'):s[i]=nop
   if 'page' in n:s=expand(s,{11:[panel('Member','ThrallSkillDetailSlot','Selected'),s[11]],66:[panel('Member','i','Member'),s[66]]})
  elif n in ('/panel47_onpagereset','/panel48_onpagereset','/panel57_other','/panel57_shape'):
   s=page_rows(page,n,fs)
  elif n=='/onpagereset':
   s=slide(expand(page,{108:[page[108],*page[197:199]]}),1)
   s.insert(0,assign('SatiationModeOption','-1'))
   for i in (1,30,37,42,67,163,203,413,503,526):s[i]=assign(b,'False')
   s[44]=assign('Page','"$PSQ_Page1"');s[45]=goto(50)
   for i in (73,88,116,*range(124,128),159,*range(165,202),233,238,239,241,329,*range(371,392,2),395,398,*range(397,412,2),*range(488,496),*range(614,622),*range(629,636),*range(656,789)):s[i]=nop
   for i in (76,78,231):s[i]=goto(i+1)
   s[615]=goto(622)
  else:continue
  finish(f,s);f['local']=[x for x in layout[n] if not (legacy_trx and x[0].lower().startswith('b06'))]

def page_rows(page,n,fs):
 def section(num):
  i=next(i for i,r in enumerate(page) if r[0]=='COMPAREEQ' and r[-1]==f'"$PSQ_Page{num}"')
  return slide(page[i+2:page[i+1][-1]-1],-i-2)
 if n.startswith('/panel47'):rows=section(5)
 elif n.startswith('/panel48'):rows=slide(page[68:109]+page[197:199]+page[109:159],-68)
 else:
  other=section(3)
  i=next(i for i,r in enumerate(other) if '"$PSQ_SchlongSettings"' in r)
  j=next(i for i,r in enumerate(other) if '"$PSQ_PSQSuccubusEye"' in r)
  shape=section(6)
  wing=next(a for a,r in enumerate(page) if r[0]=='PROPGET' and r[1].lower()=='wingmaxjumpheight')
  rows=(shape+slide(other[i:j],len(shape)-i) if n.endswith('shape') else other[:i]+slide(other[j:],i-j))+[ret]
 out=ticket()
 for i,r in enumerate(slide(rows,3),3):
  if r[0]=='ASSIGN' and r[1].lower() in ('bodyselectionoption','transformbuffmodeoption','digestionmodeoption'):r=nop
  if r[0]=='CALLMETHOD' and r[2].lower()=='self':
   name=r[1].lower();args=r[4:]
   if name=='addtoggleoptionst' and args[0]=='"HenshinSkin"':r=method('Panel47_AddTransformSkinControls',none,'request47')
   elif name=='addheaderoption':r=panel('TextRow','"Header"',args[0],'""',1,'"read"')
   elif name=='addkeymapoptionst':r=panel('TextRow',*args[:2],'"在热键设置中修改"',1,'"read"')
   elif name in ('addtextoptionst','addmenuoptionst'):r=panel('TextRow',*args,'"menu"' if 'menu' in name else '"text"')
   elif name in ('addtextoption','addmenuoption'):
    key='BodySelection' if args[0]=='"$PSQ_TransformBodySelection"' else 'TransformBuffMode' if n.startswith('/panel47') else 'DigestionMode'
    if 'menu' not in name:key='ArmorCurrent' if n.startswith('/panel47') else 'Read'
    r=panel('TextRow','"'+key+'"',*args,'"menu"' if 'menu' in name else '"read"')
   elif name in ('addslideroptionst','addtoggleoptionst','addcoloroptionst'):r=panel(name[3:-8]+'Row',*args)
   elif name.startswith(('setcursor','addemptyoption')):r=nop
   else:
    for prefix in ('panel48_','panel47_','panel57_'):
     if '/'+prefix+name in fs:
      r=method(prefix+name,r[3],'request47',*args);break
  out.append(r)
 # Disabled controls retain their original frame positions for old callbacks.
 if n.startswith('/panel47'):out[76:84]=[nop]*8
 elif n.startswith('/panel48'):
  for j in (7,22,50,58,59,60,61):out[j]=nop
  for j in (10,12):out[j]=goto(j+1)
 elif n.endswith('shape'):
  out[31]=goto(32);out[33]=nop
 else:
  wingRows=[panel('SliderRow',*r[4:]) if r[0]=='CALLMETHOD' and r[1].lower()=='addslideroptionst' else r for r in page[wing:wing+7]]
  out[52:52]=wingRows
  for j in (24,25,122):out[j]=nop
 return out
