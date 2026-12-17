import os
from pathlib import Path
import shutil,subprocess as sp,ctypes as c,time
from ctypes import wintypes as wt
w=Path(__file__).resolve().parent
ref=w.parents[2]/'ubefuta038/xedit'
import tempfile
tmp=tempfile.TemporaryDirectory(dir=Path.home()/'Documents/Codex/psq501')
job=Path(tmp.name)
data=job/'Data'
script_dir=job/'Edit Scripts'
data.mkdir(parents=True,exist_ok=True)
script_dir.mkdir(exist_ok=True)
exe=job/'SSEEdit.exe'
if not exe.exists():shutil.copy2(ref/'SSEEdit.exe',exe)
shutil.copy2(next(Path(os.environ['PSQ_MODS']).glob('*USSEP*/Skyrim.esm')),data/'Skyrim.esm')
shutil.copytree(ref/'Data/Strings',data/'Strings',dirs_exist_ok=True)
core='PSQ Menu Sounds.esp'
shutil.copyfile(w/"Data"/core,data/core)
plugins=job/'plugins.txt'
plugins.write_text('*Skyrim.esm\n*'+core+'\n',encoding='utf8')
report=w/'xedit-sounds.txt'
report.unlink(missing_ok=True)
code='''unit CheckPSQVelvet;
function Initialize: integer;
var f,g,r:IInterface; i,c,errors:integer; ed,problem:string; rows:TStringList;
begin
 Result := 0;
 rows := TStringList.Create;
 for i := 0 to FileCount-1 do begin
  if SameText(GetFileName(FileByIndex(i)),'PSQ Menu Sounds.esp') then f:=FileByIndex(i);
 end;
 g := GroupBySignature(f,'SNDR');
 c := 0;
 errors := 0;
 for i := 0 to ElementCount(g)-1 do begin
  r := ElementByIndex(g,i);
  ed := EditorID(r);
  if (Pos('PSQVelvet',ed)=1) then begin
   rows.Add(ed);
   Inc(c);
   problem := Check(r);
   if problem<>'' then begin rows.Add(ed+'='+problem);Inc(errors);end;
  end;
 end;
 rows.Add('CHECKED='+IntToStr(c));
 rows.Add('ERRORS='+IntToStr(errors));
 rows.SaveToFile('REPORT');
 rows.Free;
end;
end.'''.replace('REPORT',str(report))
script=script_dir/'CheckPSQVelvet.ssepas'
script.write_text(code,encoding='utf8')
startup=sp.STARTUPINFO()
startup.dwFlags|=sp.STARTF_USESHOWWINDOW
startup.wShowWindow=0
ini=job/'Skyrim.ini'
shutil.copyfile(Path(os.environ['PSQ_TEST_INI']),ini)
args=[str(exe),'-SSE','-D:'+str(data)+'\\','-P:'+str(plugins),'-I:'+str(ini),'-R:'+str(w/'SSEEdit.log'),'-NoBSA','-nobuildrefs','-IKnowWhatImDoing','-autoload','-autoexit','-script:'+str(script),core]
with (w/'xedit-process.log').open('w') as log:
    child=sp.Popen(args,cwd=job,startupinfo=startup,stdout=log,stderr=sp.STDOUT)
    user=c.windll.user32
    callback=c.WINFUNCTYPE(wt.BOOL,wt.HWND,wt.LPARAM)
    def windows(parent=None):
        found=[]
        def capture(handle,_):
            pid=wt.DWORD()
            user.GetWindowThreadProcessId(handle,c.byref(pid))
            if pid.value==child.pid:
                label=c.create_unicode_buffer(400); cls=c.create_unicode_buffer(100)
                user.GetWindowTextW(handle,label,400)
                user.GetClassNameW(handle,cls,100)
                found.append((handle,cls.value,label.value))
            return True
        if parent:user.EnumChildWindows(parent,callback(capture),0)
        else:user.EnumWindows(callback(capture),0)
        return found
    seen=set()
    try:
        for _ in range(40):
            if child.poll() is not None or report.exists():break
            for h,cls,label in windows():
                children=windows(h)
                if (h,len(children)) not in seen:
                    print(cls,label,[(k,v) for _,k,v in children if v][:20],flush=True)
                    seen.add((h,len(children)))
                    if cls in ('TfrmFileSelect','TfrmModuleSelect','TfrmSelection','TfrmTip','TfrmModGroupSelect'):
                        for ch,k,v in children:
                            if v.replace('&','').lower() in ('ok','close'):
                                user.PostMessageW(ch,0xf5,0,0)
            time.sleep(1)
    finally:
        if child.poll() is None:child.terminate()
        child.wait(timeout=10)
assert report.exists()
print(report.read_text())
assert 'CHECKED=11' in report.read_text() and 'ERRORS=0' in report.read_text()



