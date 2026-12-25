"""Portable PSQ build entry. Environment changes live only in this process tree."""
from pathlib import Path
import os, sys, subprocess as sp, shutil, ctypes, re

root = Path(__file__).resolve().parent
kit_default = Path(os.environ.get('ProgramFiles(x86)', 'C:/Program Files (x86)')) / 'Windows Kits/10'
def need(ok, what):
    if not ok: raise SystemExit('PSQ build: '+str(what))
def toolroot():
    if os.environ.get('PSQ_MSVC'):
        return Path(os.environ['PSQ_MSVC']).resolve()
    candidates=[]
    if os.environ.get('VCToolsInstallDir'):
        candidates.append(Path(os.environ['VCToolsInstallDir']))
    locator=kit_default.parents[1]/'Microsoft Visual Studio/Installer/vswhere.exe'
    if locator.is_file():
        installed=sp.check_output([locator,'-all','-products','*','-format','value','-utf8','-property','installationPath']).decode('utf-8-sig')
        for path in installed.splitlines():
            candidates.extend((Path(path)/'VC/Tools/MSVC').glob('14.44.*'))
    choices=sorted(p for p in candidates if p.name.startswith('14.44.') and (p/'bin/Hostx64/x64/cl.exe').is_file())
    need(choices,'set PSQ_MSVC to the x64 VC/Tools/MSVC/14.44.x directory')
    return choices[-1].resolve()

def prepare():
    need(os.name=='nt' and sys.maxsize>2**32,'Windows x64 required')
    need(__debug__ and not os.environ.get('PYTHONOPTIMIZE'),'enable assertions')
    need(sys.version_info>=(3,12),'CPython 3.12 or 3.13 required')
    ctypes.windll.kernel32.SetErrorMode(0x0001|0x0002)
    ms=toolroot()
    need(re.fullmatch(r'14\.44\.\d+',ms.name),'MSVC 14.44.x required. Got '+str(ms))
    kit=Path(os.environ.get('PSQ_WINDOWS_SDK',kit_default)).resolve()
    versions=sorted((p.name for p in (kit/'Include').glob('10.0.*') if (kit/'bin'/p.name/'x64/rc.exe').is_file() and (kit/'Lib'/p.name/'um/x64/kernel32.lib').is_file()),key=lambda v:tuple(map(int,v.split('.'))))
    need(versions,'Windows SDK 10 x64 missing')
    version=os.environ.get('PSQ_SDK_VERSION',versions[-1])
    need(version in versions,version)
    bin=ms/'bin/Hostx64/x64'
    for exe in ['cl','lib','link','dumpbin']:need((bin/(exe+'.exe')).is_file(),bin/exe)
    ansi=Path(os.environ.get('PSQ_ASAN_ROOT',ms)).resolve()
    join=lambda paths:os.pathsep.join(map(str,paths))
    inc=[ms/'include',*(kit/'Include'/version/n for n in ('ucrt','shared','um','winrt'))]
    lib=[ms/'lib/x64',*(kit/'Lib'/version/n/'x64' for n in ('ucrt','um'))]
    for p in inc+lib:need(p.is_dir(),p)
    if ansi!=ms:inc.append(ansi/'include');lib.append(ansi/'lib/x64')
    for name in ('CL','_CL_','LINK','_LINK_'):os.environ.pop(name,None)
    os.environ.update(PATH=join([bin,ansi/'bin/Hostx64/x64',kit/'bin'/version/'x64',Path(sys.executable).parent,os.environ['PATH']]),
        INCLUDE=join(inc),LIB=join(lib),VSLANG='1033',PSQ_MSVC=str(ms),PSQ_WINDOWS_SDK=str(kit),PSQ_SDK_VERSION=version,
        PYTHONHASHSEED='0',PYTHONUTF8='1',PYTHONDONTWRITEBYTECODE='1',PSQ_TOOLCHAIN_READY='1')
    os.environ.setdefault('PSQ_DEPS',str(root.parent/'deps'))
    os.environ.setdefault('PSQ_ASSETS',str(root.parent/'assets'))
    os.environ.setdefault('PSQ_INKV5',str(root.parent/'InkV5'))
    os.environ.setdefault('SEVENZIP',shutil.which('7z') or str(Path(os.environ.get('ProgramFiles','C:/Program Files'))/'7-Zip/7z.exe'))
    print('PSQ | MSVC',ms.name,'SDK',version,'Python',sys.version.split()[0],flush=True)
def main():
    prepare()
    jobs={'build':'clean_build.py','test':'lab/test.py','sdk':'sdk.py','native':'build.py','extra':'extra.py','check':'library.py'}
    need(len(sys.argv)>1 and sys.argv[1] in jobs,'choose '+', '.join(jobs))
    name=sys.argv[1]
    args=sys.argv[2:]
    if name in ('build','test','sdk'):
        need(args,'provide an unused output directory')
        args[0]=str(Path(args[0]).resolve())
    if name=='sdk':
        deps=Path(os.environ['PSQ_DEPS']).resolve()
        os.environ.update(COMMONLIB_ROOT=str(deps/'common'),PSQ_COMMON_SRC=str(deps/'common/source/third_party/CommonLibSSE-NG/src'),PSQ_HDE_SRC=str(deps/'hde'))
    if name=='test':
        need(shutil.which('clang_rt.asan_dynamic-x86_64.dll') or any((Path(d)/'clang_rt.asan_dynamic-x86_64.dll').is_file() for d in os.environ['PATH'].split(';')),'MSVC AddressSanitizer x64 required')
    return sp.call([sys.executable,'-X','utf8','-B','-u',root/jobs[name],*args],cwd=root)
if __name__=='__main__':sys.exit(main())
