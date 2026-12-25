"""Offline release gate. Inspect payload bytes, optional isolation, providers and manual routes."""
import hashlib,json,re,sys
from pathlib import Path
from xml.etree import ElementTree as ET
from itertools import product
from functools import lru_cache
import selection as r
import release52 as variants
from dsr52 import installer as inst, panel
from dsr52.compile_dsr import inspect
from contracts import digest
root=Path(__file__).resolve().parent
if not __debug__:raise RuntimeError('Assertions mandatory')
def sha_file(p):
    with p.open('rb') as s:return hashlib.file_digest(s,'sha256').hexdigest()
def load(name):return json.loads((root/name).read_bytes())
def portable(files,specs):
    # Run twice, before compression and again on the independently extracted files.
    seen=set()
    for archive,group in files.items():
        for k,p in group.items():
            ext=Path(k).suffix.lower()
            if ext not in ('.pex','.dll') or specs[archive][k] in seen:continue
            seen.add(specs[archive][k])
            blob=p.read_bytes()
            assert not re.search(rb'[a-z]:[\\/](?:users|md|nskv)[\\/]',blob,re.I),k
            if ext=='.pex':
                assert blob[:8]==bytes.fromhex('fa57c0de03020001')
                size=int.from_bytes(blob[16:18],'big')
                assert blob[18:18+size].lower()==(Path(k).stem+'.psc').lower().encode(),k
                assert blob[18+size:22+size]==bytes(4),k
    print('Release metadata checked',len(seen),'unique compiled files',flush=True)
def check_pex(files,contracts,bridge):
    done={};dsr={}
    for name in ['FOMOD','Complete']:
        refs=load('recipe.json')['scriptIds' if name=='FOMOD' else 'manualScriptIds']
        for k,p in files[name].items():
            if not k.lower().endswith('.pex'):continue
            b=p.read_bytes();sig=hashlib.sha256(b).hexdigest()
            if k in refs:
                h=refs[k]
                if h in done:assert done[h]==sig,k
                else:
                    info=inspect(b)
                    assert contracts[h]==digest((info['schema'],sorted(info['functions'].items()))),k
                    done[h]=sig
            else:
                assert '/97-DaedraSeducersRedux/Bridge/scripts/' in k,k
                assert dsr.setdefault(p.name,sig)==sig
                assert not re.search(rb'[a-z]:[\\/](?:users|md|nskv)[\\/]',b,re.I)
                t=inspect(b)
                if p.name in bridge:assert t['schema']==bridge[p.name]['schema']
    assert done.keys()==contracts.keys() and len(done)==225
    assert dsr.keys()==set(bridge)|{'PSQDSR052.pex'}
    print('Readback: 225 original PSQ VM contracts and 5 new DSR scripts',flush=True)
