from pathlib import Path
import sys,os
r=Path.cwd()
N=r/'flow52/ostim/ostim/native'
s=(N/'GameplayFlow.inc').read_text('utf8')
Path('paths.inc').write_text(s[s.index('std::string InkFileV5'):s.index('RE::BSFixedString TattooTexture')],'utf8')
os.chdir('../native52')
sys.path.insert(0,str(Path.cwd()))
from env52 import *
run('cl','/nologo','/std:c++latest','/utf-8','/EHsc','/I'+str(N),'flowmock.cpp',cwd=r)
run(r/'flowmock.exe',cwd=r)
