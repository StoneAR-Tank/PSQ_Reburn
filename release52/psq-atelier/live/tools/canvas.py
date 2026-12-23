"""Build a dedicated SE effect tree. Geometry in this file is capacity only.
Draws are supplied by the current player's skinned geometry or the ritual,
never a preselected ARMO, body or outfit. No NIF in MO2 is edited here.
"""
from paths import *
import struct,sys
sys.path.insert(0,str(PROJECT))
from tools.nif import Nif
from collections import Counter

def fmt(layout,*vals):return struct.pack('<'+layout,*vals)
def name(s):return fmt('I',len(s))+s.encode('ascii')
def small(s):return fmt('B',len(s)+1)+s.encode('ascii')+bytes(1)
def objectnet(i):return fmt('iIi',i,0,-1)
def av(i,flags):
    return objectnet(i)+fmt('I13fi',flags,0,0,0,1,0,0,0,1,0,0,0,1,1,-1)
def node(i,links):
    return av(i,0x8000e if not i else 14)+fmt('I',len(links))+fmt('I'*len(links),*links)+fmt('I',0)

descriptor=(0x3b<<44)|(7<<24)|(6<<20)|(5<<16)|(4<<8)|8
mesh=Path('meshes/PSQ/FX/Coronation/Atelier52.nif')
white='textures\\PSQ\\Coronation\\Porcelain.dds'
# V, triangle capacity. The two last surfaces are the moving crown and shards.
slots=([(320,480)]*10+[(1024,1800)]*10+[(3072,5600)]*6+[(8192,15000)]*4+
       [(24576,44000)]*2+[(51000,63500)]*1+[(17500,14500),(10000,8600)])
def geom(i,p,v,t):
    # Nondegenerate, valid indexed mesh. The 3-point pattern is invisible,
    # culled on load and only exposed after a completed upload.
    a=av(i,15)+fmt('4fiiiQHHI',0,0,74,185,-1,p,p+1,descriptor,t,v,32*v+6*t)
    sample=[fmt('4f2e4B4B4B',x,y,0,-1,x,y,128,128,255,128,128,255,128,128,255,255,255,0)
            for x,y in ((0,0),(.035,0),(0,.035))]
    verts=(b''.join(sample)*(v//3+1))[:v*32]
    return a+verts+fmt('HHH',0,1,2)*t+bytes(4)
def effect(i,additive):
    # Vertex color, vertex alpha, own emit, two-sided and depth-tested.
    # Cloth writes depth. Sparks never occlude anything else.
    f=objectnet(-1)+fmt('II4f',0x80400008,0x30 if additive else 0x31,0,0,1,1)+name(white)
    f+=fmt('I10fI',3,0,0,0,0,1,1,1,1,1+0.00002*i,0,0)
    return f
def encode():
    # Build one PSQ-only performance graph. The normal Rosette model,
    # used by older PSQ binaries, never lends any shared renderer storage.
    parts=[MODS/base/'meshes/PSQ/FX/Coronation/Rosette.nif' for _,_,base in NAMES.values()]
    if sha(parts[0])!=sha(parts[1]):raise ValueError("The profile art differs")
    legacy=Nif(parts[0])
    blocks=list(legacy.blocks)
    st=list(legacy.st)
    kinds=['BSFadeNode','NiNode','BSTriShape','BSEffectShaderProperty','NiAlphaProperty']
    ty=[kinds.index(t) for t in legacy.types]
    assert len(blocks)==317 and len(st)==107 and legacy.roots==(0,) and ty==[0,1]+[2,3,4]*105
    for i in range(105):
        j=3+3*i
        old=bytes(blocks[j])
        assert len(old)==122 and struct.unpack('<f',old[-12:-8])[0]>0
        # Avoid renderer interning of otherwise identical alpha channels.
        blocks[j]=old[:-12]+fmt('f',struct.unpack('<f',old[-12:-8])[0]+(i+1)*.00003)+old[-8:]
    st[0]='PSQ_Atelier52'
    blocks[0]=node(0,[1,len(blocks)])
    blocks.append(node(len(st),[len(blocks)+1+3*i for i in range(len(slots))]))
    st.append('PSQ_AtelierStage')
    ty.append(1)
    for i,(n,k) in enumerate(slots):
        additive=i>=len(slots)-2
        st.append(f'PSQAtelier{i:02}')
        blocks.extend((geom(len(st)-1,len(blocks)+1,n,k),effect(i,additive),
                       objectnet(-1)+fmt('HB',13 if additive else 4845,0 if additive else 5)))
        ty.extend((2,3,4))
    header=b'Gamebryo File Format, Version 20.2.0.7\n'+fmt('IBIII',0x14020007,1,12,len(blocks),100)
    header+=small('PSQ')+small('PSQ Atelier')+small('')+fmt('H',len(kinds))+b''.join(map(name,kinds))
    header+=fmt('H'*len(ty),*ty)+fmt('I'*len(ty),*map(len,blocks))
    header+=fmt('II',len(st),max(map(len,st)))+b''.join(map(name,st))+bytes(4)
    return header+b''.join(blocks)+fmt('II',1,0)
def check(out):
    nif=Nif(out)
    assert nif.roots==(0,) and len(nif.blocks)==3*len(slots)+318
    for j,(v,t) in enumerate(slots):
        i=j*3+318
        r,m,f=nif.node(i)
        assert f&1 and nif.name(i)==f'PSQAtelier{j:02}'
        s=r.read('4f')
        assert r.read('iiiQHHI')==(-1,i+1,i+2,descriptor,t,v,32*v+6*t)
        r.take(32*v)
        assert max(r.read(f'{3*t}H'))<v and r.i()==0 and r.p==len(r.b)
        assert len(nif.blocks[i+1])==88+len(white)
        assert nif.blocks[i+1][40:40+len(white)].decode()==white
        assert len(nif.blocks[i+2])==15
    print('OK',out.name,len(slots),'pages',out.stat().st_size,'bytes',hex(descriptor))
if __name__=='__main__':
    out=WORK/'assets'/mesh
    out.parent.mkdir(exist_ok=True,parents=True)
    out.write_bytes(encode())
    check(out)
