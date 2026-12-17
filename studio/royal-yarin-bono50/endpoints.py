"""Decode real BodySlide outputs with the same triangle order, before skinning."""
from character import *
from bodies import roy,hel,recipe,bs
from collections import defaultdict
sourceCarriers={0:('femalebody','Softbody'),1:('CorsetNoWings','Corset')}
for i,n in enumerate(('Stocking','Lace','Boots','Feet'),2):sourceCarriers[i]=('StockingsandHeels',n)
for i,n in enumerate(('Stocking','Lace','Glow','Gauntlets','Hands'),6):sourceCarriers[i]=('Sleeves',n)
for i,(p,n) in enumerate([
    ('Cuirass','Chains_32'),('Cuirass','Cuirass_32'),('Cuirass','Sleeves_32'),
    ('Cuisses','Cuisses_Left_54'),('Cuisses','Cuisses_Right_54'),('Ellbowguard','Ellbowguard_59'),
    ('Gauntlets','Gauntlets_33'),('Gauntlets','Gauntlets_Chain_33'),('Gorget','Gorget_45'),
    ('Greaves','Greaves_37_1'),('Greaves','Greaves_37_2'),('Sabatons','Sabatons_37'),
    ('Pauldrons','Pauldron_57'),('Vambraces','Vambraces_Left_58'),('Vambraces','Vambraces_Right_58'),
    ('Wristguard','Wristguard_Left_34'),('Wristguard','Wristguard_Right_34')],21):sourceCarriers[i]=(p,n)
states=[(p,w) for w in (1,0) for p in ('bono','yarin8','yarin7')]
def unit(x):return x/np.maximum(1e-11,np.linalg.norm(x,axis=-1,keepdims=True))
def collect():
    arrays=defaultdict(list);report={}
    for k,w in states:
        desc={}
        for name in dict.fromkeys(p for p,n in sourceCarriers.values()):
            rec=json.loads((ROOT/'nifs'/k/(name+'.json')).read_text('utf8'))
            f=path(k,name,w)
            assert sha(f)==rec['meshes'][w] and rec['preset_hash']==sha(bs/'SliderPresets'/presets[k])==sha(recipe/presets[k])
            with NifFile(str(f)) as n:
                matches={a.name:a for a in n.shapes}
                for i,(p,shape) in sourceCarriers.items():
                    if name!=p:continue
                    s=matches[shape]
                    xy=np.array(s.uvs);v=verts(s);t=np.array(s.tris)
                    k0,tex,v0,t0=old[i]
                    assert len(v0)==len(v) and t.shape==t0.shape,(i,len(v),len(v0),t.shape,t0.shape)
                    assert np.array_equal(t,t0),('index',i,shape)
                    assert np.isfinite(v).all()
                    assert np.mean(abs(xy-v0[:,20:22]))<.01,('uv',i,shape)
                    nr=unit(np.asarray(s.normals)@xform(s)[:3,:3].T) if len(s.normals) else v0[:,17:20]
                    assert nr.shape==v.shape
                    arrays[f'p{i}'].append(v.astype('f4'));arrays[f'n{i}'].append(nr.astype('f4'))
                    desc[i]=[p,shape,len(v),len(t),round(float(np.mean(np.abs(xy-v0[:,20:22]))),6)]
        print(k,w,'direct shapes',len(desc),'verts',sum(x[2] for x in desc.values()),flush=True)
        report[k+str(w)]=dict(name=rec['preset'],source=presets[k],hash=rec['preset_hash'],shapes=desc)
    assert all(len(s)==6 for s in arrays.values())
    np.savez(ROOT/'endpoints.npz',**arrays)
    (ROOT/'carrier-map.json').write_text(json.dumps(report,indent=2),'utf8')
if __name__=='__main__':collect()
