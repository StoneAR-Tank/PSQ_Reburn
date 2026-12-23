"""Reversible, hash-checked writes to two MO2 mod roots only."""
from layout import *
import shutil, tempfile, datetime, sys

def at_backup(folder,name):
    check(name in ACTIVE and folder.resolve().parent==HISTORY.resolve(),name)
    dst=folder/name/DLL
    check(dst.resolve()==dst.absolute(),dst)
    return dst

def writefile(src,dst,expected,new):
    check(version(src)==new and version(dst)==expected,('concurrent change',dst))
    dst.parent.mkdir(parents=True,exist_ok=True)
    check(dst.absolute()==dst.resolve(),dst)
    fd,path=tempfile.mkstemp(prefix='.psq-at52-',suffix='.pending',dir=dst.parent)
    os.close(fd)
    temp=Path(path)
    try:
        shutil.copy2(src,temp)
        check(version(temp)==new and version(dst)==expected,('checksum',dst))
        if expected is not None:os.replace(temp,dst)
        else:temp.rename(dst) # On Windows refuses to overwrite a newly-created destination.
    finally:
        if temp.exists():temp.unlink()

def save(manifest,folder):
    folder.mkdir(parents=True,exist_ok=False)
    for v,mods in OLD.items():
        for name,h in mods.items():
            writefile(target(name,DLL),at_backup(folder,name),None,h)
    (folder/'manifest.json').write_text(json.dumps(manifest,indent=2,ensure_ascii=False),encoding='utf-8')
    return folder

def checkbackup(folder,manifest):
    check(manifest['original']==OLD and manifest['target']==str(MO.resolve()),'backup belongs to another installation')
    for v,entries in OLD.items():
        for name,h in entries.items():check(version(at_backup(folder,name))==h,('invalid backup',name))
        check(set(manifest['new'][v])=={p.as_posix() for p in [DLL,*ADDED]},v)

def restore(folder,manifest,partial=False):
    checkbackup(folder,manifest)
    if not partial:runtime_state(manifest)
    # In the event of an interrupted installation only revert exact changes,
    # never overwrite another edit, including one made after the backup.
    work=[]
    for v,mods in OLD.items():
        base=EXPECTED[v]
        for name,h in mods.items():
            p=target(name,DLL)
            if version(p)==h and not version(hidden(p)):continue
            if name==base:
                new=manifest['new'][v][DLL.as_posix()]
                check(version(p)==new and not version(hidden(p)),('DLL changed since install',p))
                work.append(('base',p,at_backup(folder,name),new,h))
            else:
                check(version(p) is None and version(hidden(p))==h,('old overlay changed',p))
                work.append(('overlay',p,hidden(p),h,None))
        for rel in ADDED:
            p=target(base,rel)
            if not version(p):continue
            h=manifest['new'][v][rel.as_posix()]
            check(version(p)==h,('asset changed',p))
            work.append(('asset',p,None,h,None))
    for kind,p,src,h,old in work:
        if kind=='base':writefile(src,p,h,old)
        elif kind=='overlay':
            check(not p.exists() and version(src)==h,p)
            src.rename(p)
        else:
            check(version(p)==h,p)
            p.unlink()
    for base in EXPECTED.values():
        folder52=target(base,ADDED[-1]).parent
        if folder52.is_dir() and not any(folder52.iterdir()) and base in manifest['new_dirs']:
            folder52.rmdir()
    original_state()
    print('Restored the original seven DLL providers and removed only matching Atelier assets.')

def install(folder,manifest,packets,mid=lambda _:None):
    original_state()
    save(manifest,folder)
    checkbackup(folder,manifest)
    closed()
    try:
        # Add all private files before changing either active DLL.
        for v,base in EXPECTED.items():
            for rel in ADDED:
                dst=target(base,rel)
                writefile(packets[v][rel],dst,None,manifest['new'][v][rel.as_posix()])
                mid(dst)
        for v,base in EXPECTED.items():
            dst=target(base,DLL)
            writefile(packets[v][DLL],dst,OLD[v][base],manifest['new'][v][DLL.as_posix()])
            mid(dst)
        # Hide old lower-priority libraries first. The V5 data still wins.
        for v,mods in OLD.items():
            for name in reversed(mods):
                if name==EXPECTED[v]:continue
                p=target(name,DLL)
                check(version(p)==mods[name] and not version(hidden(p)),name)
                p.rename(hidden(p))
                mid(p)
        runtime_state(manifest)
        inspect(True)
        check(unchanged()==manifest['unchanged'],'unexpected profile or mod change')
        (folder/'verified.json').write_text(json.dumps(manifest['new'],indent=2),encoding='utf-8')
    except BaseException:
        print('Verification interrupted. Reverting owned changes.')
        restore(folder,manifest,partial=True)
        raise

def dated():
    return HISTORY/datetime.datetime.now(datetime.timezone.utc).strftime('%Y%m%dT%H%M%SZ')
def load(folder):
    check(folder.resolve().parent==HISTORY.resolve() and folder.resolve()==folder.absolute(),folder)
    manifest=json.loads((folder/'manifest.json').read_text(encoding='utf-8'))
    checkbackup(folder,manifest)
    return manifest
def revert(folder):
    check(MO==TARGET and MO.resolve()==TARGET.absolute(),'unexpected game path')
    closed()
    restore(folder,load(folder),partial=True)
    inspect(False)
if __name__=='__main__':
    if len(sys.argv)!=3 or sys.argv[1]!='restore':raise SystemExit('transaction.py restore BACKUP_NAME')
    revert(HISTORY/sys.argv[2])
