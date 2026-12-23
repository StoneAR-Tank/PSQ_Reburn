"""Run the engine-independent tests with the installed MSVC AddressSanitizer."""
import ctypes
from build import *
def run():
    ctypes.windll.kernel32.SetErrorMode(0x0001|0x0002)
    ms=Path("C:/Program Files (x86)/Microsoft Visual Studio/2019/BuildTools/VC/Tools/MSVC/14.29.30133")
    sdk=Path("C:/Program Files (x86)/Windows Kits/10")
    binary=ms/'bin/Hostx64/x64'
    if not (binary/'clang_rt.asan_dynamic-x86_64.dll').exists():raise RuntimeError('Install matching MSVC ASan runtime')
    os.environ.update(PATH=os.pathsep.join(map(str,[binary,sdk/'bin/10.0.19041.0/x64',os.environ['PATH']])),
        INCLUDE=os.pathsep.join(map(str,[ms/'include',*(sdk/'Include/10.0.19041.0'/x for x in ['ucrt','shared','um','winrt'])])),
        LIB=os.pathsep.join(map(str,[ms/'lib/x64',*(sdk/'Lib/10.0.19041.0'/x/'x64' for x in ['ucrt','um'])])),
        ASAN_OPTIONS='detect_leaks=0:halt_on_error=1:abort_on_error=1',VSLANG='1033')
    include=stage('ostim')/'main/native'
    for name in ('fabric','stage','driver'):
        out=WORK/(name+'-checked.exe')
        sp.run([binary/'cl.exe','/nologo','/O2','/MT','/Z7','/fsanitize=address','/EHsc','/permissive-',
           '/Zc:preprocessor','/utf-8','/std:c++latest','/W4','/I'+str(include),'/I'+str(PROJECT),
           str(LIVE/'tests'/(name+'.cpp')),'/Fe:'+str(out),'/Fo:'+name+'-checked.obj','/link','/DEBUG','/INCREMENTAL:NO'],
           cwd=WORK,check=True)
        sp.run([out],cwd=WORK,check=True)
        print('ASan OK',name,flush=True)
if __name__=='__main__':run()
