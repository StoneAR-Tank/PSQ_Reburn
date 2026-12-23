from pathlib import Path
import os,sys
r=Path.cwd()
os.chdir('../native52')
sys.path.insert(0,str(Path.cwd()))
from env52 import *
run('cl','/nologo','/O2','/std:c++20','/EHsc','vram.cpp','dxgi.lib','d3d11.lib',cwd=r)
