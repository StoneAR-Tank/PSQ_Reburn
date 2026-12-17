"""Re-open the six actual preview endpoints, their BodySlide sources and movie logs."""
from endpoints import *
from release import EXE,OUT,MOVIES
from bodies import bs,recipe
import csv
def parse():
    shift=np.array([0.,rest[5,1,3],0.])
    raw=(ROOT/'figure.bin').read_bytes()
    skeleton=np.frombuffer(raw,'<f4',116*12,offset=12).reshape(116,3,4).astype(float)
    assert raw[:12]==header[:12] and raw[12+116*48:len(header)]==header[12+116*48:]
    assert np.max(abs(np.linalg.det(skeleton[[38,39,*range(67,97)],:,:3])-1))<.0001
    off=len(header);bound={}
    for i,(kind,tex,v,t) in enumerate(old):
        k,j,n,m=struct.unpack_from('<4I',raw,off)
        off+=16
        assert (k,j,n,m)==(kind,tex,len(v),t.size)
        q=np.frombuffer(raw,'<f4',n*54,offset=off).reshape(n,54)
        assert np.isfinite(q).all()
        off+=n*216
        ind=np.frombuffer(raw,'<u2',m,offset=off).reshape(-1,3)
        assert np.array_equal(t,ind) and ind.max()<len(v)
        off+=2*m
        p=world(skeleton,q)
        bound[i]=(np.stack([p]+[p+q[:,x:x+3] for x in (23,30,36,42,48)]),q)
    assert off==len(raw)
    bind=json.loads((ROOT/'bind-audit.json').read_text())
    assert bind['states']==[list(s) for s in states] and bind['mesh']==sha(ROOT/'figure.bin')
    assert max(bind['seams'].values())<.00001
    # Check actual exported geometry, not a fitted chest / waist proxy.
    error=0.;nifs=0;native=[]
    for idx,(profile,weight) in enumerate(states):
        # 14 live projects (including the separate-wing CorsetNoWings) plus
        # the harness-only Corset used to verify the source variant.
        for project in sorted({p for p,n in sourceCarriers.values()}|{'Corset'}):
            nif=path(profile,project,weight)
            rec=json.loads((ROOT/'nifs'/profile/(project+'.json')).read_text('utf-8'))
            assert sha(nif)==rec['meshes'][weight]
            assert sha(recipe/presets[profile])==sha(bs/'SliderPresets'/presets[profile])==rec['preset_hash']
            nifs+=1
            if project!='femalebody':continue
            with NifFile(str(nif)) as src:
                obj=next(s for s in src.shapes if s.name=='Softbody')
                body=verts(obj)+shift
                native.append(body)
                assert np.array_equal(np.asarray(obj.tris),old[0][3])
                err=np.linalg.norm(bound[0][0][idx]-body,axis=1).max()
                error=max(error,float(err))
    assert error<.00002 and nifs==90
    print('verified endpoints',nifs, 'NIFs,',len(sourceCarriers),'mesh streams, max body error=',error)
    # Geometry checks on both weights and the interpolated mid-weight.
    body,bank=bound[0];tri=old[0][3]
    minimum=1e6;displacements={}
    for source in [1,2]:
        for weight in (0,.5,1):
            start=body[source]*weight+body[3+source]*(1-weight)
            end=body[0]*weight+body[3]*(1-weight)
            disp=np.linalg.norm(end-start,axis=1)
            expect=(native[source]-native[0])*weight+(native[3+source]-native[3])*(1-weight)
            np.testing.assert_allclose(start-end,expect,rtol=0,atol=1.e-5)
            assert np.count_nonzero(disp>1)==np.count_nonzero(np.linalg.norm(expect,axis=1)>1)
            assert np.count_nonzero(disp>1)>8800
            displacements[f'{states[source][0]}_{int(weight*100)}']={'median':float(np.median(disp)),'peak':float(disp.max()),'over1u':int((disp>1).sum())}
            for u in np.linspace(0,1,81):
                v=start+(end-start)*u
                a,b,c=v[tri[:,0]],v[tri[:,1]],v[tri[:,2]]
                minimum=min(minimum,float(np.linalg.norm(np.cross(b-a,c-a),axis=1).min()))
    assert minimum>1e-8
    assert np.max(np.abs(bank[:,26]))<=.04201
    # The FK source should never contain keyed digit length changes.
    raw=(PREV/'motion.bin').read_bytes()
    n,j=struct.unpack_from('<II',raw,4);off=12
    assert n==2 and j==116
    for _ in range(10):off+=4+struct.unpack_from('<I',raw,off)[0]*20
    poses={}
    for _ in range(n):
        label=raw[off:off+32].split(b'\0',1)[0].decode('ascii')
        count=struct.unpack_from('<I',raw,off+32)[0];off+=36
        a=np.frombuffer(raw,'<f4',817*count,offset=off).reshape(count,817)[:,5:].reshape(count,116,7)
        off+=817*count*4+3*10*12  # FK checks for 8 bones + 2 sole markers
        assert np.max(np.ptp(a[:,67:97,:3],axis=0))<.0001
        poses[label]=count
    assert off==len(raw) and poses==dict(ritual=187,reverse=76)
    return dict(nifs=nifs,meshes=len(sourceCarriers),vertices=len(body[0]),bodyErrorU=error,channels=displacements,seamErrorU=bind['seams'],poses=poses,minimumDoubleTriangleArea=minimum)
