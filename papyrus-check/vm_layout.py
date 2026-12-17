"""Read-only VM continuation and native dispatch checks; never emits PEX."""
from pathlib import Path
from contracts import inspect, digest
import re, json
ROOT = Path(__file__).resolve().parent
def audit(files):
    policy=(ROOT.parent/'main/native/PolicyBodies44.inc').read_text(encoding='utf8')
    methods=re.findall(r'\{"(\w+)","(PSQ44_\w+)",(\d+),(\w+)\}',policy)
    assert len(methods)==36
    table={(s.lower()+'.pex','/'+n.lower()):(i,int(sig),symbol) for i,(s,n,sig,symbol) in enumerate(methods)}
    assert len(table)==36
    bodies=dict(re.findall(r'int (\w+)\(Context& c,int pc\) \{(.*?)\n\}',policy,re.S))
    routes={};continuations={}
    for file,path in sorted(files.items()):
        ops={};frames={}
        inspect(path.read_bytes(),ops,frames)
        for name,code in ops.items():
            key=file+name
            # The VM continues at the next instruction. Check the saved PC,
            # result destination, arguments, and the successor, including EOF.
            calls=[(i+1,op,args,code[i+1] if i+1<len(code) else None)
                   for i,(op,args) in enumerate(code) if op in (23,24,25)]
            if calls:continuations[key]=[len(calls),digest(calls)]
            hits=[(i,a) for i,(op,a) in enumerate(code) if op==25 and a[0]==(1,b'psqgameplay44')]
            if not hits:continue
            # Panel wrappers use a different name and an extra request argument.
            # Gameplay44 rejects them before any slot read, returning to the VM.
            wrapper=name.startswith(('/panel47_psq44_', '/panel57_psq44_'))
            idx,sig,symbol=table[file,re.sub('^/panel(47|57)_psq44_', '/psq44_', name)]
            for pc,a in hits:
                assert len(a)==6 and a[1][1] in (b'advance',b'advancepure'),key
                assert a[2]==a[4]==(1,b'::psq44cursor'),key
                assert a[3]==(3,idx.to_bytes(4,'big')) and a[5]==(3,sig.to_bytes(4,'big')),key
            _,_,params,local=frames[name]
            slots=[s.decode().lower() for s,t in params+local]
            assert (b'::psq44cursor',b'int') in local
            refs=set(re.findall(r'c.local\((\d+),"([^"]+)"\)',bodies[symbol]))
            assert refs
            if wrapper:
                assert params[0]==(b'request47',b'int')
                refs=set()
            for i,s in refs:
                assert int(i)<len(slots) and slots[int(i)]==s.lower(),(key,i,s)
            routes[key]=[idx,len(hits),len(refs),digest(hits),digest(frames[name])]
    return dict(routes=routes,continuations=continuations)
def check(files):
    expected=json.loads((ROOT/'vm-layout.json').read_bytes())
    result=audit(files)
    return {k:sorted(n for n in expected[k].keys()|result[k].keys()
                     if expected[k].get(n)!=result[k].get(n)) for k in expected}

