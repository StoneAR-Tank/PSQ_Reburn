"""Read the locally supplied clothes only. No player, skin or body geometry.
This pass only writes a renderer cache and never modifies a NIF."""
import sys,addon_utils,json,numpy as np
from pathlib import Path
root=Path(__file__).resolve().parent
cache=root/'validation/review'
source=json.loads((cache/'input.json').read_text(encoding='utf8'))
addon_utils.enable('io_scene_nifly',default_set=False)
from io_scene_nifly.pyn.pynifly import NifFile
names=source['bones'];bones={v.lower():i for i,v in enumerate(names)}
def mat(buf):
    m=np.eye(4)
    m[:3,:3]=np.asarray([list(r) for r in buf.rotation])*buf.scale
    m[:3,3]=buf.translation[:]
    return m
def node(nif,name,group):
    direct=bones.get(name.lower())
    if direct is not None:return direct
    if 'thigh' in name.lower():return 6 if 'NPC L' in name else 9
    if 'rearcalf' in name.lower():return 7 if 'NPC L' in name else 10
    if 'breast' in name.lower():return bones['npc spine2 [spn2]']
    if 'tail' in name.lower():return 5
    n=nif.nodes.get(name)
    for i in range(36):
        if not n:break
        if n.name.lower() in bones and bones[n.name.lower()]>=4:return bones[n.name.lower()]
        n=n.parent
    return [bones['npc head [head]'],26,26,26,5,5][group]
report=[]
with (cache/'vertices.bin').open('wb') as binary:
 for rec in source['models']:
    with NifFile(rec['path']) as nif:
        for s in nif.shapes:
            ix=rec['pieces'].get(s.name)
            if ix is None:continue
            grp,original,fx=ix
            vertices=np.asarray(s.verts);n=len(vertices)
            vs=np.zeros((n,16),'<f4')
            v=vertices
            if fx<0:
                assert s.name in source['allowed']
                if s.global_to_skin is not None:
                    v=(np.c_[v,np.ones(n)]@np.linalg.inv(mat(s.global_to_skin)).T)[:,:3]
                else:
                    v=(np.c_[v,np.ones(n)]@mat(s.transform).T)[:,:3]
                weights=np.zeros((n,len(names)))
                for name,pairs in s.bone_weights.items():
                    if not pairs:continue
                    ids,w=zip(*pairs)
                    weights[np.array(ids),node(nif,name,grp)]+=w
                ids=weights.argsort(axis=1)[:,-4:].copy()[:,::-1]
                w=np.take_along_axis(weights,ids,axis=1)
                bad=w.sum(axis=1)<1.e-4
                if bad.any():
                    ids[bad,0]=node(nif,'',grp);w[bad,0]=1
                w/=w.sum(1)[:,None]
                vs[:,8:12]=ids;vs[:,12:16]=w
            tri=np.asarray(s.tris,dtype='<u4')
            vs[:,:3]=v
            t=v[tri]
            norm=np.cross(t[:,1]-t[:,0],t[:,2]-t[:,0])
            normals=np.zeros_like(v)
            for j in range(3):np.add.at(normals,tri[:,j],norm)
            vs[:,3:6]=normals/np.maximum(np.linalg.norm(normals,axis=1,keepdims=True),1.e-6)
            vs[:,6:8]=s.uvs
            assert np.isfinite(vs).all() and tri.max()<n
            diffuse=s.textures.get('Diffuse','').replace('\\','/').lower()
            tex=source['textures'].get(diffuse,'')
            if fx>=0:tex=source['art']
            colorAlpha=s.shader.properties.Alpha if fx<0 else 1.
            high=v.max(0);low=v.min(0)
            cut=bool(s.alpha_property and fx<0)
            report.append(dict(shape=s.name,group=grp,old=original,fx=fx,texture=tex,alpha=colorAlpha,cut=cut,
              vertexCount=n,indices=tri.size,offset=binary.tell(),min=low.tolist(),max=high.tolist()))
            binary.write(vs.tobytes());binary.write(tri.tobytes())
assert len(report)==len(source['allowed'])+105
assert all(r['texture'] for r in report)
(cache/'geometry.json').write_text(json.dumps(report,ensure_ascii=False,indent=1),'utf8')
print('Rebuilt isolated playback geometry',len(report),'shapes')
