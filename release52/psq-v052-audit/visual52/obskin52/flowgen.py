import sys,os
from pathlib import Path
r=Path.cwd()
os.chdir('../native52')
sys.path.insert(0,str(Path.cwd()))
from env52 import *
run('cl','/nologo','/O2','/EHsc','/std:c++20','flowgen.cpp',cwd=r)
run(r/'flowgen.exe',cwd=r)
