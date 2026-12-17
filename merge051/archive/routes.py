from package import *
build=read(W.parents[1]/'outputs/PSQ-v0.5-B04-G017/audit.json')
from itertools import product
from functools import lru_cache
import xml.etree.ElementTree as et
load=read
sha=lru_cache(None)(sha)
save=p.save
R=W.parent/'ritual-tide-1215/release050'
appRoot=W
base=index('FOMOD')
def audit(src):
    movie={f['dst']:f for f in load(R.parent/'panel-lab/release050/sync.json')['files']}
    doc=et.parse(src/'fomod/ModuleConfig.xml')
    assert doc.findtext('moduleName')=='PSQ Reburn v0.51'
    assert et.parse(src/'fomod/info.xml').findtext('Version')=='0.51'
    assert doc.find('installSteps').get('order')=='Explicit'
    assert (src/'fomod/ModuleConfig.xml').read_bytes()==(D/'FOMOD/fomod/ModuleConfig.xml').read_bytes()
    assert doc.find('installSteps/installStep').get('name').startswith('Language Translation')
    assert doc.findall('installSteps/installStep')[1].get('name').startswith('Framework Selection')
    defined={(x.get('name'),x.text) for x in doc.iter('flag')}
    needed={(x.get('flag'),x.get('value')) for x in doc.iter('flagDependency')}
    assert not needed-defined,needed-defined
    paths=0
    for entry in doc.iter():
        if entry.tag not in ('folder','file','image'):continue
        key=entry.get('source') if entry.tag!='image' else entry.get('path')
        assert key and not Path(key).is_absolute() and '..' not in Path(key).parts
        dest=Path(entry.get('destination',''))
        assert not dest.is_absolute() and '..' not in dest.parts
        path=src/key
        assert path.is_dir() if entry.tag=='folder' else path.is_file(), path
        paths+=1
    data=load(p.w/'FOMOD-index.json')
    @lru_cache(None)
    def rel(x):return x.relative_to(src).as_posix()
    @lru_cache(None)
    def read(x):return load(x)
    def check(k,expected):
        assert tree[k]==expected,(k,tree[k],expected)
    results=[]
    all_files=set()
    def configs(pattern,res,on):
        if pattern<4:return p.configs(pattern,res,on)
        # Cross independent switches and sample each optional costume by itself.
        v=pattern-4
        conf=p.configs(1+v%3,res,on)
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
    for lang,fw,res,pattern,on in product(p.langs,p.frames,range(4),range(20),[False,True]):
        p.selection.active={'dx succubus armor.esp'} if (pattern%2) else set()
        rows,opts=p.resolve(src,lang,fw,configs(pattern,res,on))
        all_files.update(rel(record[2]) for record in rows.values())
        tree={k:data[rel(row[2])] for k,row in rows.items()}
        assert not {n.lower() for n in retired}&tree.keys()
        assert core.lower() in tree and 'scripts/psqresumeeffect046.pex' in tree
        assert tree[core.lower()] == sha(W/'merge051'/base[rel(rows[core.lower()][2])])
        assert len([k for k in tree if k.startswith(('sound/fx/psq/velvet/','sound/fx/psq/coronation/')) and k.endswith('.wav')])==29
        sub='ostim' if fw=='ostim' else 'sexlab'
        check(p.dll.lower(),sha(appRoot/sub/'PSQAppearance.dll'))
        check('skse/plugins/psqscenequeue.dll',base[rel(rows['skse/plugins/psqscenequeue.dll'][2])])
        check('skse/plugins/psqgraphguard.dll',build['PSQGraphGuard'])
        for key in ('scripts/playersuccubusquestscript.pex','scripts/playersuccubusmenu.pex'):
            prev=base[rel(rows[key][2])]
            check(key,prev)
        for key,item in rows.items():
            if key.endswith(('.hkx','.wav','.esp')):check(key,base[rel(item[2])])
        assert ('scripts/psqostimbridge.pex' in rows)==(fw=='ostim')
        assert ('scripts/psqroleframework046.pex' in rows)==(fw!='ostim')
        if fw!='ostim':assert ('PPlus' if fw=='pplus' else '1.63') in rows['scripts/psqroleframework046.pex'][2].parts
        assert (p.mark.lower() in rows)==on
        swf=rel(rows['interface/psqgrowthoverview.swf'][2])
        assert movie[swf]['language']==dict(zip(p.langs,['sc','en','ja','tw','ko']))[lang]
        assert movie[swf]['resolution']==['2560x1600','2560x1440','1920x1080','3840x2160'][res]
        assert data[swf]==base[swf]
        v=read(rows['version.json'][2])
        assert v['version']=='0.51' and v['display_version']=='v0.51' and v['internalBuild']=='B06' and not v['runtime_acceptance_complete']
        m=read(rows['package-manifest.json'][2])
        bad=[k for k,h in m.items() if tree.get(k.lower())!=h]
        assert not bad,(lang,fw,res,bad[:6])
        results.append([lang,fw,res,pattern,on,rel(rows[p.dll.lower()][2]),swf,len(rows)])
    p.selection.active=set()
    save(p.w/'coverage.json',dict(routes=len(results),resourceReferences=paths,dependencies=len(needed),steps=len(doc.findall('installSteps/installStep')),selectedFiles=len(all_files),notSelected=sorted(set(data)-all_files)))
    assert len(results)==2400
    print('routes OK' ,len(results),flush=True)
    save(p.w/'routes.json',results)
def complete(src):
    data=load(p.w/'Complete-index.json')
    lower={k.lower():v for k,v in data.items()}
    fsrc=src.with_name(src.name.replace('Complete','FOMOD'))
    index=load(p.w/'FOMOD-index.json')
    # Compare all emitted assets, including optional branches not selected by
    # the default manual instructions. Exclude only the installer presentation.
    manual=set(data.values())
    missing=[k for k,v in index.items() if v not in manual and not k.startswith('fomod/') and k!='PSQ-v0.51-README.md']
    assert not missing,('missing manual content',len(missing),missing[:5])
    for k,v in data.items():
        if not k.startswith('组件/'):continue
        assert k[len("组件/"):] in index and index[k[len("组件/"):]]==v, ('manual option changed',k)
    for fw,label in p.frames.items():
        for lang in p.langs:
            rows,_=p.resolve(fsrc,lang,fw,p.configs(0,0,False))
            prefix={'legacy':[''],'pplus':['框架/SexLab-PPlus/',''],'ostim':['框架/OStim/']}[fw]
            if lang!='CN':prefix.insert(0,f'语言/{label}/{lang}/')
            for k,(_,_,fp) in rows.items():
                picked=next((lower[(root+k).lower()] for root in prefix if (root+k).lower() in lower),None)
                assert picked==index[fp.relative_to(fsrc).as_posix()],(lang,fw,k,picked)
    print('Complete OK',len(data),'15 routes')
if __name__=='__main__':
 audit(p.t/'verifyFOMOD')
 complete(p.t/'verifyComplete')
