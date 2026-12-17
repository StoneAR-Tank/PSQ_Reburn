from pathlib import Path
import json,sys,shutil
D=Path(__file__).resolve().parent
R=D.parent
sys.path.insert(0,str(R))
import build as b
base=json.loads((R/'sync.json').read_bytes())
(D/'original').mkdir(exist_ok=True)
for path in (R/'as').glob('*.as'):
    old=D/'original'/path.name
    if not old.exists():shutil.copyfile(path,old)
    s=old.read_text('utf8')
    def change(a,v):
        global s
        assert s.count(a)==1,a
        s=s.replace(a,v)
    if path.name=='Panel.as':
        change('textAt(c,a,x,y + h + 6,w,15,ivory,"center");','''if(w<=70)textAt(c,a,x-104,y+(h-21)/2,94,15,ivory,"right");
            else textAt(c,a,x,y + h + 6,w,15,ivory,"center");''')
        change('var activeTab=-1;', 'var shapeSheet=false;\n   var activeTab=-1;')
        change('if(ops[j] == "transformSide")root.', 'if(ops[j]=="transformArt" && ops[j+6]=="shape")shapeSheet=true;\n      if(ops[j] == "transformSide")root.')
        change('var role = metadata[0];','''var role = metadata[0];
      if(shapeSheet && k=="range" && (id==41 || id==44 || id==47 || id<0))role="sgBodyRail";
      if(shapeSheet && k=="tab" && (id==182 || id==183))role=(b=="active" || role=="sgSubOn" || role=="selectedTab")?"selectedTab":"sgBodyTab";''')
        change('uxRowCells[i / 8] = fresh[key];','''uxRowCells[i / 8] = fresh[key];
      if(role=="sgBodyRail" && id>=0)uxFocusRects[id].bodyRail=fresh[key].mc.liveRail;''')
        change('if((target==260 || target==261) &&','''var br=uxFocusRects[target].bodyRail;
   if((target==260 || target==261 || br!=undefined) &&''')
        change('   _root.uxWheel=(_root.uxWheel','''   if(br!=undefined){
      if(!br.down && br.enabled!=false)br.nudge(-step);
      return;
   }
   _root.uxWheel=(_root.uxWheel''')
    if path.name=='SGArt.as':
        change('[260,261,288,285,289]','[260,261,288,285,289,41,44,47]')
        change('if(f==undefined)continue;', 'if(f==undefined || (i>=5 && f.bodyRail==undefined))continue;')
    if path.name=='SGControls.as':
        assert s.count("baseline+12,")==3
        s=s.replace("baseline+12,","baseline+15,")
        change('var trx=role=="sgTrx";','''var trx=role=="sgTrx";
   var bodyRail=role=="sgBodyRail";
   if(bodyRail)sgMetal(r,w,h,false);''')
        change('textAt(r,a,6,0,w-123,16,ivory);','textAt(r,bodyRail?String(a).split(" (%)")[0]:a,framed?22:12,framed?(h<44?6:8):2,w-123,framed && h<44?15:16,ivory);')
        change('w-136,trx?-3:0,129,trx?26:18','framed?w-151:w-143,trx?1:framed?(h<44?5:7):1,129,trx?26:17')
        change('baseline-11,3,0xFFBED8','baseline-(framed?7:11),framed?2:3,0xFFBED8')
        change('baseline-10,1.2,16','baseline-(framed?7:10),1.2,framed?13:16')
        change('''      if(!sub)sgMetal(slot,w,h,active);
      else if(active){
         box(slot,0,1,w,h-1,0xBB2F5E,26);
         line(slot,0,h-1,w,h-1,0xFFABB9,92);
      }''','''      if(sub && b=="active")active=true;
      sgMetal(slot,w,h,active);''')
        change('else if(volume ||','else if(bodyRail || volume ||')
        change('r.preview(r.saved);','''if(bodyRail){
      r.nudge=function(direction){
         var total=Math.round((hi-lo)/step);
         if(total<=0)return;
         var next=Math.min(1,Math.max(0,(Math.round(this.saved*total)+direction)/total));
         if(Math.abs(next-this.saved)<.000001)return;
         this.saved=next;
         this.preview(next);
         _root.ratio=next;
         _root.releaseStamp=getTimer();
         uxPostClick(this.index,0);
      };
   }
   r.preview(r.saved);''')
        change('var sgOldSetting=setting;','')
        change('if(k=="range" && (role=="sgTrx" || role=="sgVolume" || role=="sgDial")){','if(k=="range"){')
        change('''   if(k=="range" || (k!="tab" && !sw && !icon && !arrow && !ink && !active && role=="" && (w<83 || String(b).charAt(0)=="#"))){
      sgOldSetting(c,k,id,x,y,w,h,a,b,role);return;
   }''','''   if(k!="tab" && role=="" && String(b).length==7 && String(b).charAt(0)=="#")role="sgColor";''')
        change('if(bodyRail)sgMetal(r,w,h,false);','''var framed=bodyRail || role=="";
   if(framed)sgMetal(r,w,h+(h<44?10:8),false);''')
        change('var span=w-24;\n   var inset=12;', 'var inset=framed?26:18;\n   var span=w-2*inset;')
        change('r.travel=span;', 'r.travel=span;r.originX=inset;')
        change('this._xmouse-12','this._xmouse-this.originX')
        change('this.tip._x=12+','this.tip._x=this.originX+')
        change('box(glow,12,baseline-4,w-24,8','box(glow,inset,baseline-4,span,8')
        change('tip.filters=[d5ThumbGlow];','if(!framed)tip.filters=[d5ThumbGlow];')
        for a,size in [('11:8','11:(framed?6:8)'),('9:6','9:(framed?4.5:6)'),('7:4','7:(framed?3:4)'),('3.5:2','3.5:(framed?1.3:2)')]:
            change('trx?'+a,'trx?'+size)
        change('var step=Number(parts[4]);','var step=Number(parts[4]);if(!(step>0))step=1;')
        change('f=(v-lo)/(hi-lo);','f=hi>lo?(v-lo)/(hi-lo):0;')
        change('for(var i=1;i<30;i++){','for(var i=1;h>=44 && i<30;i++){')
        change('var baseline=trx?h*.62:h-11;', 'var baseline=trx?h*.62:framed?Math.max(30,h-13):h-16;')
        change('if(parts.length>5 && df>=0 && df<=1){','if(parts.length>5 && df>=0 && df<=1 && hi>lo){')
        change('if(role=="sgTap"){','''if(role=="" && w<83 && b==""){
      sgMetal(slot,w,h,false);
      textAt(slot,a,2,center-11,w-4,17,ivory,"center");
   }else if(role=="sgTap"){''')
    if path.read_text('utf8')!=s:path.write_text(s,encoding='utf8')
