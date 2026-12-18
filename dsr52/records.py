"""Read-only proof of the actual DSR and PSQ plugin bindings. No plugin edits."""
from pathlib import Path
from collections import defaultdict
from struct import unpack_from
import os,zlib
if not __debug__:raise RuntimeError('Checks required')

def records(data,start,stop):
    while start<stop:
        typ,length,flags,form=unpack_from('<4sIII',data,start)
        if typ==b'GRUP':
            assert 24<=length<=stop-start
            yield from records(data,start+24,start+length)
            start+=length
            continue
        raw=data[start+24:start+24+length]
        assert len(raw)==length
        start+=length+24
        if flags&0x40000:
            size=int.from_bytes(raw[:4],'little')
            raw=zlib.decompress(raw[4:])
            assert len(raw)==size
        i=extended=0
        fields=defaultdict(list)
        while i<len(raw):
            key,n=unpack_from('<4sH',raw,i);i+=6
            if key==b'XXXX':
                assert not extended and n==4
                extended=int.from_bytes(raw[i:i+4],'little')
                i+=4
                continue
            n=extended or n
            assert i+n<=len(raw)
            fields[key.decode()].append(raw[i:i+n]);i+=n
            extended=0
        assert not extended
        yield typ.decode(),form,fields
    assert start==stop

def read(src):
    b=src.read_bytes()
    r=records(b,0,len(b))
    typ,idx,h=next(r)
    assert (typ,idx)==('TES4',0)
    masters=[x.rstrip(b'\0').decode().lower()for x in h['MAST']]
    return masters,{i:(typ,d) for typ,i,d in r}

def name(d,key='EDID'):return d[key][0].rstrip(b'\0').decode().casefold()
def num(b):return int.from_bytes(b,'little')
def ids(d,key):return [num(x) for x in d[key]]
def mask(d):return num((d['BOD2'] or d['BODT'])[0][:4])
def bindings(vm):
 v,f,n=unpack_from('<HHH',vm)
 assert (v,f,n)==(5,2,1)
 p=6
 def take(size):
  nonlocal p
  z=vm[p:p+size];p+=size;return z
 def u(n):return int.from_bytes(take(n),'little')
 def name():return take(u(2)).decode()
 script=name();status=u(1);props={}
 for _ in range(u(2)):
  k=name();kind=u(1);state=u(1)
  if kind==1:
   dummy=u(4);props[k]=u(4)
  elif kind in (3,4):props[k]=u(4)
  elif kind==5:props[k]=u(1)
  elif kind==2:props[k]=name()
  else:raise ValueError(k,kind)
 return script,props

esp='DaedraSeducerRace.esp'
def verify(core):
    masters,table=read(core/esp)
    own=len(masters)<<24
    def row(form,typ):
        t,r=table[own+form]
        assert t==typ,(form,t,typ)
        return r
    assert set(ids(row(0xf13,'FLST'),'LNAM'))=={own+0xd62,own+0x807}
    for form in (0xd62,0x807):
        r=row(form,'RACE')
        assert ids(r,'WNAM')==[own+0xd68] and ids(r,'NAM8')==[0x13746]
    assert set(ids(row(0xd68,'ARMO'),'MODL'))=={own+key for key in (0xd63,0xd65,0xd67)}
    m,body=read(core.parent/'01 Body Default'/'DaedraSeducerRedux-DefaultBody.esp')
    for key,unit in zip((0xd63,0xd65,0xd67),('body','hands','feet')):
        stock=name(row(key,'ARMA'),'MOD3')
        regular=name(body[(m.index(esp.lower())<<24)+key][1],'MOD3')
        assert stock==f'actors\\character\\daedra-seducer\\character assets\\female{unit}_{int(unit!="hands")}.nif'
        assert regular==f'actors\\character\\character assets\\female{unit}_1.nif'
    for form,cls,needed in [
        (1,'Settings',{}),
        (0xe49,'StateController',dict(DsSettings=1,WingStateController=0x818,DaedraTranformSpell=0x806,
            DefaultClawStyle=0xe58,DefaultTailStyle=0x90e,DefaultHornsStyle=0xf15,DaedraClawEffects=0x820,
            ClawsEquippedKeyword=0x861,DaedraFormTraits=0x85c,HumanFormTraits=0xf25)),
        (0x808,'RaceMenu',dict(StateController=0xe49,ClawFormList=0xb53,HornsFormList=0xf0e,TailFormList=0x90d)),
        (0x818,'WingStateController',dict(DsSettings=1,EquipWingsSpell=0xa77,NoFallDamageSpell=0x817,
            WingMagicKeyword=0x80e,WingArmorKeyword=0x812,EmptyWingKeyword=0xe01,WingsFormList=0xf0d,
            DefaultWingsStyle=0xcbf)),
        (0x872,'RaceMenu_MagicEffect',dict(StateController=0xe49)),
        (0xf16,'FormChange',dict(StateController=0xe49))]:
        obj,props=bindings(row(form,'MGEF' if form in (0x872,0xf16) else 'QUST')['VMAD'][0])
        assert obj=='DaedraSeducers'+cls
        assert all(props[k]==v+own for k,v in needed.items()),cls
        if form in (0x818,0xe49):assert props['PlayerRef']==0x14
    assert own+0xf16 in ids(row(0x806,'SPEL'),'EFID')
    assert len(row(0xa77,'SPEL')['EFID'])==1
    for form,start,length,bit in [(0x90d,0x90e,19,10),(0xb53,0xe58,5,31)]:
        pieces=ids(row(form,'FLST'),'LNAM')
        assert len(set(pieces))==length and pieces[0]==own+start
        assert all(mask(row(x-own,'ARMO'))==1<<bit for x in pieces)
    for plugin,slot in [('ED Horns SSE.esp',48),('ED Horns SSE - DaedraSeducers.esp',55)]:
        _,horns=read(core.parent/'07 ED Horns'/plugin)
        assert [mask(d) for t,d in horns.values() if t=='ARMO']==[1<<(slot-30)]*6
    wingdir=core.parent/'06 Animated Wings'
    m,w=read(wingdir/'DaedraSeducerRace_AnimatedWings.esp')
    key=(m.index(esp.lower())<<24)+0x80e
    names=set()
    for typ,r in w.values():
        if typ=='MGEF':
            assert key in [num(x[i:i+4])for x in r['KWDA'] for i in range(0,len(x),4)]
            names.add(name(r))
    injection=[item.strip().lower()for path in wingdir.glob('*_FLM.ini')for line in path.read_text('utf-8-sig').splitlines()
        if line.startswith('FormList = DS_Wings_List|')for item in line.split('|')[1].split(',')]
    assert len(names)==len(injection)==66 and names==set(injection)
    result=dict(races=2,vmad=6,body_routes=2,tail_styles=18,claw_styles=4,horns=12,wing_effects=len(names))
    print('DSR plugin and FLM checks',result)
    return result

if __name__=='__main__':verify(Path(os.environ['PSQ_DSR141']))
