from deploy import *
import struct,re
def readtri(p):
 f=p.open('rb');assert f.read(4)==b'PIRT'
 def u():return int.from_bytes(f.read(2),'little')
 def s():return f.read(f.read(1)[0]).decode(errors='replace')
 for _ in range(u()):
  n=s(); m=[]
  for z in range(u()):
   m.append(s());f.read(4);f.seek(8*u(),1)
  yield n,m
for i in [0,1]:
 paths=[mo/'overwrite']+[md/k for k in active(ml[i].read_bytes())]
 def win(k):return next((p/k for p in paths if (p/k).is_file()),None)
 rank='textures/psq/overlays/RankTattoos/Rank%02d.dds'
 print(i,'rank',len(set(digest(win(rank%n)) for n in range(1,11))),set(win(rank%n).relative_to(md).parts[0] for n in range(1,11)))
 if i:continue
 print('aura',sum(bool(win('textures/psq/Aura51/Rank%02d%s.dds'%(n,y))) for n in range(1,11)for y in ['Arms','All']))
 for k in ['Putra/Helena Succubus/StockingsandHeels','PSQ/ExternalOutfits/Helena/boots','PSQ/ExternalOutfits/Helena/cuirass','actors/character/character assets/femalebody','3ba gt softbody/putra/helena succubus/stockingsandheels']:
  print(k)
  for ext in ['_0.nif','_1.nif','.tri']:
   p=win('meshes/'+k+ext)
   if not p:print(ext,'absent');continue
   if ext=='.tri':
    print(p.relative_to(md).parts[0],[(a,len(b))for a,b in readtri(p)][:6])
   else: print(ext,p.relative_to(md).parts[0],p.stat().st_size,re.findall(rb'[a-zA-Z0-9 _./\\!-]{5,}\.tri',p.read_bytes(),re.I)[:2])
