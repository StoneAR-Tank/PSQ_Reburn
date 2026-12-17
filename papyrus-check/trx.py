"""Read-only VM fixture. Exercise actual compiled B06 choices through their first provider boundary."""
from contracts import inspect
from itertools import product

def execute(code, state, active, ube, available, owner, choice, transformed, player):
    v={b'i':choice,b'owner':1,b'requirebusy':True,b'request47':1,b'::playerref_var':'player',b'::psq_var':'quest',
       b'target':'player' if player else 'npc',b'transformed':transformed,b'self':'self'}
    def get(pair):
        t,x=pair
        if t==1:return v[x]
        if t==2:return x.decode()
        if t==3:return int.from_bytes(x,'big',signed=True)
        if t==5:return bool(x[0])
        assert t==0
    i=0
    for _ in range(150):
        op,a=code[i];i+=1
        dst=a[0][1] if a else None
        if op==0:continue
        if op==20:i+=get(a[0])-1
        elif op in (21,22):
            if bool(get(a[0]))==(op==21):i+=get(a[1])-1
        elif op in (13,14):v[dst]=get(a[1])
        elif op==10:v[dst]=not get(a[1])
        elif op==26:return get(a[0])
        elif op in (15,16,17,18,19):
            x,y=get(a[1]),get(a[2])
            v[dst]={15:lambda:x==y,16:lambda:x<y,17:lambda:x<=y,18:lambda:x>y,19:lambda:x>=y}[op]()
        elif op==30:v[dst]=[None]*get(a[1])
        elif op==33:get(a[0])[get(a[1])]=get(a[2])
        elif op==28:
            assert dst==b'ishenshined'
            v[a[2][1]]=active
        elif op in (23,25):
            name=a[int(op==25)][1].decode()
            result=None
            if name=='getplayer':result='player'
            elif name in ('valid','isappearanceoperationcurrent'):result=owner
            elif name=='isubeactor':result=ube
            elif name=='resolve':result=available
            elif name in ('choices','setmenudialogoptions'):return get(a[4 if name=='choices' else 3])
            elif name in ('getintvalue','getformvalue','setintvalue'):
                assert get(a[3])=='player'
                k=get(a[4])
                if name=='setintvalue':state[k]=get(a[5])
                result=state.get(k,get(a[5]))
            elif name=='removetrxfuta':
                assert get(a[3])=='player' and get(a[4])
                state['removed']+=1
            elif name=='gettrxfutachoice':result=choice+10 if available else None
            elif name=='getpluginversion':result=16777284
            elif name=='getpsqloadepoch':result=1
            elif name=='menuchoicecommit':result=2
            elif name in ('getleveledactorbase','getselectedtrxfuta','psq44_equiptrxfuta'):return 'continue'
            elif name not in ('setmenuoptionvaluest','gettrxfutalabel','showmessage','message'):raise AssertionError(name)
            v[a[2][1]]=result
        else:raise AssertionError((op,a))
    raise AssertionError('Unexpected loop')

def run(outputs):
    m={};q={}
    inspect(outputs['playersuccubusmenu.pex'].read_bytes(),m)
    inspect(outputs['playersuccubusquestscript.pex'].read_bytes(),q)
    checks=0
    for panel,t,active,ube,avail,owner,owned,item in product([False,True],repeat=8):
        part='player'+('succubus' if t else 'human')+'schlong'
        name=('/panel57_' if panel else '/')+'apply'+part+'choice'
        setting='PSQ_B06_TRX_'+('Succubus' if t else 'Human')+'Off'
        for choice in range(4):
            state={'removed':0,'PSQ_HasPenis':int(owned),'PSQ_TRXFutaItem':10 if item else None,setting:1 if choice!=3 else 0}
            def play(code):return execute(code,state,active,ube,avail,owner,choice,t,True)
            play(m[name])
            assert state['removed']==int(owner and not ube and choice==3 and active==t and owned and item)
            assert state[setting]==(int(choice==3) if owner and not ube and (avail or choice==3) else int(choice!=3))
            checks+=1
        if owner:
            choices=play(m['/panel57_'+part+'_onmenuopenst' if panel else part+'/onmenuopenst'])
            assert choices==(['UBE 原生部件'] if ube else ['TRX 普通','TRX 轻甲','TRX 重甲','$PSQ_WingsSwitchOff'])
            checks+=1
        for player in [False,True]:
            state={'removed':0,'PSQ_HasPenis':int(owned),'PSQ_TRXFutaItem':10 if item else None,setting:1}
            result=execute(q['/equiptrxfuta'],state,active,ube,avail,owner,3,t,player)
            assert result==('continue' if ube or not player else False)
            assert state['removed']==int(player and not ube and owned and item)
            if not ube:assert play(q['/gettrxfutalabel'])=='$PSQ_WingsSwitchOff'
            checks+=1
    return checks

