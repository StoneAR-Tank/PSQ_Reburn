"""Build both PSQ variants against PSQ's SE/AE CommonLib, without auxiliary project caches."""
from pathlib import Path
import subprocess
import sys
import os

root = Path(__file__).resolve().parent
sdk = Path(os.environ['COMMONLIB_ROOT'])
lib = Path(os.environ.get('PSQ_COMMONLIB52',sdk/'source/build/windows/x64/release/commonlibsse-ng.lib'))

def build_library():
    env = dict(os.environ, XMAKE_GLOBALDIR=str(sdk/'xmake-global'), XMAKE_PKG_INSTALLDIR=str(sdk/'packages'))
    subprocess.run([sdk/'xmake/xmake.exe','-j','4','commonlibsse-ng'],cwd=sdk/'source',env=env,check=True)

def build(variant,phase,queue=False):
    if variant not in ('sexlab','ostim'):
        raise ValueError(variant)
    if not queue:subprocess.run([sys.executable,root/'main/sync.py','--check'],check=True)
    out = root/variant
    native = out/'native'
    obj = out/('PSQSceneQueue.obj' if queue else 'PSQAppearance.obj')
    rc = obj.with_suffix('.res')
    def run(args):
        subprocess.run(args,cwd=out,check=True)
    packages=[]
    for path in ('d/directxmath/2024.02','d/directxtk/24.2.0','s/spdlog/v1.16.0','x/xbyak/v7.06'):
        inc, = (sdk/'packages'/path).glob('*/include')
        packages.append(inc)
    if phase!='--link':
        flags='/nologo /c /std:c++23preview /MD /EHsc /O2 /bigobj /utf-8 /DNDEBUG /Zc:preprocessor /Zc:enumTypes /permissive-'.split()
        macros='HAS_SKYRIM_MULTI_TARGETING=1 ENABLE_SKYRIM_SE=1 ENABLE_SKYRIM_AE=1 SKSE_SUPPORT_XBYAK=1 SKSE_SUPPORT_PATCH_SAFETY=1 SPDLOG_COMPILED_LIB SPDLOG_USE_STD_FORMAT SPDLOG_WCHAR_TO_UTF8_SUPPORT'.split()
        inc=[sdk/'source/third_party/CommonLibSSE-NG/include',packages[0]/'directxmath',*packages[1:]]
        if queue:
            native=root/'main/queue'
            if variant=='ostim':
                macros.append('PSQ_QUEUE_OSTIM=1')
                inc.append(Path(os.environ['OSTIM_ROOT']))
        else:
            run(['cl',*flags,root/'vendor/pugixml.cpp','/Fo'+str(out/'pugixml.obj')])
        run(['cl',*flags,*('/D'+s for s in macros),*('/I'+str(p) for p in inc),native/obj.with_suffix('.cpp').name,'/Fo'+str(obj)])
        if not queue:run(['rc','/fo',rc,native/'PSQAppearance.rc'])
    if phase!='--compile':
        libs='advapi32 bcrypt d3d11 d3dcompiler dbghelp dxgi ole32 shell32 user32 version'.split()
        extras=[] if queue else [out/'pugixml.obj',rc]
        run(['link','/nologo','/dll','/machine:x64','/out:'+str(obj.with_suffix('.dll')),obj,*extras,lib,
             packages[1].parent/'lib/DirectXTK.lib',packages[2].parent/'lib/spdlog.lib',*(s+'.lib' for s in libs)])

if __name__=='__main__':
    args=sys.argv[1:]
    queue='--queue' in args
    if queue:args.remove('--queue')
    phase=args.pop(0) if args and args[0] in ('--compile','--link') else ''
    if not phase:
        raise SystemExit('Explicit --compile / --link only. Use the release CommonLib library.')
    for variant in args or ['sexlab','ostim']:
        print(variant,flush=True)
        build(variant,phase,queue)
