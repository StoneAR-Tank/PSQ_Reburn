"""G-010 settlement comparison. Compiles a standalone process only, with no game libraries."""
from pathlib import Path
from hashlib import sha256
from itertools import product
import json
import operator
import struct
import subprocess
import sys
import tempfile

lab=Path(__file__).resolve().parent
root=lab.parent.parent
native=root/'main/native'

def block(path,first):
    source=path.read_text('utf-8-sig')
    start=source.index(first)
    return source[start:source.index('\n}',start)+2]

def compile_fixture(out):
    migration=native/'GameplayMigration.inc'
    snippets=[block(migration,key) for key in [
        'std::vector<float> DrainSettlement(','RE::Actor* ThrallAt(','int InspectThralls(',
        'bool IsLovedOrThrall(','static bool CanDrainKill50(','bool FlushDrainDamage(']]
    snippets.extend([
        block(native/'GameplayFlow.inc','int PromotionRank('),
        block(native/'KissAnimation66.inc','std::vector<float> DrainTick('),
        block(native/'Flows35.inc','int SuccubusDrain('),
        block(root/'main/queue/PSQSceneQueue.cpp','int MemberState('),
    ])
    fragment='\n'.join(snippets)
    (out/'gameplay-live.inc').write_text(fragment,encoding='utf-8')
    (out/'build.cmd').write_text(
        '@echo off\n'
        'call "%ProgramFiles(x86)%\\Microsoft Visual Studio\\2022\\BuildTools\\VC\\Auxiliary\\Build\\vcvars64.bat" >nul || exit /b 1\n'
        'cl.exe /nologo /std:c++latest /O2 /EHsc /permissive- /utf-8 /I. /I"..\\..\\..\\main\\native" /I"..\\..\\..\\main\\queue" /Fegameplay.exe ..\\gameplay.cpp\n',encoding='ascii')
    subprocess.run(['cmd.exe','/d','/c','build.cmd'],cwd=out,check=True)
    return sha256(fragment.encode()).hexdigest()

def f32(n):
    return struct.unpack('<f',struct.pack('<f',n))[0]

def execute(fn,variables,call,pc=0):
    """Small Papyrus dispatcher for the G-010 settlement paths only."""
    types={name.lower():kind.lower() for name,kind in fn[3]+fn[4]}
    operators={'eq':operator.eq,'gt':operator.gt,'gte':operator.ge,'lt':operator.lt,'lte':operator.le,'fsub':operator.sub}
    for _ in range(10000):
        if pc>=len(fn[-1]):return None
        op,args,_raw=fn[-1][pc]
        pc+=1
        keys=[str(x).lower() for _,x in args]
        values=[variables.get(k) if kind==1 else val for (kind,val),k in zip(args,keys)]
        if op=='ret':return values[0]
        if op in ('jmp','jmpt','jmpf'):
            if op=='jmp' or bool(values[0])==(op=='jmpt'):pc+=values[-1]-1
        elif op=='get':variables[keys[0]]=values[1][values[2]]
        elif op=='set':values[0][values[1]]=values[2]
        elif op=='length':variables[keys[0]]=len(values[1] or [])
        elif op=='not':variables[keys[0]]=not values[1]
        elif op=='assign':variables[keys[0]]=values[1]
        elif op=='cast':
            kind=types.get(keys[0])
            variables[keys[0]]={'int':int,'bool':bool,'float':float}.get(kind,lambda x:x)(values[1])
        elif op in operators:variables[keys[0]]=operators[op](values[1],values[2])
        elif op in ('method','static'):
            variables[keys[2]]=call(keys[0 if op=='method' else 1],values[3:])
        else:raise AssertionError((pc,op))
    raise AssertionError("unbounded PEX branch")

def price(script,native_call,rank,amount,balance,exp,mult,manual,flags,*,start_pc=42):
    # G-010's dispatcher enters its pricing continuation at opcode 42.
    v={'target':65,'self':41,'action35':16,'::succubusrank_var':'rank','i35':[0]*5,'b35':[0]*11,'f35':[0.]*9}
    v['f35'][:2]=[amount,exp];v['b35'][5:8]=[flags]*3
    paid=None;effects=[]
    class Awarded(Exception):pass
    def call(name,args):
        nonlocal balance,paid
        if name=='getpluginversion':return 16777264
        if name=='getfloatvalue':return balance
        if name=='setfloatvalue':
            balance=f32(args[-1]);return balance
        if name=='getvalue':return rank
        if name=='drainsettlement':return [f32(x) for x in native_call('price',*args,mult)]
        if name=='pricedrain048':
            actor,request,exp=args
            return execute(script[name],dict(target=actor,requested=request,experience=exp),call)
        if name=='succubusdrainstep35':
            _quest,cursor,ints,floats,booleans,*_=args
            answer=native_call('step',cursor,rank,manual,*ints,*floats,*map(int,booleans))
            assert len(answer)==26
            ints[:]=map(int,answer[1:6]);floats[:]=map(f32,answer[6:15]);booleans[:]=map(int,answer[15:])
            return int(answer[0])
        if name in ('drainhighestnpcskill','drainnpcattributes','drainnpcracialtrait'):
            effects.append(name);return None
        if name=='adjustfloatvalue':
            paid=(v['f35'][3],args[-1],balance,tuple(effects))
            raise Awarded
        raise AssertionError(name)
    try:execute(script['succubusdrain35'],v,call,start_pc)
    except Awarded:pass
    return paid

def flush(script,native_call,change,loved,marked,trapped):
    hp=30.;stamina=200.;current=True;state=2;log=[]
    ledger={'psq_draindamagethread':7,'psq_draingeneration044':3,'psq_draindamagehealth':45.,'psq_draindamagestamina':12.,
            'psq_deathmark':marked,'psq_soultrapmark':trapped}
    def call(name,args):
        nonlocal hp,stamina,current,state
        if name in ('getintvalue','getfloatvalue'):return ledger.get(args[1].lower(),args[2])
        if name in ('unsetintvalue','unsetfloatvalue'):return ledger.pop(args[1].lower(),None) is not None
        if name in ('adjustintvalue','setintvalue'):
            k=args[1].lower();ledger[k]=(ledger.get(k,0) if name=='adjustintvalue' else 0)+args[2];return ledger[k]
        if name=='positive':return max(0,args[0])
        if name=='scenematches044':return current
        if name=='memberstate':return state
        if name=='getactorvalue':return hp
        if name=='getpluginversion':return 16777264
        if name=='cast':log.append('cast');return None
        if name=='wait':
            assert abs(args[0]-.1)<1e-6
            log.append('wait')
            if change=='stale':current=False
            if change=='newOwner':ledger['psq_draindamagethread']=8
            if change=='disabled':state=0
            if change=='essential':state=1
            if change=='heal':hp+=100
            return None
        if name=='flushdraindamage':
            _,damage,fatigue,lethal=args
            hp,stamina=native_call('flush',hp,damage,fatigue,int(loved),int(lethal))
            log.append('damage');return True
        if name=='kill':log.append('kill');return None
        raise AssertionError(name)
    variables=dict(target='target',tid=7,pplusthreadid=7,fastmodecallbackgeneration=3,psqsexsceneepoch=2)
    variables.update({'::playerref_var':'player','::allowkill_var':True,'::enablesoultrap_var':True,'::succubussoultrap_var':'spell'})
    execute(script['flushdeferreddrain'],variables,call)
    return hp,stamina,log