def timelines():
    out={};rows={}
    for key,name,w,h,cam,grid,y7 in MOVIES:
        seq=np.genfromtxt(ROOT/f'render-{key}/frames.csv',delimiter=',',names=True)
        assert seq.shape==(720,) and np.array_equal(seq['i'],np.arange(720))
        assert np.max(abs(seq['t']+.6-np.arange(720)/60))<1e-6
        assert np.isfinite(seq.view('<f8')).all()
        live=grid<4
        a=seq['body'];b=seq['height']
        # --film records column 1. In the split movie this is intentionally
        # the height-only control; all columns are exercised in --test.
        assert a.min()==a[0]==a[-1]==0 and a.max()==(0 if grid==3 else 1)
        assert b.min()==b[0]==b[-1]==1 and abs(b.max()-(1.08 if live else 1.))<1e-5
        assert np.all(np.diff(a[:361])>=-1.e-6) and np.all(np.diff(a[360:])<=1.e-6)
        assert np.all(np.diff(b[:361])>=-1.e-6) and np.all(np.diff(b[360:])<=1.e-6)
        if not live:
            assert abs(a[180]-.5)<1.e-6 and abs(a[540]-.5)<1.e-6
            assert np.max(abs(a[1:]-a[:0:-1]))<1.e-5
            assert max(np.ptp(seq[col]) for col in ['x','y','z','lhand','rhand','zoom','alt'])<1e-5
            if cam!=0:assert np.ptp(seq['az'])<1.e-5
        else:assert np.max(seq['k'])>1000
        amax=float(np.max(abs(np.diff(a))))
        bmax=float(np.max(abs(np.diff(b))))
        assert amax<.022 and bmax<.0016
        rows[key]=seq
        out[key]=dict(frames=len(seq),maxBodyStep=amax,maxHeightStep=bmax)
    for key in ['orbit','seven']:
        assert np.array_equal(rows[key]['body'],rows['proof']['body'])
    for col in ['t','x','y','z','lhand','rhand','height','clock']:
        assert np.array_equal(rows['live'][col],rows['split'][col])
    return out
if __name__=='__main__':
    results={'model':parse()}
    if '--mesh' not in sys.argv:
        results['motion']=timelines()
        results['pixels']=json.loads((ROOT/'silhouettes.json').read_text())
        results['viewer']=sha(EXE)
        results['video']={a[1]:sha(OUT/a[1]) for a in MOVIES}
        (ROOT/'verified.json').write_text(json.dumps(results,indent=2),'utf-8')
        print('timelines OK',results['motion'])
    print('PASS')
