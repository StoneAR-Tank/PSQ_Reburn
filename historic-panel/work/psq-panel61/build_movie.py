from pathlib import Path
import sys,re,hashlib,json
from concurrent.futures import ThreadPoolExecutor
D=Path(__file__).resolve().parent
sys.path.insert(0,str(D.parent/'psq-panel-resolutions/layout'))
from build import BASE,MOVIE,PROFILES,ff,profile_source,rect,rect_len,pack,unpack,records,tag
base=BASE/'payload'/MOVIE
s=(D/'renderer.as').read_text('utf8')
def build(profile):
 directory=D/'variants'/profile.size
 scripts=directory/'compile/scripts/frame_1';scripts.mkdir(parents=True,exist_ok=True)
 src=s if profile==PROFILES[0] else profile_source(s,profile)
 (scripts/'DoAction.as').write_text(src,'utf8')
 compiled=directory/'compile.swf';ff('-importScript',base,compiled,directory/'compile')
 raw=unpack(compiled.read_bytes());raw=rect(*profile.stage)+raw[rect_len(raw):]
 result=pack(compiled.read_bytes()[3],raw);dest=directory/MOVIE;dest.parent.mkdir(exist_ok=True);dest.write_bytes(result)
 assert [(k,v) for _,k,v in records(raw) if k!=12]==[(k,v) for _,k,v in records(unpack(base.read_bytes())) if k!=12]
 aux=unpack((BASE/'test/aux.swf').read_bytes());extra,=[v for _,k,v in records(aux) if k==12];at,=[i for i,k,v in records(raw) if k==1]
 (directory/'fixture.swf').write_bytes(pack(result[3],raw[:at]+tag(12,extra)+raw[at:]))
 return dict(resolution=profile.size,stage=profile.stage,option_label_px=profile.label_pixels,path=str(dest.relative_to(D)).replace(chr(92),'/'),sha256=hashlib.sha256(result).hexdigest())
if __name__=='__main__':
 rows=list(ThreadPoolExecutor(3).map(build,PROFILES))
 (D/'manifest.json').write_text(json.dumps(rows,indent=2),'utf8')
 print([x['resolution'] for x in rows])

