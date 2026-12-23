"""Produce a clean, path-independent CommonLib archive for the release link.
Read only the pinned source sets and SDK. No replacement in an existing library.
Run from the x64 MSVC 14.44 Native Tools environment. See README.md.
"""
import os,subprocess as sp,sys,json,hashlib
from pathlib import Path
if not __debug__:raise SystemExit('Assertions required')
def digest(files,root):
    rows={p.relative_to(root).as_posix():hashlib.sha256(p.read_bytes()).hexdigest() for p in files}
    return hashlib.sha256(json.dumps(rows,sort_keys=True).encode()).hexdigest()
def hde_and_sdk():
    sdk=Path(os.environ['COMMONLIB_ROOT']).resolve()
    src=Path(os.environ['PSQ_COMMON_SRC']).resolve()
    hde=Path(os.environ['PSQ_HDE_SRC']).resolve()
    include=sdk/'source/third_party/CommonLibSSE-NG/include'
    cpp=sorted(src.rglob('*.cpp'))
    assert len(cpp)==len(set(p.stem.lower() for p in cpp))==515
    assert digest(cpp,src)=='208258b0b36744d86270e9aa983168fe9786e8c012fa3251350e6d3d01970a1d','CommonLib src'
    assert digest([p for p in hde.rglob('*') if p.is_file() and p.suffix in ('.cpp','.h','.c')],hde)=='f6dca09cd31c97aad2f09ea0125e4893cd7dc9327b5dcf46432d3e023e9ab7b0','MinHook hde'
    return sdk,src,hde,include,cpp
def main():
    dest=Path(sys.argv[1]).resolve()
    sdk,src,hde,include,cpp=hde_and_sdk()
    packages=[]
    for path in ('d/directxmath/2024.02','d/directxtk/24.2.0','s/spdlog/v1.16.0','x/xbyak/v7.06'):
        inc,=(sdk/'packages'/path).glob('*/include')
        packages.append(inc)
    packages[0]/='directxmath'
    dest.mkdir(parents=True)
    def run(*args):
        sp.run(list(map(str,args)),check=True,cwd=dest)
    macros='HAS_SKYRIM_MULTI_TARGETING=1 ENABLE_SKYRIM_SE=1 ENABLE_SKYRIM_AE=1 SKSE_SUPPORT_XBYAK=1 SKSE_SUPPORT_PATCH_SAFETY=1 SPDLOG_COMPILED_LIB SPDLOG_USE_STD_FORMAT SPDLOG_WCHAR_TO_UTF8_SUPPORT NDEBUG'.split()
    # The source tree can be inside the SDK. MSVC takes the first matching path.
    maps=['/experimental:deterministic','/pathmap:'+str(dest)+'=Build','/pathmap:'+str(src)+'=CommonLibSrc','/pathmap:'+str(sdk)+'=SDK','/pathmap:'+str(hde)+'=HDE']
    flags='/nologo /c /MD /O2 /W3 /std:c++23preview /utf-8 /EHsc /permissive- /bigobj /external:W0 /fp:contract /fp:except- /guard:cf- /Zc:enumTypes /Zc:preprocessor /Zc:templateScope /we4715 /wd4005 /wd4068 /wd4200 /wd4201'.split()
    flags+=maps+['/I'+str(include),'/I'+str(hde),'/DCOMMONLIB_VERSION="unknown"']+['/D'+k for k in macros]+['/external:I'+str(p)for p in packages]
    pch=dest/'SDK52.h'
    pch.write_bytes(b'#pragma system_header\n#include "SKSE/Impl/PCH.h"\n')
    (dest/'PCH52.cpp').write_bytes(b'#include "SDK52.h"\n')
    flags+=['/FpSDK52.pch','/I'+str(dest)]
    run('cl',*flags,'/YcSDK52.h','PCH52.cpp')
    run('cl','/nologo','/MD','/O2','/c','/DNDEBUG',*maps,hde/'hde64.c')
    for i in range(0,len(cpp),32):
        print('SDK',i,'of',len(cpp),flush=True)
        run('cl',*flags,'/MP4','/YuSDK52.h','/FISDK52.h',*cpp[i:i+32])
    objects=['PCH52.obj','hde64.obj']+[p.stem+'.obj'for p in cpp]
    assert len(list(dest.glob('*.obj')))==len(objects)
    (dest/'sdk.rsp').write_text('\n'.join('"'+p+'"'for p in objects),encoding='utf8')
    run('lib','/nologo','/out:commonlibsse-ng.lib','@sdk.rsp')
    print('SDK PASS',len(objects),flush=True)
if __name__=='__main__':main()
