"""Offline v0.52 release from one empty checkout. Never uses a deployed DLL, PEX,
co-save, user preset, a compiled old PSQ archive or a game executable as input."""
import os,sys,shutil,subprocess as sp,hashlib,json,re
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import rebuild as base
from rebuild import run,sha,load,verify,root,out,deps,longpath
from dsr52 import installer as inst,stock,panel,replay,records
from dsr52.compile_dsr import compile_layer
from routes051 import audit
from routes052 import check,check_pex,sha_file

def emit(path,data):
    path.parent.mkdir(parents=True,exist_ok=True)
    assert not path.exists()
    path.write_bytes(data)
    return path
def js(v):
    return (json.dumps(v,ensure_ascii=False,indent=1)+'\n').encode()
def component(where,files):
    return {k:emit(out/'supplement'/where/k,blob) for k,blob in files.items()}
def layer():
    core=Path(os.environ['PSQ_DSR141']).resolve()
    assert not (core.parent.name.lower()=='fomod')
    assert (root/'main/native/DaedraStock52.inl').read_text('ascii')==stock.checks(core)
    emit(out/'DSR-plugin.json',js(records.verify(core)))
    overrides,report=stock.build(core)
    emit(out/'DSR-stock.json',js(report))
    p=compile_layer(out/'dsr',core,Path(os.environ['PSQ_PAPYRUS_SDK']).resolve(),os.environ['CAPRICA'])
    count=replay.run(out/'dsr/ir')
    emit(out/'dsr/replay.json',js({'source_ir_cases':count,'engine':'simulated'}))
    files={'scripts/'+f.name:f.read_bytes() for f in p.glob('*.pex')}
    assert len(files)==5
    files[inst.flag]=b'PSQ Reburn 0.52 | DSR 1.4.1 | API 69\r\n'
    modules={}
    for path,label,values in ((inst.bridge,'DSR52',files),(inst.stock,'DSR52-Mesh',overrides)):
        result=component(label,inst.manifest(values,label))
        modules.update({path+'/'+k:p for k,p in result.items()})
    return modules

def masters(f,sources):
    # Produce the same merged ESM records as 0.51 with the actual merge tool.
    assert not (root/'inputs').exists()
    shutil.copytree(deps/'inputs','inputs')
    verify(root,{k:h for k,h in load('dependencies.json').items() if k.startswith('inputs/')})
    sys.path.insert(0,str(root/'merge051'))
    from merge import merge
    for p in Path('inputs/records').rglob('*.esm'):
        data=merge(p.read_bytes());digest=hashlib.sha256(data).hexdigest()
        assert digest in f.values()
        if digest not in sources:sources[digest]=emit(out/digest,data)
    for k,h in f.items():
        name=Path(k).name
        if not name.startswith('PSQ') or not name.endswith('.dll'):continue
        file=out/'core'/('ostim' if k.startswith('11_') else 'sexlab')/name
        if name=='PSQGraphGuard.dll':file=root/'lab/h1auto/build'/name
        elif not file.exists():file=out/'extras'/name
        assert file.read_bytes()[:2]==b'MZ'
        if h in sources:assert sources[h]==file
        sources[h]=file
    locked=set(load('dependencies.json').values())
    for path in (deps/'assets').iterdir():
        if path.name in locked:
            assert path.name not in sources
            sources[path.name]=path
def aura():
    for script in ('audio.py','masks.py'):run(sys.executable,'-B',script,cwd=root/'aura51')
    data=root/'aura51/Data'
    expected={k:h for k,h in load('aura51/files.json').items() if not k.endswith('.dll')}
    verify(data,expected)
    assert len(expected)==85
    # Windows merges the pre-existing textures/psq directory case-insensitively.
    # Keep that spelling in both manifests and archives, including OStim.
    result={k.replace('textures/PSQ/Aura51/','textures/psq/Aura51/'):data/k for k in expected}
    assert len(result)==85 and sum(k.startswith('textures/psq/Aura51/') for k in result)==77
    result[inst.guide]=root/'dsr52/GUIDE.md'
    return result
