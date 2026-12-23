"""Static checks against each framework's currently deployed native baseline."""
from build import *
import re,struct
from canvas import mesh,check as check_canvas
NIF=mesh
plates=Path("textures/PSQ/Coronation/AtelierV5")
PLATES=[plates/f'{kind}{i:02}.dds' for kind,nums in [('Rank',range(1,11)),('Hand',(2,4)),('Face',(3,*range(5,11)))] for i in nums]
FILES=[NIF,*PLATES]
def must(value,what):
    if not value:raise RuntimeError(str(what))
def contents(path):
    return {p.relative_to(path).as_posix():sha(p) for p in sorted(path.rglob('*')) if p.is_file() and '__pycache__' not in p.parts}
def code_fingerprint():
    x=hashlib.sha256()
    for d in ('live','core','runtime'):
        x.update(json.dumps(contents(PROJECT/d),sort_keys=True).encode())
    return x.hexdigest()
def packet(v):
    return {DLL:WORK/v/v/DLL.name,**{rel:WORK/'assets'/rel for rel in FILES}}
def inspect_art():
    directory=WORK/'assets'
    must(set(contents(directory))=={rel.as_posix()for rel in FILES},"Asset allowlist")
    check_canvas(directory/NIF)
    for p in PLATES:
        image=(directory/p).read_bytes()
        dim=2048 if p.stem.startswith('Rank')else 512 if p.stem.startswith('Hand')else 1024
        must(image[:4]==b'DDS ' and image[84:88]==b'DXT5',p)
        h,w=struct.unpack_from('<II',image,12)
        levels=struct.unpack_from('<I',image,28)[0]
        must((w,h,levels)==(dim,dim,dim.bit_length()),p)
        must(len(image)==128+sum(max(4,dim>>s)**2 for s in range(levels)),p)
    print('Package: one private graph, 19 mipmapped BC3 plates, runtime DLL only')
def dump(p,option):
    return sp.check_output(['dumpbin','/nologo','/'+option,p],encoding='utf-8',errors='replace')
def pe(p):
    b=p.read_bytes()
    loc=int.from_bytes(b[60:64],'little')
    must(b[loc:loc+6]==b'PE\x00\x00d\x86',f'not x64 {p}')
    exports=set(re.findall(r'(?m)^\s*\d+\s+[0-9ABCFDE]+\s+[0-9ABCDEF]{8}\s+(\w+)',dump(p,'exports')))
    must(exports=={'SKSEPlugin_Load','SKSEPlugin_Query','SKSEPlugin_Version','PSQ_GetExternalAPI'},(p,exports))
    libs=set(s.strip().lower()for s in dump(p,'dependents').splitlines() if s.lower().strip().endswith('.dll') and ' ' not in s.strip())
    must('kernel32.dll'in libs,(p,libs))
    return b,libs
def other_framework(b,v):
    query=b'sexlab' if v=='ostim' else b'ostim'
    # The MSVC anonymous namespace suffix incorporates the build path.
    return {re.sub(rb'\?A0x[0-9a-f]{8}',b'?A0x',s) for s in re.findall(rb'[ -~]{5,}',b) if query in s.lower()}
def inspect_plugin(v):
    check_stamp(v)
    previous=SOURCE/v/v/DLL.name
    target=WORK/v/v/DLL.name
    b0,oldlibs=pe(previous)
    b,libs=pe(target)
    must(libs==oldlibs,('imports',v,libs^oldlibs))
    must(other_framework(b,v)==other_framework(b0,v),('framework delta',v,list(other_framework(b,v)^other_framework(b0,v))[:3]))
    for signature in (b'PSQ-ATELIER',b'Atelier-52.4',b'PSQ-InkChoice','全身进化（默认）'.encode(),'腹部进化'.encode(),'开启全身进化会覆盖其他所有 PSQ 纹身。'.encode(),b'_root.uxShowTip',b'_root.sgGeneralKeys',b'faceCheck',b'skinContinuity',b'inkResult',b'skinCue',b'Atelier52.nif',b'AtelierV5',b'steadyInk',b'PSQ-AURA51',b'PSQ-MORPH'):
        must(signature in b,('missing',v,signature))
    must((b'PSQOSkinRelay'in b)==(v=='ostim'),('relay',v))
    must((b'PSQ-ATELIER] OBody'in b)==(v=='ostim'),('morph',v))
    for token in (b"Mage's Daily Outfit",b'garments.dat',b'skin.dat',b'actor.bin',b'psq-atelier/local'):
        must(token not in b,'Fixture leaked '+str(token))
    print(v,len(b),'bytes',sha(target),'exports=4 imports unchanged; no opposite-framework additions')
def validation():
    init()
    inspect_art()
    for v in NAMES:inspect_plugin(v)
    print('Source fingerprint',code_fingerprint())
if __name__=='__main__':validation()
