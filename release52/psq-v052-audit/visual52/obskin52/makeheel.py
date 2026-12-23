debug=False
from fit52 import *
def dense(v,d,k):
 x=np.zeros_like(v)
 if k in d:
  i,w=d[k];x[i]=w
 return x
def g(f,i,k):return geo(Path(str(f)+'_'+str(i)+'.nif'),k)
def check(V,T,v,t):
 # Count leg triangles touched by a clothing triangle edge or vice versa.
 T=T[(V[T,2].max(1)>11.5)&(V[T,2].min(1)<65)]
 t=t[v[t,2].max(1)>11.5]
 def intersect(x,y):
  a,b,c=y.transpose(1,0,2);e=b-a;f=c-a;n=np.cross(e,f)
  ok=np.zeros(len(a),bool)
  for i in range(3):
   u=x[:,i]-a;d=x[:,(i+1)%3]-x[:,i]
   det=dot(n,d);den=np.where(abs(det)>1e-9,det,1)
   r=-dot(n,u)/den;w=np.cross(u,d);j=-dot(w,f)/den;k=dot(w,e)/den
   ok|=(abs(det)>1e-9)&(r>=0)&(r<=1)&(j>=0)&(k>=0)&(j+k<=1)
  return ok
 x=V[T];y=v[t];lo=x.min(1);hi=x.max(1);l=y.min(1);h=y.max(1)
 cx=(lo+hi)/2;cy=(l+h)/2
 z=cKDTree(cx).sparse_distance_matrix(cKDTree(cy),np.max(hi-lo)/2+np.max(h-l)/2,p=np.inf,output_type='coo_matrix')
 i,j=z.row,z.col
 mask=((hi[i]>=l[j])&(h[j]>=lo[i])).all(1);i,j=i[mask],j[mask]
 ok=intersect(x[i],y[j])|intersect(y[j],x[i])
 if debug:
  ok&=baseV[T[i],0].mean(1)*basev[t[j],0].mean(1)>0
 return len(np.unique(i[ok]))
def transfer(V,v):
 idx=cKDTree(V).query(v,12)[1]
 for sign in [-1,1]:
  keep=np.where(V[:,0]*sign>0)[0];mask=v[:,0]*sign>0
  idx[mask]=keep[cKDTree(V[keep]).query(v[mask],12)[1]]
 delta=V[idx]-v[:,None,:];w=1/(.1+dot(delta,delta))**1.7
 w/=w.sum(1)[:,None]
 ctr=(delta*w[:,:,None]).sum(1)
 D=delta-ctr[:,None,:];A=D.transpose(0,2,1)*w[:,None,:]
 wt=w-(ctr[:,None,:]@np.linalg.solve(A@D+.06*np.eye(3),A))[:,0,:]
 return idx,wt
out=Path('helena-stage/meshes/PSQ/ExternalOutfits/Helena')
def generate():
 out.mkdir(exist_ok=True,parents=True)
 V,T,*_=g(c,1,'3BA');N=normal(V,T)
 result={}
 for k,d in orig.items():
  if k=='Feet':result[k]=d;continue
  v,t,*_=g(b,1,k);idx,w=transfer(V,v)
  mix=np.clip((v[:,2:3]-11.6)/5,0,1);mix=mix**2*(3-2*mix)
  result[k]={}
  for m in sorted(set(d)|set(alt[k])|{'ButtUnderFold','MuscleButt'}):
   x=dense(v,d,m)
   if m in body:
    y=(dense(V,body,m)[idx]*w[:,:,None]).sum(1)
    x+=mix*(y-x)
   ids=np.where(np.linalg.norm(x,axis=1)>1e-5)[0]
   if len(ids):result[k][m]=(ids,x[ids])
 for i in [0,1]:
  data=bytearray(Path(str(b)+f'_{i}.nif').read_bytes())
  V,T,*_=g(c,i,'3BA');N=normal(V,T)
  for k in ('Stocking','Boots','Lace'):
   v,t,p,stride=g(b,i,k);idx,w=transfer(V,v)
   dr=unit((N[idx]*np.maximum(w,0)[:,:,None]).sum(1))
   margin=np.clip((v[:,2:3]-11.6)/3,0,1)*(.12+.16*np.exp(-((v[:,2:3]-20)/3.5)**2))
   for j,xyz in enumerate(v+dr*margin):
    if margin[j,0]:struct.pack_into('<fff',data,p+j*stride,*xyz)
  (out/f'boots_{i}.nif').write_bytes(stock.redirect(bytes(data),'PSQ/ExternalOutfits/Helena/boots.tri'))
 def st(k):return bytes([len(k)])+k.encode()
 def u(n):return struct.pack('<H',n)
 buf=b'PIRT'+u(len(result))
 for k,d in result.items():
  buf+=st(k)+u(len(d))
  for m,(idx,x) in d.items():
   scale=np.max(abs(x))/32767
   assert scale>0
   buf+=st(m)+struct.pack('<fH',scale,len(idx))+np.column_stack((idx,np.rint(x/scale))).astype('<i2').tobytes()
 (out/'boots.tri').write_bytes(buf+bytes(2))
if __name__=='__main__':generate()