def prepare(f,c,sources,supplement,dsr):
    # Modify only fresh files. Dependency files can be hard-linked.
    paths={**c,**f}
    for k,h in paths.items():
        p=sources[h]
        if p.parent!=deps/'assets':continue
        v=None
        if k=='fomod/ModuleConfig.xml':v=inst.module(p.read_bytes())
        elif k=='fomod/info.xml':v=inst.info(p.read_bytes())
        elif k.endswith('VERSION.json'):v=inst.version(p.read_bytes())
        elif k.endswith(('README-完整版.md','README-安装说明.md','PSQ-Readme.md','PSQ-v0.51-README.md')):
            # Deduplicated language README files need their original Group ID.
            original=next((s for s in f if f[s]==h and '/91-Languages/Group' in s),k)
            v=inst.note(original,p.read_bytes())
        elif k.endswith('.md') and b'v0.51' in p.read_bytes():
            v=p.read_bytes().replace(b'v0.51',b'v0.52')
        if v is not None:sources[h]=emit(out/'meta'/h,v)
    # Update hash references in leaves before re-hashing package manifests.
    baseadd={k:sha(p) for k,p in supplement.items()}
    manifest={h for k,h in paths.items() if k.endswith('/PACKAGE-MANIFEST.json') or k=='PACKAGE-MANIFEST.json'}
    hashes={h:sha(p) for h,p in sources.items()}
    for h,p in list(sources.items()):
        if h in manifest or p.parent!=deps/'assets' or p.stat().st_size>5000000:continue
        b=p.read_bytes()
        if not b.lstrip().startswith((b'{',b'[')):continue
        new=re.sub(rb'[a-fA-F0-9]{64}',lambda m:hashes.get(m[0].decode().lower(),m[0].decode()).encode(),b)
        if new!=b:
            sources[h]=emit(out/'meta'/h,new)
            hashes[h]=sha(sources[h])
    for h in sorted(manifest,key=lambda h:len(load(sources[h]))):
        data=load(sources[h])
        if 'targets' in data and 'files' in data:
            assert set(data['files'])=={'SKSE/Plugins/PSQGraphGuard.dll'} and data['version']=='0.51'
            mapping={**data,'version':'0.52','files':{k:hashes[d] for k,d in data['files'].items()}}
        else:
            assert all(isinstance(v,str) for v in data.values())
            mapping={k:hashes.get(d,d) for k,d in data.items()}
        if 'VERSION.json' in mapping:
            assert not set(mapping)&set(baseadd)
            mapping={k.replace("textures/PSQ/Coronation/","textures/psq/Coronation/"):h for k,h in mapping.items()}
            mapping.update(baseadd)
        sources[h]=emit(out/'meta'/h,js(mapping))
        hashes[h]=sha(sources[h])
    final={('PSQ-v0.52-README.md' if k=='PSQ-v0.51-README.md' else k):sources[h] for k,h in f.items()}
    manual={k:sources[h] for k,h in c.items()}
    for k,p in supplement.items():
        assert '00_Core/'+k not in final and k not in manual and '框架/OStim/'+k not in manual
        final['00_Core/'+k]=p
        manual[k]=manual['框架/OStim/'+k]=p
    for k,p in dsr.items():
        assert k not in final and '组件/'+k not in manual
        final[k]=p;manual['组件/'+k]=p
    final={k.replace("00_Core/textures/PSQ/Coronation/","00_Core/textures/psq/Coronation/"):p for k,p in final.items()}
    assert len(final)==len(f)+len(supplement)+len(dsr)
    return final,manual
