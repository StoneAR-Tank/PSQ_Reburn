"""Render only the local offscreen player, then encode its frame stream in Blender 5.2 VSE.
No scaleform, SKSE, MO2 or external game invocation. No installer or package writes.
"""
from inputs import *
import subprocess as sp, time, csv
from concurrent.futures import ThreadPoolExecutor
OUT=ROOT.parents[1]/'outputs/PSQ-v0.5-Morph-Preview'
BLENDER=Path('PROGRAM_FILES/Blender Foundation/Blender 5.2/blender.exe')
EXE=ROOT/'bin/PSQ-Morph-Preview.exe'
AUDIO=ROOT/'ritual.wav'
MOVIES=[
    ('compare','01-Morph-Compare-60fps.mp4',1920,1080,6,2,0),
    ('cinema','02-Rose-Coronation-60fps.mp4',1920,1080,0,0,0),
    ('angles','03-Morph-Three-Views-60fps.mp4',2160,1080,1,1,1),
    ('split','04-Shape-and-Height-60fps.mp4',2160,1080,2,3,0),
]
def run(args,log):
    with log.open('w',encoding='utf8') as stream:
        sp.run([str(i) for i in args],cwd=ROOT,creationflags=sp.CREATE_NO_WINDOW,stdout=stream,stderr=sp.STDOUT,check=True)
def draw(item):
    start=time.perf_counter()
    key,out,w,h,view,count,expand=item
    frames=ROOT/('render-'+key)
    frames.mkdir(exist_ok=True)
    run([EXE,'--film',frames,w,h,view,count,0,1,expand],ROOT/(key+'-render.log'))
    rows=list(csv.DictReader((frames/'frames.csv').open()))
    assert len(rows)==720
    assert len(list(frames.glob('*.jpg')))==720
    print('frames:',key,(frames/'smoke.txt').read_text().strip(),round(time.perf_counter()-start,2),flush=True)
def encode(item):
    key,out,w,h,view,count,expand=item
    frames=ROOT/('render-'+key)
    start=time.perf_counter()
    run([BLENDER,'--background','--factory-startup','--disable-autoexec','--python-exit-code','1','--python',ROOT/'encode.py','--',frames,OUT/out,AUDIO],ROOT/(key+'-encode.log'))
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
