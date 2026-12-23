exec(open('flowcheck.py').read().split('for d in sorted')[0])
import zipfile
def decode(p,n):
 ids,v=alpha(p); raw=np.zeros((n*n//16,16),np.float32);raw[ids]=v
 return raw.reshape(n//4,n//4,4,4).transpose(0,2,1,3).reshape(n,n)
a=[];b=[]
dest=Path.cwd().parents[3]/'outputs/PSQ-v052-InkV5-Flow-Lite-Body512.zip'
with zipfile.ZipFile(dest,'w',8,compresslevel=5) as z:
 for d in sorted(Path('flowdata').glob('Rank*')):
  r=[]
  for p in sorted(d.glob('*.dds')):
   q=Path('flowlite')/d.name/p.name
   x=decode(p,1024);y=decode(q,512)
   a.append(float(x.sum()));b.append(float(y.sum())*4)
   r.append((float((x*x).sum()),4*float((y*y).sum())))
   z.write(q,'textures/PSQ/InkV5Flow/'+d.name+'/'+p.name)
  print(d.name,round(sum(y for x,y in r)/sum(x for x,y in r),3))
with zipfile.ZipFile(dest) as z:assert len(z.namelist())==500 and z.testzip()==None
print('ratio',sum(b)/sum(a),dest.stat().st_size)
print('disk',sum(f.stat().st_size for f in Path('flowdata').glob('*/*.dds'))/1048576)
