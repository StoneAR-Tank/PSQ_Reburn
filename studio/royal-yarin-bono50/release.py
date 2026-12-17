"""Render only the local offscreen player, then encode its frame stream in Blender 5.2 VSE.
No scaleform, SKSE, MO2 or external game invocation. No installer or package writes.
"""
from inputs import *
import subprocess as sp, time, csv
from concurrent.futures import ThreadPoolExecutor
OUT=ROOT.parents[1]/'outputs/PSQ-Yarin-to-BONOBODY'
BLENDER=Path('PROGRAM_FILES/Blender Foundation/Blender 5.2/blender.exe')
EXE=ROOT/'bin/PSQ-Yarin-BONOBODY.exe'
AUDIO=ROOT.parent/'rose-morph-local50/ritual.wav'
MOVIES=[
    ('proof','01-Yarin8-BONOBODY-60fps.mp4',2160,1080,2,4,0),
    ('live','02-Yarin8-Transformation-60fps.mp4',1920,1080,0,0,0),
    ('split','03-Yarin8-Shape-Height-60fps.mp4',2160,1080,2,3,0),
    ('orbit','04-Yarin8-Orbit-60fps.mp4',2160,1080,0,4,0),
    ('seven','05-Yarin7-BONOBODY-60fps.mp4',2160,1080,2,4,1),
]
def run(args,log):
    with log.open('w',encoding='utf8') as stream:
        sp.run([str(i) for i in args],cwd=ROOT,creationflags=sp.CREATE_NO_WINDOW,stdout=stream,stderr=sp.STDOUT,check=True)
def draw(item):
    start=time.perf_counter()
    key,out,w,h,view,count,y7=item
    frames=ROOT/('render-'+key)
    frames.mkdir(exist_ok=True)
    run([EXE,'--film',frames,w,h,view,count,0,1,y7],ROOT/(key+'-render.log'))
    rows=list(csv.DictReader((frames/'frames.csv').open()))
    assert len(rows)==720
    assert len(list(frames.glob('*.jpg')))==720
    print('frames:',key,(frames/'smoke.txt').read_text().strip(),round(time.perf_counter()-start,2),flush=True)
def encode(item):
    key,out,w,h,view,count,expand=item
    frames=ROOT/('render-'+key)
    start=time.perf_counter()
    run([BLENDER,'--background','--factory-startup','--disable-autoexec','--python-exit-code','1','--python',ROOT/'encode.py','--',frames,OUT/out,AUDIO if count<4 else 'SILENT'],ROOT/(key+'-encode.log'))
    print('movie:',out,(OUT/out).stat().st_size,round(time.perf_counter()-start,2),flush=True)
if __name__=='__main__':
    OUT.mkdir(exist_ok=True)
    targets=[r for r in MOVIES if r[0] in sys.argv[1:]] or MOVIES
    with ThreadPoolExecutor(max_workers=1) as pool:
        pending=[]
        for item in targets:
            if '--reencode' not in sys.argv:draw(item)
            if '--no-encode' not in sys.argv:pending.append(pool.submit(encode,item))
        for task in pending:task.result()
