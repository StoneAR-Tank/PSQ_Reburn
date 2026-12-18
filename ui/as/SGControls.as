function sgRange(c,k,id,x,y,w,h,a,b,role)
{
   var r=clip(c,"rail"+c.getNextHighestDepth(),x,y);
   c.liveRail=r;
   var trx=role=="sgTrx";
   var bodyRail=role=="sgBodyRail";
   var framed=bodyRail || role=="";
   if(framed)sgMetal(r,w,h+(h<44?10:8),false);
   var volume=role=="sgVolume";
   var parts=String(b).split("|");
   var lo=Number(parts[2]);
   var hi=Number(parts[3]);
   var step=Number(parts[4]);if(!(step>0) || !isFinite(step))step=1;
   if(!isFinite(lo))lo=0;
   if(!isFinite(hi) || hi<lo)hi=lo;
   var inset=framed?26:18;
   var span=w-2*inset;
   var baseline=trx?h*.62:framed?Math.max(30,h-13):h-16;
   if(trx){
      // Leave the top left open for the independent on/off switch.
      box(r,0,h*.37,w,h*.63,0x000000,0);
      box(r,w*.52,0,w*.48,h*.37,0x000000,0);
   }else{
      box(r,0,0,w,h,0x000000,0);
      textAt(r,bodyRail?String(a).split(" (%)")[0]:a,framed?22:12,framed?(h<44?6:8):2,w-123,framed && h<44?15:16,ivory);
   }
   box(r,inset-2,baseline-4,span+4,9,0xAD7384,85);
   box(r,inset-1,baseline-3,span+2,7,0x150919,100);
   var fill=clip(r,"filled",inset,baseline-3);
   box(fill,0,0,span,6,0xCF2059,100);
   box(fill,0,0,span,2,0xFF8299,98);
   var df=Number(parts[5]);
   for(var i=1;h>=44 && i<30;i++){
      var tick=i%5==0?6:3;
      box(r,inset+span*i/30,baseline-tick-7,.8,tick,0xE09BB0,45);
   }
   if(parts.length>5 && df>=0 && df<=1 && hi>lo){
      box(r,inset+span*df-.6,baseline-(framed?7:10),1.2,framed?13:16,0xFFD6DD,98);
      diamond(r,inset+span*df,baseline-(framed?7:11),framed?2:3,0xFFBED8);
   }
   diamond(r,inset,baseline,4,0x965A6E);
   diamond(r,inset+span,baseline,4,0x965A6E);
   if(trx){
      textAt(r,"0.25",inset,baseline+15,68,13,0xE6BCC3);
      textAt(r,"1.00",inset+span*df-36,baseline+15,72,13,0xFFCFDF,"center");
      textAt(r,"3.00",w-inset-64,baseline+15,64,13,0xE6BCC3,"right");
   }
   var tip=clip(r,"tip",inset,baseline);
   diamond(tip,0,0,trx?11:(framed?6:8),0xFFD9E6);
   diamond(tip,0,0,trx?9:(framed?4.5:6),0x510A2E);
   diamond(tip,0,0,trx?7:(framed?3:4),0xF50059);
   diamond(tip,-1,-1,trx?3.5:(framed?1.3:2),0xFFF3FD);
   if(!framed)tip.filters=[d5ThumbGlow];
   r.travel=span;r.originX=inset;
   r.saved=Math.min(1,Math.max(0,Number(parts[1])));
   if(!isFinite(r.saved))r.saved=0;
   r.position=function(){return Math.max(0,Math.min(1,(this._xmouse-this.originX)/this.travel));};
   r.preview=function(f){
      this.livePosition=f;
      var v=lo+Math.round((hi-lo)*f/step)*step;
      v=Math.min(hi,Math.max(lo,v));
      var qty=Math.round(v*100);
      var display=String(qty/100);
      if(trx)display=String(Math.floor(qty/100))+"."+(qty%100<10?"0":"")+String(qty%100)+" ×";
      else if(bodyRail || volume || String(a).indexOf("%")>=0)display=display+" %";
      if(this.valueText==undefined)this.valueText=textAt(this,display,framed?w-151:w-143,trx?1:framed?(h<44?5:7):1,129,trx?26:17,0xFFE3EF,"right");
      else uxReplaceText(this.valueText,display);
      if(this.heightField!=undefined && this.heightField._parent!=undefined)
         uxReplaceText(this.heightField,String(qty/100)+"%");
      f=hi>lo?(v-lo)/(hi-lo):0;
      this.filled._xscale=100*f;
      this.tip._x=this.originX+this.travel*f;
   };
   r.track=function(){
      this.preview(this.position());
      this.onMouseMove=function(){if(this.down)this.preview(this.position());};
   };
   if(bodyRail){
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
   r.preview(r.saved);
   if(id<0){r._alpha=45;r.enabled=false;return;}
   var glow=clip(r,"hover",0,0);
   box(glow,inset,baseline-4,span,8,0xFF8FB3,32);
   highlights[id]=glow;
   wire(r,glow,id);
   r.uxTip=sgRailHint;
   if(parts.length>5 && df>=0 && df<=1){
      var defaultValue=Math.round((lo+df*(hi-lo))*100)/100;
      r.uxTip+="     "+sgStrings[2]+" "+defaultValue+(bodyRail || volume?" %":"");
   }
}

setting=function(c,k,id,x,y,w,h,a,b,role,stable)
{
   if(b==undefined || b==null || String(b)=="null")b="";
   if(role==undefined)role="";
   var sub=role=="sgSub" || role=="sgSubOn";
   var active=role=="selectedTab" || role=="selected" || role=="sgSubOn" || role=="choice";
   var on=role=="sgSwitchOn" || role=="toggleOn";
   var sw=on || role=="sgSwitchOff" || role=="toggleOff";
   var arrow=role=="sgLess" || role=="sgMore" || role=="sgFold";
   var icon=role=="sgReset" || role=="close" || role=="audio1" || role=="audio0" || role=="fit";
   var ink=String(role).substr(0,3)=="ink";
   if(k=="range"){
      sgRange(c,k,id,x,y,w,h,a,b,role);return;
   }
   if(k!="tab" && role=="" && String(b).length==7 && String(b).charAt(0)=="#")role="sgColor";
   var slot=clip(c,"key"+c.getNextHighestDepth(),x,y);
   slot.closeKey=role=="close";
   box(slot,0,0,w,h,0x140A13,0);
   var center=h*.5;
   if(role=="" && w<83 && b==""){
      sgMetal(slot,w,h,false);
      textAt(slot,a,2,center-11,w-4,17,ivory,"center");
   }else if(role=="sgTap"){
      slot.uxTip=sgStrings[1];
   }else if(String(role).substr(0,6)=="sgMark"){
      sgMetal(slot,w,h,b!="");
      sgMark(slot,role.substr(6),9,1,h+6,h-2,0xF57198);
      textAt(slot,a,55,center-11,w-135,16,ivory);
      if(b!="")textAt(slot,b,w-76,center-10,64,15,0xFFE0E8,"right");
   }else if(icon){
      sgIcon(slot,w*.5,center,role);
      slot.uxTip=role=="sgReset"?sgStrings[2]:role=="close"?sgStrings[3]:role=="fit"?sgStrings[4]:role=="audio1"?sgStrings[5]:sgStrings[6];
   }
   else if(arrow){
      if(role=="sgFold" && w>40)textAt(slot,sgStrings[7],1,center-10,w-2,16,ivory,"center");
      else sgChev(slot,w/2,center,role=="sgLess"?1:-1,0xFFD3D5);
   }
   else if(ink){
      var chosen=role.indexOf("Chosen")>=0;
      var enabled=role.indexOf("On")>=0;
      box(slot,0,0,w,h,chosen?0xE785A8:0x784854,chosen?88:58);
      box(slot,1,1,w-2,h-2,chosen?0x53112F:0x240C1D,100);
      sgMark(slot,b,(w-45)/2,4,45,45,enabled?0xFF618B:0xC48790);
      textAt(slot,a,2,h-27,w-4,15,0xFFE4EC,"center");
      diamond(slot,w-11,12,5,enabled?0xFFC4D2:0x8A5867);
      diamond(slot,w-11,12,3.5,enabled?0xFF0B58:0x211420);
   }
   else if(sw){
      textAt(slot,a,0,center-11,w-70,16,ivory);
      sgInkSwitch(slot,w,h,on,b);
   }
   else if(sub || k=="tab"){
      if(sub && b=="active")active=true;
      sgMetal(slot,w,h,active);
      textAt(slot,a,5,center-(sub?10:12),w-10,sub?15:y<90?20:16,active?0xFFF4F2:0xF4D8D5,"center");
      if(active){
         var gem=clip(slot,"pin",w*.5,h);
         diamond(gem,0,0,sub?4:6,0xFFF0EF);
         diamond(gem,0,0,sub?3:5,0xFF4073);
         gem.filters=[d5ThumbGlow];
         sgPulse(gem);
      }
   }else if(role=="sgChoice" || role=="sgColor" || role=="sgPlain"){
      var labelW=Math.min(w*.48,Math.max(w*.25,String(a).length*16+16));
      // Keep the preset and all four headwear controls on a shared left edge.
      if(stable=="SG:p3" || String(stable).indexOf("SG:h")==0)labelW=w*.25;
      textAt(slot,a,0,center-11,labelW-4,16,ivory);
      var wide=w-labelW;
      var t=material(slot,"psqAlchemy_normal",labelW,0,wide,h);
      t._alpha=83;
      if(role=="sgColor"){
         var paint=clip(slot,"paint",labelW+12,center-8);
         box(paint,-1,-1,28,18,0xD68DA0,99);
         box(paint,0,0,26,16,parseInt(String(b).substr(1),16),100);
         textAt(slot,b,labelW+42,center-11,wide-51,16,ivory,"center");
      }else if(role=="sgPlain"){
         textAt(slot,b,labelW+10,center-11,wide-20,16,ivory,"center");
      }else{
         slot.stepLeft=labelW+13;slot.stepRight=w-13;
         var chevs=clip(slot,"arrows",0,0);
         sgChev(chevs,labelW+13,center,1,0xF0B5C6);
         sgChev(chevs,w-13,center,-1,0xF0B5C6);
         textAt(slot,b,labelW+22,center-11,wide-44,16,ivory,"center");
      }
      if(String(b).length>11)slot.uxTip=b;
   }else if(role=="sgQuiet"){
      textAt(slot,a,1,center-10,w-2,15,0xF8D9D7,"center");
   }else{
      sgMetal(slot,w,h,active || role=="confirm");
      if(role=="danger")box(slot,4,2,w-8,h-4,0x780B25,34);
      if(role=="sgPlay")sgIcon(slot,25,center,"audio1");
      if(role=="sgSelector"){
         slot.stepLeft=14;slot.stepRight=w-14;
         sgChev(slot,14,center,1,0xF7C1CA);
         sgChev(slot,w-14,center,-1,0xF7C1CA);
      }
      if(b=="" || b=="›" || b=="‹" || role=="sgPlay"){
         var border=role=="sgPlay"?34:role=="sgSelector"?25:9;
         textAt(slot,a,border,center-11,w-border-(role=="sgPlay"?6:border),17,ivory,"center");
         if(b=="›" || b=="‹")sgChev(slot,w-12,center,b=="›"?-1:1,0xF7C1CA);
      }else if(role=="choice" && w>=300){
         var margin=Math.min(96,Math.max(62,uxTranslate(b).length*16+20));
         textAt(slot,a,margin,center-11,w-margin*2,17,ivory,"center");
         c.valueField=textAt(slot,b,w-margin+3,center-10,margin-15,15,0xFFD5DC,"right");
      }else{
         var split=w*.60;
         if(role=="choice")split=w-79;
         textAt(slot,a,12,center-11,split-18,16,ivory);
         c.valueField=textAt(slot,b,split,center-11,w-split-12,16,0xFFD5DC,"right");
      }
   }
   sgAttach(slot,id,w,h,role);
};
var sgOldGlow=glowTo;
glowTo=function(g,v)
{
   if(_root.sgMotion==0){delete g.onEnterFrame;g._alpha=v;return;}
   sgOldGlow(g,v);
};
var sgOldFooter=footer;
footer=function()
{
   if(controller){sgOldFooter();return;}
   if(panel.hint!=undefined)panel.hint.removeMovieClip();
   var hint=panel.createEmptyMovieClip("hint",40000);
   hint._x=32*layoutX;
   hint._y=689*layoutY;
   var items=panel.hintTRX?sgRangeKeys:sgGeneralKeys;
   var left=0;
   for(var i=0;i<items.length;i++){
      left+=d5KeyCap(hint,items[i][0],left)+8;
      var lbl=textAt(hint,items[i][1],left,-1,170,14,0xE6C0C6);
      left+=lbl.textWidth+24;
   }
   textAt(hint,"PSQ    ·    REBURN",1002*layoutX,-1,205*layoutX,14,0xC38E9A,"right");
};
