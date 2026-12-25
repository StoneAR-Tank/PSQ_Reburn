"""Release checks over *emitted* Skyrim opcodes. No PEX or installed mod as input to codegen.
This interpreter only covers the dispatch prefix. Unknown instructions fail closed.
"""
from collections import Counter
from pathlib import Path
import json,operator

WARD={'/'+n for n in json.loads((Path(__file__).resolve().parents[1]/'ward.json').read_bytes())}
PROBE=[(1,b'skse'),(1,b'getpluginversion')]
PLUGIN=(2,b'PSQ Appearance')
API=0x01000000

def replay(ops,entry,*,version=69,ready=True,claim=(17,8),direction=1,owner=17,
           epoch=8,job=3,result=1,caster=1,current=True):
    """Run until return or the untouched legacy branch. Use deterministic engine replies."""
    player=1
    props={b'playerref':player,b'appearanceoperationid':owner,b'enableequipmentdiagnostics':False,
           b'ishenshined':direction==2}
    calls=[]
    replies={b'isready':ready,b'acquiretransformafterload':claim,b'opentransformdirection':direction,
             b'getpsqloadepoch':epoch,b'isappearanceoperationcurrent':current,
             b'startstages31':job,b'waitappearancereceipt27':result,b'setintvalue':0,
             b'castclock':0,b'align':None,b'mark':None,b'endappearanceedit':None,
             b'recoverfailednativeentry':None,b'recovernativeexit':None}
    def evaluate(fn,variables):
        def read(arg):
            t,v=arg
            if t==1:return variables[v]
            if t==3:return int.from_bytes(v,'big',signed=True)
            if t==5:return v!=b'\0'
            assert t in (0,2)
            return v if t else None
        code=ops[fn]
        pc=0
        for _ in range(256):
            op,a=code[pc]
            dest=a[0][1]
            step=1
            if op==10:variables[dest]=not read(a[1])
            elif op in (13,14):variables[dest]=read(a[1])
            elif 15<=op<=19:variables[dest]=(operator.eq,operator.lt,operator.le,operator.gt,operator.ge)[op-15](read(a[1]),read(a[2]))
            elif op in (20,21,22):
                if op==20 or bool(read(a[0]))==(op==21):step=read(a[-1])
            elif op==26:return read(a[0])
            elif op==28:variables[a[2][1]]=props[dest]
            elif op==31:variables[dest]=len(read(a[1]))
            elif op==32:variables[dest]=read(a[1])[read(a[2])]
            elif op in (23,25):
                name=a[1 if op==25 else 0][1]
                calls.append(name)
                if name in (b'begintransformafterload',b'transformstage'):return 'legacy'
                args=[read(arg) for arg in a[3:]]
                if name==b'getpluginversion':
                    assert a[:2]==PROBE and a[3:]==[PLUGIN]
                    value=-1 if version<0 else API+version
                elif name in (b'runentryflow',b'runexitflow',b'performtransformstages'):
                    assert args[0]==player and a[1][1]==b'self'
                    sub=variables.copy()
                    sub[b'succu']=player
                    if name==b'performtransformstages':sub[b'entering']=args[1]
                    value=evaluate('/'+name.decode(),sub)
                    if value=='legacy':return value
                else:
                    if name==b'startstages31':
                        assert a[0][1]==b'psqappearance'
                        assert args==[player,'quest','effect',claim[0],epoch,direction==1],args
                    if name==b'waitappearancereceipt27':assert args==[job,claim[0],epoch]
                    if name==b'opentransformdirection':assert args==[player,'quest',*claim]
                    value=replies[name]
                variables[a[2][1]]=value
            else:raise AssertionError((fn,pc,op))
            pc+=step
            assert 0<=pc<len(code)
        raise AssertionError(('loop',fn,pc))
    value=evaluate(entry,{b'akcaster':caster,b'::psq_var':'quest',b'self':'effect',b'cursor':None,
                          b'succu':player,b'operationowner':owner,b'entering':direction==1})
    return value,calls

def test_cast(ops):
    def cast(**case):return replay(ops,'/oneffectstart',**case)
    start=b'startstages31'
    wait=b'waitappearancereceipt27'
    close=b'endappearanceedit'
    for d,flow,recover in ((1,b'runentryflow',b'recoverfailednativeentry'),(2,b'runexitflow',b'recovernativeexit')):
        for v in (31,69):
            _,calls=cast(direction=d,version=v)
            order=[b'acquiretransformafterload',b'opentransformdirection',flow,b'performtransformstages',start,wait,close]
            assert [c for c in calls if c in order]==order,calls
        for v in (20,30):
            value,calls=cast(direction=d,version=v)
            assert value=='legacy' and calls[-1]==b'transformstage' and start not in calls
        for low in ({'version':-1},{'version':19},{'ready':False}):
            value,calls=cast(direction=d,**low)
            assert value=='legacy' and calls[-1]==b'begintransformafterload' and start not in calls
        assert cast(direction=d,job=-2)[1].count(wait)==0
        assert recover not in cast(direction=d,result=-2)[1]
        assert cast(direction=d,result=-1)[1].count(recover)==1
        assert recover not in cast(direction=d,result=-1,owner=18)[1]
        assert close not in cast(direction=d,current=False)[1]
    for bad in (None,(),(1,),(0,8),(-1,8),(1,2,3)):
        assert start not in cast(claim=bad)[1]
    assert not cast(caster=2)[1]
    assert cast(direction=0)[1].count(close)==1 and start not in cast(direction=0)[1]

def verify_route(file,ops):
    name=Path(file).name.lower()
    effect=name=='succubusheshinnscript.pex'
    if not effect and name!='playersuccubusquestscript.pex':return
    probes=Counter(k for k,code in ops.items() if effect or k in WARD
                   for op,a in code if op==25 and a[:2]==PROBE and a[3:]==[PLUGIN])
    if effect:
        assert sum(probes.values())==37 and len(probes)==28,(file,probes)
        test_cast(ops)
    else:
        assert set(probes)==WARD and sum(probes.values())==57,(file,probes)
        assert sum(op==23 and a[0][1]==b'getoriginalequipmenthideenabled'
                   for fn in ('striptransformaccessories','buildequipmentswapplanlegacy29','applyoriginalequipmentvisibility')
                   for op,a in ops['/'+fn])==7,file
        assert sum(op==25 and a[:2]==[(1,b'psqvis50'),(1,b'available')] for op,a in ops['/endappearanceedit'])==1,file
