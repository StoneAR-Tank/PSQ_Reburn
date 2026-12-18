from pathlib import Path
from PIL import Image
import struct,sys,zipfile,hashlib,json
w=Path(__file__).resolve().parent
sys.path[:0]=[str(w.parent/'psq-panel-resolutions/layout'),str(w.parent/'psq-panel48')]
from build import BASE,ff,pack,records,tag,unpack
from build_movie import bitmap_symbol
base=BASE/'test/aux.swf'
src=w/'as/scripts/frame_1/DoAction.as';src.parent.mkdir(parents=True,exist_ok=True)
src.write_text((w/'overlay.as').read_text('utf-8-sig'),'utf8')
ff('-importScript',base,w/'overlay.swf',w/'as')
action,=[v for _,k,v in records(unpack((w/'overlay.swf').read_bytes())) if k==12]
assert b'psqSpellGem' in action
im=Image.open(w/'spell-atlas-pink.png').convert('RGBA')
images={}
for i,key in enumerate(('fire','frost','shock','illusion','alteration','restoration','right','locked','known')):
 x=i%3;y=i//3
 cell=im.crop((round(im.width*x/3),(0,415,829)[y],round(im.width*(x+1)/3),(415,829,im.height)[y]))
 box=cell.getchannel('A').point(lambda v:255 if v>85 else 0).getbbox()
 cell=cell.crop(box);cell.thumbnail((156,156),Image.Resampling.LANCZOS)
 tile=Image.new('RGBA',(160,160));tile.paste(cell,((160-cell.width)//2,(160-cell.height)//2));images[key]=tile
defs={2,6,7,10,11,14,20,21,22,32,33,34,35,36,37,39,46,48,60,75,83,84,87,90,91}
def apply(data):
 raw=unpack(data)
 tags=list(records(raw));ident=1+max(int.from_bytes(v[:2],'little') for _,k,v in tags if k in defs)
 bits=[];exports=[]
 for n,tile in images.items():
  bits.append(bitmap_symbol(ident,tile));exports.append(struct.pack('<H',ident+2)+f'psqSpellGem{n}'.encode()+b'\0');ident+=3
 insert=next(o for o,k,v in tags if k in (12,1))
 frame,=[o for o,k,v in tags if k==1]
 return pack(data[3],raw[:insert]+b''.join(bits)+tag(56,struct.pack('<H',len(exports))+b''.join(exports))+raw[insert:frame]+tag(12,action)+raw[frame:])
live=Path('MO2_ROOT/mods/PSQ Reburn v0.4 - FOMOD 测试')
rel='interface/psqgrowthoverview.swf';before=(live/rel).read_bytes()
previous=w.parent/'growth-art040/variants'
sources=list(previous.rglob('*.swf'))
assert len(sources)==16
for original in sources:
 output=apply(original.read_bytes())
 p=w/'variants'/original.relative_to(previous);p.parent.mkdir(parents=True,exist_ok=True);p.write_bytes(output)
assert before in ((w.parent/'growth-art040/stage'/rel).read_bytes(),(w/'stage'/rel).read_bytes())
data=apply((w.parent/'growth-art040/stage'/rel).read_bytes());p=w/'stage'/rel;p.parent.mkdir(parents=True,exist_ok=True);p.write_bytes(data)
sha=lambda b:hashlib.sha256(b).hexdigest()
mf='PACKAGE-MANIFEST.json';old=(live/mf).read_bytes();m=json.loads(old);key=next(k for k in m if k.lower()==rel);m[key]=sha(data)
(w/'stage'/mf).write_text(json.dumps(m,ensure_ascii=False,indent=2)+'\n','utf8')
(w/'install.json').write_text(json.dumps({rel:sha(before),mf:sha(old)}),'utf8')
raw=unpack(data);frame,=[o for o,k,v in records(raw) if k==1];aux,=[v for _,k,v in records(unpack(base.read_bytes())) if k==12]
(w/'fixture.swf').write_bytes(pack(data[3],raw[:frame]+tag(12,aux)+raw[frame:]))
print('Built active panel and all 16 language/size variants')


