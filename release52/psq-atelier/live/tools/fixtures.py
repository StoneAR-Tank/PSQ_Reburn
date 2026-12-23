"""Send local SSE partition samples to the very same decoder used by the DLL.
Only raw garment layers and numeric biped information go to the temporary cache.
"""
from paths import *
import struct,sys
sys.path.insert(0,str(PROJECT))
from tools.wardrobe import MAGE,MAGE_FILES,HELENA_FILES
from tools.nif import Nif, Reader
import numpy as np

def make():
    entries=[]
    def fields(*vs):return struct.pack('<'+'I'*len(vs),*vs)
    for h,(file,group) in enumerate(zip([*(MAGE/x for x in MAGE_FILES),*HELENA_FILES],[2,3,0,5,0,0,1,2,3,5])):
        obj=Nif(file)
        for i,k in enumerate(obj.types):
            if k!='BSTriShape':continue
            if obj.name(i).startswith('3BA') or obj.name(i) in ('Hands','Feet'): continue
            r,_,flags=obj.node(i);r.take(16);sk,sh,alpha,desc,nt,nv,data=r.read('iiiQHHI')
            assert sk>=0
            s=Reader(obj.blocks[sk]);skin,part,root,count=s.read('4i')
            pd=Reader(obj.blocks[part]);parts,size,stride,d=pd.read('3IQ')
            buf=pd.take(size)
            name=obj.name(i).encode()
            out=fields(h<4,group,count,alpha>=0,len(name))+name+fields(parts,size,stride,((d>>8)&15)*4,((d>>28)&15)*4,((d>>24)&15)*4 if d>>44&32 else 0)+buf
            expected=np.zeros(size//stride,'<f4')
            for p in range(parts):
                nv,nt,nb,ns,nw=pd.read('5H')
                palette=pd.take(nb*2)
                assert not ns and pd.take(1)[0]
                mapping=pd.take(nv*2)
                if pd.take(1)[0]:pd.take(nv*nw*4)
                assert pd.take(1)[0]
                local=pd.take(nt*6)
                if pd.take(1)[0]:pd.take(nv*nw)
                pd.take(2+8)
                full=pd.take(nt*6)
                out+=fields(nv,nt,nb)+palette+mapping+local+full
                # SSE renders these palette weights. The legacy NiSkinData
                # vertex lists can differ (notably the corset at vertex 6874).
                take=np.unique(np.frombuffer(full,'<u2'))
                skin=((d>>28)&15)*4
                w=np.ndarray((size//stride,4),'<f2',buf,skin,(stride,2))[take].astype('f4')
                j=np.ndarray((size//stride,4),'B',buf,skin+8,(stride,1))[take]
                ids=np.frombuffer(palette,'<u2')[np.where(w>0,j,0)]
                assert np.all(np.abs(w.sum(1)-1)<.05)
                expected[take]=(((ids.astype('f4')%7-3)*w*.5).sum(1)/w.sum(1))
            out+=np.array(expected,dtype='<f4').tobytes()
            entries.append(out)
    (WORK/'garments.dat').write_bytes(fields(len(entries))+b''.join(entries))
    print('SSE fixture shapes',len(entries))
    from tools.paths import BASE
    from tools.shape import mesh
    zones=[(BASE/'femalebody_1.nif','3BA'),(MAGE/MAGE_FILES[0],'3BA'),(HELENA_FILES[3],'3BA'),
           (BASE/'femalehands_1.nif','Hands'),(HELENA_FILES[4],'Hands'),
           (BASE/'femalefeet_1.nif','Feet'),(HELENA_FILES[5],'Feet')]
    with (WORK/'skin.dat').open('wb') as f:
        for path,tag in zones:
            nif=Nif(path)
            sample=mesh(nif,next(i for i,t in enumerate(nif.types) if t=='BSTriShape' and nif.name(i)==tag))
            f.write(fields(len(sample.pos),len(sample.tri)))
            f.write(np.hstack([sample.pos,sample.uv]).astype('<f4').tobytes())
            f.write(sample.tri.astype('<u4').tobytes())
if __name__=='__main__':make()
