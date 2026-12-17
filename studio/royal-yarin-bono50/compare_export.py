"""Check the final standalone player against the encoded movies' source frames."""
from release import *
def compare():
    assert sha(EXE)==sha(OUT/EXE.name)
    stats={}
    for key,_,w,h,cam,layout,y7 in MOVIES:
        folder=ROOT/'confirm'/key
        run([OUT/EXE.name,'--film',folder,w,h,cam,layout,0,.05,y7],ROOT/('confirm-'+key+'.log'))
        hashes=[]
        for n in range(36):
            expected=sha(ROOT/f'render-{key}/{n*20:04d}.jpg')
            assert sha(folder/f'{n:04d}.jpg')==expected,(key,n)
            hashes.append(expected)
        stats[key]=hashes
        print(key, len(hashes), 'matched frames',flush=True)
    (ROOT/'reference-frames.json').write_text(json.dumps(stats,indent=2),'utf-8')
if __name__=='__main__':compare()
