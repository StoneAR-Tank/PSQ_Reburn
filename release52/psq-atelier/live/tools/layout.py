"""Fixed, local MO2 file layout for PSQ 0.52. Also used by the standalone rollback."""
from paths import *
import csv, subprocess, io

TARGET=Path("F:/sks/tuantuan-skyrim/mod organizer 2")
OLD=json.loads((LIVE/'installed-inputs.json').read_text(encoding='utf-8-sig'))
MESH=Path('meshes/PSQ/FX/Coronation/Atelier52.nif')
SEAL=Path('textures/PSQ/Coronation/AtelierV5')
ADDED=[MESH,*(SEAL/f'{key}{i:02}.dds' for key,levels in
                   [('Rank',range(1,11)),('Hand',(2,4)),('Face',(3,*range(5,11)))] for i in levels)]
MARKER=Path('SKSE/Plugins/PSQ/RoseCoronation.enabled')
RELAY=Path('scripts/PSQOSkinRelay.pex')
ORIGINAL=Path('meshes/PSQ/FX/Coronation/Rosette.nif')
SKIN=Path('textures/psq/Coronation/Porcelain.dds')
INI=Path('textures/PSQ/Aura51/InkV5/N_Rank01.dds')
ESM=Path('PSQ PlayerSuccubusQuest.esm')
ACTIVE=set().union(*(list(a) for a in OLD.values()))
EXPECTED={v:base for v,(_,_,base) in NAMES.items()}
HISTORY=WORK/'backups'
def check(value,text):
    if not value:raise RuntimeError(str(text))
def closed():
    raw=subprocess.check_output(['tasklist.exe','/fo','csv','/nh'])
    items={a[0].casefold() for a in csv.reader(io.StringIO(raw.decode('mbcs','replace'))) if a}
    check(len(items)>1,'Cannot confirm process list')
    busy=items & {'skyrimse.exe','skyrimvr.exe','skse64_loader.exe','modorganizer.exe',
                  'usvfs_proxy_x64.exe','creationkit.exe','sseedit.exe','sseeditquickautoclean.exe'}
    check(not busy,('Close active game or MO2 tooling first',busy))
def target(name,rel):
    check(any(name in items for items in OLD.values()),('unknown mod',name))
    check(rel in [DLL,*ADDED],('unknown file',rel))
    if rel!=DLL:check(name in EXPECTED.values(),'asset target is not a base')
    p=MODS/name/rel
    check(p.resolve()==p.absolute() and p.is_relative_to(MODS/name),('redirect',p))
    return p
def hidden(p):
    check(p.name==DLL.name and p.resolve()==p.absolute(),p)
    dest=p.with_name(p.name+'.mohidden')
    check(dest.absolute()==dest.resolve(),dest)
    return dest
def version(p):
    if not p.exists():
        check(not p.is_symlink(),p)
        return None
    check(p.is_file() and not p.is_symlink(),p)
    return sha(p)
def listed(p,mark):
    return [s[1:] for s in p.read_text(encoding='utf-8-sig').splitlines() if s.startswith(mark)]
def enabled(profile):
    return listed(MO/'profiles'/profile/'modlist.txt','+')
def wins(profile,files):
    # MO2 writes highest priority first. Check managed providers including
    # overwrite, then the unpacked Data path below the mod stack.
    bins={rel:[] for rel in files}
    groups={}
    for rel in files:groups.setdefault(rel.parent,[]).append(rel)
    for name,path in [('overwrite',MO/'overwrite'),*((n,MODS/n) for n in enabled(profile)),('stock',MO/'StockGame/Data')]:
        for d,paths in groups.items():
            if (path/d).is_dir():
                for rel in paths:
                    if (path/rel).is_file():bins[rel].append(name)
    return bins
def inspect(deployed=False):
    check(len(ADDED)==20 and len(ACTIVE)==7,'bad layout')
    check(MO.resolve()==MO.absolute() and MODS.resolve()==MODS.absolute(),MO)
    profiles={d.name for d in (MO/'profiles').iterdir() if (d/'modlist.txt').is_file()}
    for name in profiles.difference(p for _,p,_ in NAMES.values()):
        check(not ACTIVE.intersection(enabled(name)),('third active profile',name))
    for v,(_,profile,base) in NAMES.items():
        active=enabled(profile)
        plugins=listed(MO/'profiles'/profile/'plugins.txt','*')
        main=ESM.name
        check(main in plugins,(profile,main))
        check(('OStim.esp' in plugins)==(v=='ostim') and ('OBody.esp' in plugins)==(v=='ostim'),profile)
        check(('SexLab.esm' in plugins)==(v=='sexlab'),profile)
        check(any(n.startswith('Body Change NG ') for n in active)==(v=='sexlab'),profile)
        check(any(n.startswith('OSkin NG 1') for n in active)==(v=='ostim'),profile)
        check([n for n in active if n in ACTIVE]==list(OLD[v]),('mod stack',profile))
        check(list(OLD[v])[-1]==base,('base mod',profile))
        providers=wins(profile,[DLL,*ADDED,MARKER,ORIGINAL,SKIN,INI,RELAY,ESM])
        check(providers[DLL]==([base] if deployed else list(OLD[v])),('DLL providers',profile,providers[DLL]))
        for rel in ADDED:check(providers[rel]==([base] if deployed else []),(rel,providers[rel]))
        for rel in [MARKER,ORIGINAL,SKIN,ESM]:
            check(providers[rel] and providers[rel][0]==base,(rel,providers[rel]))
        check(providers[INI] and providers[INI][0]==next(iter(OLD[v])),providers[INI])
        check(providers[RELAY]==([base] if v=='ostim' else []),(profile,providers[RELAY]))
        print(profile, '=>',providers[DLL][0], '| new assets',sum(bool(providers[rel]) for rel in ADDED))
def unchanged():
    # Keep a digest of every other PSQ runtime file. Ignore mutable MO2
    # metadata, and keep all mod/plugin list hashes separately.
    active=set().union(*(enabled(p) for _,p,_ in NAMES.values()))
    keep={}
    for name in sorted(active):
        if not name.startswith('PSQ-'):continue
        root=MODS/name
        digest=hashlib.sha256()
        for file in sorted(root.rglob('*')):
            if not file.is_file() or file.name.lower()=='meta.ini':continue
            rel=file.relative_to(root)
            if name in ACTIVE and (rel==DLL or rel.name==DLL.name+'.mohidden'):continue
            if name in EXPECTED.values() and rel in ADDED:continue
            digest.update(rel.as_posix().encode()+b'\0'+bytes.fromhex(sha(file)))
        keep[name]=digest.hexdigest()
    for profile in (MO/'profiles').iterdir():
        for key in ['plugins.txt','modlist.txt','loadorder.txt']:
            if (profile/key).is_file():keep[profile.name+'/'+key]=sha(profile/key)
    return keep
def original_state():
    for v,mods in OLD.items():
        for name,h in mods.items():
            p=target(name,DLL)
            check(version(p)==h and not version(hidden(p)),('original DLL mismatch',name))
        for rel in ADDED:check(not version(target(EXPECTED[v],rel)),('asset collision',rel))
def runtime_state(manifest):
    for v,mods in OLD.items():
        base=EXPECTED[v]
        for name,h in mods.items():
            p=target(name,DLL)
            if name==base:check(version(p)==manifest['new'][v][DLL.as_posix()] and not version(hidden(p)),p)
            else:check(not version(p) and version(hidden(p))==h,hidden(p))
        for rel in ADDED:
            p=target(base,rel)
            check(version(p)==manifest['new'][v][rel.as_posix()],p)
