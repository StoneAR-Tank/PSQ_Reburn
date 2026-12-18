"""Step through the actual Caprica controller IR. Only engine, existing
trait application and native boundaries are fakes. Unexpected paths fail."""
from itertools import product
from pathlib import Path
import sys,re
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'papyrus-check'))
from legacy_backend import parse,functions
if not __debug__:raise RuntimeError('Assertions required')
C='daedraseducersstatecontroller'; W='daedraseducerswingstatecontroller'
E='daedraseducersracemenu'; B='psqdsr052'
def run(folder):
    code={p.stem.lower():dict(functions(parse(p.read_text('utf8'))))for p in folder.glob('*.pas')}
    class VM:
        def __init__(self,wing='magic',claw=True,foreign=False):
            self.flag=self.player=self.valid=self.ground=True
            self.ver=0x01000045; self.state=0;self.menu=False; self.world=0
            self.wing=False;self.alien=foreign;self.abort=False;self.authorized=True
            self.psq={0:1,4:int(1 if claw else 2),5:1 if wing!='psq' else 0}
            self.f={'playerref':'player','_playeractor':'player','wingstatecontroller':W,'statecontroller':C,
                'dstransformkeymap':100,'dsflykeymap':101,'dswingselectedstyle':wing,'dsclawstyle':'claw','equipwingsspell':'wingSpell',
                'wingmagickeyword':'wingMagic','wingsformlist':'wingStyles','nofalldamagespell':'safe','daedraclaweffects':'clawSpell',
                'clawsequippedkeyword':'tag','emptywingkeyword':'empty','daedraformtraits':'traits',
                'dsstatechanging':False,'updatelock':False,'dskeepclaws':False,'dsracemenuopen':False,
                'state_human':'humanform','state_daedra':'daedraform','state_wings_equipped':'wingsequippedstate',
                'state_wings_hidden':'wingshiddenstate','racesex_menu':'RaceSex Menu','ds_form_state_callback':'form',
                'ds_horn_callback':'horn','ds_tail_callback':'tail','ds_claw_callback':'claw'}
            self.own=set();self.equipment=set();self.granted=set();self.log=[];self.spell='other'
            self.capture=None; self.preview=None; self.faces=['A','B'];self.live='A';self.error=0
        def do(self,who,fn,*args):
            f=code[who][fn.lower()]
            labels={s[0][:-1]:i for i,s in enumerate(f['code']) if s[0].endswith(':')}
            a=dict(zip([k.lower() for k,t in f.get('param',[])],args,strict=True))
            types=dict((k.lower(),t.lower())for k,t in f.get('local',[]))
            a.update({'none':None,'false':False,'true':True,'self':who})
            def get(k):
                if k.startswith('"'):return k[1:-1]
                if re.fullmatch(r'-?\d+',k):return int(k)
                if re.fullmatch(r'-?\d+\.\d+',k):return float(k)
                k=k.lower()
                if k.startswith('::') and k.endswith('_var'):return self.f[k[2:-4]]
                return a[k]
            def put(k,v):
                k=k.lower()
                if k.startswith('::') and k.endswith('_var'):self.f[k[2:-4]]=v
                else:a[k]=v
            def cast(k,v):
                ty=types.get(k.lower())
                if ty=='bool':return bool(v)
                if ty=='int':return int(v)
                if ty=='string':return str(v)
                if ty=='armor' and v=='magic':return None
                return v
            pc=0;limit=400
            while pc<len(f['code']):
                op,*row=f['code'][pc]; pc+=1;limit-=1
                assert limit>0,(fn,op)
                if op.endswith(':'):continue
                if op=='RETURN':return get(row[0]) if row else None
                if op=='JUMP':pc=labels[row[0]];continue
                if op in ('JUMPT','JUMPF'):
                    if bool(get(row[0]))==(op=='JUMPT'):pc=labels[row[1]]
                    continue
                if op in ('CALLMETHOD','CALLSTATIC'):
                    x,y,k,*raw=row
                    obj,method=(get(y),x) if op=='CALLMETHOD' else (x.lower(),y)
                    put(k,self.call(obj,method.lower(),*[get(v) for v in raw]))
                elif op=='PROPGET':put(row[2],self.f[row[0].lower()])
                elif op=='PROPSET':self.f[row[0].lower()]=get(row[2])
                elif op in {'ASSIGN','CAST','NOT'}:
                    k,v=row;v=get(v)
                    put(k,(not v) if op=='NOT' else cast(k,v) if op=='CAST' else v)
                elif op.startswith('COMPARE') or op=='STRCAT':
                    k,x,y=row;x=get(x);y=get(y)
                    put(k,{'COMPAREEQ':lambda:x==y,'COMPAREGTE':lambda:x>=y,'COMPARELT':lambda:x<y,
                           'COMPARELTE':lambda:x<=y,'STRCAT':lambda:str(x)+str(y)}[op]())
                else:raise AssertionError((fn,pc,op))
        def call(self,obj,fn,*a):
            self.log.append(fn)
            if (obj==B and fn=='active') or (obj in (W,C,E) and fn.startswith('psq')):return self.do(obj,'/'+fn,*a)
            if fn=='getpluginversion':return self.ver
            if fn=='fileexists':return self.flag
            if fn=='managed':return self.player
            if fn=='ismenuopen':return self.menu
            if fn=='valid':return self.valid
            if fn=='grounded':return self.ground
            if fn=='source':return self.psq[a[0]]
            if fn=='worldform':return self.world
            if fn=='getindex':return self.state
            if fn=='displayform':return self.world if self.preview is None else self.preview
            if fn=='getdspresetfieldid':return '31415'
            if fn=='getformfromfile':return 'hair'
            if fn=='sharedkey':return a[0]==self.psqkey
            if fn=='power':return 'PSQPower' if self.valid and self.ground else None
            if fn=='cast':assert obj=='PSQPower' and a==('player','player');return
            if fn=='beginface':
                assert not self.capture
                self.capture=a
                return 'token'
            if fn=='savepreset':assert a[0]=='token';return
            if fn=='composeface':
                _,_,origin,target,store,editor,owner,epoch=self.capture
                if self.abort:self.valid=False
                if self.error:return self.error
                if store:self.faces[origin]=self.live
                return int(self.live!=self.faces[target])
            if fn=='authorizeface':return self.authorized and bool(self.capture) and self.valid and self.menu==self.capture[5]
            if fn=='loadcharacterpresetex':
                assert self.valid and a[1]=='token' and a[-1]==-1
                self.live=self.faces[self.capture[3]]
                return True
            if fn=='finishface':
                result=a[1] and self.valid
                if result and self.capture[5]:self.preview=self.capture[3]
                self.capture=None
                return result
            if fn=='finisheditor':self.preview=None;return
            if fn=='recoverface':return False
            if fn=='getstate':return 'wingsequippedstate' if self.wing else 'wingshiddenstate'
            if fn=='gotostate':
                if obj==W:self.wing=a[0]=='wingsequippedstate'
                else:self.state=int(a[0]=='daedraform')
                return self.do(obj,a[0]+'/onbeginstate')
            if fn=='switchtodaedratraits':self.own.add('traits');return
            if fn=='switchtohumantraits':self.own.discard('traits');return
            if fn=='grant':
                bit,v=a
                if v==1:self.granted.add(bit)
                if v==0:self.granted.discard(bit)
                return bit in self.granted
            if fn=='permitmagic':return self.f['dswingselectedstyle']=='magic' and not self.alien
            if fn=='isequipped':return a[0] in self.equipment
            if fn=='haskeyword':return obj=='empty' or (a[0]=='wingMagic' and obj in ('other','externalStyle')) or a[0] in self.own
            if fn=='hasform':return obj=='wingStyles' and a[0] in ('magic','other')
            if fn=='getnumeffects':return 2 if self.spell else 1
            if fn=='getntheffectmagiceffect':return self.spell
            if fn=='clearwingmagiceffect':self.spell=None;return
            if fn=='addselectedeffecttowings':self.spell=self.f['dswingselectedstyle'];return
            if fn=='hasspell':return a[0] in self.own
            if fn=='addspell':self.own.add(a[0]);return True
            if fn=='removespell':self.own.remove(a[0]);return True
            if fn=='addkeywordtoref':self.own.add(a[1]);return
            if fn=='removekeywordfromref':self.own.remove(a[1]);return
            if fn in ('defer','enableagression','disableagression','sendmodevent','trace'):return
            raise AssertionError((obj,fn,a))
    cases=0
    for ver,flag,player in product([0,0x01000044,0x01000045],[True,False],[True,False]):
        vm=VM();vm.ver=ver;vm.flag=flag;vm.player=player
        assert vm.do(B,'/active','player')==(ver>=0x01000045 and flag and player)
        assert ('managed' in vm.log)==bool(flag and ver>=0x01000045)
        cases+=1
    for shared,allowed,menu in product([0,1],repeat=3):
        vm=VM();vm.psqkey=100 if shared else 200;vm.ground=allowed;vm.menu=menu
        vm.do(C,'/onkeydown',100)
        assert vm.log.count('cast')==int(not shared and allowed and not menu)
        cases+=1
    for wing,claw,foreign,preowned in product(['magic','armor','empty','psq'],[True,False],[True,False],[True,False]):
        vm=VM(wing,claw,foreign)
        base={'tag','clawSpell','safe'} if preowned else set()
        vm.own=set(base)
        for i in range(2):
            vm.do(C,'humanform/toggledaedraform')
            assert vm.do(C,'/psqapply052',True,i+1,3,False)==1
            assert vm.live=='B' and vm.state==1 and 'traits' in vm.own
            vm.world=1
            if claw:vm.equipment.add('claw')
            if wing=='armor' and not foreign:vm.equipment.add('armor')
            assert vm.do(C,'/psqapply052',True,i+1,3,True)==1
            assert vm.wing==bool(wing in ('magic','armor') and not foreign)
            assert ('wingSpell' in vm.own)==bool(wing=='magic' and not foreign)
            if claw:assert {'clawSpell','tag'}<=vm.own
            vm.do(C,'daedraform/toggledaedraform')
            assert vm.do(C,'/psqapply052',False,i+11,3,False)==1
            vm.world=0;vm.equipment.clear()
            assert vm.do(C,'/psqapply052',False,i+11,3,True)==1
            assert not vm.granted and vm.own==base and not vm.wing
            assert vm.state==0 and vm.live=='A' and not vm.capture
        assert vm.log.count('cast')==4 and vm.log.count('savepreset')==4
        cases+=1
    for form in (0,1):
        vm=VM();vm.menu=True;vm.world=vm.state=form
        vm.live='edited'+str(form)
        vm.do(E,'/psqedit052','form',1-form)
        assert vm.preview==1-form and vm.faces[form]=='edited'+str(form)
        assert vm.live==['A','B'][1-form]
        vm.live='second';vm.menu=False
        vm.do(E,'/psqclose052')
        assert vm.faces[1-form]=='second' and vm.live==vm.faces[form] and vm.state==form and vm.preview is None
        assert 'cast' not in vm.log and 'gotostate' not in vm.log and not vm.capture
        cases+=1
    vm=VM();vm.abort=True
    assert vm.do(C,'/psqapply052',True,1,2,False)==-1
    assert vm.live=='A' and vm.state==0 and not vm.capture and not vm.f['dsstatechanging']
    cases+=1
    vm=VM();vm.authorized=False
    assert vm.do(C,'/psqapply052',True,1,2,False)==0
    assert vm.live=='A' and not vm.capture and 'loadcharacterpresetex' not in vm.log
    cases+=1
    for external in ('externalStyle','alien'):
        vm=VM();vm.spell=external
        vm.do(W,'/psqwing052',True)
        assert vm.spell==external and not vm.wing and not vm.granted and not vm.own
        vm.own.add('wingSpell')
        vm.do(W,'/psqwing052',True);vm.do(W,'/psqwing052',False)
        assert vm.spell==external and vm.own=={'wingSpell'} and not vm.wing and not vm.granted
        cases+=1
    for err in range(-7,0):
        vm=VM();vm.error=err
        assert vm.do(C,'/psqapply052',True,1,2,False)==0
        assert vm.state==1 and vm.live=='A' and not vm.capture and 'loadcharacterpresetex' not in vm.log
        cases+=1
    for target in (0,1):
        vm=VM();vm.world=target;vm.state=1-target;vm.live=vm.faces[vm.state]
        vm.ground=False;vm.do(C,'/psqload052')
        assert vm.state!=target and 'defer' in vm.log
        vm.ground=True;vm.do(C,'/psqload052');vm.do(C,'/psqload052')
        assert vm.state==target and vm.live==vm.faces[target] and 'cast' not in vm.log
        assert vm.log.count('loadcharacterpresetex')==1
        cases+=1
    for world in (0,1):
        vm=VM();vm.state=vm.world=world;vm.live='uncommitted'
        vm.f['dsstatechanging']=True;vm.do(C,'/psqload052')
        assert vm.faces==['A','B'] and vm.live==vm.faces[world] and not vm.capture
        assert 'cast' not in vm.log and vm.log.count('loadcharacterpresetex')==1
        cases+=1
    print('PASS',cases,'source-IR replays with modeled engine calls')
    return cases
if __name__=='__main__':run(Path(sys.argv[1]))
