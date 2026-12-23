from deploy import *
import struct
def bounds(p):
 raw=p.read_bytes()
 height,width=struct.unpack_from('<II',raw,12)
 assert raw[84:88]==b'DXT5'
 blocks=width//4
 xs=[];ys=[]
 for i in range(blocks*(height//4)):
  a=128+i*16
  if max(raw[a],raw[a+1])<24:continue
  xs.append(i%blocks);ys.append(i//blocks)
 return tuple(round(100*t/blocks,1)for t in (min(xs),max(xs),min(ys),max(ys)))
for n in range(1,11):
 f=md/name/('textures/psq/overlays/RankTattoos/Rank%02d.dds'%n)
 print(n,bounds(f))
print('base',bounds(md/name/'textures/psq/overlays/body_0.dds'))
