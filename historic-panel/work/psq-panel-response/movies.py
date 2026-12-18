from pathlib import Path
import sys,zipfile,re,struct
from concurrent.futures import ThreadPoolExecutor
D=Path(__file__).resolve().parent;W=D.parent
sys.path.insert(0,str(W/'psq-panel-resolutions/layout'));from build import unpack,pack,records,ff,BASE,MOVIE,tag
zpath=W.parent/'outputs/PSQ-Reburn-v0.34-FOMOD.zip'
def update(s):
 a=s.index('function setFocus(id)');b=s.index('function setting(',a);s=s[:a]+(D/'events.as').read_text('utf-8-sig')+s[b:]
 s=re.sub(r'(s|slot)\.onRollOver=function\(\)\{_root.hovered=this.index;\};\s*\1\.onRelease=function\(\)\{_root.clicked=this.index;\};',lambda m:'wire('+m[1]+',highlights[id],id);',s)
 s=s.replace('box(g,-292*layoutX,0,w+292*layoutX,h,0xAB6986,12);','').replace('textAt(g,"查看强化详情",-159*layoutX,h-15,140*layoutX,12,0xE8BCBF,"right");','oct(g,w/2,h/2,r+1,0xD299AA);')
 a=s.index('        textAt(slot,a,12,0,w-126');b=s.index('        return;',a)
 s=s[:a]+'''        textAt(slot,a,12,0,w-126,16,ivory);slot.saved=fraction;slot.travel=w-24;
        slot.position=function(){return Math.max(0,Math.min(1,(this._xmouse-12)/this.travel));};
        slot.preview=function(f){if(this.indicator!=undefined)this.indicator.removeMovieClip();var d=clip(this,"indicator",0,0);
        var lo=Number(parts[2]);var hi=Number(parts[3]);var step=Number(parts[4]);var value=parts[0];
        if(step>0 && hi>lo){var v=Math.min(hi,lo+Math.round(f*(hi-lo)/step)*step);f=(v-lo)/(hi-lo);value=String(Math.round(v*100)/100);}
        textAt(d,value,w-108,0,94,16,pink,"right");box(d,12,h-11,w-24,4,0x64515D,100);box(d,12,h-11,(w-24)*f,4,pink,100);diamond(d,12+(w-24)*f,h-9,5,ivory);};
        slot.track=function(){this.preview(this.position());this.onMouseMove=function(){if(this.down)this.preview(this.position());};};
        slot.preview(fraction);
'''+s[b:]
 s=s.replace('if(_root.panel!=undefined)_root.panel.removeMovieClip();','var reuse=page==4 && displayedPage==4 && backdrop.layoutAspect==aspect; if(!reuse && _root.panel!=undefined)_root.panel.removeMovieClip();')
 s=s.replace('var c=clip(_root,"panel",0,0);','var c=reuse?_root.panel:clip(_root,"panel",0,0);var canvas=c;var fresh={};if(!reuse){cached={};focusedGlow=-1;}')
 s=s.replace('}else{box(c,38*layoutX','}else if(!reuse){box(c,38*layoutX')
 marker='var id=ops[i+5];var a=ops[i+6];var b=ops[i+7];'
 s=s.replace(marker,marker+'''
        if(page==4){var key="r"+k+"_"+x+"_"+y+"_"+id;var prev=cached[key];
        if(prev!=undefined && prev.a==a && prev.b==b && prev.w==w && prev.h==h){fresh[key]=prev;if(id>=0)highlights[id]=prev.glow;continue;}
        if(prev!=undefined)prev.mc.removeMovieClip();c=clip(canvas,"cell"+canvas.getNextHighestDepth(),0,0);}
''')
 s=s.replace('    footer();setFocus(focus);','    if(page==4){for(var expired in cached)if(fresh[expired]==undefined)cached[expired].mc.removeMovieClip();cached=fresh;}\n    if(!reuse)footer();setFocus(focus);')
 pos=s.index('    if(page==4){for(var expired');end=s.rindex('    }',0,pos)
 s=s[:end]+'        if(page==4)fresh[key]={mc:c,a:a,b:b,w:w,h:h,glow:highlights[id]};\n'+s[end:]
 assert 'wire(s,highlights[id],id)' in s and s.count('wire(slot,highlights[id],id)')==2 and 'slot.onRollOver=function(){_root.hovered=this.index;};' not in s
 return s
def one(n):
 parts=n.split('/');lang=parts[2] if '91-Languages' in parts else 'sc';size=parts[-3];p=W/'psq-release-v033/panels'/lang/size/'compile/scripts/frame_1/DoAction.as'
 if not p.exists():p=W/'psq-panel63/variants'/size/'compile/scripts/frame_1/DoAction.as'
 folder=D/lang/size;script=folder/'compile/scripts/frame_1/DoAction.as';script.parent.mkdir(parents=True,exist_ok=True);script.write_text(update(p.read_text('utf8')),'utf8')
 ff('-importScript',BASE/'payload'/MOVIE,folder/'compiled.swf',folder/'compile')
 with zipfile.ZipFile(zpath) as z:orig=z.read(n)
 raw=unpack(orig);main=[v for _,code,v in records(unpack((folder/'compiled.swf').read_bytes())) if code==12][-1];assert b'feedbackMs' in main and b'onReleaseOutside' in main
 pos,old=[(i,v) for i,c,v in records(raw) if c==12][-1];end=pos+len(tag(12,old));assert raw[pos:end]==tag(12,old)
 (folder/'panel.swf').write_bytes(pack(orig[3],raw[:pos]+tag(12,main)+raw[end:]));print(lang,size,flush=True)
if __name__=='__main__':
 with zipfile.ZipFile(zpath) as z:ns=[n for n in z.namelist() if n.endswith('/PSQGrowthOverview.swf')]
 assert len(ns)==16
 list(ThreadPoolExecutor(3).map(one,ns))
