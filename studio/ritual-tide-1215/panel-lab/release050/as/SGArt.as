// Scarlet panel. These are interface sprites; no external browser or runtime texture paths.
var sgCompact = false;
function sgSize()
{
   var s = sgCompact ? 0.91 : 1;
   var root = _root.panel;
   var sx=s/_root.sgAspectX;
   var sy=s/_root.sgAspectY;
   root._xscale = 100 * uxStage * sx;
   root._yscale = 100 * uxStage * sy;
   root._x = 640 * uxStage * (1-sx);
   root._y = 360 * uxStage * (1-sy);
   _root.backdrop._xscale = root._xscale;
   _root.backdrop._yscale = root._yscale;
   _root.backdrop._x=root._x;
   _root.backdrop._y=root._y;
}
function scarletFit()
{
   sgCompact=!sgCompact;
   sgSize();
   uxHideTip();
}
function scarletTarget()
{
   var ids=[260,261,288,285,289,41,44,47];
   for(var i=0;i<ids.length;i++)
   {
      var f=uxFocusRects[ids[i]];
      if(f==undefined || (i>=5 && f.bodyRail==undefined))continue;
      var p=f.drawer ? panel.drawer : panel;
      var x=p._xmouse-f.x;
      var y=p._ymouse-f.y;
      if(x>=0 && x<=f.w && y>=0 && y<=f.h && (i>=2 || y>=f.h*0.37 || x>f.w*0.52))
         return ids[i];
   }
   return -1;
}
function sgSpark()
{
   var c=_root.panel;
   if(c.dust!=undefined)return;
   var m=c.createEmptyMovieClip("dust",41000);
   m.enabled=false;
   for(var i=0;i<6;i++)
   {
      var pt=clip(m,"pt"+i,(918+i*61)*layoutX,(5+(i*19)%58)*layoutY);
      diamond(pt,0,0,1.9,0xFFD1D9);
      line(pt,0,-5,0,5,0xFFD1D9,45);
      line(pt,-5,0,5,0,0xFFD1D9,45);
   }
   m.onEnterFrame=function(){
      var now=getTimer();
      if(this.paintAt!=undefined && now-this.paintAt<55)return;
      if(_root.sgMotion==0 && this.still)return;
      this.still=_root.sgMotion==0;
      this.paintAt=now;
      for(var j=0;j<6;j++)this["pt"+j]._alpha=this.still?43:42+37*Math.sin(now*.002+j*5.12);
   };
}
function sgLeather(c,x,y,w,h)
{
   box(c,x-4,y-4,w+8,h+8,0x8F5159,53);
   box(c,x-3,y-3,w+6,h+6,0x220C19,100);
   material(c,"roseLeather",x,y,w,h);
   box(c,x,y,w,h,0x1C0312,11);
   line(c,x,y,x+w,y,0xBB8384,84);
   line(c,x,y+h,x+w,y+h,0xBB8384,80);
   line(c,x,y,x,y+h,0xBB8384,80);
   line(c,x+w,y,x+w,y+h,0xBB8384,80);
}
function sgMark(c,n,x,y,w,h,tint)
{
   if(!(Number(n)>0))return undefined;
   var mark=material(c,"sgMark"+n,x,y,w,h);
   if(mark!=undefined)
   {
      var t=new Color(mark);
      t.setRGB(tint==undefined?0xF35183:tint);
   }
   return mark;
}
function sgPulse(c)
{
   if(c==undefined)return;
   c.onEnterFrame=function(){
      if(_root.sgMotion==0 || _root.sgGlint==0){this._alpha=100;return;}
      var now=getTimer();
      if(this.lastTick!=undefined && now-this.lastTick<50)return;
      this.lastTick=now;
      this._alpha=87+13*Math.cos(now*.0029);
   };
}
function sgDecoration(c,k,x,y,w,h,a,b)
{
   if(k=="sgRule")
   {
      var f=textAt(c,a,x,y,w,16,0xF4C7BE);
      var start=x+(f==undefined?0:f.textWidth+19);
      line(c,start,y+h*.49,x+w,y+h*.49,0xB77B81,43);
      if(f!=undefined)diamond(c,start,y+h*.49,2.5,0xE895AB);
   }
   else if(k=="sgTitle")textAt(c,a,x,y,w,23,ivory);
   else if(k=="sgTitleCenter")
   {
      var title=textAt(c,a,x,y,w,20,ivory,"center");
      var sz=(w-title.textWidth)*.40;
      if(sz>12)
      {
         material(c,"sgOrnament",x+3,y+3,sz,22);
         material(c,"sgOrnament",x+w-sz-3,y+3,sz,22);
      }
   }
   else if(k=="sgMark")
   {
      var tint=String(b).charAt(0)=="#"?Number("0x"+String(b).substr(1)):0xF24278;
      var size=Math.min(w,h);
      var mark=sgMark(c,a,x+(w-size)/2,y+(h-size)/2,size,size,tint);
      if(mark!=undefined && size>60)
      {
         mark.filters=[new flash.filters.GlowFilter(0xE12263,.62,11,11,1.7,1,false,false)];
         sgPulse(mark);
      }
   }
   else if(k=="sgPool")
   {
      var v=String(b).split(" ").join("").split("/");
      var available=parseFloat(v[0]);
      var total=parseFloat(v[1]);
      var fraction=0;
      if(total>0 && available>0 && isFinite(total) && isFinite(available))
         fraction=Math.min(1,available/total);
      var extent=Math.max(0,Math.min(w-4,Math.round(fraction*(w-4))));
      textAt(c,a,x,y,w*.39,16,ivory);
      textAt(c,b,x+w*.35,y,w*.65,16,ivory,"right");
      box(c,x,y+27,w,11,0xA57278,82);
      box(c,x+1,y+28,w-2,9,0x291420,100);
      if(extent>0){
         box(c,x+2,y+29,extent,7,0xD43D66,99);
         box(c,x+2,y+29,extent,2,0xFFB2C1,100);
      }
   }
}
function sgChev(c,x,y,d,color)
{
   line(c,x+d*3,y-6,x-d*3,y,color,95);
   line(c,x-d*3,y,x+d*3,y+6,color,95);
}
function sgIcon(c,x,y,mode)
{
   var p=clip(c,"symbol",x,y);
   var co=0xFFDDDE;
   p.lineStyle(1.35,co,98);
   if(mode=="close"){
      p.moveTo(-6,-6);p.lineTo(6,6);p.moveTo(-6,6);p.lineTo(6,-6);
      p.moveTo(-21,-10);p.lineStyle(.65,co,46);p.lineTo(-21,10);
   }
   else if(mode=="fit"){
      for(var i=0;i<4;i++)
      {
         var xx=i%2==1?8:-8;var yy=i>=2?8:-8;
         p.moveTo(xx*.43,yy);p.lineTo(xx,yy);p.lineTo(xx,yy*.43);
      }
   }
   else if(mode=="sgReset"){
      p.moveTo(-6,-2);p.curveTo(-3,-9,4,-5);p.curveTo(10,1,4,6);p.curveTo(0,9,-5,5);
      p.moveTo(-6,-6);p.lineTo(-6,-1);p.lineTo(-1,-1);
   }
   else{
      p.moveTo(-8,-3);p.lineTo(-5,-3);p.lineTo(0,-7);p.lineTo(0,7);p.lineTo(-5,3);p.lineTo(-8,3);p.lineTo(-8,-3);
      if(mode=="audio0"){p.moveTo(4,-3);p.lineTo(10,3);p.moveTo(10,-3);p.lineTo(4,3);}
      else{p.moveTo(4,-4);p.curveTo(8,0,4,4);p.moveTo(7,-7);p.curveTo(14,0,7,7);}
   }
}
function sgInkSwitch(c,w,h,on,b)
{
   var lamp=clip(c,"lamp",w-52,h*.5);
   diamond(lamp,0,0,8,on?0xFFA6BD:0x856473);
   diamond(lamp,0,0,6,on?0xEC155D:0x3E2635);
   diamond(lamp,0,-1,2.8,on?0xFFEBF5:0x927483);
   if(on)lamp.filters=[new flash.filters.GlowFilter(0xED2359,.68,7,7,1.7,1,false,false)];
   textAt(c,b,w-38,(h-22)/2,38,15,on?0xFFF4E9:0xDBBCC4,"center");
}
function sgAttach(slot,id,w,h,mode)
{
   if(id<0){slot._alpha=57;slot.enabled=false;return undefined;}
   var g=clip(slot,"feedback",0,0);
   box(g,0,0,w,h,0xE64075,25);
   if(mode!="sgSwitchOn" && mode!="sgSwitchOff")line(g,5,h-1,w-5,h-1,0xFFB9CA,95);
   highlights[id]=g;
   wire(slot,g,id);
   return g;
}
function sgMetal(c,w,h,active)
{
   var tile=material(c,active?"psqAlchemy_focus":"psqAlchemy_normal",0,0,w,h);
   if(!active)tile._alpha=89;
}
psqTransformPick=function(c,id,x,y,w,h,label,metadata)
{
   var parts=metadata.split("|");
   var active=parts[1]=="active";
   var s=clip(c,"part"+id,x,y);
   sgMetal(s,w,h,active);
   var size=Math.min(41,h*.79);
   material(s,"psqTransform_"+parts[0],7,(h-size)/2,size,size);
   var summary=parts[2];
   if(summary==undefined)summary="";
   textAt(s,label,51,summary.length?4:(h-23)/2,w-59,17,0xFFF0EC);
   if(summary.length){
      textAt(s,summary,51,27,w-57,14,0xF7C9CF);
      if(summary.length>7)s.uxTip=summary;
   }
   if(active){
      var spot=clip(s,"active",id<175?0:w,h/2);
      diamond(spot,0,0,7,0xFFC2CD);
      diamond(spot,0,0,5,0xE74378);
      spot.filters=[d5ThumbGlow];
   }
   sgAttach(s,id,w,h,"part");
};
