from rig51 import np
from PIL import Image
from pathlib import Path
s=Path('studio.hlsl').read_text()
assert 'float4(inkFrame.rgb,visible*saturate(mask*1.76))' in s
for frame in (5910,6330):
 a=np.array(Image.open('unified/%s.png'%frame).convert('RGB')).astype(int)
 colors=[]
 for x,y,w,h in [(447,255,16,10),(388,212,26,16),(512,212,26,16),(443,342,32,29)] if frame==5910 else [(447,285,14,9),(380,224,12,20),(501,224,12,20),(439,369,37,35)]:
  b=a[y-h:y+h,x-w:x+w].reshape(-1,3)
  bright=b[(b[:,0]>235)&(b[:,2]>72)&(b[:,2]>b[:,1]+25)]
  assert len(bright)>3
  colors.append(np.median(bright,0).astype(int).tolist())
 print(frame,colors)
 assert np.ptp(colors,axis=0).max() < 30

