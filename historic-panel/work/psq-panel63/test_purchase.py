"""Exercise the compiled purchase and hostility wrappers with in-memory engine calls."""
from pathlib import Path
import operator,sys
d=Path(__file__).resolve().parent
sys.path.insert(0,str(d.parent/'psq-native-44-gameplay'))
from lower import parse,decode,functions
p=parse((d/'payload/scripts/PSQSettings59.pex').read_bytes())
def run(n,locals,call):
    ops=decode(p,functions(p)['',n])[-1];pc=0
    def read(arg):
        t,v=arg
        return locals.get(v.lower()) if t==1 else v
    for _ in range(500):
        op,a,_=ops[pc];pc+=1
        if op=='ret':return read(a[0])
        if op.startswith('jmp'):
            if op=='jmp' or bool(read(a[0]))==(op=='jmpt'):pc+=read(a[-1])-1
        elif op in ('method','static','propget'):
            key=a[1 if op=='static' else 0][1]
            locals[a[2][1].lower()]=call(key,*map(read,a[3:]))
        else:
            fn=dict(assign=lambda x:x,cast=lambda x:x,eq=operator.eq,lte=operator.le,
                    gt=operator.gt,lt=operator.lt,gte=operator.ge,fneg=operator.neg,
                    fadd=operator.add,**{'not':operator.not_})[op]
            locals[a[0][1].lower()]=fn(*map(read,a[1:]))
    raise AssertionError('loop')
def purchase(choice,energy,points=0,ledger=0,ready=True,carry=True,current=True,apply=True):
    balance=energy;records=[];stats=[];ends=[]
    def call(key,*args):
        nonlocal balance
        if key=='ApplyPool63':
            if apply:stats.append((key,(args[1],10)))
            return apply
        if key=='AdjustIntValue':
            assert args[1]=='PSQ_Growth_StrongBody_'+('Health' if choice==4 else 'Stamina') and args[2]==10
            records.append(choice)
        if key=='Mod':balance+=args[0];return balance
        if key=='RecordStrongBodyPurchase':records.append(args[0])
        if key in ('SetActorValue','AddPerkPoints'):stats.append((key,args))
        if key=='EndStrongBodyMenu':ends.append(1)
        return dict(CanBuy=ready,BeginStrongBodyMenu=1,IsStrongBodyMenuCurrent=current,
                    GetIntValue=ledger,GetFormFromFile=carry,GetPerkPoints=points,
                    PlayerRef=1,SuccubusEnergy=1,GetValue=balance,GetBaseActorValue=100).get(key)
    result=run('purchase',dict(host=1,choice=choice,session=9),call)
    if result>0:
        assert result==choice and records==[choice] and balance==energy-(3000 if choice==3 else 1000)
        assert stats=={1:[('SetActorValue',('Magicka',110.0))],2:[],3:[('AddPerkPoints',(1,))],4:[('ApplyPool63',(4,10))],5:[('ApplyPool63',(5,10))]}[choice]
    else:assert not records and not stats and balance==energy
    assert len(ends)==int(ready)
    return result
for choice,price in ((1,1000),(2,1000),(3,3000),(4,1000),(5,1000)):
    assert purchase(choice,price)==choice and purchase(choice,price-1)==-1
    assert purchase(choice,price,ready=False)==0 and purchase(choice,price,current=False)==0
assert purchase(3,3000,points=255)==-2
assert purchase(2,1000,ledger=2147483598)==-3 and purchase(2,1000,carry=False)==-3
for choice in (4,5):
 assert purchase(choice,1000,apply=False)==0
 assert purchase(choice,1000,ledger=2147483638)==0
print('Five purchase paths, insufficient funds, rejected writes and refunds passed')
