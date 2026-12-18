from itertools import product
from collections import defaultdict
from functools import lru_cache
from pathlib import Path, PurePosixPath
from xml.etree import ElementTree as ET
import json
import sys
langs=['CN','EN','JP','TW','KR']
frames={'legacy':'SexLab-1.63','pplus':'SexLab-PPlus','ostim':'OStim'}
dll='SKSE/Plugins/PSQAppearance.dll'
mark='SKSE/Plugins/PSQ/OutfitGalleryCompat.enabled'
def configs(v,res,on):
    return {(0,0):([0] if v&1 else [])+([1] if on else []),(0,1):[min(v,2)],(1,0):[int(v==0)],(2,0):[0] if v==3 else [],(3,0):[int(v!=0)],(4,0):list(range(7)) if v else [],(4,1):[0] if v else [],(5,0):list(range(9)) if v else [],(6,0):list(range(3)) if v else [],(7,0):[res],(8,0):[0] if v&2 else [],(9,0):[0] if on else []}
# Only cache the pure path join. Priority and collision checks still run
# for every selected file and every installation route.
@lru_cache(maxsize=16384)
def destination(target,tail):
    path=(target/tail).as_posix()
    assert path!='.' and '..' not in target.parts and ':' not in path
    return path.casefold(),path

def resolve(folder,lang='CN',framework='legacy',options=None):
    global active
    xml=doc
    steps=xml.findall('installSteps/installStep')
    flags={}
    def applies(node):
        if node is None:return True
        if node.tag=='flagDependency':return flags.get(node.get('flag'))==node.get('value')
        if node.tag=='fileDependency':
            assert node.get('state') in ('Active','Missing','Inactive')
            return (node.get('file').casefold() in active)==(node.get('state')=='Active')
        return (any if node.get('operator')=='Or' else all)(applies(k) for k in node)
    selected=[]
    blocks=[xml.find('requiredInstallFiles')]
    original_index=-1
    for i,page in enumerate(steps):
        gallery_only=page.get('name','').endswith(' · OStim')
        if not gallery_only:original_index+=1
        if not applies(page.find('visible')):continue
        for j,group in enumerate(page.findall('optionalFileGroups/group')):
            opts=group.findall('plugins/plugin')
            if i==0:
                chosen=[o for o in opts if o.findtext("conditionFlags/flag[@name='Lang']")==lang]
            elif page.get('name','').endswith(' · DSR 1.4.1'):
                assert j==0 and len(opts)==3 and group.get('type')=='SelectExactlyOne'
                chosen=[opts[options.get('dsr52',0)]]
            elif i==1:
                chosen=[o for o in opts if o.get('name')=={'legacy':'SexLab 1.63','pplus':'SexLab P+','ostim':'OStim Standalone'}[framework]]
            else:
                chosen=[opts[k] for k in (options.get((9,j),[]) if gallery_only else options[((original_index-2)%9,j)])]
            assert len(chosen)==1 or group.get('type')!='SelectExactlyOne'
            for o in chosen:
                flags.update((f.get('name'),f.text) for f in o.findall('conditionFlags/flag'))
                blocks.append(o.find('files'))
                selected.append(o.get('name'))
    for pattern in xml.findall('conditionalFileInstalls/patterns/pattern'):
        if applies(pattern.find('dependencies')):blocks.append(pattern.find('files'))
    result={}
    for block in blocks:
        if block is None:continue
        for item in block:
            src=folder/item.get('source')
            target=PurePosixPath(item.get('destination',''))
            rank=int(item.get('priority','0'))
            for source,tail in assets(src,item.tag):
                k,path=destination(target,tail)
                if k in result:
                    r,_,alt=result[k]
                    if r>rank:continue
                    if r==rank and source!=alt:assert fom[source.as_posix()]==fom[alt.as_posix()],(k,source,alt)
                result[k]=(rank,path,source)
    return result,selected

@lru_cache(None)
def assets(src,tag):
    key=src.as_posix()
    if tag=='file':
        assert key in fom,key
        return [(src,'')]
    assert tag=='folder'
    paths=[(Path(k),k[len(key)+1:]) for k in fom if k.startswith(key+'/')]
    assert paths,key
    return paths

