from PIL import Image
from pathlib import Path
d=Path('MO2_ROOT/mods/PSQ Reburn v0.51 - SexLab/textures/PSQ/overlays')
for k,f in enumerate(['RankTattoos/Rank08','body_0','hand_0','feet_0','face_0']):
 a=Image.open(d/(f+'.dds')).getchannel('A')
 c=Image.new('RGBA',a.size,'white');c.putalpha(a);c.save(f'ink{k}.png')
