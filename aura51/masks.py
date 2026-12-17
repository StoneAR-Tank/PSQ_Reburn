# Generate alpha-only UV coverage for the interval before SKEE attaches overlays.
from pathlib import Path
from PIL import Image,ImageChops,ImageDraw
base=Path('../inputs/overlays')
out=Path('Data/textures/PSQ/Aura51')
out.mkdir(exist_ok=True,parents=True)
def mask(p):
 return Image.open(p).getchannel('A').resize((1024,1024),Image.Resampling.LANCZOS)
def save(name,m):
 dst=Image.new('RGBA',m.size,'white')
 dst.putalpha(m)
 p=out/(name+'.dds')
 dst.save(p,pixel_format='DXT5')
 lo,hi=Image.open(p).getchannel('A').getextrema();assert lo==0 and hi>15,(p,lo,hi)
body=mask(base/'body_0.dds')
arms=body.copy()
d=ImageDraw.Draw(arms)
d.rectangle((450,0,574,1024),fill=0);d.rectangle((0,645,1024,1024),fill=0)
save('Arms',arms)
for folder in ['RankTattoos','LewdMarks']:
 for p in (base/folder).glob('*.dds'):
  m=mask(p)
  for suffix,b in [('Arms',arms),('All',body)]:save(p.stem+suffix,ImageChops.lighter(m,b))
print(len(list(out.glob('*.dds'))))

# Keep authored UV proportions for head, hands and UBE; brightness comes from the transient shader.
for p in base.rglob('*.dds'):
 if p.stem not in ['body_0','hand_0','feet_0','face_0'] and not p.stem.startswith(('3BA_LM_','Rank')):continue
 alpha=Image.open(p).getchannel('A')
 size=(1024,round(1024*alpha.height/alpha.width))
 save(('U_' if 'UBE' in p.parts else 'N_')+p.stem,alpha.resize(size,Image.Resampling.LANCZOS))
print(len(list(out.glob('*.dds'))))
