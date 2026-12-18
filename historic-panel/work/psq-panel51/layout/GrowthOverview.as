stop();
var clicked=-1;var hovered=-1;var highlights=[];var meters=[];var controller=false;var displayedPage=-1;
var ivory = 0xF1E5CF;
var muted = 0xC1B7AC;
var pink = 0xF2AAC2;
var silver = 0x9C9292;
var layoutX=1;var layoutY=1;
// Injected at build time from the same glyphs as the exported symbols.
var widths = __GLYPH_WIDTHS__;
function clip(parent, name, x, y) {
    var c=parent.createEmptyMovieClip(name,parent.getNextHighestDepth());
    c._x=x; c._y=y; return c;
}
function box(c,x,y,w,h,color,alpha) {
    c.lineStyle();c.beginFill(color,alpha);c.moveTo(x,y);c.lineTo(x+w,y);
    c.lineTo(x+w,y+h);c.lineTo(x,y+h);c.lineTo(x,y);c.endFill();
}
function line(c,x1,y1,x2,y2,color,alpha) {
    c.lineStyle(1,color,alpha);c.moveTo(x1,y1);c.lineTo(x2,y2);c.lineStyle();
}
function diamond(c,x,y,r,color) {
    c.lineStyle(1,color,90);c.moveTo(x,y-r);c.lineTo(x+r,y);c.lineTo(x,y+r);c.lineTo(x-r,y);c.lineTo(x,y-r);c.lineStyle();
}
function rule(c,x,y,w) {
    line(c,x,y,x+w,y,silver,83);diamond(c,x,y,4,silver);diamond(c,x+w,y,4,silver);
}
function ribbon(c,x,y,w,h,fill,alpha) {
    c.lineStyle(1,silver,80);c.beginFill(fill,alpha);c.moveTo(x+8,y);c.lineTo(x+w-8,y);
    c.lineTo(x+w,y+h/2);c.lineTo(x+w-8,y+h);c.lineTo(x+8,y+h);c.lineTo(x,y+h/2);c.lineTo(x+8,y);c.endFill();c.lineStyle();
}
function textAt(c,str,x,y,w,size,color,align) {
    str=String(str);
    var holder=clip(c,"text"+c.getNextHighestDepth(),x,y);
    var advance=0;
    for(var i=0;i<str.length;i++){
        var k=str.charCodeAt(i);var width=widths[k];
        if(width!=undefined){
            var g=holder.attachMovie("g"+k,"g"+i,holder.getNextHighestDepth());
            if(g!=undefined){g._x=advance;new Color(g).setRGB(color);}
            advance+=width;
        }else{
            holder.createTextField("f"+i,holder.getNextHighestDepth(),advance,-1,76,64);
            var f=holder["f"+i];f.selectable=false;f.text=str.charAt(i);
            var fmt=new TextFormat("$EverywhereFont",48,color);f.setTextFormat(fmt);
            advance+=Math.max(18,f.textWidth);
        }
    }
    var scale=Math.min(size/48,w/Math.max(1,advance));
    holder._xscale=holder._yscale=scale*100;
    if(align=="right")holder._x+=w-advance*scale;
    if(align=="center")holder._x+=(w-advance*scale)/2;
}
function footer(){
    if(displayedPage<0)return;
    if(panel.hint!=undefined)panel.hint.removeMovieClip();
    var hint=clip(panel,"hint",54*layoutX,673*layoutY);
    if(displayedPage==4){textAt(hint,controller?"方向键  选择　　 A  确认　　 Y  说明　　 B  返回":"方向键  选择　　 E / Enter  确认　　 F1  说明　　 Tab / Esc  返回",0,0,1160*layoutX,14,muted);return;}
    textAt(hint,controller?"方向键  选择　　 A  确认　　 B  返回":"方向键  选择　　 E / Enter  确认　　 Tab / Esc  返回",0,0,1000*layoutX,14,muted);
}
function SetPlatform(platform,swapButtons){controller=platform==1;footer();}
function setFocus(id){
    for(var i=0;i<highlights.length;i++)if(highlights[i]!=undefined)highlights[i]._alpha=i==id?100:21;
}
function setting(c,k,id,x,y,w,h,a,b){
    if(b==null||b==undefined||String(b)=="null")b="";
    var slot=clip(c,"setting"+c.getNextHighestDepth(),x,y);
    box(slot,0,0,w,h,k=="tab"?0x30242E:0x2B252D,100);
    if(k=="tab" && b=="active")box(slot,0,h-3,w,3,pink,100);
    if(id>=0){
        var glow=clip(slot,"glow",0,0);highlights[id]=glow;
        ribbon(glow,0,0,w,h,0xAC6C88,43);slot.index=id;
        slot.onRollOver=function(){_root.hovered=this.index;};
        slot.onRelease=function(){_root.clicked=this.index;};
    }
    if(k=="tab"){textAt(slot,a,8,(h-26)/2,w-16,19,b=="active"?ivory:muted,"center");return;}
    if(k=="range"){
        var parts=b.split("|");var fraction=Math.max(0,Math.min(1,Number(parts[1])));
        textAt(slot,a,12,0,w-126,16,ivory);textAt(slot,parts[0],w-108,0,94,16,pink,"right");
        box(slot,12,h-11,w-24,4,0x64515D,100);box(slot,12,h-11,(w-24)*fraction,4,pink,100);
        diamond(slot,12+(w-24)*fraction,h-9,5,ivory);slot.travel=w-24;
        slot.onRelease=function(){_root.ratio=Math.max(0,Math.min(1,(this._xmouse-12)/this.travel));_root.clicked=this.index;};
        return;
    }
    if(k=="disabled")slot._alpha=58;
    var split=b==""?w-24:(w>350?w*0.48:w-55);
    textAt(slot,a,11,(h-23)/2,split,17,ivory);
    if(b!="")textAt(slot,b,split+15,(h-23)/2,w-split-26,16,pink,"right");
}
function button(c,id,x,y,w,h,a,b){
    var slot=clip(c,"button"+id,x,y);
    box(slot,0,0,w,h,0x32262F,100);
    var glow=clip(slot,"glow",0,0);highlights[id]=glow;
    ribbon(glow,0,0,w,h,0xAD6884,48);
    textAt(slot,a,14,(h-24)/2,w-61,17,ivory);textAt(slot,b,w-99,(h-24)/2,85,16,pink,"right");
    slot.index=id;slot.onRollOver=function(){_root.hovered=this.index;};
    slot.onRelease=function(){_root.clicked=this.index;};
}
function meter(c,id,x,y,w,label,value){
    textAt(c,label,x,y,w*0.46,20,ivory);textAt(c,value,x+w*0.46,y+3,w*0.54,16,pink,"right");
    ribbon(c,x,y+39,w,16,0x24212A,100);
    var fill=clip(c,"meter"+id,x+8,y+43);meters[id]=fill;
    box(fill,0,0,w-16,8,id==0?0xBF8A9D:0x9672A1,100);
    fill.travel=w-16-42;
    var glint=clip(fill,"glint",0,1);
    for(var n=0;n<14;n++)box(glint,n*3,0,3,6,0xFFF4E9,4+3*(7-Math.abs(7-n)));
    box(fill,0,0,w-16,2,id==0?0xFFCDDA:0xE8B7ED,100);fill._xscale=0;
}
function setMeters(xp,energy,phaseXP,phaseEnergy){
    if(meters[0]!=undefined){meters[0]._xscale=xp*100;meters[0].glint._x=phaseXP*meters[0].travel;meters[0].glint._alpha=100*Math.sin(phaseXP*Math.PI);}
    if(meters[1]!=undefined){meters[1]._xscale=energy*100;meters[1].glint._x=phaseEnergy*meters[1].travel;meters[1].glint._alpha=100*Math.sin(phaseEnergy*Math.PI);}
}
function present(ops,focus,page,aspect){
    if(!(aspect>0))aspect=1280/720;
    layoutX=Math.max(1,aspect*720/1280);
    layoutY=Math.max(1,1280/(720*aspect));
    if(_root.panel!=undefined)_root.panel.removeMovieClip();
    if(_root.backdrop==undefined || backdrop.layoutAspect!=aspect){
        if(_root.backdrop!=undefined)_root.backdrop.removeMovieClip();
        var bg=clip(_root,"backdrop",0,0);bg.layoutAspect=aspect;
        // ExactFit fills the physical viewport. In this logical canvas a unit
        // is square on the display. Only the layout bounds grow with the screen.
        bg._xscale=100/layoutX;bg._yscale=100/layoutY;
        box(bg,0,0,1280*layoutX,720*layoutY,0x17171D,100);
        box(bg,0,0,1280*layoutX,86*layoutY,0x221E26,100);
        var sky=bg.attachMovie("nightSky","sky",bg.getNextHighestDepth());
        sky._x=1280*layoutX-717;sky._y=0;sky._xscale=sky._yscale=95;
        var crest=bg.attachMovie("titleCrest","crest",bg.getNextHighestDepth());
        crest._x=43*layoutX;crest._y=9*layoutY;crest._xscale=crest._yscale=76;
        rule(bg,49*layoutX,87*layoutY,1182*layoutX);rule(bg,49*layoutX,660*layoutY,1182*layoutX);
    }
    var c=clip(_root,"panel",0,0);
    c._xscale=100/layoutX;c._yscale=100/layoutY;
    highlights=[];meters=[];displayedPage=page;
    if(page==0){line(c,529*layoutX,129*layoutY,529*layoutX,630*layoutY,silver,34);line(c,872*layoutX,129*layoutY,872*layoutX,630*layoutY,silver,34);}
    for(var i=0;i<ops.length;i+=8){
        var k=ops[i];var x=ops[i+1]*layoutX;var y=ops[i+2]*layoutY;var w=ops[i+3]*layoutX;var h=ops[i+4]*layoutY;
        var id=ops[i+5];var a=ops[i+6];var b=ops[i+7];
        if(k=="header"){textAt(c,a,99*layoutX,20*layoutY,208*layoutX,33,ivory);}
        else if(k=="option"||k=="tab"||k=="disabled"||k=="range")setting(c,k,id,x,y,w,h,a,b);
        else if(k=="swatch"){box(c,x,y,w,h,Number("0x"+a.substr(1)),100);textAt(c,a,x,y+h+6,w,15,ivory,"center");}
        else if(k=="title")textAt(c,a,x,y,w,33,ivory);
        else if(k=="small")textAt(c,a,x,y,w,16,muted);
        else if(k=="head"){textAt(c,a,x,y,w,22,ivory);line(c,x,y+32,x+w,y+32,silver,70);}
        else if(k=="row"){
            line(c,x,y+h+2,x+w,y+h+2,silver,23);
            var split=page==2?0.67:0.60;
            textAt(c,a,x,y,w*split-4,17,ivory);textAt(c,b,x+w*split,y,w*(1-split),17,pink,"right");
        }else if(k=="button")button(c,id,x,y,w,h,a,b);
        else if(k=="meter")meter(c,id,x,y,w,a,b);
        else if(k=="emblem" && id>0){
            var emblem=c.attachMovie("rank"+id,"emblem",c.getNextHighestDepth());
            emblem._x=x;emblem._y=y;emblem._xscale=emblem._yscale=Math.min(w,h)/224*100;
        }
    }
    footer();setFocus(focus);
}
