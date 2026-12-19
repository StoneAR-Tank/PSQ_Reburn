import json,sys,os,shutil,subprocess,copy
from pathlib import Path
root=Path(__file__).resolve().parent
sys.path[:0]=[str(root/'papyrus-check')]
from legacy_backend import lower_ir,functions,assemble,parse,LAYOUT,unquote
from contracts import inspect,digest,verify_frontend
def sign(v):return digest((v["schema"],sorted(v["functions"].items())))
from standard import standard
def read(n):return json.loads((root/n).read_bytes())
A=read('recipe.json')['scriptIds'];C=read('contracts.json');rows=read('catalog.json')
ward=set(read('ward.json'))
hide={'striptransformaccessories','buildequipmentswapplanlegacy29','applyoriginalequipmentvisibility'}
out=root/'out/scripts';out.mkdir(parents=True,exist_ok=True)
asm=root/'out/frontend';asm.mkdir(exist_ok=True)
sdk=Path(os.environ['PSQ_PAPYRUS_SDK'])
compiler=os.environ['CAPRICA']
base={p.name.lower():p for p in next((root/'psc06/checks').glob('verified-*')).glob('*.pex')}
assert len(base)==110
def compile(d,files,imports,loc,extra=[]):
 loc.mkdir(exist_ok=True)
 cmd=[compiler,'--dump-asm','--game=skyrim','--flags='+str(sdk/'flags.flg'),'--import='+';'.join(map(str,imports)),'--output='+str(loc),*extra,*files]
 subprocess.run(cmd,cwd=d,check=True)
# G018 is a source IR pass. The reference export remains immutable.
# Source trees are assembled twice. Never load instructions from a PEX.
import legacy_backend
from flow_ir import graph,finish,redirect,F,jf,jt,goto
from contracts import resume_contract
newdir=root/'out/g018';newdir.mkdir()
updated={}
def emit18(v,tree):
 old=legacy_backend.assemble(tree)
 assert emit(v,old),v
 before=inspect(old)
 tree=copy.deepcopy(tree)
 for name,fn in functions(tree):
  if name not in ('/acquireappearanceeditticket','/endappearanceedit'):continue
  ops=graph(fn)
  original=copy.deepcopy(ops)
  changes=set()
  if name=='/acquireappearanceeditticket':
   for i,r in enumerate(original):
    if r[:2]!=['CALLMETHOD','CancelDeferredTransformRefill']:continue
    assert original[i+8][1]=='ClearEquipmentSwapPlan' and original[i+16][2]=='GetCurrentRealTime'
    assert original[i+1][0]==original[i+2][0]=='ARRAYGETELEMENT'
    changes.add(i)
    redirect(ops,i,original[i+1],original[i+2],F('Prepare18','::temp0',original[i+1][1],original[i+2][1]),
             jt('::temp0',i+16),r,goto(i+1))
  else:
   for i,r in enumerate(original):
    if r[:2]!=['CALLMETHOD','ClearEquipmentSwapPlan']:continue
    changes.add(i)
    redirect(ops,i,F('Finish18','::temp0','Owner','PSQLoadEpoch'),jt('::temp0',i+1),r,goto(i+1))
  assert changes and all(ops[i]==r or (i in changes and ops[i][0]=='JUMP' and ops[i][1]>=len(original)) for i,r in enumerate(original))
  finish(fn,ops)
  assert graph(fn)==ops
 blob=legacy_backend.assemble(tree)
 after=inspect(blob)
 assert before['schema']==after['schema']
 assert set(before['functions'])==set(after['functions'])
 assert {k for k,vv in before['functions'].items() if after['functions'][k]!=vv}=={'/acquireappearanceeditticket','/endappearanceedit'}
 frames=resume_contract(blob)
 for k,prior in resume_contract(old).items():
  assert prior[:2]==frames[k][:2] and prior[2]<=frames[k][2],(k,prior,frames[k])
 updated[v]=sign(after)
 (newdir/v).write_bytes(blob)
 return True
