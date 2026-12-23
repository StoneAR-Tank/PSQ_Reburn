"""Rebuild PSQAppearance with the exact v0.52 provider source and SDK for each target."""
from paths import *
import shutil, subprocess as sp, sys

def init():
    here=Path.cwd()
    os.chdir(TOOL)
    try:
        sys.path.insert(0,str(TOOL))
        import env52
    finally:os.chdir(here)
    return env52

def copy(src,dst):
    dst.parent.mkdir(parents=True,exist_ok=True)
    if not dst.exists() or src.read_bytes()!=dst.read_bytes():shutil.copy2(src,dst)

def stage(v):
    pin(v)
    full=WORK/v
    refs=SOURCE/v
    fixed=set()
    for loc in ('flight','main/native','main/policy44','vendor','main/sync.py','build.py'):
        src=refs/loc
        for f in (src.rglob('*') if src.is_dir() else [src]):
            if not f.is_file() or '__pycache__' in f.parts:continue
            dst=full/f.relative_to(refs)
            edits=LIVE/f.relative_to(refs)
            if loc=='main/native':
                edits=LIVE/'main'/f.name
                provider=LIVE/'providers'/v/f.name
                if provider.exists():edits=provider
            copy(edits if edits.is_file() else f,dst)
            fixed.add(dst)
    native=full/'main/native'
    for d,dest in [(LIVE/'main/atelier',native/'atelier'),(PROJECT/'core',native/'atelier/core')]:
        for f in d.rglob('*'):
            if f.is_file() and f.suffix in {'.inc','.inl','.h'}:
                k=dest/f.relative_to(d)
                copy(f,k);fixed.add(k)
    for name in ('SurfaceCut.h','Visibility.h'):
        k=native/'atelier'/name
        copy(PROJECT/'runtime'/name,k)
        fixed.add(k)
    for f in native.rglob('*'):
        if f.is_file() and f not in fixed:raise RuntimeError(f'Stale input {f}')
    for f in [*(LIVE/'main').glob('*'),*(LIVE/'providers'/v).glob('*')]:
        if f.is_file() and (native/f.name) not in fixed:raise RuntimeError(f'Missing upstream input {f}')
    from variants import provider_files
    provider_files(native,v)
    sp.run([sys.executable,'-B','main/sync.py','--sync'],cwd=full,check=True)
    sp.run([sys.executable,'-B','main/sync.py','--check'],cwd=full,check=True)
    return full
def source_id(v):
    h=hashlib.sha256()
    h.update(json.dumps(pin(v),sort_keys=True).encode())
    for folder in (LIVE/'main',LIVE/'providers'/v,PROJECT/'core'):
        for p in sorted(folder.rglob('*')):
            if p.is_file() and '__pycache__' not in p.parts:
                h.update(p.relative_to(PROJECT).as_posix().encode()+b'\0'+bytes.fromhex(sha(p)))
    for p in (PROJECT/'runtime/SurfaceCut.h',PROJECT/'runtime/Visibility.h',HERE/'build.py',HERE/'variants.py'):
        h.update(bytes.fromhex(sha(p)))
    return h.hexdigest()
def check_stamp(v):
    record=WORK/v/'build-proof.json'
    if not record.is_file():raise RuntimeError('No compilation receipt for '+v)
    stamp=json.loads(record.read_text(encoding='utf8'))
    if stamp.get('source')!=source_id(v) or stamp.get('dll')!=sha(WORK/v/v/DLL.name):
        raise RuntimeError('Native source or DLL changed since compile: '+v)
def build(v):
    stamp=source_id(v)
    env=init()
    full=stage(v)
    sp.run([sys.executable,'-B','build.py','--compile',v],cwd=full,check=True)
    libs='advapi32 bcrypt d3d11 d3dcompiler dbghelp dxgi ole32 shell32 user32 version'.split()
    out=full/v
    sp.run(['link','/nologo','/dll','/machine:x64','/out:PSQAppearance.dll','/map:PSQAppearance.map',
        'PSQAppearance.obj','pugixml.obj','PSQAppearance.res',TOOL/'lib52/exact.lib',
        next(env.sdk.glob('packages/s/spdlog/*/*/lib/spdlog.lib')),*[s+'.lib' for s in libs]],cwd=out,check=True)
    if source_id(v)!=stamp:raise RuntimeError('Native inputs changed while compiling '+v)
    (full/'build-proof.json').write_text(json.dumps(dict(source=stamp,dll=sha(out/DLL.name)),indent=2),encoding='utf8')
    check_stamp(v)
    print(v,sha(out/DLL.name))
if __name__=='__main__':
    for variant in sys.argv[1:] or list(NAMES):
        if variant not in NAMES:raise SystemExit('choose ostim or sexlab')
        build(variant)
