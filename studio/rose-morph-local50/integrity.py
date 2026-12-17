"""Independent numeric checks on the exact offline render inputs, not the game."""
from inputs import *
import csv,wave
from release import MOVIES
from fit import P,unit,face_normal
def load_meshes():
    a=(ROOT/'figure.bin').read_bytes()
    h,r,s=load_character()
    assert a[:len(h)]==h
    off=len(h)
    for i,(k,tex,v,f) in enumerate(s):
        typ,idx,n,nf=struct.unpack_from('<4I',a,off)
        assert (k,tex,len(v),f.size)==(typ,idx,n,nf)
        off+=16
        data=np.frombuffer(a,'<f4',n*30,off).reshape(n,30)
        off+=n*120
        assert v.tobytes()==data[:,:23].tobytes()
        assert f.tobytes()==a[off:off+2*nf]
        off+=2*nf
        assert np.isfinite(data[:,23:]).all()
        yield i,k,world(r,v),f,data[:,23:26].astype(float),data[:,26].astype(float)
    assert off==len(a)
def step(x):
    p=np.minimum(x,1-x)
    f=p*p*p*(10-15*p+6*p*p)
    return np.where(x<=.5,f,1-f)
def raw(t):
    return np.where(t<7.4,np.clip((t-.88)/2.22,0,1),1-np.clip((t-7.4-.82)/1.14,0,1))
def check_orientation():
    # At each time the progress scales linearly with the chosen strength:
    # the signed projected triangle area is a quadratic in that strength.
    # Check both endpoints and any internal minimizer instead of sampling strength.
    t0=np.arange(721)/60-.60
    phases=np.unique(np.r_[np.linspace(0.,1.,73),raw(t0)])
    affected=total=worst=0
    refmin=1.
    seams=[]
    for mesh,kind,pos,idx,d,delay in load_meshes():
        if not np.any(d):continue
        if kind>=20:d=-d
        affected+=1
        a,b,c=(pos[i] for i in idx.T)
        ab=b-a;ac=c-a
        ref=np.cross(ab,ac)
        sq=np.sum(ref*ref,axis=1)
        ok=(sq>1.e-12)&(np.sqrt(sq)>np.maximum((ab*ab).sum(1),(ac*ac).sum(1))*1e-4)
        tri=idx[ok];ab=ab[ok];ac=ac[ok]
        w=ref[ok]/sq[ok,None];total+=len(tri)
        def edges(a):return a[tri[:,1]]-a[tri[:,0]],a[tri[:,2]]-a[tri[:,0]]
        for inv in (False,True):
            direct=inv if kind<20 else not inv
            base=pos if direct else pos+d
            A,B=edges(base);sgn=1 if direct else -1
            def dot(r,s):return np.einsum("ij,ij->i",np.cross(r,s),w)
            baseArea=dot(A,B)
            for p in phases:
                delta=sgn*d*step(p+delay*p*(1-p)*4)[:,None]
                x,y=edges(delta)
                l=dot(x,B)+dot(A,y);q=dot(x,y)
                m=np.minimum(baseArea,baseArea+l+q)
                inside=(q>0)&(l<0)&(l>-2*q)
                m[inside]=np.minimum(m[inside],baseArea[inside]-l[inside]**2/(4*q[inside]))
                worst=max(worst,int((m<=0).sum()))
                refmin=min(refmin,float(m.min()))
            if mesh==0:
                assert not np.any(d[(pos[:,2]>112.7)|(pos[:,2]<12.5)|(abs(pos[:,0])>27)])
        print(mesh,round(refmin,5),worst,flush=True)
    return {'phaseSamples':len(phases),'affectedDraws':affected,'nondegenerateFaces':total,
            'orientations':2,'minimumAreaRatio':round(refmin,7),'worstFlipsInOneSample':worst}
def load_times():
    test={}
    first=None
    for key,_,w,h,view,count,expand in MOVIES:
        path=ROOT/('render-'+key)
        data=np.genfromtxt(path/'frames.csv',delimiter=',',names=True)
        if first is not None:
            for name in ['t','x','y','z','lhand','rhand','body','height','jumpbody','jumpheight','clock']:
                assert np.array_equal(first[name],data[name]),name
        else:first=data
        assert len(data)==720 and abs(data['t']-(np.arange(720)/60-.6)).max()<.000002
        if count in (2,3):
            assert all(np.ptp(data[n])==0 for n in ['alt','az','zoom'])
        assert np.all(np.isfinite(data.view(np.float64)))
        assert np.max(abs(data['body']-step(raw(data['t']))))<.000003
        t=data['t']
        expected=1+.08*step(np.where(t<7.4,np.clip((t-.70)/3.24,0,1),1-np.clip((t-7.4-.39)/1.61,0,1)))
        assert np.max(abs(data['height']-expected))<.000002
        for a,b,k in [(0,480,'enter'),(480,720,'exit')]:
            x,y=(data[f][a:b] for f in ('body','height'))
            assert np.all(np.diff(x)*(1 if k=='enter' else -1)>=-1e-6)
            assert np.all(np.diff(y)*(1 if k=='enter' else -1)>=-1e-6)
            test[k]={'maxBodyStep_percent':round(float(np.max(abs(np.diff(x)))*100),4),
                     'maxHeightStep_percent':round(float(np.max(abs(np.diff(y)))*100),4),
                     'firstHeight':float(y[0]),'lastHeight':float(y[-1]),'firstShape':float(x[0]),'lastShape':float(x[-1])}
        assert len(np.where(abs(np.diff(data['jumpbody']))>.5)[0])==2
    return test
def motions():
    sys.path.insert(0,str(STUDIO/'tools/ritual-v1'))
    import skeleton_io as rig
    p=RELEASE/'ritual/meshes/actors/character/animations/PSQHenshinAnim'
    src=p/'PSQHenshinchu.hkx';dst=p/'PSQDisHenshinchu.HkX'
    u=rig.load(src)[1];v=rig.load(dst)[1]
    assert (len(u),len(v))==(187,76)
    pos=ang=0.
    for a,b in ((u[-1],v[0]),(u[0],v[-1])):
        ang=max(ang,float(rig.ang(a[:,3:],b[:,3:]).max()))
        pos=max(pos,float(np.linalg.norm(rig.fk(a)[:,:3]-rig.fk(b)[:,:3],axis=1).max()))
    assert pos<.0001 and ang<.001
    return dict(enter=sha(src),exit=sha(dst),maxJoinU=pos,maxJoinDegrees=ang)
if __name__=='__main__':
    orient=check_orientation()
    print(orient)
    report={'scope':'local preview only','orientation':orient,'controls':(ROOT/'standalone-check/result/smoke.txt').read_text().splitlines(),'timing':load_times(),'hkx':motions()}
    (ROOT/'numerics.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),'utf8')
    assert orient['worstFlipsInOneSample']==0
    print(json.dumps(report['timing']))
