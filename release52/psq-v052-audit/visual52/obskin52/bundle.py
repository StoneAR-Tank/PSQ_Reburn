from relay import *
import xml.etree.ElementTree as ET
from copy import deepcopy
from collections import defaultdict
import itertools
base='30_OSuite/'
dst=root/'bundle'
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
stub='00_Core_Shared/Group002/scripts/BCNGPSQBridge.pex'
original={p.relative_to(pkg).as_posix():p for p in pkg.rglob('*') if p.is_file()}
def put(path,data):
 p=new/path;p.parent.mkdir(parents=True,exist_ok=True);p.write_bytes(data);return p
def xml(path,x):
 ET.indent(x);put(path,ET.tostring(x,encoding='utf-8',xml_declaration=True))
def patchfile(p):
 raw=p.read_bytes()
 changed,n=re.subn(b'BCNGPSQBridge',relay.encode(),raw,flags=re.I)
 assert n==1,(p,n)
 return changed
def build():
 tree=ET.parse(pkg/'fomod/ModuleConfig.xml').getroot()
 info=ET.parse(pkg/'fomod/info.xml').getroot()
 title='PSQ Reburn v0.52 · OBody NG + OSkin NG / Body Change NG'
 tree.find('moduleName').text=title;info.find('Name').text=title
 xml('fomod/info.xml',info)
 patterns=tree.find('conditionalFileInstalls/patterns')
 initial=list(patterns)
 def route(src,prio=1500,flags={},dep=None,backend='O',dest=''):
  node=ET.SubElement(patterns,'pattern')
  deps=ET.SubElement(node,'dependencies',operator='And')
  for key,v in dict(flags,PSQBodyProvider=backend).items():ET.SubElement(deps,'flagDependency',flag=key,value=v)
  if dep is not None:deps.append(deepcopy(dep))
  ET.SubElement(ET.SubElement(node,'files'),'file' if dest else 'folder',source=src,destination=dest,priority=str(prio))
 labels={'sc':('变身身形与皮肤来源','需自行安装 OBody NG 5.3.2+ 和 OSkin NG 1.3.0+，停用 Body Change NG。请在普通形态下更换分支，再到魅魔面板选择身形和皮肤。'),
 'en':('Transformation body and skin provider','Requires OBody NG 5.3.2+ and OSkin NG 1.3.0+. Disable Body Change NG. Switch while untransformed, then select the preset and skin in PSQ.'),
 'ja':('変身用の体型とスキン','OBody NG 5.3.2+ と OSkin NG 1.3.0+ が必要です。Body Change NG を無効化し、通常時に切り替えてください。'),
 'tw':('變身身形與皮膚來源','需安裝 OBody NG 5.3.2+ 和 OSkin NG 1.3.0+，停用 Body Change NG。在普通形態下切換後，於魅魔面板選擇身形和皮膚。'),
 'ko':('변신 체형 및 피부','OBody NG 5.3.2+ 및 OSkin NG 1.3.0+ 필요. Body Change NG를 끄고 변신 해제 후 전환하세요.')}
 for g in tree.findall('.//group'):
  ps=g.findall('plugins/plugin')
  if not ps:continue
  fl=ps[0].find('conditionFlags/flag')
  if fl is None or not fl.get('name').startswith('PSQ_BCNG138_'):continue
  lang=fl.get('name').split('_')[-1]
  assert len(ps)==2 and g.get('type')=='SelectExactlyOne'
  g.set('name',labels[lang][0])
  for p,key in zip(ps,['BC','O']):
   ET.SubElement(p.find('conditionFlags'),'flag',name='PSQBodyProvider').text=key
  ps[0].set('name','Body Change NG 1.3.8')
  ps[1].set('name','OBody NG + OSkin NG')
  ps[1].find('description').text=labels[lang][1]
  t=ps[1].find('typeDescriptor');t.clear()
  dt=ET.SubElement(t,'dependencyType');ET.SubElement(dt,'defaultType',name='Optional')
  pattern=ET.SubElement(ET.SubElement(dt,'patterns'),'pattern')
  deps=ET.SubElement(pattern,'dependencies',operator='And')
  for path in ['OBody.esp','SKSE/Plugins/OBody.dll','SKSE/Plugins/OSkin.dll']:ET.SubElement(deps,'fileDependency',file=path,state='Active')
  ET.SubElement(pattern,'type',name='Recommended')
 assert len(tree.findall(".//flag[@name='PSQBodyProvider']"))==10
 put(base+'BC/scripts/BCNGPSQBridge.pex',original[stub].read_bytes())
 route(base+'BC',backend='BC');route(base+'Common')
 mapping={};folders=set()
 for rel,p in original.items():
  if p.name.lower() in (qn,'playersuccubusmenu.pex'):
   f=put(base+'Scripts/'+rel,patchfile(p))
   folders.add(rel.rsplit('/',2)[0])
   mapping[digest(p)]=digest(f)
 for fw,v in [('OStim','ostim'),('SexLab','sexlab')]:
  f=put(base+fw+'/SKSE/Plugins/PSQAppearance.dll',(root/v/'PSQAppearance.dll').read_bytes())
  assert b'PSQOSkinRelay' in f.read_bytes() and b'BCNGPSQBridge' not in f.read_bytes()
  route(base+fw,1600,{'Framework':fw})
  for rel,p in original.items():
   if p.name.lower()=='psqappearance.dll' and ('11_OStim' in rel)==(fw=='OStim'):mapping[digest(p)]=digest(f)
 route(base+'Scripts/11_OStim',1100,{'Framework':'OStim'})
 def transformed(f,dep):
  source=f.get('source')
  if source in folders:route(base+'Scripts/'+source,1100+int(f.get('priority','0')),dep=dep)
  file=f.tag=='file'
  key=source if file else source+'/PACKAGE-MANIFEST.json'
  if key not in original or (file and f.get('destination','').lower()!='package-manifest.json'):return
  mp=original[key]
  old=json.loads(mp.read_text(encoding='utf-8-sig'))
  assert 'scripts/BCNGPSQBridge.pex' in old
  old.pop('scripts/BCNGPSQBridge.pex')
  old['scripts/'+relay+'.pex']=digest(target/(relay+'.pex'))
  for k,v in list(old.items()):
   if k.lower().endswith(('playersuccubusquestscript.pex','playersuccubusmenu.pex','psqappearance.dll')):old[k]=mapping[v]
  path=base+'Manifest/'+key
  put(path,json.dumps(old,ensure_ascii=False,indent=1).encode())
  route(path,2000+int(f.get('priority','0')),dep=dep,dest='PACKAGE-MANIFEST.json')
 for p in initial:
  for f in p.find('files'):transformed(f,p.find('dependencies'))
 for pl in tree.findall('.//plugin'):
  for f in pl.findall('files/*'):
   if f.get('source') not in folders and f.get('source')+'/PACKAGE-MANIFEST.json' not in original:continue
   dep=ET.Element('dependencies',operator='And')
   for flag in pl.findall('conditionFlags/flag'):ET.SubElement(dep,'flagDependency',flag=flag.get('name'),value=flag.text)
   transformed(f,dep)
 xml('fomod/ModuleConfig.xml',tree)
 print(len(folders),'script folders',len(mapping),'distinct replacements')
 return tree
if __name__=='__main__':build()

