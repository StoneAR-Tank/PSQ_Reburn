"""Replay both real B06 and candidate PSC against the same isolated native functions."""
from pathlib import Path
import json,sys,subprocess,struct,tempfile
from itertools import product
from contracts import inspect
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'lab/entry'))
import gameplay as g

def read(raw):
    sample={}; frames={}
    inspect(raw,sample,frames)
    out={}
    codes={4:'fsub',10:'not',13:'assign',14:'cast',15:'eq',16:'lt',17:'lte',18:'gt',19:'gte',20:'jmp',21:'jmpt',22:'jmpf',23:'method',25:'static',26:'ret',31:'length',32:'get',33:'set'}
    def val(t,x):
        if t==0:return None
        if t<=2:return x.decode()
        return struct.unpack({3:'>i',4:'>f',5:'?'}[t],x)[0]
    for name in ('succubusdrain35','pricedrain048','flushdeferreddrain'):
        k='/'+name
        args,loc=[[(a.decode(),t.decode()) for a,t in items] for items in frames[k][2:]]
        ops=[(codes.get(o,str(o)),[(t,val(t,x)) for t,x in a],None) for o,a in sample[k]]
        out[name]=(None,None,None,args,loc,ops)
    return out

def run(raw):
    script=read(raw)
    ops=script['succubusdrain35'][-1]
    callidx,=[i for i,(op,args,_) in enumerate(ops) if op=='static' and args[1][1]=='succubusdrainstep35']
    start=next(i for i,(op,a,_) in enumerate(ops) if i>callidx and op=='lt' and a[1][1]=='action35' and a[2][1]==130)

    with tempfile.TemporaryDirectory(dir=g.lab,prefix='psc-') as tmp:
        path=Path(tmp)
        g.compile_fixture(path)
        with subprocess.Popen([path/'gameplay.exe'],cwd=path,stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True) as proc:
            try:
                native=json.loads(proc.stdout.readline())
                def call(op,*values):
                    proc.stdin.write(' '.join([op,*map(str,values)])+'\n')
                    proc.stdin.flush()
                    return list(map(float,proc.stdout.readline().split()))
                results=[]
                for case in product(range(1,11),(0.,23.5,1000.),(0.,30.,300.),(.75,2.),(.25,1.,5.),(0,1),(0,1)):
                    rank,request,stock,exp,mult,manual,flags=case
                    take,credit=map(g.f32,call('price',request,stock,rank,exp,mult))
                    expected=(take,credit,stock if manual and flags else g.f32(stock-take),('drainhighestnpcskill','drainnpcattributes','drainnpcracialtrait') if take>0 else ())
                    actual=g.price(script,call,*case,start_pc=start)
                    assert actual==expected,(case,actual,expected,start)
                    results.append(actual)
                damage=[]
                for case in product(('none','newOwner','stale','disabled','essential','heal'),(False,True),(False,True),(False,True)):
                    hp,sta,log=g.flush(script,call,*case)
                    if case[1]:assert hp>=1 and 'kill' not in log
                    if case[2:]==(True,True) and case[0] in ('newOwner','stale','disabled'):assert (hp,sta,log)==(30.,200.,['cast','wait'])
                    damage.append((hp,sta,log))
            finally:proc.stdin.close()
        assert proc.returncode==0
    from contracts import digest
    return dict(pricing=len(results),damage=len(damage),checksum=digest((results,damage)))

