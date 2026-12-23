"""Build inputs and test paths. Never auto-discover the selected profile."""
from pathlib import Path
import hashlib, json, os
HERE=Path(__file__).resolve().parent
LIVE=HERE.parent
PROJECT=LIVE.parent
BASE=PROJECT.parent/'psq-v052-audit'/'visual52'
WORK=PROJECT/'local/runtime'
SOURCE=BASE/'obskin52/flow52'
TOOL=BASE/'native52'
BOOTSTRAP=TOOL/'env52.py'
MO=Path(os.environ.get('PSQ_MO','F:/sks/tuantuan-skyrim/mod organizer 2'))
MODS=MO/'mods'
DLL=Path('SKSE/Plugins/PSQAppearance.dll')
NAMES={'ostim':('OStim','TuanTuan V11 - OStim','PSQ-Reburn-v0.52-OStim-OBody-OSkin'),
       'sexlab':('PPlus','团娜娜 V11','PSQ-Reburn-v0.52-PPlus')}
def sha(f):
    with f.open('rb') as fp:return hashlib.file_digest(fp,'sha256').hexdigest()
def fingerprint(v):
    root=SOURCE/v
    h=hashlib.sha256()
    for loc in ['main/native','main/policy44','main/sync.py','flight','vendor','build.py']:
        p=root/loc
        for file in sorted(p.rglob('*') if p.is_dir() else [p]):
            if not file.is_file() or '__pycache__' in file.parts:continue
            h.update(file.relative_to(root).as_posix().encode()+b'\0'+bytes.fromhex(sha(file)))
    return {'source':h.hexdigest(),'reference':sha(root/v/DLL.name) if (root/v/DLL.name).exists() else None}
def pin(v):
    ref=json.loads((LIVE/'upstream.json').read_text())[v]
    # Binary references are omitted from the source distribution.
    if fingerprint(v)['source']!=ref['source']:raise RuntimeError(f'{v}: original inputs changed, inspect before rebuilding')
    return ref
