"""Read-only adapter for the frozen Rev70 lab, no game runtime, assets or game profile writes."""
import hashlib,json,subprocess,tempfile,pathlib,sys,os
from pathlib import Path
WORK=Path(__file__).resolve().parent
SRC=Path.home()/'Documents/Codex/PSQ-Animation/outputs/PSQ-Ground-Gaits-Rev70'
PROBES=('check','protected','trace','trails','brakes','swaps','halts','accents','releases','sweep')
def sha(file):
    with file.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def reference(tmp):
    base=SRC.parents[1]
    src=base/'tools/locomotion-v70/testbench'
    work=base/'work/locomotion-v2'
    rc=(src/'frozen.rc').read_text('utf-8').replace('../../rev50/',(work/'rev50').as_posix()+'/').replace('../../rev69/',(work/'rev69').as_posix()+'/')
    (tmp/'fixture.rc').write_text(rc,'utf8')
    (tmp/'compile.cmd').write_text(r'''@echo off
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
rc.exe /nologo /fo reference.res fixture.rc || exit /b 2
cl.exe /nologo /O2 /fp:precise /MT /EHsc /std:c++20 /utf-8 /W3 /DUNICODE /D_UNICODE /DNOMINMAX /DWIN32_LEAN_AND_MEAN "%~1" reference.res /Fe:frozen.exe || exit /b 3
frozen.exe
exit /b %errorlevel%
''','ascii')
    subprocess.run(['cmd','/d','/c','compile.cmd',src/'frozen.cpp'],cwd=tmp,check=True,timeout=240)
    assert (tmp/'frozen.bin').stat().st_size>0
def main():
    dst=WORK/'runs'/'movement'
    dst.mkdir(exist_ok=True,parents=True)
    expected=dict(line.split('  ',1)[::-1] for line in (SRC/'SHA256.txt').read_text('utf-8-sig').splitlines() if line)
    for k,h in expected.items():
        assert (SRC/k).resolve().is_relative_to(SRC) and sha(SRC/k)==h,k
    exe=SRC/'Helena-Courtyard-Rev70.exe'
    assert expected[exe.name]==sha(exe) and 'Walk_Runway_Rev70.hkx' in expected
    results={}
    for name in PROBES:
        # Explicit non-window, non-recording paths in testbench/main.cpp. No changes to sealed Rev70.
        with tempfile.TemporaryDirectory(dir=dst) as tmp:
            if name=='protected':reference(Path(tmp))
            p=subprocess.run([exe,'--'+name],cwd=tmp,timeout=480,creationflags=subprocess.CREATE_NO_WINDOW)
            f=Path(tmp)/'studio-test.log'
            log=f.read_bytes() if f.exists() else b''
            (dst/(name+'.log')).write_bytes(log)
            assert p.returncode==0 and log and b'FAIL' not in log,(name,p.returncode,log[-300:])
            if name in ('check','protected'):
                assert log.splitlines()==(SRC/(name+'-native.log')).read_bytes().splitlines(),name
            results[name]=dict(lines=len(log.splitlines()),sha256=hashlib.sha256(log).hexdigest())
            print(name,results[name]['lines'],log.splitlines()[-1][:100],flush=True)
    for k,h in expected.items():assert sha(SRC/k)==h,k
    (dst/'results.json').write_text(json.dumps(dict(exe=sha(exe),sealed=len(expected),checks=results,shipped=False),indent=2),'utf8')
if __name__=='__main__':main()
