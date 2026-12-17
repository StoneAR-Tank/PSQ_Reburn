// Emulator-only render hook. Never shipped: build.py adds it only to preview movies.
function uiProbe()
{
   return "ready|" + typeof _root.present;
}
function uiPaint(ops, page, aspect, focus, roles)
{
   _root.present(ops,focus,page,aspect,roles);
   return cellsBuilt + "|" + cellsKept;
}
function uiFocus(id)
{
   setFocus(id);
   return String(uxFocus);
}
var uiApi = flash.external.ExternalInterface;
uiApi.addCallback("probe",_root,uiProbe);
uiApi.addCallback("paint",_root,uiPaint);
uiApi.addCallback("focus",_root,uiFocus);

function uiDbg(){var s=_root.d5Dbg;_root.d5Dbg='';return s+'|wheel='+_root.uxWheel;}
uiApi.addCallback('dbg',_root,uiDbg);
