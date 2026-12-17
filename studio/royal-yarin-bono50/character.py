"""3BA bodies and outfit models built within the demonstration directory."""
from inputs import *
from bodies import presets
ADDON=Path.home()/'AppData/Roaming/Blender Foundation/Blender/5.2/scripts/addons/io_scene_nifly'
sys.path.insert(0,str(ADDON));sys.path.insert(0,str(ADDON/'tri'))
from pyn.pynifly import NifFile
from tripfile import TripFile
PREV=ROOT.parent/'rose-morph-local50'
header,rest,old=load_character(PREV/'character.bin')
names=json.loads((PREV/'bones.json').read_text('utf8'))
projects=json.loads((ROOT/'projects.json').read_text('utf8'))
def path(key,name,weight=1):
    return ROOT/'nifs'/key/(projects[name]['output']+f'_{weight}.nif')
def mat(buf):
    m=np.eye(4);m[:3,:3]=np.asarray([list(r) for r in buf.rotation])*buf.scale;m[:3,3]=buf.translation[:];return m
def xform(s):
    return np.linalg.inv(mat(s.global_to_skin))
def verts(s):
    m=xform(s)
    return np.asarray(s.verts)@m[:3,:3].T+m[:3,3]
def summarize(key,name,weight=1):
    with NifFile(str(path(key,name,weight))) as nif:
        for s in nif.shapes:
            if not s.textures.get('Diffuse') and 'softbody' not in s.name.lower():continue
            v=verts(s)
            if not len(v):continue
            print(f'{key} {name} {s.name} {len(v)} {len(s.tris)}',Path(s.textures.get('Diffuse','')).name,v.min(0).round(1),v.max(0).round(1))
if __name__=='__main__':
    for key in presets:
        for w in (0,1):summarize(key,'femalebody',w)
    for name in sys.argv[1:]:
        if path('yarin8',name).exists():summarize('yarin8',name)
