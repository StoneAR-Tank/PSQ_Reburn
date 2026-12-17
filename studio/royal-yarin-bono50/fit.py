"""Offline wardrobe registration. All fields live in character bind space.
Solve a smooth ambient map from the Helena body onto the Royal body.
Do not swap either geometry or bone weights during the performance.
"""
from inputs import *
import itertools
h,rest,shapes=load_character()
target=shapes[0];source=shapes[20]
assert target[0]==1 and source[0]==18
P,Q=world(rest,target[2]),world(rest,source[2])
def ramp(x,a,b):
    x=np.clip((x-a)/(b-a),0,1)
    return x*x*(3-2*x)
def anchors():
    a=target[2][:,20:22];b=source[2][:,20:22]
    # Avoid connecting mirrored UVs or a different UV island.
    idx={}
    for i,xy in enumerate(b):idx.setdefault(tuple(xy),[]).append(i)
    i,j=[],[]
    for n,u in enumerate(a):
        candidates=idx.get(tuple(u))
        if not candidates:continue
        best=min(candidates,key=lambda c:np.linalg.norm(P[n]-Q[c])) if len(candidates)>1 else candidates[0]
        if np.linalg.norm(P[n]-Q[best])>6.3:continue
        i.append(n);j.append(best)
    return np.array(i),np.array(j)
def seam(p):
    x,y,z=p.T
    # One bind around the wrists and neck. Preserve the existing face and shoe joins.
    return ramp(z,12.5,22)*ramp(z,112.7,105.5)*(1-ramp(abs(x),20,27))
def build_grid(p,d,spacing=1.12,steps=3):
    # Weighted splat, separable binomial diffusion and trilinear gathering. A
    # single deformation for cloth, straps and body. No nearest-point snaps.
    offset=np.array([-39.,-22.,0.])
    size=np.array([int(n/spacing)+2 for n in (80,50,129)])
    volume=np.zeros((*size,4))
    def corners(v):
        u=np.clip((v-offset)/spacing,0,size-1.00001)
        j=u.astype(np.int32); f=u-j
        for c in itertools.product((0,1),repeat=3):
            yield tuple((j+c).T),np.prod(np.where(c,f,1-f),axis=1)
    weighted=np.column_stack([d,np.ones(len(d))])
    # Compensate for strongly non-uniform topology density.
    vox=np.clip(((p-offset)/spacing).round().astype(int),0,size-1)
    key=np.ravel_multi_index(vox.T,size)
    weighted/=np.maximum(1,np.bincount(key)[key,None])**.72
    for indices,w in corners(p):np.add.at(volume,indices,w[:,None]*weighted)
    for _ in range(steps):
        for ax in range(3):
            a=volume.swapaxes(0,ax)
            a[1:-1]=.25*(a[2:]+a[:-2])+.50*a[1:-1]
    def get(v):
        y=np.zeros((len(v),4))
        for ids,w in corners(v):y+=volume[ids]*w[:,None]
        return y[:,:3]/np.maximum(y[:,3:],1e-12),y[:,3]
    return get
def movement():
    i,j=anchors()
    a,b=P[i],Q[j]
    d=(b-a)*seam(a)[:,None]
    # Dense internal geometry must not dominate the exterior field.
    coarse=build_grid(a,d,1.57,4)
    field=build_grid(a,d,.96,3)
    inv=build_grid(b,d,1.05,3)
    inv_coarse=build_grid(b,d,1.65,4)
    def deform(x,source=False):
        c,z=(inv_coarse if source else coarse)(x)
        f,density=(inv if source else field)(x)
        # Plate metal keeps a broad support, unlike the more pliant fabric.
        frac=(.18 if source else .89)*ramp(density,.010,.074)
        v=c+(f-c)*frac[:,None]
        norm=seam(x)*ramp(z,.00005,.018)
        return v*norm[:,None]
    delta=deform(P)
    return i,j,delta,deform
def face_normal(p,tr):
    x=p[tr];return np.cross(x[:,1]-x[:,0],x[:,2]-x[:,0])
def unit(n):return n/np.maximum(1e-12,np.linalg.norm(n,axis=1,keepdims=True))
def normal_delta(p,new,tr,n):
    def vertex(x):
        o=np.zeros_like(x);f=face_normal(x,tr)
        for j in range(3):np.add.at(o,tr[:,j],f)
        return unit(o)
    a,b=vertex(p),vertex(new)
    # Transport original split normals by relative surface rotation.
    v=np.cross(a,b);u=np.sum(a*b,axis=1)
    new=unit(n+np.cross(v,n)+np.cross(v,np.cross(v,n))/np.maximum(.1,1+u)[:,None])
    return new-n
def flips(x,y,tr):
    a,b=face_normal(x,tr),face_normal(y,tr)
    norm=np.linalg.norm(a,axis=1)
    maxedge=np.max(np.linalg.norm(x[tr]-x[tr[:,[1,2,0]]],axis=2),axis=1)
    stable=(norm>1e-6)&(norm>maxedge**2*.0001)
    cos=(unit(a)*unit(b)).sum(1)
    return int(((cos<0)&stable).sum()),round(float((cos[stable]).min(initial=1)),4)
def export():
    i,j,displace,deform=movement()
    outf=ROOT/'figure.bin'
    summary={'anchors':len(i),'source':len(Q),'canonical':len(P),'data':[]}
    err=np.linalg.norm((P+displace)[i]-Q[j],axis=1)
    print('UV matches',len(i),'UV target error',np.percentile(err,[50,80,95,99,100]))
    summary['error_u']=np.round(np.percentile(err,[50,95,99,100]),4).tolist()
    with outf.open('wb') as f:
        f.write(h)
        for ix,(kind,tex,v,tr) in enumerate(shapes):
            base=world(rest,v)
            garment=kind>=20
            delta=displace if ix==0 else deform(base,garment) if garment or ix in (1,2,3,4,6,7,8,9) else np.zeros_like(base)
            # Use a persistent bind on both sides. Royal garments are built at the
            # source endpoint, so move in the opposite direction with progress.
            shifted=base-delta if garment else base+delta
            dn=normal_delta(base,shifted,tr,v[:,17:20]) if np.any(delta) else np.zeros_like(base)
            # Slight phase lag down the silhouette. Center at abdomen.
            elev=shifted[:,2] if garment else base[:,2]
            band=(np.clip((elev-77)/36,-1,1)*.055)
            extra=np.column_stack([delta,band,dn])
            data=np.column_stack([v,extra]).astype('<f4')
            assert data.shape==(len(v),30) and np.isfinite(extra).all()
            f.write(struct.pack('<4I',kind,tex,len(v),tr.size)+data.tobytes()+tr.tobytes())
            fail,dot=flips(base,shifted,tr)
            if np.any(delta) and (ix==0 or fail or ix==22):
                print(ix,len(tr),fail,dot,round(np.linalg.norm(delta,axis=1).max(),3))
            summary['data'].append(dict(id=ix,k=kind,vertices=len(v),faces=len(tr),flips=fail,minNormalDot=dot))
    summary['hash']=sha(outf)
    (ROOT/'fit.json').write_text(json.dumps(summary,indent=2),'utf8')
    print('body normals',summary['data'][0])
if __name__=='__main__':export()