def pack(name,files,expected):
    target=longpath(out/'stage'/name)
    target.mkdir(parents=True)
    # Keep duplicates adjacent in the solid block. Original names are
    # restored in the archive header only. Never write through a hardlink.
    groups={};dirs={}
    for k in files:
        assert k==Path(k).as_posix() and not Path(k).is_absolute() and '..' not in Path(k).parts and ':' not in k
        assert not re.search(r'[\r\n*?]',k)
        for parent in Path(k).parents:
            key=parent.as_posix()
            assert dirs.setdefault(key.casefold(),key)==key,(dirs[key.casefold()],key)
        groups.setdefault(expected[k],[]).append(k)
    def order(names):
        t=Path(min(names,key=lambda k:(len(k),k)).casefold())
        return (t.suffix,re.sub(r'\d+','#',t.parent.as_posix()),re.sub(r'\d+','#',t.stem),t.stem,t.as_posix())
    pairs=[]
    for group in sorted(groups.values(),key=order):
        for k in sorted(group):
            p=files[k]
            label='b%05d'%(len(pairs)//2)
            d=target/label
            try:os.link(p,d)
            except OSError:shutil.copyfile(p,d)
            pairs.extend([label,k])
    names=emit(out/(name+'.paths'),('\n'.join(pairs)+'\n').encode('utf8'))
    file=out/('PSQ-Reburn-v0.52-'+name+'.7z')
    assert not file.exists()
    z=os.environ['SEVENZIP']
    print('Packing',file.name,flush=True)
    run(z,'a','-t7z','-mx=5','-md=96m','-ms=1g','-mmt=2','-bso0',file,'.',cwd=target)
    run(z,'rn','-scsUTF-8','-bso0',file,'@'+str(names))
    details=sp.check_output([z,'l','-slt','-ba','-sccUTF-8',file]).decode('utf8')
    entries=[line[7:].replace('\\','/') for line in details.splitlines() if line.startswith('Path = ')]
    assert len(entries)==len(expected) and set(entries)==set(expected)
    run(z,'t','-bso0',file)
    sub=longpath(out/'readback'/name)
    sub.mkdir(parents=True)
    run(z,'x','-o'+str(sub),'-bso0',file)
    got={p.relative_to(sub).as_posix():p for p in sub.rglob('*') if p.is_file()}
    assert set(got)==set(expected),(len(got),len(expected),list(set(got)^expected.keys())[:5])
    for k,p in got.items():assert sha_file(p)==expected[k],k
    digest=sha_file(file)
    print('Archive readback',file.name,len(got),digest,flush=True)
    return got,dict(file=file.name,sha256=digest,size=file.stat().st_size,files=len(got))
def build():
    os.environ['PSQ_BUILD_EPOCH']='1797552000'
    os.environ['PYTHONHASHSEED']='0'
    lib=Path(os.environ['PSQ_COMMONLIB52']).resolve(strict=True)
    assert lib.name=='commonlibsse-ng.lib' and lib.is_file()
    os.environ['PSQ_COMMONLIB52']=str(lib)
    # MSVC stores the call site of source_location in optimized DLLs too.
    # Map the release tree and SDKs at compile time. Never rewrite a DLL.
    paths={root:'PSQ',deps:'Deps',Path(os.environ['COMMONLIB_ROOT']).resolve():'SDK',
           Path(os.environ['OSTIM_ROOT']).resolve():'OStimSDK'}
    maps=['/pathmap:'+str(p)+'='+paths[p] for p in sorted(paths,key=lambda p:-len(str(p)))]
    os.environ['CL']=sp.list2cmdline(['/experimental:deterministic',*maps])
    sources,refs,f,gaps=base.compile_scripts()
    assert not gaps and len(refs)==len(sources)==225
    c=load('Complete.json')
    assert {v for k,v in f.items() if k.lower().endswith('.pex')}==set(refs)
    assert {v for k,v in c.items() if k.lower().endswith('.pex')}<=set(refs)
    run('cmd','/d','/c','dsr52\\check.cmd',out/'unit')
    dsr=layer()
    run(sys.executable,'-B','native.py','--v052')
    run('cmd','/d','/c','extra.cmd')
    masters(f,sources)
    assert (set(c.values())|set(f.values()))<=sources.keys()
    supplement=aura()
    return finish(f,c,sources,supplement,dsr)
def finish(f,c,sources,supplement,dsr):
    original=audit(f,c,deps/'assets',{})
    routes,manual=prepare(f,c,sources,supplement,dsr)
    sets={'FOMOD':routes,'Complete':manual}
    specs={n:{k:sha_file(p) for k,p in w.items()} for n,w in sets.items()}
    tests=check(sets,specs)
    for name in sets:emit(out/(name+'-v052.files.json'),js(specs[name]))
    readback={};archives={}
    with ThreadPoolExecutor(2) as workers:
        work={name:workers.submit(pack,name,files,specs[name]) for name,files in sets.items()}
        for name,job in work.items():
            readback[name],archives[name]=job.result()
    check_pex(readback,load('contracts.json'),load(out/'dsr/contracts.json'))
    assert check(readback,specs)==tests
    proof={'release':'0.52','offline':True,'prior_contracts':original,'delivery':tests,
            'dsr':load(out/'dsr/contracts.json'),'replays':load(out/'dsr/replay.json'),'plugin':load(out/'DSR-plugin.json'),'stock':load(out/'DSR-stock.json'),'archives':archives}
    emit(out/'report-v052.json',js(proof))
    emit(out/'SHA256SUMS-v052.txt',''.join(d['sha256']+'  '+d['file']+'\n' for d in archives.values()).encode())
    print('0.52 PASS',tests,flush=True)
if __name__=='__main__':build()
