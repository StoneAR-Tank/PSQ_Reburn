"""Attach a separate fixture frame action to the finished movie. Release bytes stay intact."""
from build import here as HERE, prior, ff, tag, struct, zlib
d=HERE/'test';d.mkdir(exist_ok=True)
imp=d/'scripts/frame_1';imp.mkdir(exist_ok=True,parents=True)
(imp/'DoAction.as').write_text("""
function probe(){
 return displayedPage+"|"+clicked+"|"+hovered+"|"+(panel.emblem==undefined?0:Math.round(panel.emblem._width))+"|"+(meters[0]==undefined?-1:Math.round(meters[0]._xscale))+"|"+(meters[1]==undefined?-1:Math.round(meters[1]._xscale))+"|"+(meters[0]==undefined?-1:Math.round(meters[0].glint._x))+"|"+_root.ratio+"|"+panel._x+"|"+panel._y+"|"+panel._xscale+"|"+panel._yscale+"|"+backdrop._width+"|"+backdrop._height;
}
function paint(ops,page,aspect){clicked=-1;hovered=-1;present(ops,0,page,aspect);return probe();}
Stage.scaleMode="exactFit";
function changeMeters(a,b,c,d){setMeters(a,b,c,d);return probe();}
var api=flash.external.ExternalInterface;
api.addCallback("probe",_root,probe);api.addCallback("paint",_root,paint);api.addCallback("meters",_root,changeMeters);
""",'utf8')
ff('-importScript',prior/'art.swf',d/'aux.swf',d)
def raw(p):
 b=p.read_bytes();return zlib.decompress(b[8:]) if b[:3]==b'CWS' else b[8:]
def tags(raw):
 p=(5+4*(raw[0]>>3)+7)//8+4
 while p<len(raw):
  at=p;v=int.from_bytes(raw[p:p+2],'little');p+=2;size=v&63
  if size==63:size=int.from_bytes(raw[p:p+4],'little');p+=4
  yield at,v>>6,raw[p:p+size]
  p+=size
extra,=[body for _,code,body in tags(raw(d/'aux.swf')) if code==12]
production=raw(HERE/'payload/interface/PSQGrowthOverview.swf')
at,=[i for i,code,_ in tags(production) if code==1]
test=production[:at]+tag(12,extra)+production[at:]
(d/'fixture.swf').write_bytes(b'CWS\x08'+struct.pack('<I',len(test)+8)+zlib.compress(test))
print('Attached isolated test data to the production movie.')