def flow18():
 key=next(k for k in A if k.lower().endswith('/psqflow50.pex'))
 v=A[key]
 folder=newdir/'api';folder.mkdir()
 src='PSQFlow50.psc'
 (folder/src).write_text((root/'main/papyrus'/src).read_text('utf8')+'\n'+(root/'main/flow18.pscinc').read_text('utf8'),'utf8')
 compile(folder,[src],[sdk/'legacy'],folder)
 new=verify_frontend(folder/'PSQFlow50.pas')
 a=inspect((out/v).read_bytes());b=inspect(new)
 assert a['schema']==b['schema'] and all(b['functions'][k]==sig for k,sig in a['functions'].items())
 assert set(b['functions'])-set(a['functions'])=={'/prepare18','/finish18'}
 updated[v]=sign(b);(newdir/v).write_bytes(new)
 assert len(updated)==16,len(updated)
 (newdir/'contracts.json').write_text(json.dumps(updated,sort_keys=True,indent=1),'utf8')
 print('G018 verified 15 quest layouts + flow API, all prior frames preserved')
def emit(v,blob):
 if sign(inspect(blob))!=C[v]:return False
 (out/v).write_bytes(blob);return True
def run():
 names=sorted({base[n].stem+'.psc' for n,t,cat in rows.values() if t!='default'})
 compile(root/'main/papyrus',names,[sdk/'legacy'],asm)
 cache={}
 for v,(n,t,cat) in rows.items():
  if t=='default' and n!='playersuccubusquestscript.pex':assert emit(v,base[n].read_bytes()),n;continue
  if n not in cache:
   p=asm/(base[n].stem+'.pas')
   cache[n]=lower_ir(p) if n in LAYOUT else parse(p.read_text('utf8'))
  ir=copy.deepcopy(cache[n])
  for key,fn in functions(ir):
   m=key.split('/')[-1]
   for row in fn.get('code',[]):
    if t=='standard':
     op=[s.lower() for s in row]
     if m in ward and op[:3]==['callstatic','skse','getpluginversion'] and op[4:]==['"psq appearance"']:row[:]=['ASSIGN',row[3],'-1']
     elif (m in hide and op[:2]==['callmethod','getoriginalequipmenthideenabled']) or (m=='endappearanceedit' and op[:3]==['callstatic','psqvis50','available']):row[:]=['ASSIGN',row[3],'False']
    for j,s in enumerate(row):
     if s.startswith('"') and unquote(s) in cat.get(key,{}):row[j]=json.dumps(cat[key][unquote(s)],ensure_ascii=False)
   if t=='standard':standard(m,fn)
  if n=='playersuccubusquestscript.pex':emit18(v,ir);continue
  if not emit(v,assemble(ir)):print('not matched',n,t,v[:8])
 assert set(rows)<=set(p.name for p in out.iterdir())
def plus():
 dest=root/'out/plus'
 d=root/'main/variants/pplus'
 files=[p.name for p in d.glob('*.psc')]
 compile(d,files,[sdk/'pplus',sdk/'legacy',root/'main/papyrus'],dest,['--optimize'])
 for p in dest.glob('*.pex'):
  v=next(v for k,v in A.items() if k.lower()=='21_sexlab_version/pplus/scripts/'+p.name.lower())
  assert emit(v,verify_frontend(p.with_suffix('.pas'))),p.name

def optional():
 for key in ['ostim','tdf']:
  d=root/'main/variants'/key
  for flag in ['plain','opt']:
   dest=root/'out'/(key+flag)
   compile(d,['PSQNPCReceipts.psc'] if key=='ostim' else [p.name for p in d.glob('*.psc')],[sdk.parent/'ostim-headers',sdk/'legacy',root/'main/papyrus'],dest,[] if flag=='plain' else ['--optimize'])
   for p in dest.glob('*.pex'):
    for k,v in A.items():
     if Path(k).name.lower()==p.name.lower() and emit(v,verify_frontend(p.with_suffix('.pas'))):print('verified',k,flag)

