"""Pack six actual shape endpoints, with the BONOBODY/100 bind as common origin.
NIF playback placement is a single constant translation for ALL presets.
No envelope magnification or projection between independent body topologies.
"""
from endpoints import *
D=np.load(ROOT/'endpoints.npz')
shift=np.array([0.,rest[5,1,3],0.])
pos={i:D['p'+str(i)].astype('f8')+shift for i in sourceCarriers}
def fit_hands():
    # NIF uses a scaled hand where the animation bank uses rigid matrices.
    # Bake the actual skeleton scale once into the joint origins AND the mesh.
    # Keep the unmodified GT body endpoints, including its wrist seam.
    kin=rest.copy()
    parents=np.frombuffer(header,'<i4',116,offset=12+116*48)
    scale=np.cbrt(np.linalg.det(rest[38,:,:3]))
    assert .8<scale<1
    with NifFile(str(path("yarin8","Sleeves",1))) as n:
        skin=next(s for s in n.shapes if s.name=="Hands")
        for k in [38,39,*range(67,97)]:
            bind=xform(skin)@np.linalg.inv(mat(skin.get_shape_skin_to_bone(names[k])))
            h=k if k<40 else int(parents[k] if parents[k]<40 else (38 if k<82 else 39))
            pivot=rest[h,:,3]
            kin[k,:,:3]=bind[:3,:3]/np.cbrt(np.linalg.det(bind[:3,:3]))
            kin[k,:,3]=pivot+(bind[:3,3]+shift-pivot)*scale
            assert np.linalg.norm(kin[k,:,:3].T@kin[k,:,:3]-np.eye(3))<1.e-4
    for i in (6,7,8,9,10,23,27,28,34,36,37):
        q=pos[i];anchor=q[1]
        v=old[i][2]
        j=joint(v);w=v[:,:16].reshape(-1,4,4)[:,:,3]
        amount=(w*np.isin(j,[38,39,*range(67,97)])).sum(1)
        pivot=rest[np.where(anchor[:,0]<0,38,39),:,3]
        f=np.clip((76.5-anchor[:,2])/4.0,0.,1.)
        q+=(q-pivot)*(f*f*(3.-2.*f)*amount*(scale-1.))[:,None]
    return kin
def normals(p,t):
    # Generate preview normals from the exported surfaces (GT skin's normal
    # streams are zero, the game recomputes them). Merge split UV normals.
    q=p[t]
    fn=np.cross(q[:,1]-q[:,0],q[:,2]-q[:,0])
    out=np.zeros_like(p)
    for j in range(3):np.add.at(out,t[:,j],fn)
    # A UV seam has a second index, not a second tangent plane. Do not weld
    # positions on nearby surfaces (fingers / folds) across separate shells.
    _,ix=np.unique(p.round(5),axis=0,return_inverse=True)
    ix=ix.ravel()
    acc=np.zeros_like(out)
    np.add.at(acc,ix,out)
    return unit(acc[ix])
def decompose(v,p):
    js=joint(v)
    delta=p-world(rest,v)
    b=v[:,:16].reshape(-1,4,4)
    w=b[:,:,3].copy().astype('f8')
    w/=w.sum(1)[:,None]
    inv=np.linalg.inv(rest[:,:,:3])[js]
    # Preserve residual local bind offsets, especially on independent finger
    # phalanges. Only transport the common-space delta into each influence.
    b[:,:,:3]+=np.einsum('nkij,nj->nki',inv,delta)*w[:,:,None]
    hand=(np.isin(js,[38,39,*range(67,97)])&(w>0.)).any(1)
    if hand.any():
        local=p[hand,None]-rest[js[hand],:,3]
        b[hand,:,:3]=np.einsum('nkij,nkj->nki',inv[hand],local)*w[hand,:,None]
def nearest(a,b):
    d=np.linalg.norm(a[:,None]-b[None],axis=2)
    return d.argmin(1),d.min(1)
