from gear import *
db={int(k):v for k,v in json.loads(read(p/'forms.json')).items()}
files2={}
for arm,slot,label,records in json.loads(read(p/'gear.json'))['catalog']:
    targets=[]
    for ad in db[arm]['addons']:
        if ad<0: continue
        private=ad+0x40000+(0xe000 if slot in [42,44] else 0xd000)
        if arm<65536 and db.get(private,{}).get('model'):ad=private
        path=db[ad]['model']
        if path:targets.append(path)
    assert targets,(arm,slot,label)
    files2[arm]={'slot':slot,'label':label,'addons':dict.fromkeys(targets)}
left={s for v in files2.values() for s in v['addons']}
winners={}
for d in [M.parent/'overwrite',*(M/x for x in modlist)]:
    root=d/'meshes'
    if not root.is_dir():continue
    # Only visit directories used by the installed entries.
    for group in {s.split('\\')[0] for s in left}:
        if not (root/group).is_dir():continue
        for fn in list(left):
            if fn.startswith(group+'\\') and (root/fn).is_file():
                assert (root/fn).read_bytes()[:18].startswith(b'Gamebryo File Format'[:18]),fn
                left.remove(fn);winners[fn]=d.name
sys.path.insert(0,str(w.parent/'g013'))
from archives import entries,extract
loose=dict(winners)
archives={}
for archive in (M/'為龍之奥秘石 3BA').glob('*.bsa'):
    assert (archive.stem+'.esp').casefold() in [z.casefold() for z in plugins]
    index=entries(archive)
    for fn in list(left):
        record=index.get('meshes\\'+fn.casefold())
        if record:
            body=extract(archive,record)
            assert body.startswith(b'Gamebryo File Format'),fn
            archives[fn]={'archive':archive.name,'bytes':len(body),'sha':hashlib.sha256(body).hexdigest()}
            left.remove(fn);winners[fn]=archive.name
for item in files2.values():
    for s in item['addons']:item['addons'][s]=winners.get(s)
print('verified',len(winners),'unique assets from',len(files2),'pieces',collections.Counter(winners.values()))
print('unresolved',len(left),sorted(left)[:7])
put(p/'meshes.json',json.dumps({'gear':files2,'loose':loose,'fromArchive':archives,'unresolved':sorted(left)},ensure_ascii=False,indent=2))
