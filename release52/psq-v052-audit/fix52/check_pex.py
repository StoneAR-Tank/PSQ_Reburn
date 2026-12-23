"""Small deterministic PEX control-flow harness. External Skyrim/OStim calls are mocks."""
from make import *
import operator
fns={}
for s in ['PSQOStimBridge','playersuccubusquestscript','psqplayeraliasscript']:
    for (st,k),f in methods(PK/f'11_OStim/scripts/{s}.pex').items():
        if not st:fns[k]=f
def run(name,*values):
    f=fns[name.lower()]
    types={p['name'].lower():p['type'].lower() for p in f['params']+f['locals']}
    frame={p['name'].lower():v for p,v in zip(f['params'],values,strict=True)}
    frame.update(state)
    pc=0
    for _ in range(12000):
        if pc==len(f['instructions']):return
        i=f['instructions'][pc]
        op=b.pex.pex.OPCODES[i['opcode']][0]
        a=i['args']
        val=lambda x:frame[x['value'].lower()] if x['tag']==1 else x['value']
        key=lambda j:a[j]['value'].lower()
        if op=='Return':return val(a[0])
        if op.startswith('Jump'):
            pc+=val(a[-1]) if op=='Jump' or bool(val(a[0]))==(op=='JumpT') else 1
            continue
        if op in ('CallMethod','CallStatic'):
            target=val(a[1]) if op=='CallMethod' else key(0)
            method=key(0) if op=='CallMethod' else key(1)
            args=[val(x) for x in a[3:]]
            calls.append((method,target,*args))
            frame[key(2)]=mock(method,target,*args)
        elif op=='ArraySetElement': val(a[0])[val(a[1])]=val(a[2])
        elif op=='ArrayFindElement':
            arr=val(a[0])
            frame[key(1)]=arr.index(val(a[2])) if val(a[2]) in arr else -1
        else:
            x=[val(arg) for arg in a[1:]]
            if op=='Cast':res={'string':str,'int':int,'float':float,'bool':bool}.get(types[key(0)],lambda v:v)(x[0])
            else:res={'CompareEQ':operator.eq,'CompareLT':operator.lt,'CompareGT':operator.gt,'CompareGE':operator.ge,
              'Assign':lambda v:v,'IAdd':operator.add,'ISub':operator.sub,'StrCat':operator.add,'Not':operator.not_,
              'ArrayLength':len,'ArrayGetElement':operator.getitem,'ArrayCreate':lambda n:[None]*n}[op](*x)
            frame[key(0)]=res
        pc+=1
    raise RuntimeError(name)
def reset():
    global state,meta,tags,calls,roster,running,scene,serial,sleep,sit,valid,stand,success,queued,steps
    state={'self':'psq','::playerref_var':14,'fishcount':2,'fish':[101,102],'psqostimtoken':'token','psqostimowner':4,'psqostimthread':0,'psqostimending':False,'::uninstallprepared_var':False,'::uninstallcleanupbusy_var':False,'psqsexsceneepoch':5,'fastmodecallbackgeneration':1}
    meta={};tags=[];calls=[];roster=[14,101,102];running=True;scene='intro';serial=1
    sleep=0;sit=0;valid=True;stand=None;success=1;queued=0;steps=[1,1]
