"""Small offline interpreter for the verified relay PEX subset. Provider calls are mocks."""
import operator

def replay(blob,inspect):
    ops={};frames={}
    inspect(blob,ops,frames=frames)
    db={};calls=[]
    versions={'OBody':0x05030020,'OSkin':0x01030000}
    esp=True;body='Base';skin='Auto';picked=False;fail=False;dead=False;loaded=True
    compare={15:operator.eq,16:operator.lt,18:operator.gt,19:operator.ge}
    def invoke(what,target,*a):
        nonlocal body,skin,picked
        calls.append((what,target,*a))
        if target=='psqoskinrelay':return run(what,*a)
        if what=='getpluginversion':return versions[a[0]]
        if what=='getmodbyname':return 4 if esp and a[0]=='OBody.esp' else 255
        if what=='getplayer':return 14
        if what=='isdead':return dead
        if what=='is3dloaded':return loaded
        if what=='isskinnable':return True
        if what=='getallpossiblepresets':return ['Base','A','B']
        if what=='getpresetassignedtoactor':return body
        if what=='assignpresettoactor':
            assert a[0]==14 and a[2:]==(True,False)
            if fail:return False
            body=a[1];return True
        if what in ('resetactorobodymorphs','reapplyactorobodymorphs'):return None
        if what=='getskinsfor':return ['S1','S2']
        if what=='getskin':return skin
        if what=='isskinpickedbyhand':return picked
        if what=='setskin':
            assert a[0]==14
            if fail:return False
            skin=a[1];picked=True;return True
        if what=='followrules':skin='Auto';picked=False;return None
        if target=='storageutil':
            assert a[0]==14
            if what=='adjustintvalue':db[a[:2]]=db.get(a[:2],0)+a[2];return db[a[:2]]
            if what.startswith('get'):return db.get(a[:2],a[2])
            if what.startswith('unset'):db.pop(a[:2],None);return True
            if what.startswith('set'):db[a[:2]]=a[2];return a[2]
        raise ValueError((what,target,a))

    def run(name,*values):
        fn='/'+name.lower()
        _,_,params,locals_=frames[fn]
        frame=dict(zip((k for k,v in params),values,strict=True))
        types=dict(params+locals_)
        def value(arg):
            kind,raw=arg
            if kind==0:return None
            if kind==1:return frame[raw]
            if kind==2:return raw.decode('utf8')
            if kind==3:return int.from_bytes(raw,'big',signed=True)
            if kind==5:return raw!=b'\0'
            raise ValueError(kind)
        pc=0
        for _ in range(512):
            if pc==len(ops[fn]):return None
            assert 0<=pc<len(ops[fn])
            op,a=ops[fn][pc]
            if op==26:return value(a[0])
            if op in (20,21,22):
                pc+=value(a[-1]) if op==20 or bool(value(a[0]))==(op==21) else 1
                continue
            if op in (23,25):
                target=value(a[1]) if op==23 else a[0][1].decode()
                method=a[0 if op==23 else 1][1].decode()
                frame[a[2][1]]=invoke(method,target,*(value(x) for x in a[3:]))
            elif op==34:
                items=value(a[0])
                try:result=items.index(value(a[2]),value(a[3]))
                except ValueError:result=-1
                frame[a[1][1]]=result
            else:
                key=a[0][1]
                arg=value(a[1])
                if op==10:result=not arg
                elif op==13:result=arg
                elif op==14:result={b'bool':bool,b'int':int,b'string':str}.get(types[key],lambda v:v)(arg)
                else:result=compare[op](arg,value(a[2]))
                frame[key]=result
            pc+=1
        raise AssertionError((fn,pc))
    def player(name,*a):return run(name,14,*a)
    for provider,minimum in versions.items():
        for v in (-1,minimum-1):
            versions[provider]=v
            assert not run('IsReady') and run('ProviderRevision')==-1
            assert not player('GetPresetIds') and player('RequestSkin','S1')<0
        versions[provider]=minimum
    esp=False
    assert not run('IsReady')
    esp=True
    assert run('IsReady') and run('ProviderRevision')==16973953
    for other in (None,15):
        assert run('ApplyTemporaryPreset',other,'A')<0 and run('RequestSkin',other,'S1')<0
    dead=True
    assert player('ApplyTemporaryPreset','A')<0 and player('RequestSkin','S1')<0
    dead=False
    loaded=False
    assert player('RequestEquipmentMorphRefresh')<0
    loaded=True
    ref=player('RequestEquipmentMorphRefresh')
    assert ref>0 and player('GetEquipmentMorphRefreshStatus',ref)==1
    for prior in ('Base','','A'):
        body=prior
        for name in ('A','B','A'):
            ticket=player('ApplyTemporaryPreset',name)
            assert ticket>0 and player('GetRequestStatus',ticket)==1 and body==name
        fail=True
        assert player('ApplyTemporaryPreset','B')<0 and body=='A'
        fail=False
        restore=player('ClearTemporaryPreset')
        assert player('GetRequestStatus',restore)==2 and body==prior and player('GetRequestStatus',ticket)<0
    assert player('ApplyTemporaryPreset','Missing')<0
    assert player('ApplyTemporaryPreset','A')>0
    body='manual'
    assert player('ApplyTemporaryPreset','B')<0 and body=='manual'
    assert player('ClearTemporaryPreset')>0 and body=='manual'
    for prior,mode in [('Auto',0),('Manual',2),('',2)]:
        skin=prior;picked=mode==2
        assert player('GetSkinSelectionMode')==mode
        assert player('RequestSkin','missing')<0
        for name in ('S1','S2'):
            assert player('RequestSkin',name)==1 and player('GetSkinApplicationState',name)==1
        assert player('RestoreSkinSelection','S2',prior,mode)==1 and skin==prior and picked==(mode==2)
    assert player('RequestSkin','S1')==1
    skin='manual'
    assert player('RestoreSkinSelection','S1','prior',2)==2 and skin=='manual'
    fail=True
    assert player('RequestSkin','S1')<0 and skin=='manual'
    assert not any(k[1] in ('PSQ_OB52_Applied','PSQ_OB52_Original','PSQ_OS52_Applied') for k in db)
    print('Verified PEX provider replay',len(calls),'mixed calls, including third-party edits',flush=True)
    return len(calls)