def adapters():
 import hashlib
 vdir='main/papyrus/variants/'
 variants=read(vdir+'locale.json')
 assert len(variants)==10
 def submit(k,p):
  assert emit(k,verify_frontend(p.with_suffix('.pas'))),p.name
 temp=root/'out/tdf-source';temp.mkdir(exist_ok=True)
 dest=root/'out/tdf-build'
 for name,(expected,changes) in read(vdir+'tdf.json').items():
  upstream=Path(os.environ['PSQ_DEPS'])/'tdf-src'/name
  assert hashlib.sha256(upstream.read_bytes()).hexdigest()==expected,name
  lines=upstream.read_text('utf-8-sig').splitlines()
  for start,end,replacement in reversed(changes):lines[start:end]=replacement
  (temp/name).write_text('\n'.join(lines)+'\n','utf8')
 shutil.copyfile(root/'main/variants/tdf/PSQTDFCompat039.psc',temp/'PSQTDFCompat039.psc')
 disabled='psqaproposrepairscript.psc'
 shutil.copyfile(root/vdir/'apropos-disabled.psc.in',temp/disabled)
 imports=[sdk/'legacy',root/'main/papyrus']
 auto='BB_PlayerAutoWhoreScanner.psc'
 compile(temp,[auto,disabled],imports,dest)
 for file in (auto,disabled):
  p=dest/(file[:-4]+'.pex')
  h,=[v for k,v in A.items() if (k.startswith('00_Core_Shared/') or '95-TDF-' in k) and k.endswith('/'+p.name)]
  submit(h,p)
 scanner=temp/'BB_TDF_Scanner.psc'
 cn=scanner.read_text('utf8')
 for h,template in variants.items():
  name,t,cat=rows[template]
  if name=='bb_tdf_scanner.pex':
   text=cn
   for terms in cat.values():
    for a,b in terms.items():
     assert '"'+a+'"' in text
     text=text.replace('"'+a+'"','"'+b+'"')
   scanner.write_text(text,'utf8')
   compile(temp,[scanner.name],imports,dest)
   submit(h,dest/'BB_TDF_Scanner.pex')
  else:
   assert name=='psqaproposrepairscript.pex'
   ir=lower_ir(asm/'psqaproposrepairscript.pas',repair_morphs=False)
   for key,fn in functions(ir):
    for row in fn.get('code',[]):
     for j,x in enumerate(row):
      if x.startswith('"') and unquote(x) in cat.get(key,{}):row[j]=json.dumps(cat[key][unquote(x)],ensure_ascii=False)
   assert emit(h,assemble(ir)),h
 print('verified 6 TDF + 6 Apropos from sources')
def build_standalone():
 from standalone import standalone,unavailable
 vdir=root/'main/papyrus/variants'
 jobs=read('main/papyrus/variants/standalone.json')
 assert len(jobs)==24
 names={n[:-4] for n,_,_ in jobs.values()}|{'succubusfeedscript','psqplayeraliasscript'}
 work=root/'out/standalone-src'
 work.mkdir(exist_ok=True)
 for stem in names:
  orig=vdir/(stem+'.psc.in')
  if not orig.exists():orig=root/'main/papyrus'/(stem+'.psc')
  shutil.copyfile(orig,work/(stem+'.psc'))
 dest=root/'out/standalone-ir'
 callbacks={'psqplayeraliasscript','succubusfeedscript'}
 compile(work,sorted(n+'.psc' for n in names-callbacks),[sdk/'legacy',root/'main/papyrus'],dest)
 compile(root/'main/papyrus',sorted(n+'.psc' for n in callbacks),[sdk/'legacy'],dest)
 trees={}
 for n in names:
  path=dest/(n+'.pas')
  trees[n]=lower_ir(path) if not (vdir/(n+'.psc.in')).exists() and n+'.pex' in LAYOUT else parse(path.read_text('utf8'))
 # The compatibility entry has the same argument and return type as the
 # public handler. Both are dormant in Standalone but saved callers need both.
 alias=trees['psqsuccubusnpcaliasscript']
 original=copy.deepcopy(dict(functions(alias))['/israper'])
 original['header'][0]='PSQOriginal_IsRaper'
 alias['object'][0]['state'][0]['function'].append(original)
 for n in ('playersuccubusquestscript','playersuccubusmenu'):
  shutil.copyfile(root/'main/papyrus'/(n+'.psc'),work/(n+'.psc'))
  compile(work,[n+'.psc'],[sdk/'legacy',root/'main/papyrus'],dest)
  trees[n]=parse((dest/(n+'.pas')).read_text('utf8'))
 removed={n:{x['header'][0].lower() for x in t['object'][0].get('property',[]) if unavailable(x['header'][1])} for n,t in trees.items()}
 add_callbacks(trees)
 for n in names:standalone(trees[n],removed)
 for name in ('succubusfeedscript','psqplayeraliasscript'):
  h=next(v for k,v in A.items() if k.lower()=='11_ostim/scripts/'+name+'.pex')
  assert emit(h,assemble(trees[name])),name
 for h,(name,template,words) in jobs.items():
  ir=copy.deepcopy(trees[name[:-4]])
  cat=rows[template][2] if template else {}
  for key,fn in functions(ir):
   terms=cat.get(key,{})|words
   for row in fn.get('code',[]):
    for j,x in enumerate(row):
     if x.startswith('"') and unquote(x) in terms:row[j]=json.dumps(terms[unquote(x)],ensure_ascii=False)
  assert emit(h,assemble(ir)),(name,h)
 print('verified standalone',len(jobs)+2)
