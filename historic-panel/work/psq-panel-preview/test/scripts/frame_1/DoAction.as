
function probe(){
 return displayedPage+"|"+clicked+"|"+hovered+"|"+(panel.emblem==undefined?0:Math.round(panel.emblem._width))+"|"+(meters[0]==undefined?-1:Math.round(meters[0]._xscale))+"|"+(meters[1]==undefined?-1:Math.round(meters[1]._xscale))+"|"+(meters[0]==undefined?-1:Math.round(meters[0].glint._x));
}
function paint(ops,page,focus){clicked=-1;hovered=-1;present(ops,focus,page);return probe();}
function changeMeters(a,b,c,d){setMeters(a,b,c,d);return probe();}
var api=flash.external.ExternalInterface;
api.addCallback("probe",_root,probe);api.addCallback("paint",_root,paint);api.addCallback("meters",_root,changeMeters);

api.addCallback("highlight",_root,setFocus);
