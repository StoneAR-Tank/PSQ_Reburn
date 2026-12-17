from rig51 import *
from PIL import Image
d=Path('MO2_ROOT/mods/PSQ Reburn v0.51 - SexLab/textures')
for f in d.glob('**/Rank08.dds'):print(f)
raw=Path('../figure.bin').read_bytes()
nt,nm=struct.unpack_from('<2I',raw,4)
rest=np.frombuffer(raw,'<f4',116*12,offset=12).reshape(116,3,4).astype(float)
i=12+116*52
for _ in range(nt):i+=4+struct.unpack_from('<I',raw,i)[0]
for j in range(nm):
 k,idx,n,nf=struct.unpack_from('<4I',raw,i);i+=16
 v=np.frombuffer(raw,'<f4',n*54,i).reshape(n,54).copy();i+=n*216+nf*2
 p=world(rest,v)
 print(j,k,n,p.min(0).round(),p.max(0).round())
 if j==0:
  for x,y in [(.5,.90),(.353,.846),(.5,.1),(.35,.154)]:print(x,y,p[np.argmin(((v[:,20:22]-[x,y])**2).sum(1))])
  for x,y in [(.19,.51),(.15,.78),(.5,.38)]:
   a=(np.linalg.norm(v[:,20:22]-[x,y],axis=1)<.07)
   print('map',x,y,p[a].min(0),p[a].max(0))
