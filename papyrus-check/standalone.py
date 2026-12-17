"""Standalone policy for the PSC compiler. Input is Caprica IR only."""
UNAVAILABLE_TYPES = {
    "sexlabframework", "effcore", "sr_inflatequest", "sr_inflatethread",
    "bb_tdfapconfigmenu", "bb_tdfenhanced_scannerinit", "sleninterface",
    "bm_licenses", "bm_licenses_mcm", "slifng", "sloangnative",
}

UNAVAILABLE_PLUGINS = {
    "sexlab.esm", "slso.esp", "sexlab tdf aggressive prostitution.esp",
    "tdf enhanced prostitution.esp", "sr_fillherup.esp", "effcore.esm",
}

# Legacy scene adapters and deferred FHU jobs have no valid OStim operation.
# Keep their callable names for saved callbacks and PSQ's internal callers.
LEGACY_ENTRY_POINTS = {
 "succubusmasturbationspellscript":{"psqoriginal_oneffectstart"},
 "psqplayeraliasscript":{"onhit","israper","psqoriginal_israper"},
 "succubusfeedscript":{"psqoriginal_choosesex"},
 "psqsuccubusnpcaliasscript":{"onhit","israper","psqoriginal_israper"},
 "psqsceneroles042":{"handle","trystartfeed"},
 "psqarousalng":{"isarousalngavailable","isavailable","modifyarousal","getarousal"},
 "psqsoulgemincubatequestscript":{"preprocessing","oviposition"},
}

def unavailable(name):
    name = name.lower().removesuffix("[]")
    return name in UNAVAILABLE_TYPES or name.startswith("ssl")


def replacement_type(name):
    return "Form[]" if name.lower().endswith("[]") else "Form"


from legacy_backend import functions,OPS

def default(t):
 return {'int':'0','float':'0.0','bool':'False','string':'""'}.get(t.lower(),'None')

def standalone(tree,removed):
 obj=tree['object'][0]
 script=obj['header'][0].lower()
 fields={x['header'][0].lower():x['header'][1] for x in obj.get('variable',[])}
 for section in ('variable','property'):
  obj[section]=[x for x in obj.get(section,[]) if not unavailable(x['header'][1])]
 for key,fn in functions(tree):
  name=key.split('/')[-1]
  types=fields|{'self':script}
  for kind in ('param','local'):
   for pair in fn.get(kind,[]):
    types[pair[0].lower()]=pair[1]
    if unavailable(pair[1]):pair[1]=replacement_type(pair[1])
  ret=fn['return'][0]
  if unavailable(ret):fn['return'][0]=replacement_type(ret)
  if name in LEGACY_ENTRY_POINTS.get(script,()):
   fn['local']=[]
   fn['code']=[['RETURN','-1' if name=='getarousal' else default(fn['return'][0])]]
   continue
  if script=='psqarousalosl' and name=='isavailable':
   fn['local']=[['PluginVersion','Int'],['Ready','Bool'],['OSLQuest','Form']]
   fn['code']=[
    ['CALLSTATIC','SKSE','GetPluginVersion','PluginVersion','"OSLAroused"'],
    ['COMPAREGTE','Ready','PluginVersion','0'],['JUMPF','Ready','missing'],
    ['CALLSTATIC','Game','GetFormFromFile','OSLQuest','2054','"OSLAroused.esp"'],
    ['COMPAREEQ','Ready','OSLQuest','None'],['NOT','Ready','Ready'],
    ['RETURN','Ready'],['missing:'],['RETURN','False']]
   continue
  for row in fn.get('code',[]):
   if row[0].endswith(':'):continue
   op=OPS.index(row[0].upper())
   args=row[1:]
   low=[a.lower() for a in args]
   dstidx=0 if 1<=op<=19 or op in (30,31) else 1 if op in (24,32,34,35) else 2 if op in (23,25,28) else None
   dst=args[dstidx] if dstidx is not None else ''
   typ=types.get(dst.lower(),'None')
   owner=types.get(low[1],'').lower() if len(low)>1 else ''
   gone=(op==25 and unavailable(low[0])) or (op in (23,28,29) and unavailable(owner))
   if op==23 and low[0]=='haskeywordstring' and args[3:4]==['"SexLabActive"']:
    row[:]=['CALLSTATIC','PSQOStimBridge','Active',dst,args[1]]
   elif op==23 and low[0]=='isactoractive' and gone:
    row[:]=['CALLSTATIC','PSQOStimBridge','Active',dst,args[3]]
   elif op in (28,29) and low[0] in removed.get(owner,()):
    row[:]=['NOP'] if op==29 else ['ASSIGN',dst,default(typ)]
   elif gone:
    row[:]=['NOP'] if typ.lower()=='none' else ['ASSIGN',dst,default(typ)]
   elif op in (14,30) and unavailable(typ):
    row[:]=['ASSIGN',dst,'None']
   elif op in (23,25) and low[0 if op==23 else 1] in ('isintegrationpluginloaded','compatibilitypluginloaded','getformfromfile') and any(a.strip('"') in UNAVAILABLE_PLUGINS for a in low[3:]):
    row[:]=['ASSIGN',dst,default(typ)]
   elif (dst.lower() in fields and unavailable(typ)) or (op==33 and unavailable(types.get(low[0],''))):
    row[:]=['NOP']
   else:
    row[1:]=['None' if unavailable(fields.get(a.lower(),'')) else a for a in args]
  if script=='psqarousalruntime' and name=='resolvebackend':
   fn.setdefault('local',[]).extend([['StandaloneMode','Int'],['PreferOSL','Bool']])
   fn['code'][:0]=[
    ['CALLSTATIC','PSQArousalRuntime','GetMode','StandaloneMode'],
    ['COMPAREEQ','PreferOSL','StandaloneMode','0'],['JUMPT','PreferOSL','osl'],
    ['COMPAREEQ','PreferOSL','StandaloneMode','3'],['JUMPF','PreferOSL','other'],
    ['osl:'],['CALLSTATIC','PSQArousalOSL','IsAvailable','PreferOSL'],
    ['JUMPF','PreferOSL','other'],['RETURN','3'],['other:']]
 return tree
