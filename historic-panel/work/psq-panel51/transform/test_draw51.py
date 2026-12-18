"""Exercise the production native settings reader, including legacy and mixed outfits."""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

d=Path(__file__).resolve().parent
w=d.parents[1]
sys.path.insert(0,str(w/'psq-native-28-planner/tests'))
from test_outfit_catalog import compile_driver
os.environ['_CL_']=(os.environ.get('_CL_','')+' /utf-8').strip()
with tempfile.TemporaryDirectory(dir=d) as tmp:
    t=Path(tmp)
    compile_driver(d/'test_draw51.cpp',t/'test.exe',[d,w/'psq-perf50/native'])
    subprocess.run([str(t/'test.exe')],cwd=t,check=True)
print('PASS 38 production settings rows, mixed outfit slots, renamed external armor, old/no preset, provider unavailable, optional horn, hair, eyes, rank, stale request; no provider catalog access on draw.')