def add_callbacks(trees):
 # Compile historical extensions against declarations. Only import the named
 # functions into the source IR. The shared class owns all saved properties.
 v=root/'main/papyrus/variants/ostim044'
 d=root/'out/callbacks';d.mkdir(exist_ok=True)
 alias='psqplayeraliasscript'
 feed='succubusfeedscript'
 (d/(feed+'.psc')).write_bytes((v/'feed.inc').read_bytes())
 (d/'playersuccubusquestscript.psc').write_text("""ScriptName playersuccubusquestscript Extends Quest Native
Int Function GetSceneFramework() Native
Bool Function StartPSQOStimWithCharge044(Actor[] People, Actor ChargeTarget, Float Charge) Native
Bool Function StartPSQOStimMode045(Actor[] People, String Mode) Native
""")
 (d/(alias+'.psc')).write_text((v/'alias.inc').read_text()+'\nFunction PSQOriginal_OnInit()\nEndFunction\nFunction PSQOriginal_OnPlayerLoadGame()\nEndFunction\n')
 (d/'PSQOStimNPCDrain.psc').write_text((sdk.parent/'ostim-headers/PSQOStimNPCDrain.psc').read_text()+'\nFunction RecordOrgasm(Actor Donor, Int Thread, String Scene) Global Native\n')
 for name,imports,replace,keep in [
  (alias,[sdk.parent/'ostim-headers',sdk/'legacy'],'oninit onplayerloadgame registernpcdrain046 psqreleaserole044 psqnpcorgasm046','oninit onplayerloadgame israper'),
  (feed,[sdk/'legacy',sdk.parent/'ostim-headers'],'fragment_7 choosesex startfeed045 fragment_2 fragment_3 fragment_5','choosesex')]:
  compile(d,[name+'.psc'],imports,d)
  tree=trees[name]
  body=tree['object'][0]['state'][0]['function']
  public=dict(functions(tree))
  for key in keep.split():
   old=public['/'+key]
   helper=copy.deepcopy(old)
   helper['header'][0]='PSQOriginal_'+old['header'][0]
   body.append(helper)
  additions=dict(functions(parse((d/(name+'.pas')).read_text('utf8'))))
  for key in replace.split():
   if '/'+key in public:body.remove(public['/'+key])
   body.append(additions['/'+key])

def npc44():
 v=root/'main/papyrus/variants/ostim044'
 d=root/'out/npc44-src';d.mkdir(exist_ok=True)
 dest=root/'out/npc44'
 for f in v.glob('*.decl'):shutil.copyfile(f,d/(f.stem+'.psc'))
 for n in ['PlayerSuccubusQuestScript','PSQNPCReceipts','PSQSceneQueue']:
  shutil.copyfile(sdk.parent/'ostim-headers'/(n+'.psc'),d/(n+'.psc'))
 names=[]
 for unit in ('PSQOStimNPCDrain','PSQOStimNPCOrderEffect','psqterminatelurescript'):
  f=v/(unit+'.psc.in')
  names.append(f.stem)
  shutil.copyfile(f,d/f.stem)
 compile(d,sorted(names),[sdk/'legacy',sdk.parent/'ostim-headers',root/'main/papyrus'],dest)
 terms=json.loads((v/'languages.json').read_bytes())
 count=0
 for k,h in A.items():
  name=Path(k).stem
  if name.lower()+'.psc' not in {n.lower() for n in names} or 'OStim' not in k:continue
  tree=parse((dest/(name+'.pas')).read_text('utf8'))
  if k.startswith('20_Options/'):
   index=int(k.split('/')[2][-1])-1
   for _,fn in functions(tree):
    for row in fn.get('code',[]):
     for j,x in enumerate(row):
      if x.startswith('"') and unquote(x) in terms:row[j]=json.dumps(terms[unquote(x)][index],ensure_ascii=False)
  assert emit(h,assemble(tree)),k
  count+=1
 print('verified NPC and lure',count)
 assert count==7
