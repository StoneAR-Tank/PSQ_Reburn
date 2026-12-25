"""Offline v0.53 release from one empty checkout. Never uses a deployed DLL, PEX,
co-save, user preset, a compiled old PSQ archive or a game executable as input."""
import os,sys,shutil,subprocess as sp,hashlib,json,re,tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import compile_psc as base
from compile_psc import run,sha,load,verify,root,out,deps,longpath
from dsr52 import installer as inst,stock,panel,replay,records
from dsr52.compile_dsr import compile_layer
from selection import audit
from verify import check,check_pex,sha_file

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
    files[inst.flag]=b'PSQ Reburn 0.53 | DSR 1.4.1 | API 69\r\n'
    modules={}
    for path,label,values in ((inst.bridge,'DSR52',files),(inst.stock,'DSR52-Mesh',overrides)):
        result=component(label,inst.manifest(values,label))
        modules.update({path+'/'+k:p for k,p in result.items()})
    return modules

def assemble(assets,scripts,adapter):
    """One producer per distinct input. Both package shapes project from it."""
    from ui.panel import build as render
    recipe=load('recipe.json')
    layout={name:load(name+'.json') for name in ('FOMOD','Complete')}
    f=layout['FOMOD']
    by_id={k:assets/name for k,name in recipe['files'].items()}
    # The inputs remain the immutable G018 templates. Refresh these two
    # release labels before recomputing the manifest dependency graph.
    for name in ('00_Core/Docs/PSQ-GraphGuard/PACKAGE-MANIFEST.json','20_Options/60-UBE/Group001/PSQ-UBE服装说明.md'):
        key=f[name]
        data=by_id[key].read_bytes()
        assert data.count(b'0.52')==1
        by_id[key]=emit(out/'labels'/key,data.replace(b'0.52',b'0.53'))
    def register(key,path):
        assert path.is_file(),path
        if key in by_id:assert sha_file(by_id[key])==sha_file(path),(key,path)
        else:by_id[key]=path
    for path,vm in recipe['scriptIds'].items():
        register(f[path],scripts[vm])
    assert not (root/'inputs').exists()
    for rel,key in recipe['masters'].items():
        p=root/'inputs'/rel
        p.parent.mkdir(exist_ok=True,parents=True)
        shutil.copyfile(by_id[key],p)
        assert sha_file(p)==key
    sys.path.insert(0,str(root/'records'))
    from merge import merge,clean_intro
    for p in sorted(Path('inputs/records').rglob('*.esm')):
        raw=merge(p.read_bytes())
        h=hashlib.sha256(raw).hexdigest()
        assert h in f.values()
        register(h,emit(out/'masters'/h,clean_intro(raw)))
    for k,h in f.items():
        name=Path(k).name
        if not name.startswith('PSQ') or not name.endswith('.dll'):continue
        file=out/'core'/('ostim' if k.startswith('11_') else 'sexlab')/name
        if name=='PSQGraphGuard.dll':file=root/'lab/h1auto/build'/name
        elif not file.exists():file=out/'extras'/name
        assert file.read_bytes()[:2]==b'MZ'
        register(h,file)
    for k,p in adapter.items():register(f[k],p)
    run(sys.executable,'-B','masks.py',cwd=root/'aura51')
    data=root/'aura51/Data'
    masks=load('aura51/files.json')
    for k,h in masks.items():
        if k.endswith('.wav'):
            supplied=assets/'atelier'/k
            assert sha_file(supplied)==h
            emit(data/k,supplied.read_bytes())
    assert len(masks)==85 and sum(k.startswith('textures/') for k in masks)==77
    verify(data,masks)
    for k,h in masks.items():
        assert f['00_Core/'+k.replace('textures/PSQ/','textures/psq/')]==h
        register(h,data/k)
    register(f['00_Core/'+inst.guide],root/'dsr52/GUIDE.md')
    for key,path in render(assets,deps,out/'ui',f).items():register(key,path)
    required=set(f.values())|set(layout['Complete'].values())|set(recipe['masters'].values())
    assert required==set(by_id), ('missing',required-by_id.keys(),'extra',by_id.keys()-required)
    # Only real rebuilds change hashes. Refresh manifests from leaf to root.
    hashes={h:sha_file(p) for h,p in by_id.items()}
    templates={h for h,k in recipe['files'].items() if k.lower().endswith('.json')}
    referenced={}
    for h in templates:
        b=by_id[h].read_bytes()
        referenced[h]={x.decode() for x in re.findall(rb'[a-f0-9]{64}',b)} & templates
    pending=set(templates)
    while pending:
        level={h for h in pending if not referenced[h]&pending}
        assert level,'manifest cycle'
        for h in sorted(level):
            b=by_id[h].read_bytes()
            new=re.sub(rb'[a-f0-9]{64}',lambda m:hashes.get(m[0].decode(),m[0].decode()).encode(),b)
            if new!=b:
                by_id[h]=emit(out/'metadata'/h,new)
                hashes[h]=sha_file(by_id[h])
        pending-=level
    return {n:{k:by_id[h] for k,h in mapping.items()} for n,mapping in layout.items()}


