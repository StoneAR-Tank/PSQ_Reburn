from pathlib import Path
import os, subprocess
here=Path(__file__).resolve().parent
vs=Path(os.environ['ProgramFiles(x86)'])/'Microsoft Visual Studio/2022/BuildTools/VC/Auxiliary/Build/vcvars64.bat'
sdk=Path(os.environ['COMMONLIB_ROOT'])
common=sdk/'source/third_party/CommonLibSSE-NG'
lib=Path(os.environ.get('PSQ_COMMONLIB52',sdk/'source/build/windows/x64/release/commonlibsse-ng.lib'))
out=here/'build'
out.mkdir(exist_ok=True)
packages=[next((sdk/'packages'/path).glob('*/include')) for path in ('d/directxmath/2024.02','d/directxtk/24.2.0','s/spdlog/v1.16.0','x/xbyak/v7.06')]
macros='HAS_SKYRIM_MULTI_TARGETING=1 ENABLE_SKYRIM_SE=1 ENABLE_SKYRIM_AE=1 SKSE_SUPPORT_XBYAK=1 SKSE_SUPPORT_PATCH_SAFETY=1 SPDLOG_COMPILED_LIB SPDLOG_USE_STD_FORMAT SPDLOG_WCHAR_TO_UTF8_SUPPORT'.split()
inc=[common/'include',packages[0]/'directxmath',*packages[1:]]
libs='advapi32 bcrypt d3d11 d3dcompiler dbghelp dxgi ole32 shell32 user32 version'.split()
flags='/nologo /std:c++23preview /MD /EHsc /O2 /Z7 /bigobj /utf-8 /DNDEBUG /Zc:preprocessor /Zc:enumTypes /permissive- /guard:cf /LD'.split()
line=subprocess.list2cmdline(['cl',*flags,*('/D'+s for s in macros),*('/I'+str(f) for f in inc),here/'guard/PSQGraphGuard.cpp',here/'guard/Identity.cpp','/link','/DLL','/machine:x64','/out:PSQGraphGuard.dll','/guard:cf','/DEBUG:FULL','/OPT:REF,ICF','/INCREMENTAL:NO','/PDBALTPATH:PSQGraphGuard.pdb',lib,packages[1].parent/'lib/DirectXTK.lib',packages[2].parent/'lib/spdlog.lib',*(s+'.lib' for s in libs)])
(out/'build.cmd').write_text(f'@echo off\ncall "{vs}" >nul || exit /b 1\n{line} || exit /b 1\ndumpbin /exports PSQGraphGuard.dll\n',encoding='ascii')
with (out/'compile.log').open('wb') as fp:
    result=subprocess.run(['cmd','/d','/c','build.cmd'],cwd=out,stdout=fp,stderr=subprocess.STDOUT)
print((out/'compile.log').read_bytes().decode('utf-8','replace')[:2000])
raise SystemExit(result.returncode)