layer,code=b.renderer()
print('compiled',len(code),flush=True)
hook=b.swf.one('\n'.join(b.read(p) for p in (b.swf.legacy/'Probe.as',b.LAB/'qa/Extras.as',R/'qa/LocaleProbe.as')))
out=[]
for v in sorted(base['files'],key=lambda t:t['language']!='sc' or t['stage']!='1920x1080'):
    src=R/v['src']
    before=src.read_bytes()
    assert b.sha(before)==v['sha256']
    raw=b.unpack(before)
    old,=[x for _,k,x in b.tags(raw) if k==12 and b.is_renderer(x)]
    assert b.sha(old)==base['qa']['renderer']
    block=b.tag(12,old)
    assert raw.count(block)==1
    data=b.compress(before,raw.replace(block,b.tag(12,code)))
    final=b.unpack(data)
    assert final.replace(b.tag(12,code),block)==raw
    assert b'uiProbe' not in final and b'sgBodyRail' in final
    dst=D/v['src']
    dst.parent.mkdir(parents=True,exist_ok=True)
    dst.write_bytes(data)
    out.append(dict(src=v['src'],original=b.sha(before),sha256=b.sha(data)))
    if len(out)==1:
        assert v['sha256'].startswith('9729ed')
        (D/'preview-sc-2.swf').write_bytes(b.qa_preview(data,hook))
        shutil.copyfile(R/'qa/movie.html',D/'movie.html')
    print(v['language'],v['stage'],b.sha(data)[:12],flush=True)
assert len(out)==20
b.dump(D/'verified.json',out)
