"""Read-only inputs for the local 0.5 morphology rehearsal."""
import os,sys,struct,hashlib,math,json
from pathlib import Path
ROOT=Path(__file__).resolve().parent
STUDIO=Path.home()/'Documents/Codex/PSQ-Animation'
RELEASE=ROOT.parent/'ritual-tide-1215'/'release050'
SFX=ROOT.parent/'ritual-r2'/'Data'/'sound'/'fx'/'psq'/'coronation'
sys.path.append('PROGRAM_FILES/Blender Foundation/Blender 5.2/5.2/python/lib/site-packages')
import numpy as np
def load_character(path=ROOT/'character.bin'):
    raw=path.read_bytes()
    assert raw[:4]==b'MUSE'
    nt,nm=struct.unpack_from('<2I',raw,4)
    rest=np.frombuffer(raw,'<f4',116*12,offset=12).reshape(116,3,4).astype(float)
    i=12+116*52
    for _ in range(nt):i+=4+struct.unpack_from('<I',raw,i)[0]
    header=raw[:i];surfaces=[]
    for j in range(nm):
        k,idx,n,nf=struct.unpack_from('<4I',raw,i);i+=16
        vs=np.frombuffer(raw,'<f4',n*23,i).reshape(n,23).copy();i+=n*92
        tris=np.frombuffer(raw,'<u2',nf,i).reshape(-1,3).copy();i+=nf*2
        surfaces.append((k,idx,vs,tris))
    assert i==len(raw)
    return header,rest,surfaces
def joint(vs):
    return vs[:,16].copy().view('u1').reshape(len(vs),4)
def world(rest,v):
    m=np.zeros((127,3,4));m[:116]=rest;m[116:,:,:3]=np.eye(3)
    return np.einsum('nijk,nik->nj',m[joint(v)],v[:,:16].reshape(len(v),4,4))
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def motion():
    sys.path.insert(0,str(STUDIO/'tools/ritual-v1'))
    import skeleton_io as rig
    rig.WORK=ROOT
    d=Path('MO2_ROOT/mods/PSQ Reburn v0.51 - SexLab')/'meshes/actors/character/animations/PSQHenshinAnim'
    poses={}
    for label,f,count in [('ritual','PSQHenshinchu.hkx',187),('reverse','PSQDisHenshinchu.HkX',76)]:
        a,p=rig.load(d/f)
        assert len(p)==count and a.num_tracks==97
        print(f,sha(d/f),p.shape,round(a.duration,4))
        poses[label]=p
    rig.bank(poses)
    for key in poses:
        f=rig.fk(poses[key])
        print(key,'ankle 0/50/100%',np.round(f[[0,len(f)//2,-1],8,:3],3),'feet',rig.feet(f)[:,:,-1].min(axis=1)[::10].round(2))
if __name__=='__main__':
    motion();quit()
    for j,(k,idx,v,tr) in enumerate(s):
        p=world(rest,v)
        print(j,k,idx,len(v),len(tr),p.min(axis=0).round(1),p.max(axis=0).round(1),v[:,22].min().round(2),v[:,22].max().round(2))
    motion()

