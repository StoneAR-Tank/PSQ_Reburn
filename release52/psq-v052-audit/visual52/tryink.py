from pathlib import Path
import subprocess
r=Path('src52')
d=Path('inktest');d.mkdir(exist_ok=True)
N=(r/'main/native').resolve();T=d.resolve()
(d/'InkRepair.h').write_text((N/'InkRepair.h').read_text('utf8').replace('std::isfinite(n)','std::isfinite(static_cast<double>(n))'),'utf8')
s=(r/'lab/current/extract.py').read_text('utf8')
exec(s[s.index("src=(N/'TattooPaint22.inc'"):].splitlines()[0] if False else '\n'.join(s.splitlines()[43:48]))
ov=d/'overlay.inc'
ov.write_text(ov.read_text('utf8').replace('Entry e(female,node);','Entry e{female,node};'),'utf8')
bat=next(Path('C:/Program Files (x86)/Microsoft Visual Studio').glob('*/*/VC/Auxiliary/Build/vcvars64.bat'))
(d/'run.cmd').write_text(f'@call "{bat}" >nul\n@cl /O1 /nologo /EHsc /utf-8 /std:c++latest /Zc:preprocessor /I. /I"{N}" ../src52/lab/current/overlay-test.cpp /Fe:test.exe && test.exe\n')
subprocess.run(['cmd','/d','/c','run.cmd'],cwd=d,check=True)


