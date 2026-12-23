from env52 import *
r=Path('../src52').resolve()
N=(r/'main/native')
T=base/'overlaylab'
T.mkdir(exist_ok=True)
s=(r/'lab/current/extract.py').read_text('utf8')
exec('\n'.join(s.splitlines()[43:48]))
run('cl','/nologo','/EHsc','/utf-8','/std:c++latest','/Zc:preprocessor','/I.','/I'+str(N),r/'lab/current/overlay-test.cpp','/Fe:test.exe',cwd=T)
run(T/'test.exe',cwd=T)
