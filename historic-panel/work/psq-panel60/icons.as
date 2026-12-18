function upgradeIcon(c,id,x,y,w,h){
    var s=clip(c,"upgrade"+c.getNextHighestDepth(),x,y);
    box(s,0,0,w,h,0x25202B,1);
    var cx=w/2;var cy=h/2;
    diamond(s,cx,cy,15,0xA57289);
    diamond(s,cx,cy,13,0x412E40);
    var g=clip(s,"focus",0,0);
    diamond(g,cx,cy,13,0x995B78);g._alpha=0;
    line(s,cx-7,cy+1,cx,cy-6,0xF6CBDC,100);
    line(s,cx,cy-6,cx+7,cy+1,0xF6CBDC,100);
    line(s,cx-4,cy+3,cx,cy-1,0xDCA7C2,100);
    line(s,cx,cy-1,cx+4,cy+3,0xDCA7C2,100);
    diamond(s,cx,cy+7,1.5,0xE5B4C9);
    if(id<0){s._alpha=42;return;}
    highlights[id]=g;s.index=id;
    s.onRollOver=function(){_root.hovered=this.index;};
    s.onRelease=function(){_root.clicked=this.index;};
}
function purchaseSheet(c,x,y,w,h){
    var shade=clip(c,"purchaseDim",0,0);
    box(shade,0,0,1280*layoutX,720*layoutY,0x100D16,83);
    shade.onRelease=function(){};shade.useHandCursor=false;
    box(shade,x+5,y+6,w,h,0x100E15,90);
    box(shade,x,y,w,h,0xA07488,100);box(shade,x+1,y+1,w-2,h-2,0x2C2430,100);
    box(shade,x+1,y+1,w-2,66*layoutY,0x372B38,100);
    diamond(shade,x+w-41*layoutX,y+33*layoutY,10,0xAE798F);
    diamond(shade,x+w-41*layoutX,y+33*layoutY,7,0x372B38);
}

