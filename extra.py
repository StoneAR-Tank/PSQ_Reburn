from pathlib import Path
import subprocess as sp,os,sys
root=Path(__file__).resolve().parent
sdk=Path(os.environ['COMMONLIB_ROOT'])
common=sdk/'source/third_party/CommonLibSSE-NG'
lib=Path(os.environ.get('PSQ_COMMONLIB52',sdk/'source/build/windows/x64/release/commonlibsse-ng.lib'))
packages=[next((sdk/'packages'/path).glob('*/include')) for path in ('d/directxmath/2024.02','d/directxtk/24.2.0','s/spdlog/v1.16.0','x/xbyak/v7.06')]
flags='/nologo /std:c++23preview /MD /EHsc /O2 /bigobj /utf-8 /DNDEBUG /Zc:preprocessor /Zc:enumTypes /permissive- /LD'.split()
macros='HAS_SKYRIM_MULTI_TARGETING=1 ENABLE_SKYRIM_SE=1 ENABLE_SKYRIM_AE=1 SKSE_SUPPORT_XBYAK=1 SKSE_SUPPORT_PATCH_SAFETY=1 SPDLOG_COMPILED_LIB SPDLOG_USE_STD_FORMAT SPDLOG_WCHAR_TO_UTF8_SUPPORT NOMINMAX'.split()
inc=[common/'include',packages[0]/'directxmath',*packages[1:],Path(os.environ['PSQ_DEPS'])/'vendor']
libs='advapi32 bcrypt d3d11 d3dcompiler dbghelp dxgi ole32 shell32 user32 version'.split()
out=root/'out/extras';out.mkdir(parents=True,exist_ok=True)
for dll,src in [('PSQTDFCompatibility',['tdf/PSQTDFCompatibility.cpp']),('PSQElementFX',['element/plugin.cpp','element/nif.cpp','element/dds.cpp'])]:
 sp.run(['cl',*flags,*('/D'+s for s in macros),*('/I'+str(f) for f in inc),*[root/'extras'/x for x in src],'/link','/DLL','/machine:x64','/out:'+dll+'.dll','/PDBALTPATH:'+dll+'.pdb',lib,packages[1].parent/'lib/DirectXTK.lib',packages[2].parent/'lib/spdlog.lib',*(s+'.lib' for s in libs)],cwd=out,check=True)
sp.run([sys.executable,root/'lab/h1auto/build_guard.py'],check=True)
