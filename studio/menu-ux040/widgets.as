function uxTranslate(value){
   var str=String(value);
   if(uxLang=="sc")return str;
   var exact=labels["_"+str];
   if(exact!=undefined)return exact;
   // Translate complete label components around numeric values and separators.
   var out="";var word="";
   for(var i=0;i<=str.length;i++){
      var ch=str.charAt(i);var cp=str.charCodeAt(i);
      if((cp>=0x3400 && cp<=0x9fff)||(cp>=0x3040 && cp<=0x30ff)){word+=ch;continue;}
      if(word.length){
         var known=labels["_"+word];
         out+=known==undefined?word:known;word="";
      }
      out+=ch;
   }
   return out;
}
function uxText(c,str,x,y,w,h,size,color,align,wrap){
   str=uxTranslate(str);
   if(str.length==0 || w<=0)return;
   var fieldName="label"+c.getNextHighestDepth();
   c.createTextField(fieldName,c.getNextHighestDepth(),x-2,y-2,w+4,h+4);
   var f=c[fieldName];f.selectable=false;f.mouseWheelEnabled=false;
   var embedded=true;
   for(var i=0;i<str.length;i++){if(uxChars.indexOf(str.charAt(i))<0){embedded=false;break;}}
   var pixels=Math.round(size*uxFontScale*10)/10;
   var fmt=new TextFormat(embedded?"PSQ Engraved":"$EverywhereFont",pixels,color);
   fmt.align=align==undefined?"left":align;f.embedFonts=true;
   f.multiline=wrap;f.wordWrap=wrap;f.setNewTextFormat(fmt);f.text=str;
   if(!wrap && f.textWidth>w){
      fmt.size=Math.max(pixels*.76,pixels*(w-2)/f.textWidth);
      f.setTextFormat(fmt);f.setNewTextFormat(fmt);
   }
   if(!wrap && f.textWidth>w){
      var low=0;var high=str.length;
      while(low<high){var mid=Math.ceil((low+high)/2);f.text=str.substr(0,mid)+"…";if(f.textWidth<=w)low=mid;else high=mid-1;}
      f.text=str.substr(0,low)+"…";
      var tip=clip(c,"tip"+c.getNextHighestDepth(),x,y);
      box(tip,0,0,w,h,0,0);tip.tipText=str;tip.useHandCursor=false;
      // Interactive rows already own their mouse handler; use their tooltip there.
      if(c.index!=undefined){c.uxTip=str;tip.removeMovieClip();}
      else {tip.onRollOver=function(){uxShowTip(this.tipText);};tip.onRollOut=function(){uxHideTip();};}
   }
}
function uxHideTip(){if(_root.uxHint!=undefined)_root.uxHint.removeMovieClip();}
function uxShowTip(str){
   uxHideTip();var c=clip(_root,"uxHint",0,0);
   c._xscale=100*uxStage/layoutX;c._yscale=100*uxStage/layoutY;
   var w=850*layoutX;box(c,212*layoutX,607*layoutY,w,50,0x21131e,98);
   uxText(c,str,220*layoutX,611*layoutY,w-16,45,16,ivory,"left",true);
}
var engravedTitleText=textAt;
textAt=function(c,str,x,y,w,size,color,align){uxText(c,str,x,y,w,Math.ceil(size*1.65),size,color,align,false);};
footer=function(){
   if(panel==undefined)return;
   if(panel.hint!=undefined)panel.hint.removeMovieClip();
   var hint=panel.createEmptyMovieClip("hint",40000);hint._x=54*layoutX;hint._y=673*layoutY;
   textAt(hint,controller?uxPad:uxKeys,0,0,1160*layoutX,14,muted);
};
function uxScroll(c,id,x,y,w,h,value,max){
   var rail=clip(c,"scroll"+id,x-3,y);box(rail,0,0,w+6,h,0x38232f,80);
   var thumb=clip(rail,"thumb",2,0);var len=Math.max(22,h*9/(9+max));box(thumb,0,0,w+2,len,0xba788c,95);
   thumb._y=(h-len)*value/max;
   rail.drag=function(){var p=Math.max(0,Math.min(1,(this._ymouse-len/2)/(h-len)));thumb._y=p*(h-len);_root.scrollRatio=p;};
   rail.onPress=function(){this.drag();this.onMouseMove=this.drag;};
   rail.onRelease=rail.onReleaseOutside=function(){this.drag();delete this.onMouseMove;_root.clicked=id;_root.releaseStamp=getTimer();};
}
var uxWire=wire;
wire=function(slot,g,id){
   uxWire(slot,g,id);
   var over=slot.onRollOver;var out=slot.onRollOut;
   slot.onRollOver=function(){over.call(this);if(this.uxTip!=undefined)uxShowTip(this.uxTip);};
   slot.onRollOut=function(){out.call(this);uxHideTip();};
};

var uxSetFocus=setFocus;
setFocus=function(id){uxFocus=id;uxSetFocus(id);};
var uxFinalWire=wire;
wire=function(slot,g,id){
   uxFinalWire(slot,g,id);
   slot.onRollOver=function(){_root.hovered=this.index;if(this.index!=uxFocus)glowTo(g,55);if(this.uxTip!=undefined)uxShowTip(this.uxTip);};
   slot.onRollOut=function(){glowTo(g,this.index==uxFocus?100:0);uxHideTip();};
};
function uxPress(id){
   var g=highlights[id];
   if(g!=undefined){g._alpha=100;glowTo(g,55);}
}
