import sys,hashlib
from pathlib import Path
sys.path.insert(0,'fitlib')
import numpy as np
def alpha(p):
 raw=p.read_bytes()
 assert raw[84:88]==b'DXT5'
 w=int.from_bytes(raw[16:20],'little')
 b=np.frombuffer(raw,'<u8',offset=128)[::2]
 assert len(b)==w*w//16
 ids=np.nonzero(b)[0];b=b[ids]
 a=(b&255).astype('f')
 idx=(b[:,None]>>(16+np.arange(16,dtype='uint64')*3))&7
 f=np.where(idx==0,1,np.where(idx==1,0,(8-idx.astype('f'))/7))
 return ids,(a[:,None]*f)
for d in sorted(Path('flowdata').iterdir()):
 files=sorted(d.glob('*.dds'))
 assert len(files)==50
 s=[];h=set()
 for p in files:
  ids,v=alpha(p);s.append(v.sum());h.add(hashlib.sha256(p.read_bytes()).digest())
 print(d.name,len(h),sum(x>0 for x in s),int(min(s)),int(max(s)))
