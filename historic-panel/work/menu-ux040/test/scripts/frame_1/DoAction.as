
function probe(){
 return displayedPage+"|"+clicked+"|"+hovered+"|"+(panel.emblem==undefined?0:Math.round(panel.emblem._width))+"|"+(meters[0]==undefined?-1:Math.round(meters[0]._xscale))+"|"+(meters[1]==undefined?-1:Math.round(meters[1]._xscale))+"|"+(meters[0]==undefined?-1:Math.round(meters[0].glint._x))+"|"+_root.ratio+"|"+panel._x+"|"+panel._y+"|"+panel._xscale+"|"+panel._yscale+"|"+backdrop._width+"|"+backdrop._height;
}
function paint(ops,page,aspect){clicked=-1;hovered=-1;present(ops,0,page,aspect);return probe();}
Stage.scaleMode="exactFit";
function changeMeters(a,b,c,d){setMeters(a,b,c,d);return probe();}
var api=flash.external.ExternalInterface;
api.addCallback("probe",_root,probe);api.addCallback("paint",_root,paint);api.addCallback("meters",_root,changeMeters);

function stats(){return cellsBuilt+"|"+cellsKept+"|"+liquidGoal+"|"+liquidValue+"|"+meters[1].ink._width;} api.addCallback("stats",_root,stats);