def check(sets,specs,provider=None):
    portable(sets,specs)
    f,c=specs['FOMOD'],specs['Complete']
    assert set(sets['Complete'])==set(c) and set(sets['FOMOD'])==set(f)
    for files in (f,c):
        assert len(files)==len(set(k.casefold() for k in files))
        for name in files:
            assert not re.search(r'royalcurve\.tri|royaltag\.nif|groundgaits|pandora|skee64\.ini|(?:^|/)(?:saves|profiles|\.git)/|\.psqface$|\.jslot$|\.log$|\.pdb$|\.ess$|\.skse$|^DaedraSeducerRace\.esp$',name,re.I),name
            assert not name.lower().endswith(('psq external resume.esp','psq menu sounds.esp','psq rose coronation.esp'))
    def read(k):return sets['FOMOD'][k].read_bytes()
    r.fom=f;r.doc=doc=ET.fromstring(read('fomod/ModuleConfig.xml'))
    r.assets.cache_clear()
    release='0.53' if provider else '0.52'
    assert doc.findtext('moduleName')=='PSQ Reburn v'+release and doc.find('installSteps').get('order')=='Explicit'
    assert ET.fromstring(read('fomod/info.xml')).findtext('Version')==release
    assert {(x.get('flag'),x.get('value')) for x in doc.iter('flagDependency')} <= {(x.get('name'),x.text) for x in doc.iter('flag')}
    for el in doc.iter():
        if el.tag in ('file','folder','image'):
            key=el.get('source') or el.get('path')
            assert key and '..' not in Path(key).parts and not Path(key).is_absolute()
            r.assets(Path(key),'folder' if el.tag=='folder' else 'file')
    steps=doc.findall('installSteps/installStep')
    assert len(steps)==57
    for lang,step in zip(r.langs,steps[52:],strict=True):
        assert step.find('visible/flagDependency').attrib==dict(flag='Lang',value=lang)
        options=step.findall('optionalFileGroups/group/plugins/plugin')
        assert len(options)==3
        assert options[0].find('files') is None and options[0].find('typeDescriptor/type').get('name')=='Recommended'
        for i,o in enumerate(options[1:],1):
            d=o.find('typeDescriptor/dependencyType')
            assert d.find('defaultType').get('name')=='NotUsable'
            assert d.find('patterns/pattern/dependencies/fileDependency').attrib==dict(file=inst.esp,state='Active')
            assert d.find('patterns/pattern/type').get('name')=='Optional'
            assert [z.get('source') for z in o.findall('files/folder')]==[inst.bridge,inst.stock][:i]
    if provider:
        assert provider in variants.BRANCH
        prefix=variants.folder(provider)
        common={k[len(variants.SHARED):]:v for k,v in c.items() if k.startswith(variants.SHARED)}
        overlay={k[len(prefix):]:v for k,v in c.items() if k.startswith(prefix)}
        assert not {k.casefold() for k in common}.intersection(k.casefold() for k in overlay)
        manual_files=common|overlay
    else:manual_files=c
    lower={k.casefold():v for k,v in manual_files.items()}
    assert len(lower)==len(manual_files)
    manual=set(c.values())
    assert not [k for k,h in f.items() if h not in manual and not k.startswith('fomod/') and k!=f'PSQ-v{release}-README.md']
    for k,h in manual_files.items():
        if k.startswith('组件/'):
            item=k[3:]
            if provider and item not in f:item=variants.source(provider)+item
            assert f[item]==h,k
    aura={k.casefold():v for k,v in load('aura51/files.json').items() if not k.endswith('.dll')}
    assert len(aura)==85
    if provider:art={k.casefold():h for k,h in load('atelier/reference.json').items()}
    panels=load('panels.json')
    glyphs=panel.audit(root,panels,read)
    assert glyphs==20
    def module(src):
        data={k[len(src)+1:].casefold():v for k,v in f.items() if k.startswith(src+'/')}
        assert data
        return data
    ctrl=module(inst.bridge)
    mesh=module(inst.stock)
    groups=[{},ctrl,{**ctrl,**mesh}]
    assert set(ctrl).isdisjoint(mesh) and len(ctrl)==7 and len(mesh)==12
    assert sum(k.endswith('.pex') for k in ctrl)==5
    assert sum(k.startswith('meshes/actors/character/daedra-seducer/character assets/') and k.endswith('.nif') for k in mesh)==10
    assert all(k.endswith(('.pex','.enabled','.json')) for k in ctrl)
    for prefix,group in ((inst.bridge,ctrl),(inst.stock,mesh)):
        key=next(k for k in f if k.startswith(prefix+'/') and k.endswith('.manifest.json'))
        actual=json.loads(read(key))
        assert {k.casefold():v for k,v in actual.items()}=={k:h for k,h in group.items() if not k.endswith('.manifest.json')}
    @lru_cache(None)
    def meta(name):return json.loads(read(name))
    report={k:[0,0,0] for k in r.frames}
    manual_total=[0,0,0]
    manifests=set()
    selections=set()
    dlls={}
    for lang,fw,res,n,on in product(r.langs,r.frames,range(4),range(20),[False,True]):
        r.active={'dx succubus armor.esp'} if n%2 else set()
        reference={}
        for choice in range(3):
            if choice:r.active.add(inst.esp.casefold())
            options=r.matrix(n,res,on);options['dsr52']=choice
            if provider:
                options[(1,0)]=[int(provider=='O')]
                if n>=4:
                    # Cover every state of Faster Outfits, Mysticism and TDF.
                    # The old matrix toggled them together in most samples.
                    bits=n-4
                    options[(6,0)]=[j for j in range(3) if bits&(2<<j)]
                    options[(8,0)]=[0] if bits&4 else []
            rows,selected=r.resolve(Path('.'),lang,fw,options)
            assert selected[-1]==inst.labels[lang][choice+1]
            paths={k:x[2].as_posix() for k,x in rows.items()}
            tree={k:f[path] for k,path in paths.items()}
            if choice:
                assert tree=={**reference,**groups[choice]} and reference.keys().isdisjoint(groups[choice])
            else:
                reference=tree
                assert not (tree.keys() & groups[2].keys())
            assert ('scripts/psqdsr052.pex' in tree)==bool(choice)
            assert (inst.flag.lower() in tree)==bool(choice)
            assert 'psq playersuccubusquest.esm' in tree and 'scripts/psqresumeeffect046.pex' in tree
            assert not any(k==inst.esp.casefold() for k in tree)
            assert ('scripts/psqostimbridge.pex' in tree)==(fw=='ostim')
            assert ('scripts/psqroleframework046.pex' in tree)==(fw!='ostim')
            if fw!='ostim':assert ('PPlus' if fw=='pplus' else '1.63') in rows['scripts/psqroleframework046.pex'][2].parts
            for dll in ('psqappearance','psqscenequeue'):
                key='skse/plugins/'+dll+'.dll'
                layer=variants.source(provider) if provider and dll=='psqappearance' else ''
                assert paths[key].startswith(layer+('11_OStim/' if fw=='ostim' else '10_SexLab')) or (fw!='ostim' and paths[key].startswith(layer+'20_Options/91-Languages/')),paths[key]
                assert dlls.setdefault((fw=='ostim',dll),tree[key])==tree[key]
            assert 'skse/plugins/psqgraphguard.dll' in tree
            assert (r.mark.lower() in rows)==on
            assert panels[paths['interface/psqgrowthoverview.swf']]==[lang,res]
            assert sum(k.startswith(('sound/fx/psq/velvet/','sound/fx/psq/coronation/')) and k.endswith('.wav') for k in tree)==29
            assert aura.items()<=tree.items()
            v=meta(paths['version.json'])
            assert v['version']==release and v['display_version']=='v'+release and v['internalBuild']==('Atelier-52.6' if provider else 'DSR52') and v['appearance_api']==69 and not v['runtime_acceptance_complete']
            if provider:
                assert v['provider']==variants.PROVIDER[provider]
                guide=paths['psq-readme.md']
                assert guide.startswith(variants.source(provider))
                if fw=='ostim':assert guide.endswith('/Guides/OStim/'+lang+'.md')
                ob=provider=='O'
                assert (variants.OSCRIPT.casefold() in tree)==ob
                assert (variants.STUB.casefold() in tree)!=ob
                assert ('skse/plugins/bodychangeng.dll' in tree)!=ob
                assert not ob or not any(k.startswith(('futanari/','docs/bodychangeng','docs/fomod-40-bcng')) for k in tree)
                for q in ('scripts/playersuccubusquestscript.pex','scripts/playersuccubusmenu.pex','version.json','package-manifest.json'):
                    assert paths[q].startswith(variants.source(provider)),(q,paths[q])
                assert art.items()<=tree.items()
            manifest=paths['package-manifest.json']
            if provider and fw=='pplus' and n>=4:
                assert manifest.endswith('/'+lang+'-'+str((n-4)&7)+'.json'),manifest
            m=meta(manifest)
            assert all(tree.get(k.casefold())==h for k,h in m.items()),(lang,fw,res,n,on,choice,[(k,h[:8],tree.get(k.casefold(),'')[:8])for k,h in m.items()if tree.get(k.casefold())!=h][:4])
            if provider and manifest not in manifests:
                assert art.items()<={k.casefold():h for k,h in m.items()}.items()
            manifests.add(manifest)
            selections.add((lang,fw,res,choice))
            report[fw][choice]+=1
            if not (res or n or on):
                prefix={'legacy':[''],'pplus':['框架/SexLab-PPlus/',''],'ostim':['框架/OStim/']}[fw].copy()
                if lang!='CN':prefix.insert(0,'语言/'+r.frames[fw]+'/'+lang+'/')
                if choice:prefix.insert(0,'组件/'+inst.bridge+'/')
                if choice==2:prefix.insert(0,'组件/'+inst.stock+'/')
                for k,h in tree.items():
                    assert next((lower[(s+k).casefold()] for s in prefix if (s+k).casefold() in lower),None)==h,(lang,fw,choice,k)
                if provider:
                    actual={}
                    for part in reversed(prefix):
                        part=part.casefold()
                        actual.update({k[len(part):]:v for k,v in lower.items()
                            if k.startswith(part) and not k[len(part):].startswith(('语言/','框架/','组件/'))})
                    assert tree==actual,(lang,fw,choice,'manual extras',sorted(actual.keys()-tree.keys())[:3])
                manual_total[choice]+=1
    if provider:
        assert len(manifests)==90
        # Two legacy base manifests are superseded by framework-specific ones.
        all_maps={k for k in f if k.startswith(variants.source(provider)) and k.endswith('.json') and not k.endswith('VERSION.json')}
        assert all_maps-manifests=={variants.source(provider)+k for k in (
            '10_SexLab/PACKAGE-MANIFEST.json',
            '20_Options/85-PSQ-Lightning-Mysticism/Group002/PACKAGE-MANIFEST.json')}
    assert len(selections)==180 and manual_total==[15,15,15]
    assert all(v==[800,800,800] for v in report.values())
    assert dlls[True,'psqappearance']!=dlls[False,'psqappearance']
    print(release,'routes',report,manual_total,len(manifests),'manifests',flush=True)
    return dict(fomod=report,manual=manual_total,selections=len(selections),manifests=len(manifests),glyphs=glyphs,PSQAppearance={'SexLab':dlls[False,'psqappearance'],'OStim':dlls[True,'psqappearance']})
