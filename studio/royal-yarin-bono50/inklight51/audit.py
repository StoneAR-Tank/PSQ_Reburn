from rig51 import np
import subprocess as sp,os
from PIL import Image
def shots(food,mask):
 folder=f'a{food}-{mask}'
 sp.run(['PSQ-Yarin-BONOBODY.exe','--sample',folder,'800','450','0','0','0','0.51','4.68','5.91','6.8','7.25','8.11','10.3'],env=dict(os.environ,WING='1',INK_SATIETY=str(food),PSQ_INK_MASK=str(mask)),check=True)
 return [np.array(Image.open(f'{folder}/{i}.png')).astype(int)[:,:,:3] for i in [510,4680,5910,6800,7250,8110,10300]]
a,b,c,d=shots(0,31),shots(50,31),shots(100,31),shots(100,0)
for i in range(7):
 diff=np.abs(c[i]-a[i]);region=np.max(diff,axis=2)>3
 print(i,region.sum(),diff.max(),np.abs(c[i]-d[i]).sum())
 if i in (3,4):
  assert region.sum()>1500
  assert (np.abs(a[i]-b[i]).sum()<diff.sum() and np.abs(b[i]-c[i]).sum()<diff.sum())
 else:assert diff.max()==0
assert np.array_equal(c[-1],d[-1])
