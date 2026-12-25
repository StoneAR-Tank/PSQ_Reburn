"""Appearance routing at source-IR level, after the audited G018 lowering.
The base image is an oracle for layout only. Every output is assembled from source.
"""
from pathlib import Path
import json
from contracts import inspect, analyze, digest, verify_frontend
from legacy_backend import assemble, functions, unquote
from variant_ir import fork,map_functions

ROOT=Path(__file__).resolve().parent
DEST=ROOT/'out/unified'
RELAY='PSQOSkinRelay'
BASE='BCNGPSQBridge'
INDEX={'bc':{},'ob':{}}
STAT={}
def signature(report):
    return digest((report['schema'],sorted(report['functions'].items())))

def store(key,branch,data,report):
    assert key not in INDEX[branch]
    dest=DEST/branch/key
    dest.parent.mkdir(exist_ok=True,parents=True)
    dest.write_bytes(data)
    INDEX[branch][key]=signature(report)

def bind(key,source,original,quest=False):
    # Do not renumber PCs, rewrite locals or add properties, even on saved stacks.
    a,old=original
    tree=fork(source,{'psqreloadcore35'}) if quest else source
    actions=0
    if quest:
        for path,fn in functions(tree):
            if path!='/psqreloadcore35':continue
            for r in fn.get('code',[]):
                if [x.lower() for x in r[:3]]==['callstatic','nioverride','applynodeoverrides']:
                    assert len(r)==5
                    # Only suspended G018 stacks can reach this continuation now.
                    r[:]=['CALLSTATIC','PSQBackground039','QueueSatietyPaint',r[3],'self']
                    actions+=1
        assert actions==1,(key,actions)
        bc=assemble(tree)
        b,frames=analyze(bc)
        assert a['schema']==b['schema'] and old==frames
        assert {k for k in a['functions'] if a['functions'][k]!=b['functions'][k]}=={'/psqreloadcore35'}
        store(key,'bc',bc,b)
    calls=revision=installed=0
    def route(path,fn):
        nonlocal calls,revision,installed
        code=fn.get('code',[])
        edited=None
        for pc,row in enumerate(code):
            if row[0]=='CALLSTATIC' and row[1].lower() in ('bcngpsqbridge','skse','miscutil'):
                op=[x.lower() for x in row]
            else:op=[]
            if not op and not any('Body Change NG' in t for t in row):continue
            r=row.copy()
            if op[:2]==['callstatic',BASE.lower()]:
                r[1]=RELAY
                calls+=1
            elif op[:3]==['callstatic','skse','getpluginversion'] and op[4:]==['"body change ng"']:
                r[:]=['CALLSTATIC',RELAY,'ProviderRevision',r[3]]
                revision+=1
            elif op[:3]==['callstatic','miscutil','fileexists'] and 'bodychangeng' in op[-1]:
                r[:]=['CALLSTATIC',RELAY,'IsReady',r[3]]
                installed+=1
            # Localized messages must describe the selected provider, too.
            for i,token in enumerate(r):
                if not token.startswith('"'):continue
                value=unquote(token)
                if 'Body Change NG' not in value:continue
                value=value.replace('Body Change NG 1.3.8 及对应的 PSQ 接口补丁','OBody NG 和 OSkin NG')
                value=value.replace('对应的 Body Change NG 接口补丁','OBody NG 和 OSkin NG')
                value=value.replace('新增身形XML后，请先在Body Change NG的身体页面刷新预设，再点击本项。','新增身形预设后，请重启游戏。')
                value=value.replace('Body Change NG 1.3.8','OBody NG + OSkin NG').replace('Body Change NG','OBody NG + OSkin NG')
                r[i]=json.dumps(value,ensure_ascii=False)
            if row!=r:
                if edited is None:edited=code.copy()
                edited[pc]=r
        return fn if edited is None else fn | {'code':edited}
    data=assemble(map_functions(tree,route))
    assert calls>0 and BASE.lower().encode() not in data.lower(),(key,calls)
    assert not quest or (revision>0 and installed>0),(key,revision,installed)
    report,frames=analyze(data)
    assert old==frames and a['schema']==report['schema'],key
    STAT[key]=[actions,calls,revision,installed]
    store(key,'ob',data,report)

def relay(compile_fn,sdk,reference):
    d=ROOT/'main/variants/obskin'
    target=DEST/'api'
    compile_fn(d,[RELAY+'.psc'],[d,sdk/'legacy'],target)
    data=verify_frontend(target/(RELAY+'.pas'))
    def api(blob):
        frames={}
        inspect(blob,frames=frames)
        return {k:(ret,[v for n,v in args],flags[-1]&1) for k,(ret,flags,args,loc) in frames.items()}
    old=api(reference.read_bytes());new=api(data)
    assert len(old)>=20 and all(v==new.get(k) for k,v in old.items()),{k:(v,new.get(k)) for k,v in old.items() if v!=new.get(k)}
    assert len(INDEX['bc'])==15 and len(INDEX['ob'])==25
    store(RELAY+'.pex','ob',data,inspect(data))
    (DEST/'contracts.json').write_text(json.dumps(INDEX,sort_keys=True,indent=1),'utf8')
    (DEST/'bindings.json').write_text(json.dumps(STAT,sort_keys=True,indent=1),'utf8')
    print('Appearance source IR verified | 15 load paths, 25 OBody/OSkin variants,',len(old),'bridge signatures')