def final_routes():
 from legacy_ostim import legacy_bridge,legacy_spell,standalone_menu,standard_effect
 v=root/'main/papyrus/variants/ostim044'
 d=root/'out/bridge-src';d.mkdir(exist_ok=True)
 for name,lines in json.loads((v/'bridge-api.json').read_bytes()).items():
  (d/(name+'.psc')).write_text('\n'.join(lines)+'\n')
 name='PSQOStimBridge'
 shutil.copyfile(v/(name+'.psc.in'),d/(name+'.psc'))
 compile(d,[name+'.psc'],[sdk/'legacy',sdk.parent/'ostim-headers'],d)
 bridge=parse((d/(name+'.pas')).read_text('utf8'))
 legacy_bridge(bridge)
 assert emit(A['11_OStim/scripts/PSQOStimBridge.pex'],assemble(bridge))
 print('verified bridge',flush=True)
 spell='succubusmasturbationspellscript'
 effect='succubusheshinnscript'
 menu='playersuccubusmenu'
 dest=root/'out/common051'
 compile(root/'main/papyrus',[n+'.psc' for n in [spell,effect,menu]],[sdk/'legacy'],dest)
 tree=lower_ir(dest/(effect+'.pas'))
 for key,fn in functions(tree):standard_effect(key,fn)
 assert emit(A['11_OStim_Shared/Group003/scripts/'+effect+'.pex'],assemble(tree))
 print('verified standard effect',flush=True)
 draft=root/'out/spell-src';draft.mkdir(exist_ok=True)
 (draft/(spell+'.psc')).write_text((v.parent/'ostim043/source'/(spell+'.psc.in')).read_text().replace(' Native\n','\nEndFunction\n'))
 (draft/'playersuccubusquestscript.psc').write_text('ScriptName playersuccubusquestscript Extends Quest Native\nInt Function GetSceneFramework() Native\nBool Function StartPSQOStim(Actor[] People) Native\n')
 compile(draft,[spell+'.psc'],[sdk/'legacy',sdk.parent/'ostim-headers'],draft)
 tree=lower_ir(dest/(spell+'.pas'))
 legacy_spell(tree,parse((draft/(spell+'.pas')).read_text()))
 assert emit(A['11_OStim/scripts/'+spell+'.pex'],assemble(tree))
 print('verified spell',flush=True)
 ir=lower_ir(dest/(menu+'.pas'),legacy_trx=True)
 from standalone import unavailable
 removed={}
 for path in (root/'out/standalone-ir').glob('*.pas'):
  removed[path.stem.lower()]={x['header'][0].lower() for x in parse(path.read_text('utf8'))['object'][0].get('property',[]) if unavailable(x['header'][1])}
 standalone_menu(ir,removed)
 assert emit(A['11_OStim/scripts/'+menu+'.pex'],assemble(ir))
 extra=json.loads((v/'ui-terms.json').read_bytes())
 for i in range(4):
  h=next(v for k,v in A.items() if k.lower()=='20_options/ostim/group00'+str(i+1)+'/scripts/'+menu+'.pex')
  cat=[c for name,t,c in rows.values() if name==menu+'.pex' and t=='locale'][-i-1]
  tree=copy.deepcopy(ir)
  for key,fn in functions(tree):
   terms=cat.get(key,{})|{k:v[i] for k,v in extra.items()}
   for r in fn.get('code',[]):
    for j,x in enumerate(r):
     if x.startswith('"') and unquote(x) in terms:r[j]=json.dumps(terms[unquote(x)],ensure_ascii=False)
  assert emit(h,assemble(tree))
 print('verified OStim menu x5')
 import quest_ostim
 quest_ostim.build(sys.modules[__name__],removed)

if __name__=='__main__':
 if not __debug__:raise SystemExit('Assertions required')
 run();plus();optional();adapters();build_standalone();npc44();final_routes();flow18()
