"""Standard outfit recovery and diagnostic branches only.
Never bypass SKSE capability, player visibility or scene checks to choose a wardrobe."""
from legacy_backend import tokens
from dispatch44 import indexed
HANDLERS={'changeoutfitpartfrommenu40','equiptransformpartsphase','applysuccubusoutfitselectioncorecompat39'}

def standard(n,f):
 if n not in HANDLERS:return
 seq=f['code'];ops=[r for r in seq if not r[0].endswith(':')]
 def label(i):
  s='std'+str(i)
  j=next(k for k,r in enumerate(seq) if r is ops[i])
  if [s+':'] not in seq:seq.insert(j,[s+':'])
  return s
 def block(i):
  old=ops[i][:]
  ops[i][:]=['JUMP','alt'+str(i)]
  seq.append(['alt'+str(i)+':'])
  return old
 def emit(s):seq.extend(tokens(x) for x in s.splitlines() if x)
 if n.startswith('change'):
  old=block(0)
  emit("""COMPAREGTE ::temp1 Choice 10000
JUMPT ::temp1 native
COMPAREEQ ::temp1 Part 3
JUMPF ::temp1 legacy
CAST ::temp1 ::TransformPartSources_var
JUMPF ::temp1 legacy
ARRAYLENGTH ::temp0 ::TransformPartSources_var
COMPAREEQ ::temp1 ::temp0 5
JUMPF ::temp1 legacy
ARRAYGETELEMENT ::temp0 ::TransformPartSources_var 3
COMPAREEQ ::temp1 ::temp0 101
JUMPF ::temp1 legacy
native:""")
  seq.extend([['JUMP',label(6)],['legacy:'],old,['JUMP',label(1)]])
 elif n.startswith('equip'):
  emit('RETURN None')
  old=block(378)
  emit("""JUMPF ::HenshinCuirass_var stop
JUMPF Chest stop
COMPAREEQ ::temp2 EntryLoad PSQLoadEpoch
JUMPF ::temp2 stop
COMPAREEQ ::temp2 Owner ::AppearanceOperationId_var
JUMPF ::temp2 stop
CAST ::temp8 Chest
ARRAYFINDELEMENT Parts ::temp6 ::temp8 0
COMPARELT ::temp2 ::temp6 0
JUMPT ::temp2 stop
ARRAYFINDELEMENT Protected ::temp6 ::temp8 0
COMPAREGTE ::temp2 ::temp6 0
JUMPT ::temp2 stop
CALLMETHOD IsEquipped ::PlayerRef_var Worn ::temp8
JUMPT Worn observed
JUMPF MainOnly observed
ARRAYFINDELEMENT TransformInventoryItems ::temp6 ::temp8 0
COMPARELT ::temp2 ::temp6 0
JUMPT ::temp2 observed
CALLMETHOD GetItemCount ::PlayerRef_var ::temp6 ::temp8
COMPARELTE ::temp2 ::temp6 0
JUMPT ::temp2 observed
CALLMETHOD IsEquipmentRecoveryCurrent self ::temp2 Owner RequireBusy EntryLoad
JUMPF ::temp2 stop
CALLMETHOD EquipItemEx ::PlayerRef_var ::nonevar ::temp8 0 True True
CALLMETHOD IsEquipped ::PlayerRef_var Worn ::temp8
observed:
JUMPF Worn inspect
JUMPF ::EnableEquipmentDiagnostics_var stop
inspect:
CAST ::temp11 MainOnly
STRCAT ::temp12 "[PSQ-STANDARD] chest mainPass=" ::temp11
STRCAT ::temp12 ::temp12 " item="
CAST ::temp11 Chest
STRCAT ::temp12 ::temp12 ::temp11
STRCAT ::temp12 ::temp12 " equipped="
CAST ::temp11 Worn
STRCAT ::temp12 ::temp12 ::temp11
CALLSTATIC debug Trace ::nonevar ::temp12 0
stop:""")
  seq.extend([old,['JUMP',label(379)]])
 else:
  slots=['chest','boots','gloves','horns','tail','wings']
  switches=['Cuirass','Boots','Gloves','Horn','Tail','Wings']
  def fail(reason):emit(f'CALLSTATIC PSQStandardOutfitLog Failed ::nonevar Owner "{reason}" ::AppearanceOperationId_var ::AppearanceEditBusy_var ::IsHenshinchu_var')
  old=block(0)
  emit('CALLSTATIC PSQStandardOutfitLog Start ::nonevar Owner Selection ::TransformPartSources_var OptionalHornSelectedKey ::AWUWingID_var')
  seq.extend([old,['JUMP',label(1)]])
  old=block(38)
  emit('COMPAREEQ ::temp0 Selection 100')
  seq.extend([['JUMPT','::temp0',label(43)],old,['JUMP',label(39)]])
  reasons={18:'acquire.owner-or-busy',26:'acquire.external-appearance',41:'selection.range-or-transform-active',53:'before.chest',68:'after.chest',83:'after.boots',98:'after.gloves',113:'after.horns',128:'after.tail',209:'reuse.models',224:'clear.previous-body',243:'commit.chest',256:'commit.boots',269:'commit.gloves',282:'commit.horns',295:'commit.tail',308:'commit.wings',321:'commit.set',534:'refresh.body',551:'refresh.model',564:'refresh.eyes',578:'finish'}
  for idx,o in enumerate([341,374,407,440,473,506]):
   reasons[o]='remove.'+slots[idx];reasons[o+13]='equip.'+slots[idx]
  for i,reason in reasons.items():
   old=block(i);fail(reason);seq.append(old)
  for i,j in enumerate([57,72,87,102,117,131]):
   old=block(j);seq.append(old)
   source='Selection' if i==5 else '::temp1'
   emit(f'CALLSTATIC PSQStandardOutfitLog Part ::nonevar Owner "{slots[i]}" {source} ::Henshin{switches[i]}_var Next{i}')
   if i in (1,2):
    f['local'].append(['StandardSource'+str(i),'int'])
    emit(f'ASSIGN StandardSource{i} ::temp1')
   seq.append(['JUMP',label(j+1)])
  block(132)
  for i in range(3):
   emit(f'JUMPF ::Henshin{switches[i]}_var end{i}\nJUMPT Next{i} end{i}')
   if i:
    emit(f"""CALLSTATIC pSQRaceCompatibility IsUBEActor ::temp0 ::PlayerRef_var
JUMPT ::temp0 fail{i}
COMPAREGTE ::temp0 StandardSource{i} 0
JUMPF ::temp0 fail{i}
COMPARELTE ::temp0 StandardSource{i} 8
JUMPT ::temp0 end{i}
COMPAREEQ ::temp0 StandardSource{i} 100
JUMPT ::temp0 end{i}
fail{i}:""")
   fail('required-model.'+slots[i]);seq.append(ops[160][:]);emit(f'end{i}:')
  seq.append(['JUMP',label(162)])

def standard_effect(key,fn):
 if key not in ('/captureentryoutfitresult','/oneffectstart','/runentryflow'):return
 seq=fn['code']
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
