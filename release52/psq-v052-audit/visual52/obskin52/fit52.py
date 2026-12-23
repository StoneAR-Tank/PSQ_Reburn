from boots52 import *
sys.path[:0]=['fitlib','../src52/dsr52']
import stock
import numpy as np
from scipy.spatial import cKDTree
def geo(f,k):
 v=np.array(mesh(f)[k]);raw=f.read_bytes()
 p=raw.index(struct.pack('<fff',*v[0]),raw.index(b'NiSkinPartition'))
 n,size,w=struct.unpack_from('<III',raw,p-20)
 assert size==len(v)*w,(n,size,w)
 q=p+size
 t=[]
 for _ in range(n):
  nv,nt,nb,ns,nw=struct.unpack_from('<5H',raw,q);q+=10+nb*2
  assert not ns and raw[q];q+=1+nv*2
  if raw[q]:q+=nv*nw*4
  q+=1
  assert raw[q];q+=1+nt*6
  if raw[q]:q+=nv*nw
  q+=1+2+8
  t.extend(np.frombuffer(raw,'<u2',nt*3,q).reshape(-1,3));q+=nt*6
 return v,np.array(t),p,w
def read(f):
 r=Reader(f.read_bytes());r.p=4;d={}
 for _ in range(r.uint(2)):
  k=r.string(1);d[k]={}
  for _ in range(r.uint(2)):
   m=r.string(1);scale=struct.unpack_from('<f',r.b,r.p)[0];r.p+=4;n=r.uint(2)
   ar=np.frombuffer(r.b,'<i2',4*n,r.p).reshape(-1,4);r.p+=8*n
   d[k][m]=(ar[:,0],ar[:,1:]*scale)
 print('end',len(r.b)-r.p,r.b[r.p:r.p+8])
 return d
def unit(x):return x/np.maximum(np.linalg.norm(x,axis=-1,keepdims=True),1e-12)
def dot(x,y):return (x*y).sum(-1)
def normal(v,t):
 a,b,c=v[t].transpose(1,0,2);n=np.zeros_like(v);z=np.cross(b-a,c-a)
 for i in t.T:np.add.at(n,i,z)
 return unit(n)
body=read(c.with_suffix('.tri'))['3BA'];orig=read(b.with_suffix('.tri'));alt=read(ps/'boots.tri')
if __name__=='__main__':
 V,T,*_=geo(c.with_name('cuirass_1.nif'),'3BA')
 print(T.shape,normal(V,T)[V[:,0].argmax()])
 for k,x in orig.items():
  v,t,p,w=geo(s/'stockingsandheels_1.nif',k)
  print(k,len(v),t.shape,w)
  if k=='Feet':continue
  print('same?',[(m,round(np.mean(np.linalg.norm(dictarr[1]-alt[k][m][1],axis=1)),3) if np.array_equal(dictarr[0],alt[k][m][0])else '-' ) for m,dictarr in x.items() if m in alt[k]][:10])
  dst,ix=cKDTree(V).query(v);gap=dot(v-V[ix],normal(V,T)[ix])
  for l,h in [(12,25),(25,40),(40,55),(55,65)]:
   g=gap[(v[:,2]>l)&(v[:,2]<=h)]
   if len(g):print(l,len(g),np.percentile(g,[0,10,50,90]).round(3),sum(g<0))
 print(set(alt['Boots'])-set(body))
