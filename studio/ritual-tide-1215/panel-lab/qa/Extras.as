_root.uxUseClickQueue=true;
function dbgMouse(){
  var n=scarletTarget();
  return String(n)+"|"+_root.hovered+"|"+_root.clicked+"|"+_root.ratio+"|"+_root.uxWheel+"|"+_root._xmouse+"|"+_root._ymouse+"|"+_root.sgStep;
}
function dbgNext(){return String(uxNextClick());}
function dbgZero(){_root.uxWheel=0;return "ok";}
uiApi.addCallback("pointer",_root,dbgMouse);
uiApi.addCallback("next",_root,dbgNext);
uiApi.addCallback("zero",_root,dbgZero);
function dbgWheelMode(mode,delta){
   _root.sgWheelMode=mode;
   d5Wheel.onMouseWheel(delta);
   return String(_root.uxWheel);
}
uiApi.addCallback("wheelTick",_root,dbgWheelMode);
