"""Local-only roundtrip against copies. Each failure point must restore all prior bytes."""
from pathlib import Path
import tempfile, sys, os
tools=Path(__file__).resolve().parents[1]/'tools'
sys.path.insert(0,str(tools))
work=tools.parent.parent/'local/runtime'
with tempfile.TemporaryDirectory(dir=work,prefix='mo2-check-') as scratch:
    os.environ['PSQ_MO']=str(Path(scratch)/'MO')
    import layout as l, transaction as t
    assert l.MO.absolute().is_relative_to(work) and l.MO!=l.TARGET
    t.HISTORY=l.HISTORY=Path(scratch)/'history'
    t.closed=lambda:None
    def put(file,text):
        file.parent.mkdir(exist_ok=True,parents=True)
        file.write_text(text,encoding='utf-8')
        return file
    def fingerprint():
        return {f.relative_to(l.MO).as_posix():l.sha(f) for f in l.MO.rglob('*') if f.is_file()}
    packets={}
    for v,(_,p,base) in l.NAMES.items():
        profile=l.MO/'profiles'/p
        ol=v=='ostim'
        put(profile/'plugins.txt','*PSQ PlayerSuccubusQuest.esm\n'+('*OStim.esp\n*OBody.esp' if ol else '*SexLab.esm'))
        put(profile/'modlist.txt','\n'.join('+'+x for x in l.OLD[v])+('\n+OSkin NG 1.3' if ol else '\n+Body Change NG 1'))
        for name in l.OLD[v]:
            item=put(l.target(name,l.DLL),name)
            l.OLD[v][name]=l.sha(item)
        for x in [l.MARKER,l.ORIGINAL,l.SKIN,l.ESM]+([l.RELAY] if ol else []):
            put(l.MODS/base/x,str(x))
        put(l.MODS/next(iter(l.OLD[v]))/l.INI,'existing ink')
        packets[v]={x:put(Path(scratch)/'new'/v/x,'test_payload_'+v+str(x)) for x in [l.DLL,*l.ADDED]}
    l.inspect();l.original_state()
    old=fingerprint()
    data=dict(original=l.OLD,target=str(l.MO.resolve()),new_dirs=list(l.EXPECTED.values()),unchanged=l.unchanged(),
        new={v:{k.as_posix():l.sha(s) for k,s in files.items()} for v,files in packets.items()})
    class TestAbort(Exception):pass
    for point in [1,39,41,42,43,45,47,0]:
        wrote=[]
        def fail(dst):
            wrote.append(dst)
            if point==len(wrote):raise TestAbort
        folder=t.HISTORY/f'trial{point}'
        try:t.install(folder,data,packets,mid=fail)
        except TestAbort:assert point>0 and len(wrote)==point
        else:
            assert not point and len(wrote)==47
            l.runtime_state(data)
            path=l.target(l.EXPECTED['sexlab'],l.ADDED[-1])
            before=path.read_bytes()
            path.write_bytes(b'unexpected content')
            changed=fingerprint()
            try:t.restore(folder,t.load(folder),True)
            except RuntimeError:assert changed==fingerprint()
            else:raise AssertionError('foreign change ignored')
            path.write_bytes(before)
            t.restore(folder,t.load(folder))
        assert old==fingerprint()
    print('MO2 copies: 7 interrupted installs and risk of external edit detected, all 47 writes reverted cleanly.')
