from merge import *
fw=sys.argv[1] if False else None
"""Verify the staged spell, effect and inherited properties with an isolated xEdit session."""
from pathlib import Path
import ctypes
import shutil
import subprocess
import sys
import time
from ctypes import wintypes

here = Path(__file__).resolve().parent
sys.path.insert(0,str(Path.home()/"Documents/Codex/Tools/Skyrim-Codex-Adapter"))
from skyrim import context, providers
c = context()
fw=sys.argv[1]
run=D/('xedit-'+fw)
data = run/"Data"
scripts = run/"Edit Scripts"
data.mkdir(exist_ok=True,parents=True)
scripts.mkdir(exist_ok=True)
def stage(src, dst):
    if dst.exists() and dst.stat().st_size == src.stat().st_size and dst.stat().st_mtime_ns == src.stat().st_mtime_ns:
        return
    shutil.copy2(src,dst)
stage(here.parents[1]/"familiar038-audit/xedit/SSEEdit.exe",run/"SSEEdit.exe")
masters = ["Skyrim.esm","Update.esm","Heels Sound.esm","SexLab.esm","PSQ PlayerSuccubusQuest.esm"]
if fw=='11_OStim':masters.remove('SexLab.esm')
for name in masters[:-1]:
    src = Path(providers(name,c)[0]["path"])
    stage(src,data/name)
name=core
stage(here/sha(F/fw/name),data/name)
(run/"plugins.txt").write_text("".join("*"+f+"\n" for f in masters),"utf8")
report = run/"verify.txt"
if report.exists(): report.unlink()
(scripts/"VerifyResume.pas").write_text("""unit VerifyResume;
function Initialize: integer;
var g,r:IInterface; n,i:integer; f,spell,fx,effectRef,vm,props,prop,target:IInterface; outp:TStringList;
begin
outp:=TStringList.Create;
for i:=0 to FileCount-1 do if SameText(GetFileName(FileByIndex(i)),'PSQ PlayerSuccubusQuest.esm') then f:=FileByIndex(i);
if Assigned(f) then begin
g:=GroupBySignature(f,'SNDR'); n:=0;
for i:=0 to ElementCount(g)-1 do begin
r:=ElementByIndex(g,i);
if (Pos('PSQVelvet',EditorID(r))=1) or (Pos('PSQRCRose',EditorID(r))=1) then begin
n:=n+1;
if Check(r)<>'' then outp.Add('soundError='+Check(r));
end;
end;
outp.Add('sounds='+IntToStr(n));
spell:=MainRecordByEditorID(GroupBySignature(f,'SPEL'),'PSQExternalResumeSpell046');
fx:=MainRecordByEditorID(GroupBySignature(f,'MGEF'),'PSQExternalResumeEffect046');
effectRef:=LinksTo(ElementByPath(spell,'Effects\\[0]\\EFID'));
outp.Add('target='+EditorID(effectRef));
outp.Add('spellErrors='+Check(spell));
outp.Add('effectErrors='+Check(fx));
vm:=ElementByPath(fx,'VMAD\\Scripts\\[0]');
outp.Add('script='+GetElementEditValues(vm,'scriptName'));
props:=ElementByPath(vm,'Properties');
for i:=0 to ElementCount(props)-1 do begin
prop:=ElementByIndex(props,i);
outp.Add(GetElementEditValues(prop,'propertyName')+'='+GetElementEditValues(prop,'Value\\Object Union\\Object v2\\FormID'));
end;
end;
outp.SaveToFile('OUTFILE');outp.Free;Result:=0;
end;end.""".replace("OUTFILE",str(report)),"utf8")
args = [str(run/"SSEEdit.exe"),"-SSE","-D:"+str(data)+"\\","-P:"+str(run/"plugins.txt"),"-I:"+str(Path(c["profile_dir"])/"Skyrim.ini"),"-NoBSA","-nobuildrefs","-IKnowWhatImDoing","-autoload","-autoexit","-script:VerifyResume.pas",name]
si=subprocess.STARTUPINFO();si.dwFlags=subprocess.STARTF_USESHOWWINDOW
proc=subprocess.Popen(args,cwd=run,startupinfo=si)
user=ctypes.windll.user32
cb=ctypes.WINFUNCTYPE(wintypes.BOOL,wintypes.HWND,wintypes.LPARAM)
def windows(parent=0):
    rows=[]
    @cb
    def visit(h,_):
        pid=wintypes.DWORD();user.GetWindowThreadProcessId(h,ctypes.byref(pid))
        if pid.value == proc.pid:
            cls=ctypes.create_unicode_buffer(128);text=ctypes.create_unicode_buffer(200)
            user.GetClassNameW(h,cls,128); user.GetWindowTextW(h,text,200)
            rows.append((h,cls.value,text.value))
        return True
    if parent:user.EnumChildWindows(parent,visit,0)
    else:user.EnumWindows(visit,0)
    return rows
try:
    for _ in range(65):
        if report.exists() or proc.poll() is not None:break
        for h,cls,title in windows():
            if cls in ("TfrmFileSelect","TfrmModuleSelect","TfrmSelection","TfrmTip","TfrmModGroupSelect"):
                for button,_,label in windows(h):
                    if label.replace("&","").lower() in ("ok","close"):user.PostMessageW(button,0xF5,0,0)
        time.sleep(0.6)
    if not report.exists(): raise RuntimeError("No xEdit report: "+str([(c,t) for _,c,t in windows()]))
    result=report.read_text(encoding="utf-8-sig",errors="replace");print(result)
    assert 'sounds=29' in result and 'soundError=' not in result
    assert "target=PSQExternalResumeEffect046" in result and "script=PSQResumeEffect046" in result
    assert "spellErrors=\n" in result and "effectErrors=\n" in result
finally:
    if proc.poll() is None:proc.terminate()
