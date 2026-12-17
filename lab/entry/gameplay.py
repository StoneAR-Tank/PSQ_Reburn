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
work=root.parent
sys.path.insert(0,str(work/'dragon037'))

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

def pex_tests(native_call):
    from pex import parse, functions, decode
    idx=json.loads((root/'release501/FOMOD-index.json').read_bytes())
    sample=Path.home()/'Documents/Codex/psq501/FOMOD'
    def read(raw,names):
        p=parse(raw)
        return {name:decode(p,f) for (state,name),f in functions(p).items() if not state and name in names}
    names=('succubusdrain35','pricedrain048','flushdeferreddrain','commitend048','finishtargets048')
    legacy=read((work/'g010/stage/scripts/playersuccubusquestscript.pex').read_bytes(),names)
    scripts={};variants={};samples={}
    for path,digest in idx.items():
        if not path.lower().endswith(('/playersuccubusquestscript.pex','/psqkissingquestscript.pex')):continue
        raw=(sample/path).read_bytes()
        assert sha256(raw).hexdigest()==digest,path
        samples[path]=digest
        if path.lower().endswith('/psqkissingquestscript.pex'):
            kiss=read(raw,['kissdrain'])['kissdrain'][-1]
            assert kiss[20][1][1][1].lower()=='draintick'
            assert kiss[22][0]=='length' and kiss[23][0]=='eq' and kiss[23][1][-1][1]==3
            assert kiss[24][0]=='jmpf' and kiss[24][1][-1][1]+24==68
            assert kiss[54][1][0][1].lower()=='kill' and kiss[94][1][0][1].lower()=='damageactorvalue'
            continue
        script=read(raw,names)
        assert set(script)==set(names),path
        canonical={name:[(op,args) for op,args,_ in fn[-1]] for name,fn in script.items()}
        sig=sha256(repr(canonical).encode()).hexdigest()
        variants[sig]=variants.get(sig,0)+1
        scripts.setdefault(sig,script)
        assert any(op=='static' and a[1][1].lower()=='commitnonlethal048' for op,a in canonical['commitend048'])
    assert len(scripts)>=2 and 'kiss' in locals()
    pairs=0;replays=0;transfers=0
    for case in product(range(1,11),(0.,23.5,1000.),(0.,30.,300.),(.75,2.),(.25,1.,5.),(0,1),(0,1)):
        baseline=price(legacy,native_call,*case)
        rank,request,stock,exp,mult,manual,flags=case
        take,reward=map(f32,native_call('price',request,stock,rank,exp,mult))
        expected=(take,reward,stock if manual and flags else f32(stock-take),
                  ('drainhighestnpcskill','drainnpcattributes','drainnpcracialtrait') if take>0 else ())
        assert baseline==expected,(case,baseline,expected)
        for script in scripts.values():
            current=price(script,native_call,*case)
            assert current==baseline,(case,current,baseline)
            amount,reward,balance,_=current
            assert 0<=amount<=stock and reward>=0 and 0<=balance<=stock
            transfers+=int(amount>0)
            pairs+=1
    assert transfers==960*len(scripts)
    for case in product(('none','newOwner','stale','disabled','essential','heal'),(False,True),(False,True),(False,True)):
        baseline=flush(legacy,native_call,*case)
        for script in scripts.values():
            current=flush(script,native_call,*case)
            assert current==baseline,(case,current,baseline)
            if case[1]:assert current[0]>=1 and 'kill' not in current[2]
            if case[2:] == (True,True) and case[0] in ('newOwner','stale','disabled'):
                assert current==(30.,200.,['cast','wait']),current
            replays+=1
    return dict(priceComparisons=pairs,positivePayments=transfers,soulTrapAndOwnershipComparisons=replays,
                bytecodeFamilies=variants,sampleSHA256=samples)

def run():
    with tempfile.TemporaryDirectory(prefix='gameplay-',dir=lab) as t:
        out=Path(t)
        digest=compile_fixture(out)
        with subprocess.Popen([out/'gameplay.exe'],cwd=out,stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True) as proc:
            try:
                first=proc.stdout.readline()
                if not first: raise RuntimeError('native tests failed')
                report=json.loads(first)
                report.update(nativeSlicesSHA256=digest)
                print('native tests',first,flush=True)
                def call(op,*values):
                    proc.stdin.write(' '.join([op,*map(str,values)])+'\n');proc.stdin.flush()
                    return list(map(float,proc.stdout.readline().split()))
                if '--native-only' not in sys.argv:
                    report.update(pex_tests(call))
            finally:
                proc.stdin.close()
        assert proc.returncode==0
    if '--native-only' not in sys.argv:
        report.update(status='PASS',scope='offline native code with actor doubles and PEX bytecode dispatcher replay')
        text=json.dumps(report,ensure_ascii=False,indent=2)
        (lab/'gameplay-report.json').write_text(text+'\n',encoding='utf-8')
        print(text)

if __name__=='__main__':
    run()
