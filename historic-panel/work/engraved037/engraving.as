function strokePath(d,p,color,weight){
 d.lineStyle(weight,color,100);d.moveTo(p[0],p[1]);
 for(var j=2;j<p.length;j+=2)d.lineTo(p[j],p[j+1]);d.lineStyle();
}
function plate(d,p,tone){
 d.beginFill(tone,100);d.moveTo(p[0],p[1]);for(var j=2;j<p.length;j+=2)d.lineTo(p[j],p[j+1]);d.lineTo(p[0],p[1]);d.endFill();
}
function sigil(c,n,x,y,size){
 var d=clip(c,"engraving"+c.getNextHighestDepth(),x,y);d._xscale=d._yscale=size*100;
 var light=0xE3D9C3;var mid=0xACA591;var shadow=0x696C64;var cut=0x242927;
 if(n==6){
 // Horned skull in profile: brow socket, notched nasal bones and open lower jaw.
 plate(d,[-20,-15,-6,-11,-13,-19,1,-12,8,-10,10,-6,20,-1,18,3,10,4,5,2,0,5,-4,12,-12,17,-9,7,-13,5,-10,-1,-17,-5,-9,-6],mid);
 plate(d,[-20,-15,-4,-9,7,-9,10,-6,4,-6,-2,-4,-6,-6],light);
 plate(d,[-7,-4,3,-6,1,-1,-5,1],cut);
 strokePath(d,[3,4,7,7,16,5,11,10,4,10,0,8,-5,14,-12,18],light,1.6);
 strokePath(d,[-12,3,-6,2,-8,7,-10,9],shadow,1.4);
 strokePath(d,[11,-3,18,0,15,1],cut,1.4);
 }else if(n==4){
 // Vascular heart: a tapered muscle with forked vessels and incised arteries.
 plate(d,[-10,-5,-6,-9,-1,-9,4,-12,9,-8,12,-1,10,7,4,15,-1,18,-8,11,-13,2],mid);
 plate(d,[-9,-7,-10,-15,-7,-17,-4,-10,0,-10,-2,-17,2,-19,5,-11,10,-14,12,-11,7,-6],light);
 strokePath(d,[-11,-1,-5,-5,1,-3,3,1,1,7,0,14],light,1.7);strokePath(d,[3,1,7,3,9,6],cut,1.4);
 strokePath(d,[0,7,-5,4,-8,4],cut,1.2);strokePath(d,[-10,5,-6,12,-1,16],shadow,1.2);
 }else if(n==1){
 // A split mineral cluster: planes of different brightness define the facets.
 plate(d,[-11,4,-10,-12,-4,-6,0,-19,5,-14,5,-3,13,-10,11,7,0,18],mid);
 plate(d,[0,-19,2,-11,0,14,-4,-5],light);plate(d,[2,-11,5,-14,4,0,0,14],shadow);
 plate(d,[-10,-12,-5,-4,-2,10,-7,4],shadow);plate(d,[13,-10,8,2,2,12,7,-3],light);
 strokePath(d,[-12,8,-1,18,11,11],light,1.2);
 }else if(n==5){
 // Recurved bow, taut string and diagonal shaft.
 strokePath(d,[-15,13,-15,8,-10,8,-6,3,-4,-5,3,-10,10,-11,13,-15,17,-14],mid,3.1);
 strokePath(d,[-15,13,-10,9,-6,5,-5,-1],light,1.3);strokePath(d,[3,-10,10,-12,13,-15],light,1.2);
 strokePath(d,[-15,13,2,2,17,-14],shadow,1.25);
 strokePath(d,[-9,-9,11,11],light,1.7);plate(d,[13,13,6,11,10,9,11,6],light);
 strokePath(d,[-8,-8,-12,-8,-14,-11,-11,-11,-12,-14,-9,-12,-8,-8],mid,1.3);
 }else if(n==2){
 // A balance with suspended metal pans.
 strokePath(d,[0,-18,0,11,-7,16,7,16,0,11],light,2);
 strokePath(d,[-15,-6,-12,-8,11,-12,15,-10],mid,2.4);
 strokePath(d,[-12,-7,-18,4,-7,4,-12,-7],mid,1.2);plate(d,[-19,4,-6,4,-9,8,-15,8],light);
 strokePath(d,[11,-11,6,0,17,0,11,-11],mid,1.2);plate(d,[5,0,18,0,15,4,9,4],light);
 }else{
 // Dividers laid across a graduated arc.
 d.lineStyle(1.4,mid,100);d.moveTo(-14,5);d.curveTo(-1,18,14,3);d.lineStyle();
 for(var i=0;i<5;i++){var t=(42+i*23)*Math.PI/180;strokePath(d,[13*Math.cos(t),13*Math.sin(t),16*Math.cos(t),16*Math.sin(t)],shadow,1.2);}
 plate(d,[-2,-12,-15,17,-10,12,1,-8],light);plate(d,[2,-12,13,17,12,9,5,-8],mid);
 diamond(d,1,-12,4.2,light);diamond(d,1,-12,1.8,cut);strokePath(d,[1,-16,1,-19],light,2);
 }
}
function upgradeIcon(c,id,x,y,w,h,n){
 var cx=w/2;var cy=h/2;var g=clip(c,"incision"+c.getNextHighestDepth(),x,y);
 line(g,2,h-4,w-3,h-4,0xD9C29E,90);line(g,2,h-7,2,h-4,0xD9C29E,90);g._alpha=0;
 var s=clip(c,"engravedKey"+c.getNextHighestDepth(),x,y);box(s,0,0,w,h,0x252A28,1);
 sigil(s,id==77?6:n,cx,cy,Math.min(w,h)/43);
 if(id<0){s._alpha=42;return;}highlights[id]=g;wire(s,g,id);
}

