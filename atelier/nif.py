"""Read-only Skyrim SE NIF reader for the preview. Reject unsupported versions."""
from pathlib import Path
import struct
import numpy as np
from dataclasses import dataclass

class Reader:
    def __init__(self, b, p=0): self.b,self.p=b,p
    def take(self,n):
        i=self.p;self.p+=n
        if self.p>len(self.b):raise ValueError((self.p,len(self.b)))
        return self.b[i:self.p]
    def read(self,s):
        return struct.unpack('<'+s,self.take(struct.calcsize('<'+s)))
    def i(self):return self.read('i')[0]
    def h(self):return self.read('H')[0]
    def string(self,short=False):
        return self.take(self.read('B')[0] if short else self.i()).rstrip(b'\0').decode('utf8','replace')
    def tf(self,order=False):
        if order:
            x=np.array(self.read('9f')).reshape(3,3)
            t=self.read('3f')
        else:
            t=self.read('3f')
            x=np.array(self.read('9f')).reshape(3,3)
        m=np.eye(4);m[:3,:3]=x*self.read('f')[0];m[:3,3]=t
        return m

class Nif:
    def __init__(self,path):
        self.path=Path(path);raw=self.path.read_bytes()
        r=Reader(raw,raw.index(b'\n')+1)
        version,endian,user,n,bs=r.read('IBIII')
        assert (version,endian,user,bs)==(0x14020007,1,12,100),path
        for i in range(3):r.string(True)
        types=[r.string() for _ in range(r.h())]
        self.types=[types[j] for j in r.read(f'{n}H')]
        sizes=r.read(f'{n}I')
        ns,maxstr=r.read('II');self.st=[r.string() for _ in range(ns)]
        r.take(4*r.i());self.blocks=[r.take(l) for l in sizes]
        self.roots=r.read(f'{r.i()}i')
        assert r.p==len(raw)
    def name(self,i):
        if i<0:return ''
        j=Reader(self.blocks[i]).i()
        return self.st[j] if 0<=j<len(self.st) else ''
    def find(self,*kinds):
        return [i for i,t in enumerate(self.types) if t in kinds]
    def node(self,i):
        r=Reader(self.blocks[i])
        r.i();r.take(r.i()*4);r.i();flags=r.i()
        local=r.tf();r.i()
        return r,local,flags
    def info(self):
        from collections import Counter
        print(self.path.name,self.roots,Counter(self.types).most_common(12))
        for i in self.find('BSTriShape','BSDynamicTriShape','BSSubIndexTriShape'):
            r,m,f=self.node(i);r.take(16)
            sk,sh,al,d,nt,nv,total=r.read('iiiQHHI')
            print(f' {i} {self.name(i)} s={sk} p={sh} a={al} d={d:x} {nt}t {nv}v {total}b +{len(r.b)-r.p} T={m[:3,3].round(2)}')
        for i in self.find("BSShaderTextureSet"):
            r=Reader(self.blocks[i]);print('   ',i,([r.string() for j in range(r.i())])[:1])
if __name__=='__main__':
    import sys
    for p in sys.argv[1:]:Nif(p).info()
