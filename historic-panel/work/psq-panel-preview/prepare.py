from pathlib import Path
import json,sys,struct,zlib,shutil
here=Path(__file__).resolve().parent
base=here.parent/'psq-panel46'
sys.path.insert(0,str(base))
from build_movie import ff,tag
mod=Path('MO2_ROOT/mods/PSQ Reburn v0.29')
swf=mod/'interface/PSQGrowthOverview.swf'
assert swf.read_bytes()==(base/'payload/interface/PSQGrowthOverview.swf').read_bytes()
aux=here/'test';aux.mkdir(exist_ok=True);imp=aux/'scripts/frame_1';imp.mkdir(exist_ok=True,parents=True)
scr=(base/'test/scripts/frame_1/DoAction.as').read_text('utf8').replace('function paint(ops,page)','function paint(ops,page,focus)').replace('present(ops,0,page)','present(ops,focus,page)')
scr+='\napi.addCallback("highlight",_root,setFocus);\n'
(imp/'DoAction.as').write_text(scr,'utf8')
ff('-importScript',base/'art.swf',here/'aux.swf',aux)
def raw(p):
 b=p.read_bytes();return zlib.decompress(b[8:]) if b[:3]==b'CWS' else b[8:]
def tags(data):
 pos=(5+4*(data[0]>>3)+7)//8+4
 while pos<len(data):
  start=pos;h=int.from_bytes(data[pos:pos+2],'little');pos+=2;size=h&63
  if size==63:size=int.from_bytes(data[pos:pos+4],'little');pos+=4
  yield start,h>>6,data[pos:pos+size];pos+=size
release=raw(swf)
action,=[b for _,c,b in tags(raw(here/'aux.swf')) if c==12]
frame,=[p for p,c,_ in tags(release) if c==1]
fixture=release[:frame]+tag(12,action)+release[frame:]
(aux/'fixture.swf').write_bytes(b'CWS\x08'+struct.pack('<I',len(fixture)+8)+zlib.compress(fixture))
cat=json.loads((mod/'SKSE/Plugins/StorageUtilData/PSQ/RacialTraitsMannaz.json').read_text('utf-8-sig'))['stringList']
q=lambda v:json.dumps(v,ensure_ascii=False)
sample=(base/'test_panel.cpp').read_text('utf8').replace('"native/Panel46.h"','"../psq-panel46/native/Panel46.h"')
a=sample.index('    s.ready=true;');b=sample.index('    emit("acquired")',a)
n=len(cat['name'])
sample=sample[:a]+'    s.ready=true;\n'+''.join('    s.traits.push_back({'+q(name)+','+q(race)+','+str(1 if i<15 else 0 if i<n-2 else 2)+'});\n' for i,(name,race) in enumerate(zip(cat['name'],cat['race'])))+sample[b:]
sample=sample.replace('r.acquired=12','r.acquired=15').replace('r.records={30,150,2,12}','r.records={30,150,2,15}')
(here/'sample.cpp').write_text(sample,'utf8')
(here/'sample.cmd').write_text((base/'test_native.cmd').read_text().replace('test_panel.cpp','sample.cpp'))
