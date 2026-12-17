import subprocess as sp,os,shutil
from pathlib import Path
f=Path('frames');f.mkdir(exist_ok=True)
for j,i in enumerate([1,2,0]):
 assert shutil.disk_usage('.').free>470000000
 sp.run(['PSQ-Yarin-BONOBODY.exe','--film',f's{i}','1280','720','0','0','0','1','0'],env=dict(os.environ,WING=str(i),INK_SATIETY=str([100,50,15][j])),check=True)
 for k in range(960):Path(f's{i}/{k:04}.jpg').rename(f/f'{k+j*960:04}.jpg')
 print(i,sum(p.stat().st_size for p in f.glob('*.jpg')),flush=True)
