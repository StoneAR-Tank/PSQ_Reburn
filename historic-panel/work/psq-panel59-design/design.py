from pathlib import Path
import sys,re,hashlib,json
from concurrent.futures import ThreadPoolExecutor
D=Path(__file__).resolve().parent
sys.path.insert(0,str(D.parent/'psq-panel-resolutions/layout'))
from build import BASE,MOVIE,PROFILES,ff,profile_source,rect,rect_len,pack,unpack,records,tag
base=BASE/'payload'/MOVIE
s=(BASE/'movie/scripts/frame_1/DoAction.as').read_text('utf8')
def change(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
change('function footer()', '''function surface(c,x,y,w,h){
    box(c,x,y,w,h,0x25202B,100);
    box(c,x,y,w,2,0x8E637A,70);
    line(c,x,y+h,x+w,y+h,0x655367,65);
}
function footer()''')
change('if(i'+'d>=0){','''if(id>=0){''') if False else None
change('k=="tab"?0x30242E:0x2B252D','k=="tab"?(b=="active"?0x714557:0x342C38):(b=="◆"?0x503547:0x352C39)')
change('box(slot,0,h-3,w,3,pink,100);','box(slot,0,h-3,w,3,0xF6ACC5,100);')
change('ribbon(glow,0,0,w,h,0xAC6C88,43);','box(glow,0,0,w,h,0x9F677D,30);box(glow,0,0,3,h,0xFFD3DC,100);')
change('i==id?100:21','i==id?100:0')
change('if(k=="disabled")slot._alpha=58;', '''if(b=="◆"){
        box(slot,0,h-2,w,2,pink,100);textAt(slot,a,8,(h-24)/2,w-16,17,ivory,"center");return;
    }
    if(b=="开启" || b=="关闭"){
        var on=b=="开启";var bw=62;
        box(slot,w-bw-8,(h-21)/2,bw,21,on?0x654150:0x28242D,100);
        textAt(slot,a,12,(h-23)/2,w-bw-27,17,ivory);
        textAt(slot,b,w-bw-8,(h-21)/2+1,bw,15,on?0xFFD6DE:0xC4B9C2,"center");return;
    }
    if(k=="disabled")slot._alpha=74;''')
change('box(slot,0,0,w,h,0x32262F,100);','box(slot,0,0,w,h,0x503544,100);box(slot,0,0,3,h,0xC787A0,100);')
change('ribbon(glow,0,0,w,h,0xAD6884,48);','box(glow,0,0,w,h,0xBF7C98,33);box(glow,0,h-2,w,2,pink,100);')
change('rule(bg,49*layoutX,87*layoutY,1182*layoutX);rule(bg,49*layoutX,660*layoutY,1182*layoutX);','line(bg,48*layoutX,86*layoutY,1232*layoutX,86*layoutY,0xB18095,70);line(bg,48*layoutX,660*layoutY,1232*layoutX,660*layoutY,0x766273,62);')
change('0x17171D,100','0x19161E,100')
change('if(page==0){line(c,529*layoutX,129*layoutY,529*layoutX,630*layoutY,silver,34);line(c,872*layoutX,129*layoutY,872*layoutX,630*layoutY,silver,34);}', '''if(page==0){
        surface(c,38*layoutX,105*layoutY,479*layoutX,545*layoutY);
        surface(c,539*layoutX,105*layoutY,316*layoutX,253*layoutY);
        surface(c,539*layoutX,372*layoutY,316*layoutX,278*layoutY);
        surface(c,882*layoutX,105*layoutY,360*layoutX,545*layoutY);
    }else{
        surface(c,38*layoutX,96*layoutY,1204*layoutX,552*layoutY);
    }''')
change('line(c,x,y+32,x+w,y+32,silver,70);','line(c,x,y+32,x+w,y+32,0x83677A,67);line(c,x,y+32,x+25*layoutX,y+32,0xEFACC2,100);')
change('line(c,x,y+h+2,x+w,y+h+2,silver,23);','line(c,x,y+h+2,x+w,y+h+2,0x846F80,32);')
change('id==0?0xBF8A9D:0x9672A1','id==0?0xD58B9F:0xAA83C4')
change('if(k=="disabled")slot._alpha=74;', 'if(k=="disabled")slot._alpha=74;')
(D/'renderer.as').write_text(s,'utf8')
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