def matrix(pattern,res,on):
        if pattern<4:return configs(pattern,res,on)
        # Cross independent switches and sample each optional costume by itself.
        v=pattern-4
        conf=configs(1+v%3,res,on)
        conf[(0,0)]=([0] if v&1 else [])+([1] if on else [])
        conf[(0,1)]=[v%3]
        conf[(1,0)]=[int(v%4==3)]
        conf[(2,0)]=[0] if v%4<2 else []
        conf[(3,0)]=[int(v%5!=4)]
        conf[(4,0)]=[v%7] if v%2==0 else [j for j in range(7) if j!=v%7]
        conf[(4,1)]=[0] if v%3==2 else []
        conf[(5,0)]=[v%9] if v%2==0 else [j for j in range(9) if j!=v%9]
        conf[(6,0)]=[j for j in range(3) if v&(1<<j)]
        conf[(8,0)]=[0] if v&1 else []
        return conf

def audit(f,c,assets_dir,gaps):
    global fom,active,doc
    fom=f
    assets.cache_clear()
    def read(k):return (assets_dir/f[k]).read_bytes()
    doc=ET.fromstring(read('fomod/ModuleConfig.xml'))
    assert doc.findtext('moduleName')=='PSQ Reburn v0.51'
    assert ET.fromstring(read('fomod/info.xml')).findtext('Version')=='0.51'
    assert doc.find('installSteps').get('order')=='Explicit'
    assert {(x.get('flag'),x.get('value')) for x in doc.iter('flagDependency')} <= {(x.get('name'),x.text) for x in doc.iter('flag')}
    for item in doc.iter():
        if item.tag in ('folder','file','image'):
            key=item.get('source') or item.get('path')
            assert key and '..' not in Path(key).parts and not Path(key).is_absolute()
            assets(Path(key),'folder' if item.tag=='folder' else 'file')
    lower={k.casefold():v for k,v in c.items()}
    assert len(lower)==len(c)
    manual=set(c.values())
    assert not [k for k,h in f.items() if h not in manual and not k.startswith('fomod/') and k!='PSQ-v0.51-README.md']
    for k,h in c.items():
        if k.startswith('组件/'):assert f[k[3:]]==h,k
    panels=json.loads(Path('panels.json').read_bytes())
    blocked=set(gaps.values())
    report={key:[0,0,0,0] for key in frames}
    for lang,fw,res,pattern,on in product(langs,frames,range(4),range(20),[False,True]):
        active={'dx succubus armor.esp'} if pattern%2 else set()
        rows,_=resolve(Path('.'),lang,fw,matrix(pattern,res,on))
        paths={k:r[2].as_posix() for k,r in rows.items()}
        tree={k:f[path] for k,path in paths.items()}
        assert not {'psq menu sounds.esp','psq rose coronation.esp','psq external resume.esp'}&tree.keys()
        assert 'psq playersuccubusquest.esm' in tree and 'scripts/psqresumeeffect046.pex' in tree
        assert sum(k.startswith(('sound/fx/psq/velvet/','sound/fx/psq/coronation/')) and k.endswith('.wav') for k in tree)==29
        for dllname in ('psqappearance','psqscenequeue'):
            assert paths['skse/plugins/'+dllname+'.dll'].startswith('11_OStim/')==(fw=='ostim')
        assert 'skse/plugins/psqgraphguard.dll' in tree
        assert ('scripts/psqostimbridge.pex' in tree)==(fw=='ostim')
        assert ('scripts/psqroleframework046.pex' in tree)==(fw!='ostim')
        if fw!='ostim':assert ('PPlus' if fw=='pplus' else '1.63') in rows['scripts/psqroleframework046.pex'][2].parts
        assert (mark.lower() in rows)==on
        assert panels[paths['interface/psqgrowthoverview.swf']]==[lang,res]
        v=json.loads(read(paths['version.json']))
        assert v['version']=='0.51' and v['display_version']=='v0.51' and v['internalBuild']=='B06' and not v['runtime_acceptance_complete']
        m=json.loads(read(paths['package-manifest.json']))
        assert all(tree.get(k.casefold())==h for k,h in m.items())
        missing=bool(blocked.intersection(tree.values()))
        report[fw][int(missing)]+=1
        if not (res or pattern or on):
            prefix={'legacy':[''],'pplus':['框架/SexLab-PPlus/',''],'ostim':['框架/OStim/']}[fw]
            if lang!='CN':prefix.insert(0,f'语言/{frames[fw]}/{lang}/')
            for k,h in tree.items():
                assert next((lower[(root+k).casefold()] for root in prefix if (root+k).casefold() in lower),None)==h,(lang,fw,k)
            report[fw][2+int(missing)]+=1
    assert sum(a+b for a,b,_,_ in report.values())==2400
    assert sum(a+b for _,_,a,b in report.values())==15
    print('Route plans [FOMOD covered, blocked, Complete covered, blocked]',report,flush=True)
    return report
