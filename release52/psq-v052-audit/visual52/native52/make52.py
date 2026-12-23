from env52 import *
import sys
for v in sys.argv[1:]:
 if v=='spd':
  out=next(sdk.glob('packages/s/spdlog/*/*'))/'lib';out.mkdir(exist_ok=True)
  run('cl','/MP3','/nologo','/c','/MD','/EHsc','/O2','/std:c++23preview','/utf-8','/Zc:preprocessor','/DNDEBUG','/DSPDLOG_COMPILED_LIB','/DSPDLOG_USE_STD_FORMAT','/DSPDLOG_WCHAR_TO_UTF8_SUPPORT','/I'+str(out.parent/'include'),*[str(f) for f in (base/'spd/src').glob('*.cpp') if not f.name.startswith('bundled')],cwd=out)
  run('lib','/nologo','/out:spdlog.lib',*out.glob('*.obj'),cwd=out)
 elif v in ('ostim','sexlab'):run('python','-B','build.py','--compile',v)
 else:
  p=base/v[1:]
  run('link','/nologo','/dll','/machine:x64','/map:appearance.map','/out:PSQAppearance.dll','PSQAppearance.obj','pugixml.obj','PSQAppearance.res',os.environ['PSQ_COMMONLIB52'],next(sdk.glob('packages/s/spdlog/*/*/lib/spdlog.lib')),*[s+'.lib' for s in 'advapi32 bcrypt d3d11 d3dcompiler dbghelp dxgi ole32 shell32 user32 version'.split()],cwd=p)