def weld():
    base=world(rest,old[0][2])
    seams={}
    for i in (16,10,18,5):
        q=world(rest,old[i][2])
        a=np.where((base[:,2]>108) if i==16 else ((base[:,2]<84)&(abs(base[:,0])>23)) if i==10 else base[:,2]<15)[0]
        b=np.where((q[:,2]<116) if i==16 else q[:,2]>75 if i==10 else q[:,2]>10)[0]
        k,err=nearest(q[b],base[a])
        match=err<(.4 if i==18 else .01)
        u=b[match];j=a[k[match]]
        assert len(u)==(25 if i==16 else 42)
        seams[i]=np.array([u,j])
        pts=pos.get(i,np.broadcast_to(q+shift*(i==18),(6,*q.shape)).copy())
        for h in range(6):
            diff=pos[0][h,j]-pts[h,u]
            if i in (16,18):
                side=np.where((q[:,2]<118) if i==16 else q[:,2]>8)[0]
                d=np.linalg.norm(q[side,None]-q[None,u],axis=2)
                wt=np.exp(-(d/1.63)**2)
                lim=np.clip(1-d.min(axis=1)/3.9,0.,1.)
                pts[h,side]+=((wt@diff)/np.maximum(1.e-8,wt.sum(1)[:,None]))*(lim**2*(3-2*lim))[:,None]
            pts[h,u]=pos[0][h,j]
        pos[i]=pts
    return seams
def surface(i,v,tr):
    if i not in pos:
        return np.column_stack([v,np.zeros((len(v),31))]).astype('<f4')
    pts=pos[i]
    decompose(v,pts[0])
    n=np.stack([normals(p,tr) for p in pts]) if i in (0,10,16,5,18) else D['n'+str(i)].astype('f8')
    if i==16:
        # Keep the original poly-shaded face normals, adjust only the nape.
        n[:,pts[0,:,2]>117]=v[pts[0,:,2]>117,17:20]
    v[:,17:20]=n[0]
    v[:,22]=pts[0,:,2]
    # Identical delay at all welded interfaces. Pose comparison has no delay.
    band=np.clip((pts[0,:,2]-77)/36,-1,1)*.042
    out=[v]
    for q in range(1,6):
        out.append(pts[q]-pts[0])
        if q==1:out.append(band)
        out.append(n[q]-n[0])
    return np.column_stack(out).astype('<f4')
def bake():
    kin=fit_hands()
    seams=weld()
    rest[:]=kin
    f=ROOT/'figure.bin'
    check=[];baked={}
    with f.open('wb') as stream:
        stream.write(header[:12]+rest.astype("<f4").tobytes()+header[12+116*48:])
        for i,(code,tex,vs,tr) in enumerate(old):
            v=vs.copy()
            if i in seams:
                u,j=seams[i]
                v[u,:17]=old[0][2][j,:17]
            data=surface(i,v,tr)
            assert data.shape==(len(v),54) and np.isfinite(data).all()
            stream.write(struct.pack('<4I',code,tex,len(v),tr.size)+data.tobytes()+tr.tobytes())
            if i not in pos:continue
            p=world(rest,data)
            lod=np.stack([p]+[p+data[:,a:a+3] for a in [23,30,36,42,48]])
            err=np.max(np.linalg.norm(lod-pos[i],axis=2))
            assert err<.00008,(i,err)
            baked[i]=lod
            check.append(dict(id=i,count=len(v),errU=float(err)))
    e={}
    for i,(u,j) in seams.items():
        e[i]=float(np.max(np.linalg.norm(baked[i][:,u]-baked[0][:,j],axis=2)))
        assert e[i]<.0001
    metrics=dict(states=states,shift=shift.tolist(),bind=check,seams=e,vertices=len(baked[0][0]),
        mesh=sha(f),measurements={})
    for w,off in [(0,3),(100,0)]:
        p=pos[0][off]
        for y in [1,2]:
            q=pos[0][off+y]
            samples=np.linalg.norm(q-p,axis=1)
            metrics['measurements'][f'{states[off+y][0]}-{w}']=dict(maxDisplacement=float(samples.max()),
                over1u=int((samples>1).sum()),p50=float(np.median(samples)),p95=float(np.percentile(samples,95)))
    (ROOT/'bind-audit.json').write_text(json.dumps(metrics,indent=2),'utf8')
    print('max bind error',max(a['errU'] for a in check),'seam max',max(e.values()),'packed bytes',f.stat().st_size)
    print(metrics['measurements'])
if __name__=='__main__':bake()
