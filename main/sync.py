"""PSQ v0.53. Materialize byte-stable compiler inputs from one source tree."""
from pathlib import Path
import hashlib
import json
import sys
from policy44.generate import build

HERE=Path(__file__).resolve().parent
ROOT=HERE.parent
POLICY="PolicyBodies44.inc"
POLICY_SHA="e7a109caa337e38e0bb8c879171230be5dc2e58f7a45394e8f9c96dd98fe1ed4"
FLAG=b"PSQ_TARGET_OSTIM"
ON=b"#if defined("+FLAG+b")"
OFF=b"#if !defined("+FLAG+b")"
OTHER=b"#else // "+FLAG
END=b"#endif // "+FLAG

PROVIDER=b"PSQ_PROVIDER_OBSKIN"
def split(name,data,flag=FLAG):
    FLAG=flag
    ON=b"#if defined("+FLAG+b")"
    OFF=b"#if !defined("+FLAG+b")"
    OTHER=b"#else // "+FLAG
    END=b"#endif // "+FLAG
    """Ordinary C++ selectors. Refuse nesting, orphan markers and hidden #if's."""
    if FLAG not in data:
        return data,data
    out=[bytearray(),bytearray()]
    active=None
    has_else=False
    for n,line in enumerate(data.splitlines(True),1):
        tag=line.strip()
        if tag in (ON,OFF) and active is None:
            active=int(tag==ON)
            has_else=False
        elif tag==OTHER and active is not None and not has_else:
            active=1-active
            has_else=True
        elif tag==END and active is not None:
            active=None
        elif FLAG in tag or active is not None and tag.startswith(b'#') and not tag.startswith(b'#include "'):
            raise ValueError(f"{name}:{n} unexpected framework directive")
        else:
            for i in (0,1) if active is None else (active,):
                out[i].extend(line)
    if active is not None:
        raise ValueError(f"{name}: unfinished framework guard")
    sexlab,ostim=map(bytes,out)
    # This file had different line endings across the two audited releases.
    if name=="ScarletPages.inc":
        ostim=ostim.replace(b"\r\n",b"\n").replace(b"\n",b"\r\n")
    return sexlab,ostim

def digest(data):
    return hashlib.sha256(data).hexdigest()

def materialize(file,data,write):
    if file.is_file() and file.read_bytes()==data:
        return
    if not write or file.is_symlink():
        raise ValueError(f"{file} is missing or stale. Check local changes before --sync.")
    file.parent.mkdir(parents=True,exist_ok=True)
    file.write_bytes(data)
    if file.read_bytes()!=data:
        raise IOError(file)

def check(write=False):
    root=HERE/'native'
    policy=build()
    if digest(policy)!=POLICY_SHA:
        raise ValueError("Policy44 changed. Recheck the VM signatures, continuations and hotfixes.")
    target=('sexlab','ostim','sexlab-obskin','ostim-obskin')
    src={p.relative_to(root).as_posix():p.read_bytes() for p in root.rglob('*') if p.is_file()}
    src[POLICY]=policy
    trees={}
    for name,raw in sorted(src.items()):
        bc,ob=split(name,raw,PROVIDER)
        trees[name]=(*split(name,bc),*split(name,ob))
        if any(PROVIDER in text or FLAG in text for text in trees[name]):
            raise ValueError('Unresolved branch '+name)
    for fw in target:
        folder=ROOT/fw/'native'
        unknown={p.relative_to(folder).as_posix() for p in folder.rglob('*') if p.is_file()}-src.keys()
        if unknown:
            raise ValueError(f"{fw}: unexpected compiler inputs {unknown}")
    materialize(root/POLICY,policy,write)
    index={}
    for i,fw in enumerate(target):
        index[fw]={}
        for name,pair in trees.items():
            materialize(ROOT/fw/'native'/name,pair[i],write)
            index[fw][name]=digest(pair[i])
    materialize(HERE/'source-index.json',json.dumps(index,indent=2).encode(),write)
    print('Verified',len(src),'native files per target,',sum(a!=b for a,b,c,d in trees.values()),'framework and',sum(a!=c for a,b,c,d in trees.values()),'provider differences.')
    return index

if __name__=='__main__':
    if sys.argv[1:] not in (['--check'],['--sync']):
        raise SystemExit("Choose --check or --sync")
    check('--sync' in sys.argv)