def count(m):return sum(c[0]==m for c in calls)
def mock(m,t,*args):
    global tags,serial,sleep,sit
    if m in ('acceptlaunch044','confirmlure052','owns','holdforhandoff052','fishlisted044','fishmenucurrent044','infurniture044','allready044','alleligible047'):return run(m,*args)
    if m=='getplayer':return 14
    if m=='getpsq':return 'psq'
    if m=='getformid':return t
    if m=='getscene':return scene
    if m=='getactors':return roster
    if m=='getthreadid':return 0 if args[0] in roster else -1
    if m=='getmetadata':return tags
    if m=='setmetadatacsv':tags=args[1].lower().split(',');return
    if m=='hasmetadata':return args[1].lower() in tags
    if m=='getmetastring':return meta.get(args[1],'')
    if m=='setmetastring':meta[args[1]]=args[2];return
    if m=='getintvalue':return serial
    if m=='adjustintvalue':serial+=1;return serial
    if m=='find':return args[0].find(args[1],args[2])
    if m=='substring':return args[0][args[1]:args[1]+args[2] if args[2] else None]
    if m=='getformex':return args[0]
    if m=='isrunning':return running
    if m=='getsceneframework':return 2
    if m=='getmenu':return 'menu'
    if m=='getresultint':return steps.pop(0)
    if m=='getdisplayname':return str(t)
    if m=='pushactor':return args[0]+[args[1]]
    if m=='startpsqostimmode045':return run('launchwithhandoff047',args[0],14,None,0.0,args[1],False)
    if m=='preferredslot045':return 1
    if m=='sort':return list(reversed(args[0]))
    if m=='emptyarray':return []
    if m=='opening045':return 'intro'
    if m=='create':return 42
    if m=='start':return queued
    if m=='enable':return count(m)>=success
    if m=='getformfromfile':return args[0]
    if m=='getfurniturereference':return 88 if sleep or sit else None
    if m=='getsleepstate':return sleep
    if m=='getsitstate':return sit
    if m=='wait':
        if count('wait')==stand:sleep=sit=0
        return
    if m in ('canprepare044','verifyactors','is3dloaded','installed','fisheligible044'):return valid
    if m in ('getcurrentpackage','applyrolegear045','syncrolegear045','setfloatvalue','setstringvalue','dischargefish','trace','setstartinganimation','nofurniture','addpackageoverride','removepackageoverride','evaluatepackage','activate','playidle','registerformodevent','unregisterformodevent','orderpower','clearorder','waitmenumode','resetmenu','addentryitem','openmenu','signalroster044'):return
    if m in ('active','isinostim','isdead','isdisabled'):return False
    raise ValueError((m,t,args))
def lure():
    run('fishery')
    assert 'psq.lure.2.3' in tags and 'psq.pick.101' in tags and 'psq.pick.102' in tags
    assert not count('dischargefish')
def stamp():run('stamp',0,'token')
reset();lure();stamp();stamp();run('psqactorchange044','','',0.0,None);assert count('dischargefish')==1
reset();steps=[1,0];run('fishery');roster=[101,14];stamp();assert count('dischargefish')==1
reset();steps=[-1];run('fishery');assert not count('start') and not count('dischargefish')
reset();queued=-1;lure()
reset();lure();scene='';stamp();assert not count('dischargefish')
scene='intro';run('psqactorchange044','','',0.0,None);assert count('dischargefish')==1
for change in ('missing','other','duplicate','newlist','stale','stopped','end','uninstall','nometadata','otherthread','oldtoken'):
    reset();lure()
    if change=='missing':roster.pop()
    if change=='other':roster[2]=222
    if change=='duplicate':roster[2]=101
    if change=='newlist':state['fishcount']=3
    if change=='stale':serial+=1
    if change=='stopped':running=False
    if change=='end':state['psqostimending']=True
    if change=='uninstall':state['::uninstallprepared_var']=True
    if change=='nometadata':tags=[]
    if change=='oldtoken':state['psqostimtoken']='next'
    run('stamp',1 if change=='otherthread' else 0,'token')
    assert not count('dischargefish'),change
for mode in ('normal','sneak','sleep','forced','charge'):
    reset()
    run('launchwithhandoff047',[14,101],14,101 if mode=='charge' else None,24.5,mode,False)
    assert not count('setfloatvalue') and 'psq.rolegear' in tags
    if mode=='forced':assert 'psq.drain.forced.101' in tags
    stamp();stamp()
    assert count('setfloatvalue')==int(mode=='charge') and not count('dischargefish')
    if mode=='charge':assert ('setfloatvalue','storageutil',101,'PSQ_ChargeValue',24.5) in calls
for sleeping,sitting,after in [(0,0,None),(3,0,2),(0,3,3),(4,0,None),(0,3,None),(3,0,None)]:
    reset();sleep=sleeping;sit=sitting;stand=after;prepared=[None,None]
    floor=run('preparefurniture047',[14,101],14,prepared)
    assert bool(floor)==bool(sleeping or sitting)
    assert count('activate')==int(3 in (sleeping,sitting))
    assert count('playidle')==int(bool(floor) and not stand)
    assert count('wait')==(stand or (9 if floor else 0))
    run('releasefurniture047',prepared)
    assert count('addpackageoverride')==count('removepackageoverride')==int(bool(floor))
reset();running=False;run('holdforhandoff052',0,'req',[14,101]);assert count('wait')==10
for n in (1,2,3,99):
    reset();success=n;run('registernpcdrain046')
    assert count('enable')==min(n,3) and count('waitmenumode')==min(n-1,2)
    assert count('registerformodevent')==(1+int(n<=3))
print('PEX mock checks passed: lure, delayed start, duplicates, cancellation, stale/changed roster, 5 modes, charge, furniture, native receipt registration.')