def pack(name,files,expected,readback_root):
    # On volumes without hardlink support the stage alone may exceed 9 GiB.
    # Discard this private temporary tree before extracting the archive.
    with tempfile.TemporaryDirectory(prefix='stage-'+name+'-',dir=out) as directory:
        file=compress(name,files,expected,longpath(Path(directory)))
    return extract(name,file,expected,readback_root)

def compress(name,files,expected,target):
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
    file=out/('PSQ-Reburn-v0.53-'+name+'.7z')
    assert not file.exists()
    z=os.environ['SEVENZIP']
    print('Packing',file.name,flush=True)
    run(z,'a','-t7z','-mx=5','-md=96m','-ms=1g','-mmt=2','-bso0',file,'.',cwd=target)
    run(z,'rn','-scsUTF-8','-bso0',file,'@'+str(names))
    return file

def extract(name,file,expected,readback_root):
    z=os.environ['SEVENZIP']
    details=sp.check_output([z,'l','-slt','-ba','-sccUTF-8',file]).decode('utf8')
    entries=[line[7:].replace('\\','/') for line in details.splitlines() if line.startswith('Path = ')]
    assert len(entries)==len(expected) and set(entries)==set(expected)
    run(z,'t','-bso0',file)
    sub=longpath(readback_root/name)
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
    paths={Path(os.environ['PSQ_MSVC']).resolve():'MSVC',root:'PSQ',deps:'Deps',Path(os.environ['COMMONLIB_ROOT']).resolve():'SDK',
           Path(os.environ['OSTIM_ROOT']).resolve():'OStimSDK'}
    maps=['/pathmap:'+str(p)+'='+paths[p] for p in sorted(paths,key=lambda p:-len(str(p)))]
    os.environ['CL']=sp.list2cmdline(['/experimental:deterministic',*maps])
    from library import inventory
    assets=inventory(root,deps)
    scripts,refs,ids,gaps=base.compile_scripts()
    assert not gaps and len(refs)==len(scripts)==len(ids)==225 and set(refs)==set(ids.values())
    run('cmd','/d','/c','dsr52\\check.cmd',out/'unit')
    adapter=layer()
    run(sys.executable,'-B','native.py')
    run(sys.executable,'-B','extra.py')
    from atelier.artwork import build as build_art
    art=build_art(assets,out/'atelier')
    return finish(assemble(assets,scripts,adapter),art)

def finish(sets,art):
    from release52 import compose
    from release_audit import delivery
    specs={name:{k:sha_file(p) for k,p in rows.items()} for name,rows in sets.items()}
    original=audit(specs['FOMOD'],specs['Complete'],sets['FOMOD'],{})
    assert all(v==[800,0,5,0] for v in original.values())
    dsr=load(out/'dsr/contracts.json')
    check_pex(sets,load('contracts.json')|load(out/'g018/contracts.json'),dsr)
    baseline=check(sets,specs)
    sets=compose(sets,out,art)
    specs={name:{k:sha_file(p) for k,p in rows.items()} for name,rows in sets.items()}
    tests=delivery(sets,specs,dsr)
    for name in sets:emit(out/(name+'-v053.files.json'),js(specs[name]))
    readback={};archives={}
    with tempfile.TemporaryDirectory(prefix='readback-',dir=out) as directory:
        with ThreadPoolExecutor(2) as workers:
            work={name:workers.submit(pack,name,files,specs[name],Path(directory)) for name,files in sets.items()}
            for name,job in work.items():
                readback[name],archives[name]=job.result()
        assert delivery(readback,specs,dsr)==tests
    proof={'release':'0.53','offline':True,'prior_contracts':original,'baseline':baseline,'delivery':tests,
            'dsr':load(out/'dsr/contracts.json'),'replays':load(out/'dsr/replay.json'),'plugin':load(out/'DSR-plugin.json'),'stock':load(out/'DSR-stock.json'),'archives':archives}
    emit(out/'report-v053.json',js(proof))
    emit(out/'SHA256SUMS-v053.txt',''.join(d['sha256']+'  '+d['file']+'\n' for d in archives.values()).encode())
    print('0.53 PASS',tests,flush=True)
if __name__=='__main__':build()
