"""Build the V5 branch from the private masters into its own runtime namespace."""
from pathlib import Path
import hashlib, json, os, struct, subprocess, zipfile
from . import canvas, inkplates
HERE=Path(__file__).resolve().parent
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()

PIGMENTS=[f'{part}{n:02}.dds' for part,levels in [('Rank',range(1,11)),('Hand',(2,4)),('Face',(3,*range(5,11)))] for n in levels]
STATICS=set(PIGMENTS)|{'N_'+f for f in PIGMENTS if f.startswith('Rank')}
def inputs():
    source=Path(os.environ.get('PSQ_INKV5',HERE.parents[1]/'InkV5')).resolve()
    masters=json.loads((HERE/'inputs.json').read_bytes())
    assert len(masters)==3
    for name,h in masters.items():
        p=source/name
        if not p.is_file() or sha(p)!=h:raise ValueError(f'Wrong InkV5 input: {p}')
    return [source/name for name in masters if not name.endswith('-Art.zip')]

def build(assets,work,verify=True):
    work.mkdir(parents=True,exist_ok=False)
    runtime=work/'data'
    psq=runtime/'textures/psq'
    ink=psq/'overlays/InkV5'
    flow=psq/'InkV5Flow'
    plates=psq/'Coronation/AtelierV5'
    result=set()
    for path in inputs():
        with zipfile.ZipFile(path) as z:
            for item in z.infolist():
                name=Path(item.filename).name
                if name not in STATICS:continue
                assert name not in result and item.file_size<=32*1024**2
                result.add(name)
                target=(psq/'Aura51/InkV5' if name.startswith('N_') else ink)/name
                target.parent.mkdir(exist_ok=True,parents=True)
                data=z.read(item)
                assert data.startswith(b'DDS ')
                target.write_bytes(data)
    assert result==STATICS and len(result)==29
    nif=runtime/canvas.mesh
    nif.parent.mkdir(exist_ok=True,parents=True)
    nif.write_bytes(canvas.encode(assets/'payload/00_Core/meshes/PSQ/FX/Coronation/Rosette.nif'))
    canvas.check(nif)
    subprocess.run(['cl','/nologo','/std:c++20','/O2','/EHsc','/utf-8',HERE/'flow.cpp','/Feflow.exe'],cwd=work,check=True)
    subprocess.run([work/'flow.exe',ink,flow],cwd=work,check=True)
    plates.mkdir(exist_ok=True,parents=True)
    for name in PIGMENTS:
        pixels,error=inkplates.compile_mask(ink/name)
        (plates/name).write_bytes(pixels)
        for i in range(50):
            f=flow/Path(name).stem/f'{i:02}.dds'
            size=1024 if name.startswith('Rank') else 512
            assert f.stat().st_size==128+size*size
            with f.open('rb') as stream:h=stream.read(128)
            assert h[:4]==b'DDS ' and h[84:88]==b'DXT5' and struct.unpack_from('<II',h,12)==(size,size)
    files={p.relative_to(runtime).as_posix():p for p in runtime.rglob('*') if p.is_file()}
    assert len(files)==999
    digests={k:sha(p) for k,p in sorted(files.items())}
    (work/'artwork.json').write_text(json.dumps(digests,indent=1)+'\n','utf8')
    if verify:
        reference=json.loads((HERE/'reference.json').read_bytes())
        bad=[k for k in reference.keys()|digests if reference.get(k)!=digests.get(k)]
        assert not bad,('Atelier artwork changed',len(bad),bad[:5])
    print('V5: 29 static maps + 500 1024px frames + 450 512px frames + 19 transformation masks + 1 effect tree',flush=True)
    return files
