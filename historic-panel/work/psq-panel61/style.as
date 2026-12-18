function oct(s,x,y,r,color){
    var cut=r*0.44;s.lineStyle();s.beginFill(color,100);s.moveTo(x-r+cut,y-r);s.lineTo(x+r-cut,y-r);s.lineTo(x+r,y-r+cut);s.lineTo(x+r,y+r-cut);s.lineTo(x+r-cut,y+r);s.lineTo(x-r+cut,y+r);s.lineTo(x-r,y+r-cut);s.lineTo(x-r,y-r+cut);s.lineTo(x-r+cut,y-r);s.endFill();
}
function sigil(c,n,x,y,size){
 var s=clip(c,"sig"+c.getNextHighestDepth(),x,y);s._xscale=s._yscale=size*100;
 var gold=0xECC4B1;s.lineStyle(1.5,gold,100);s.beginFill(0xAD7889,100);
 if(n==1){s.moveTo(0,-13);s.curveTo(-3,-7,-8,0);s.curveTo(-13,13,0,14);s.curveTo(13,13,8,0);s.curveTo(3,-8,0,-13);s.endFill();s.moveTo(-5,4);s.curveTo(-5,9,-1,10);}
 else if(n==2){s.moveTo(-8,-4);s.lineTo(8,-4);s.lineTo(13,12);s.lineTo(-13,12);s.lineTo(-8,-4);s.endFill();s.moveTo(-5,-4);s.lineTo(-5,-8);s.curveTo(-5,-16,0,-15);s.curveTo(5,-15,5,-8);s.lineTo(5,-4);s.moveTo(-7,8);s.lineTo(7,8);}
 else{s.moveTo(0,-15);s.curveTo(2,-3,12,0);s.curveTo(2,3,0,15);s.curveTo(-2,3,-12,0);s.curveTo(-2,-3,0,-15);s.endFill();diamond(s,0,0,3,gold);}s.lineStyle();
}
function upgradeIcon(c,id,x,y,w,h,n){
 var cx=w/2;var cy=h/2;var r=Math.min(w,h)*0.41;
 var g=clip(c,"halo"+c.getNextHighestDepth(),x,y);box(g,-292*layoutX,0,w+292*layoutX,h,0xAB6986,12);box(g,w-2,0,2,h,0xD2A1AC,92);
 textAt(g,"查看强化详情",-159*layoutX,h-15,140*layoutX,12,0xE8BCBF,"right");g._alpha=0;
 var s=clip(c,"upgrade"+c.getNextHighestDepth(),x,y);box(s,0,0,w,h,0x302531,1);
 oct(s,cx,cy,r,0xC29792);oct(s,cx,cy,r-1.4,0x48303F);oct(s,cx,cy,r-4,0x553849);sigil(s,n,cx,cy,r/20);
 oct(s,cx+r-2,cy+r-2,6.5,0xDEB3A4);line(s,cx+r-5,cy+r-2,cx+r+1,cy+r-2,0x3B2734,100);line(s,cx+r-2,cy+r-5,cx+r-2,cy+r+1,0x3B2734,100);
 if(id<0){s._alpha=42;return;}highlights[id]=g;s.index=id;s.onRollOver=function(){_root.hovered=this.index;};s.onRelease=function(){_root.clicked=this.index;};
}
function purchaseSheet(c,x,y,w,h,n){
 var shade=clip(c,"purchaseDim",0,0);box(shade,0,0,1280*layoutX,720*layoutY,0x110C15,86);
 shade.onRelease=function(){};shade.useHandCursor=false;box(shade,x+4,y+6,w,h,0x0D0A10,85);box(shade,x,y,w,h,0x997282,100);box(shade,x+1,y+1,w-2,h-2,0x2B202D,100);
 line(shade,x+37*layoutX,y+204*layoutY,x+w-37*layoutX,y+204*layoutY,0x845D70,72);
 sigil(shade,n,x+47*layoutX,y+39*layoutY,1);
}
function orbit(c,x,y,r,start,end){
 c.lineStyle(1,0xB48691,67);
 for(var j=start;j<=end;j+=2){var t=j*Math.PI/180;if(j==start)c.moveTo(x+r*Math.cos(t),y+r*Math.sin(t));else c.lineTo(x+r*Math.cos(t),y+r*Math.sin(t));}c.lineStyle();
}
