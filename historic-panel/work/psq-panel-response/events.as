var cached={};var focusedGlow=-1;function releasedAgo(){return getTimer()-_root.releaseStamp;}
function glowTo(g,to){
 if(g==undefined)return;
 g.goal=to;
 if(g._alpha==to)return;
 g.fromAlpha=g._alpha;g.since=getTimer();
 g.onEnterFrame=function(){var f=Math.min(1,(getTimer()-this.since)/70);this._alpha=this.fromAlpha+(this.goal-this.fromAlpha)*f;if(f>=1)delete this.onEnterFrame;};
}
function setFocus(id){
 if(focusedGlow!=id)glowTo(highlights[focusedGlow],0);
 focusedGlow=id;glowTo(highlights[id],100);
}
function wire(slot,g,id){
 slot.index=id;g._alpha=0;
 slot.onRollOver=function(){_root.hovered=this.index;setFocus(this.index);};
 slot.onRollOut=function(){if(focusedGlow==this.index)setFocus(-1);};
 slot.onPress=function(){var at=getTimer();this.down=true;this._alpha=74;_root.pressID=this.index;_root.feedbackMs=getTimer()-at;if(this.travel!=undefined)this.track();};
 slot.onDragOut=function(){this._alpha=100;setFocus(-1);};
 slot.onDragOver=function(){this._alpha=74;setFocus(this.index);};
 slot.onReleaseOutside=function(){this.down=false;this._alpha=100;setFocus(-1);if(this.travel!=undefined)this.preview(this.saved);delete this.onMouseMove;};
 slot.onRelease=function(){this.down=false;this._alpha=100;if(this.travel!=undefined){_root.ratio=this.position();this.preview(_root.ratio);}delete this.onMouseMove;_root.releaseStamp=getTimer();_root.clicked=this.index;};
}

