from pathlib import Path
import hashlib,json,zipfile,xml.etree.ElementTree as ET
mo=Path('F:/sks/tuantuan-skyrim/mod organizer 2')
out=Path('outputs')
def sha(b):return hashlib.sha256(b).hexdigest()
def read(p):return p if isinstance(p,bytes) else p.read_bytes()
def js(d):return (json.dumps(d,ensure_ascii=False,indent=2)+'\n').encode()
def collect(profile,framework,provider):
 mods=[l[1:] for l in (mo/'profiles'/profile/'modlist.txt').read_text('utf-8-sig').splitlines() if l.startswith('+PSQ-') and 'RaceMenu-OverlayCapacity-Local' not in l]
 files={}
 for mod in reversed(mods):
  root=mo/'mods'/mod
  print(mod,flush=True)
  for p in root.rglob('*'):
   if not p.is_file() or p.name.lower() in ['meta.ini','package-manifest.json'] or p.suffix=='.mohidden':continue
   assert p.suffix.lower() in '.ini .dds .dll .enabled .esm .esp .hkx .json .md .nif .osd .osp .pex .seq .swf .tri .txt .wav .xml'.split(),p
   k=p.relative_to(root).as_posix()
   files[k.lower()]=(k,p)
 v=json.loads(read(files['version.json'][1]).decode('utf-8-sig'))
 v.update(version='0.52',channel='release',framework=framework,body_provider=provider,date='2026-12-23',internalBuild='Atelier-52.4',runtime_acceptance_complete=False)
 files['version.json']=('VERSION.json',js(v))
 hashes={k:sha(read(p)) for k,p in sorted(files.values())}
 files['package-manifest.json']=('PACKAGE-MANIFEST.json',js(hashes))
 print(len(files),flush=True)
 return files,{k.lower():v for k,v in hashes.items()}
a,ha=collect('TuanTuan V11 - OStim','OStim Standalone','OBody NG + OSkin NG')
b,hb=collect('团娜娜 V11','SexLab P+','Body Change NG')
shared={k for k in ha if ha[k]==hb.get(k)}
data={}
for root,files,keys in [('00_Core',a,shared),('10_OStim',a,set(a)-shared),('11_PPlus',b,set(b)-shared)]:
 for key in sorted(keys):
  k,p=files[key];data[root+'/'+k]=p
data['fomod/info.xml']=b'<fomod><Name>PSQ Reburn</Name><Author>PSQ Reburn</Author><Version>0.52</Version></fomod>'
data['fomod/ModuleConfig.xml']='''<config><moduleName>PSQ Reburn v0.52</moduleName><requiredInstallFiles><folder source="00_Core" destination="" priority="0"/></requiredInstallFiles><installSteps order="Explicit"><installStep name="Framework / 互动框架"><optionalFileGroups order="Explicit"><group name="Choose one / 选择一套配置" type="SelectExactlyOne"><plugins order="Explicit">
<plugin name="OStim Standalone + OBody NG + OSkin NG"><description>需另装 OStim Standalone、OBody NG、OSkin NG 及其前置。Includes PSQ OStim NPC Drain.</description><files><folder source="10_OStim" destination="" priority="10"/></files><typeDescriptor><type name="Optional"/></typeDescriptor></plugin>
<plugin name="SexLab P+ + Body Change NG"><description>需另装 SexLab P+ 及其前置。Includes the Body Change NG integration.</description><files><folder source="11_PPlus" destination="" priority="10"/></files><typeDescriptor><type name="Optional"/></typeDescriptor></plugin>
</plugins></group></optionalFileGroups></installStep></installSteps></config>'''.encode()
data['README.md']='''# PSQ Reburn v0.52 · 蔷薇加冕

用 MO2 安装本包，选择与当前环境匹配的一套。安装前备份存档，停用旧 PSQ 本体及相关修复补丁。保留所选框架及前置。两套均为当前简中配置，含 V5 纹身与流光、变身演出及新版外观面板。OStim 包含海伦娜靴子适配。

- OStim Standalone 使用 OBody NG 和 OSkin NG。
- SexLab P+ 使用 Body Change NG。

未打包个人 RaceMenu 设置。多层纹身需要足够的叠加槽位，本机配置为身体 12、手 5、脚 5、脸 5。目标环境 Skyrim SE 1.5.97。尚未完成游戏内验收。
'''.encode()
zpath=out/'PSQ-Reburn-v0.52-FOMOD.zip'
with zipfile.ZipFile(zpath,'w',zipfile.ZIP_DEFLATED,compresslevel=2) as z:
 for k,p in data.items():z.writestr(k,read(p))
with zipfile.ZipFile(zpath) as z:
 assert len(set(n.lower() for n in z.namelist()))==len(data)
 x=ET.fromstring(z.read('fomod/ModuleConfig.xml'))
 for pl,files,hashes in zip(x.findall('.//plugin'),[a,b],[ha,hb],strict=True):
  roots=[x.find('requiredInstallFiles/folder').get('source'),pl.find('files/folder').get('source')]
  result={n.split('/',1)[1].lower():sha(z.read(n)) for n in z.namelist() if n.split('/')[0] in roots}
  assert result.pop('package-manifest.json')==sha(files['package-manifest.json'][1]) and result==hashes
  assert ('skse/plugins/bodychangeng.dll' in result)==(files is b)
  assert ('psq ostim npc drain.esp' in result)==(files is a)
  print(roots,len(result),result['skse/plugins/psqappearance.dll'],flush=True)
print(zpath.stat().st_size)
