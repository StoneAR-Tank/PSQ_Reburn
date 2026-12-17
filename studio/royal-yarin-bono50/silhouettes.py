"""Check the real rendered panels, with trace suppressed for pixel comparison.
This examines the renderer's unmodified PNG output. It does not synthesize images.
"""
from inputs import *
from preview import preview
from PIL import Image
def inspect():
    results={}
    cases=[(8,100,2),(8,100,1),(8,50,6),(8,0,2),(7,100,2),(7,0,2)]
    for y,w,view in cases:
        name=f'Y{y}-w{w}-v{view}'
        sub='silhouette-qa/'+name
        timeline=[-.6,2.4,5.4,8.4,11.4]
        preview(sub,view,4,timeline,w=1440,h=720,yarin=y,weight=w,trace=0)
        ims=[]
        for t in timeline:
            with Image.open(ROOT/sub/f'{round(t*1000)}.png') as im:
                ims.append(np.asarray(im.convert('RGB'),dtype=np.int16))
        a,b,c=np.split(np.stack(ims),3,axis=2)
        # Per-pixel dither is screen anchored and differs by 1–2 display codes.
        def stat(x,y):
            delta=np.abs(x-y).max(-1)
            return [round(float(delta.mean()),4),int((delta>10).sum()),int((delta>40).sum())]
        assert np.array_equal(a,np.broadcast_to(a[0],a.shape))
        assert np.array_equal(c,np.broadcast_to(c[0],c.shape))
        assert np.array_equal(b[0],b[-1])
        err1=stat(b[0],a[0]);err2=stat(b[2],c[2]);sym=stat(b[1],b[3])
        full=stat(a[0],c[2]);half1=stat(b[1],a[0]);half2=stat(b[1],c[0])
        result=dict(start=err1,finish=err2,halfReturn=sym,difference=full,firstHalf=half1,secondHalf=half2)
        print(name,err1,err2,sym,full,half1,half2,flush=True)
        assert max(err1[1],err2[1],sym[1]) < 100
        assert min(half1[1],half2[1])>500 and full[1]>max(half1[1],half2[1])
        results[name]=result
    (ROOT/'silhouettes.json').write_text(json.dumps(results,indent=2),'utf8')
if __name__=='__main__':inspect()
