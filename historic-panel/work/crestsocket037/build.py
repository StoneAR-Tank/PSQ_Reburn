from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import sys, zipfile
w=Path(__file__).resolve().parent
sys.path.insert(0,str(w.parent/'ironpanel037'))
from movies import ff,BASE,MOVIE,unpack,pack,records,tag,paths,o
plate="""
function medallionDisk(g,r,dy){
    var k=0.41421356*r;
    var m=0.70710678*r;
    g.moveTo(r,dy);
    g.curveTo(r,k+dy,m,m+dy);g.curveTo(k,r+dy,0,r+dy);
    g.curveTo(-k,r+dy,-m,m+dy);g.curveTo(-r,k+dy,-r,dy);
    g.curveTo(-r,-k+dy,-m,-m+dy);g.curveTo(-k,-r+dy,0,-r+dy);
    g.curveTo(k,-r+dy,m,-m+dy);g.curveTo(r,-k+dy,r,dy);
    g.endFill();
}
function crestSocket(c,x,y,r){
    var g=clip(c,"crestSocketPlate",x,y);
    g.beginFill(0x180E16,85);medallionDisk(g,r+1.2,1.4);
    var light={matrixType:"box",x:-r,y:-r,w:2*r,h:2*r,r:1.12};
    g.beginGradientFill("linear",[0x90535B,0xF4C9AA,0x9A5864,0xEBC0A6,0xB7787A],[100,100,100,100,100],[0,29,130,226,255],light);
    medallionDisk(g,r,0);
    g.beginGradientFill("linear",[0x543541,0x281723,0x160F19,0x2C1922],[100,100,100,100],[0,52,174,255],light);
    medallionDisk(g,r-Math.max(1.5,r*0.021),0);
    diamond(g,0,-r,2.7,0xEAC3AD);
}
"""
old='orbit(c,ex,ey,cr+8,-80,64);orbit(c,ex,ey,cr+8,90,242);orbit(c,ex,ey,cr+13,128,204);diamond(c,ex,ey-cr-8,3,0xCEA399);'
def build(item):
    name,data,source=item
    assert source.count(old)==1 and source.count('function orbit(')==1
    folder=w.joinpath(*paths(name))
    dest=folder/'compile/scripts/frame_1/DoAction.as';dest.parent.mkdir(parents=True,exist_ok=True)
    dest.write_text(source.replace(old,'crestSocket(c,ex,ey,cr+8);').replace('function orbit(',plate+'\nfunction orbit('),'utf8')
    ff('-importScript',BASE/'payload'/MOVIE,folder/'compiled.swf',folder/'compile')
    raw=unpack(data);pos,prior=[(p,b) for p,k,b in records(raw) if k==12][-1]
    action=[b for p,k,b in records(unpack((folder/'compiled.swf').read_bytes())) if k==12][-1]
    assert b'crestSocketPlate' in action and b'rank' in action
    (folder/'panel.swf').write_bytes(pack(data[3],raw[:pos]+tag(12,action)+raw[pos+len(tag(12,prior)):]))
with zipfile.ZipFile(next(o.glob('*0.37-FOMOD.zip'))) as z,zipfile.ZipFile(next(o.glob('*0.37-Developer*.zip'))) as d:
    items=[(n,z.read(n),d.read('Interface/'+'/'.join(paths(n))+'/DoAction.as').decode('utf8')) for n in z.namelist() if n.endswith('/PSQGrowthOverview.swf')]
assert len(items)==16
list(ThreadPoolExecutor(4).map(build,items))
