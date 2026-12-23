from study import *
import shutil,subprocess,hashlib
H=Path(__file__).resolve().parent
alias='psqplayeraliasscript.pex'
out=H/'stage'
read=b.pex.read
def compile_menu():
 src=H/'headers';src.mkdir(exist_ok=True)
 for n in ('Alias','ReferenceAlias','Actor','ObjectReference','ActorBase','StorageUtil','Form','Quest','GlobalVariable','Utility','Debug','Package','Idle','Spell'):
  shutil.copyfile(R/'compile'/f'{n}.psc',src/f'{n}.psc')
 with (src/'Alias.psc').open('a') as f:f.write('\nFunction RegisterForMenu(string menuName) native\nEvent OnMenuClose(string menuName)\nEndEvent\n')
 (src/'UI.psc').write_text('Scriptname UI Hidden\nBool Function IsMenuOpen(string menuName) global native\n')
 (src/'PSQAppearance.psc').write_text('Scriptname PSQAppearance Hidden\nBool Function IsReady() global native\n')
 q=read(mods[0]/qn)[-1]
 dec=['Scriptname playersuccubusquestscript extends Quest']
 for prop in q['properties']:
  if prop['name'] in ('PlayerRef','PlayerIsSuccubus','AppearanceEditBusy','AppearanceRecoveryInProgress','UninstallPrepared','UninstallCleanupBusy'):
   dec.append(f"{prop['type']} Property {prop['name']} Auto")
 for n in ('GetPSQLoadEpoch','InvalidateTattooPresentation','ChangeBodyPaint','HasNiOverrideRuntime','GetEnergyRatio'):
  dec.append(b.pex.signature(fs(mods[0]/qn)[n.lower()]))
 (src/'playersuccubusquestscript.psc').write_text('\n'.join(dec)+'\n')
 (src/'psqplayeraliasscript.psc').write_text('Scriptname psqplayeraliasscript extends ReferenceAlias\nplayersuccubusquestscript Property PSQ Auto\n'+(H/'menu.inc').read_text('utf-8-sig'))
 subprocess.run([str(b.COMPILER),'--game','skyrim','-o',str(H),'-f',str(b.HEADERS/'tesv_papyrus_flags.flg'),'psqplayeraliasscript.psc'],cwd=src,check=True)
def transfer(src,donor,dest,names,edits):
 def patched(p):
  if p!=donor:return read(p)
  data,strings,head,debug,flags,o=read(p)
  for fn,change in edits.items():
   fun=b.functions(o)['',fn]
   change(fun)
  for row in debug:
   if row['function'].lower() in edits and row['function'].lower() in ('oninit','onplayerloadgame'):row['lines']=[0]+list(row['lines'])
  return data,strings,head,debug,flags,o
 b.pex.read=patched
 try:b.pex.merge(src,donor,dest,names,set())
 finally:b.pex.read=read
def hook(f):
 assert any(x['name'].lower()=='::nonevar' for x in f['locals'])
 f['instructions'].insert(0,fs(H/alias)['bindmenu052']['instructions'][0])
def verify(p,orig,allowed):
 a,c=read(orig)[-1],read(p)[-1]
 for k in ['property_table_span','variable_table_span']:
  assert orig.read_bytes()[slice(*a[k])]==p.read_bytes()[slice(*c[k])],k
 f1=fs(orig);f2=fs(p)
 assert set(f2)-set(f1)==({'onmenuclose'} if p.name==alias else set())
 for name,fn in f2.items():
  if name in f1:
   if name not in allowed:assert fn['byte_sha256']==f1[name]['byte_sha256']
   def sig(x):return x['flags'],x['return_type'].lower(),[y['type'].lower() for y in x['params']]
   assert sig(fn)==sig(f1[name]),name
  if name in allowed:
   b.pex.pex.render_function(fn,0)
   for op,args in code(fn):
    if op==23 and args[1]=='self' and args[0] in f2:assert len(args)-3==len(f2[args[0]]['params']),args
    if op==25 and args[0].startswith('psq'):
     path=orig.parent/(args[0]+'.pex')
     assert path.exists(),args
     target=providers.setdefault(path,None)
     if target is None:target=providers[path]=fs(path)
     assert len(args)-3==len(target[args[1]]['params']),args
providers={}
if __name__=='__main__':
 compile_menu()
 fastfs=fs(fast);normal=fs(mods[1]/qn);ost=fs(mods[0]/qn)
 assert {n for n,x in normal.items() if code(x)!=code(fastfs[n])}==ward
 assert {n for n in ward if code(ost[n])!=code(normal[n])}=={'beginappearanceedit','tryrecoverinterruptedappearance'}
 for i,variant in enumerate(('OStim','PPlus')):
  folder=out/variant/'scripts';folder.mkdir(exist_ok=True,parents=True)
  if i:transfer(mods[i]/qn,fast,folder/qn,ward,{})
  else:
   def adapt(fn):
    original=ost[fn['name'].lower()]
    for j,(orig,ref) in enumerate(zip(code(original),code(normal[fn['name'].lower()]),strict=True)):
     if orig!=ref:
      assert ref==code(fn)[j] and orig[0] in (13,25)
      fn['instructions'][j]=original['instructions'][j]
   transfer(mods[i]/qn,fast,folder/qn,ward,{'beginappearanceedit':adapt,'tryrecoverinterruptedappearance':adapt})
   for n,f in fs(folder/qn).items():
    if n in ward:assert not re.search('sexlab|sslthread|sslbase',str(code(f)),re.I)
  shutil.copyfile(fx,folder/hn)
  transfer(mods[i]/alias,H/alias,folder/alias,{'onmenuclose'}, {})
  # Add one registration at the beginning, preserving relative branch offsets.
  tmp=H/(variant+'.pex');shutil.copyfile(folder/alias,tmp)
  transfer(tmp,mods[i]/alias,folder/alias,{'oninit','onplayerloadgame'},{'oninit':hook,'onplayerloadgame':hook})
  for n,allowed in [(qn,ward),(hn,set(fs(fx))),(alias,{'oninit','onplayerloadgame','onmenuclose'})]:
   verify(folder/n,mods[i]/n,allowed)
  for n in ['oninit','onplayerloadgame']:
   a=code(fs(folder/alias)[n]);assert a[0][1][0]=='registerformenu' and a[1:]==code(fs(mods[i]/alias)[n])
  for n in ('oneffectstart','runentryflow','performtransformstages'):
   assert any(op==25 and args[1]=='getpluginversion' for op,args in code(fs(folder/hn)[n]))
  print(variant,'passed')
