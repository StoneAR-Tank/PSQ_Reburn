"""Upgrade both Atelier builds in place, leaving assets and MO2 alone."""
from transaction import *
import argparse
PRIOR=HISTORY/'20261223T091117Z'
ARCHIVE=WORK/'revisions'
KEY=DLL.as_posix()
BASELINE={'ostim':'e98221b221e101d6066d0df949dbb2f5f6f2127fc85d0175dce14e888b175f34',
       'sexlab':'b4981b40b226d1e05da9a4e0137ada4780330926f0d35a4ca596a871789de527'}

R2='20261223T113221Z'
R2_HASH={'ostim':'97f74715803f6ca3615101df5fa733c44f37ca05531f7eea38a9c437da3e3b81',
         'sexlab':'25bf73d2eed13bc7477d83905627573857d2668c4a5a4611fde01272a07809fe'}
R3='20261223T114209Z'
R3_HASH={'ostim':'b8950f4af5c4a4b706834ab2e3f30f7f75188bcbcccb968fdbb6282564fbd12b',
         'sexlab':'06d3b4aff3ceae531ccee2f61dfb03e5c7fed39972a8843852c9d352b840ebb8'}
def prior_hash(folder):
    return BASELINE if folder.name==R2 else R2_HASH if folder.name==R3 else R3_HASH
def release(folder):
    return '52.2' if folder.name==R2 else '52.3' if folder.name==R3 else '52.4'
def previous():
    check(MO==TARGET and MO.resolve()==TARGET,'Unexpected MO2')
    m=load(PRIOR)
    for v in NAMES:check(m['new'][v][KEY]==BASELINE[v],('Unexpected original',v))
    return m

def versions(m):
    return {v:m['new'][v][KEY] for v in NAMES}

def state(next_dll):
    m=previous()
    for v in NAMES:m['new'][v][KEY]=next_dll[v]
    return m

def backup_path(folder,v):
    check(folder.parent==ARCHIVE and folder.resolve()==folder.absolute() and v in NAMES,'Invalid backup path')
    p=folder/EXPECTED[v]/DLL
    check(p.resolve()==p.absolute(),p)
    return p

def write_pair(from_files,to_files,sources,recovery,validate_both):
    # A failure after the first replacement cannot strand opposite versions.
    # Only roll back our exact bytes. Never overwrite concurrent changes.
    replaced=[]
    try:
        for v in NAMES:
            p=target(EXPECTED[v],DLL)
            writefile(sources[v],p,from_files[v],to_files[v])
            replaced.append(v)
        validate_both()
    except BaseException:
        for v in reversed(replaced):
            p=target(EXPECTED[v],DLL)
            writefile(recovery[v],p,to_files[v],from_files[v])
        raise

def read_record(folder):
    before=prior_hash(folder)
    with (folder/'update.json').open(encoding='utf-8') as src:record=json.load(src)
    check(record['target']==str(MO) and record['prior']==before and
          set(record['new'])==set(NAMES),'Unexpected revision')
    for v in NAMES:
        check(version(backup_path(folder,v))==before[v],('Corrupt backup',v))
        check(version(folder/(v+'-'+release(folder)+'.dll'))==record['new'][v],('Corrupt update',v))
    return record

def verify(folder,unchanged_now=None):
    record=read_record(folder)
    runtime_state(state(record['new']))
    inspect(True)
    for v in NAMES:
        b=target(EXPECTED[v],DLL).read_bytes()
        check(('Atelier-'+release(folder)).encode() in b and b'faceCheck'in b and b'inkResult'in b,('Marker',v))
        check((b'PSQOSkinRelay' in b)==(v=='ostim'),('Provider',v))
    if unchanged_now is not None:check(unchanged()==unchanged_now,'Mod or profile changed during write')
    print('Verified active DLLs',record['new'])

def apply(commit=False):
    from validate import validation,packet,code_fingerprint
    check(read_record(ARCHIVE/R3)['new']==R3_HASH,'Unexpected 52.3 archive')
    current=state(R3_HASH)
    runtime_state(current)
    inspect(True)
    validation()
    next_dll={}
    for v in NAMES:
        bundle=packet(v)
        check(set(bundle)=={DLL,*ADDED},('Unexpected files',v))
        for rel in ADDED:check(sha(bundle[rel])==current['new'][v][rel.as_posix()],('Changed art',rel))
        next_dll[v]=sha(bundle[DLL])
        check(next_dll[v]!=R3_HASH[v],('No change',v))
    print('Only replacing',KEY,next_dll)
    if not commit:return
    closed()
    original=unchanged()
    folder=ARCHIVE/dated().name
    check(folder.resolve()==folder.absolute(),folder)
    folder.mkdir(parents=True,exist_ok=False)
    backups={v:backup_path(folder,v) for v in NAMES}
    updates={v:folder/(v+'-'+release(folder)+'.dll') for v in NAMES}
    for v in NAMES:
        writefile(target(EXPECTED[v],DLL),backups[v],None,R3_HASH[v])
        writefile(packet(v)[DLL],updates[v],None,next_dll[v])
    record={'prior':R3_HASH,'new':next_dll,'target':str(MO),'base_release':str(ARCHIVE/R3),
            'unchanged':original,'sources':code_fingerprint()}
    (folder/'update.json').write_text(json.dumps(record,indent=2,ensure_ascii=False),encoding='utf8')
    read_record(folder)
    print('Backup',folder,flush=True)
    closed()
    runtime_state(current)
    check(unchanged()==original,'Files changed during backup')
    write_pair(R3_HASH,next_dll,updates,backups,lambda:verify(folder,original))
    (folder/'installed.json').write_text(json.dumps(next_dll,indent=2),encoding='utf8')
    print('Verified all other active PSQ files, hidden layers, existing assets and profile lists unchanged.')

def undo(folder):
    closed()
    record=read_record(folder)
    verify(folder)
    original=unchanged()
    def confirm():
        runtime_state(state(record['prior']))
        inspect(True)
        check(unchanged()==original,'Mod or profile changed during restore')
    closed()
    write_pair(record['new'],record['prior'],{v:backup_path(folder,v)for v in NAMES},
        {v:folder/(v+'-'+release(folder)+'.dll') for v in NAMES},confirm)
    print('Restored both prior DLLs from',folder)

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('action',choices=('plan','install','verify','restore'))
    parser.add_argument('revision',nargs='?')
    args=parser.parse_args()
    if args.action in ('install','plan'):apply(args.action=='install')
    else:
        check(args.revision and args.revision==Path(args.revision).name,'Missing revision folder name')
        folder=ARCHIVE/args.revision
        if args.action=='verify':verify(folder)
        else:undo(folder)
