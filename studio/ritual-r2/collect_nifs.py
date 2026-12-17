"""Read-only input catalogue. The Blender worker never writes to a mod directory."""
from pathlib import Path
import addon_utils,json,hashlib,struct,re,sys
addon_utils.enable('io_scene_nifly',default_set=False)
from io_scene_nifly.pyn.pynifly import NifFile
home=Path(__file__).resolve().parent
qa=home/'validation'
def check_art():
    """Read the actual shipped NIF, including drawable data. Do not import a scene or alter any mesh."""
    path=home/'Data/meshes/PSQ/FX/Coronation/Rosette.nif'
    recipe=json.loads((qa/'mesh.json').read_text('utf8'))
    sig=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    assert recipe['sha256']==sig(path)
    expected=['RC'+r['shape'] for r in recipe['shapes']]
    assert len(set(expected))==len(expected)==105
    assert expected==re.findall(r'"([^"]+)"',(home/'source/RosetteNodes.inl').read_text('utf8'))
    vertices=faces=0
    with NifFile(str(path)) as nif:
        lookup={sh.name:sh for sh in nif.shapes}
        assert set(lookup)==set(expected) and len(nif.shapes)==len(expected)
        for i,row in enumerate(recipe['shapes']):
            sh=lookup[expected[i]]
            assert sh.textures['Diffuse']==recipe['texture']
            assert not sh.flags&1 and sh.alpha_property.properties.flags==13 and not sh.shader.controller
            xyz=sh.verts;uv=sh.uvs;tris=sh.tris
            assert len(xyz)==len(uv)==row['verts'] and len(tris)==row['tris'] and row['index']==i
            assert all(0<=n<len(xyz) for tri in tris for n in tri)
            assert all(abs(x)<220 for p in xyz for x in p)
            assert all(0<=x<=1 for p in uv for x in p)
            vertices+=len(xyz);faces+=len(tris)
    textures={}
    for name in ('Vellum','Porcelain','Afterglow'):
        p=home/'Data/textures/PSQ/Coronation'/(name+'.dds')
        b=p.read_bytes()
        assert b[:4]==b'DDS ' and len(b)>128
        head,h,w=struct.unpack_from('<I4xII',b,4)
        assert head==124 and 0<w<=8192 and 0<h<=8192 and w&(w-1)==0 and h&(h-1)==0
        textures[name]=dict(width=w,height=h,sha256=sig(p))
    artifact=dict(sha256=sig(path),shapes=len(expected),vertices=vertices,triangles=faces,invalidIndices=0,invalidUVs=0,textures=textures)
    (qa/'mesh-readback.json').write_text(json.dumps(artifact,indent=2)+'\n',encoding='utf8')
    print('Verified Rosette.nif:',len(expected),'shapes',faces,'triangles and all three DDS textures')
check_art()
if '--art-only' in sys.argv:
    sys.exit(0)
base=Path('MO2_ROOT')
psq=base/'mods/PSQ Reburn v0.48 - SexLab/meshes'
royal=base/'overwrite/meshes/armor/Aokili/ShatteredRoyalArmor'
rows=[]
def inspect(family,path,rel):
    with NifFile(str(path)) as nif:
        for shape in nif.shapes:
            diffuse=shape.textures.get('Diffuse','') or ''
            name=shape.name
            kind=str(getattr(getattr(shape.shader,'properties',None),'Shader_Type',''))
            rows.append([family,rel,name,diffuse,kind])
for family,root in [('PSQ',psq),('Royal',royal)]:
    files=sorted(p for p in root.rglob('*.nif') if family=='Royal' or
        p.relative_to(root).parts[0].lower()!='psq' or p.relative_to(root).parts[1].lower() in
        {'externaloutfits','bodies','ube','succubusbody','humanbody','weilongcrowns'})
    assert files,(family,root)
    for path in files:
        inspect(family,path,path.relative_to(root).as_posix())
for row in json.loads((home/'validation/providers.json').read_text('utf8')):
    inspect("Providers",Path(row["file"]),row["rel"])
assert not any('\t' in s or '\n' in s for row in rows for s in row)
(home/'validation/shapes.tsv').write_text(''.join('\t'.join(row)+'\n' for row in rows),'utf8')
print(len(rows),'shapes')
