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
(d/'run.cmd').write_text(f'@call "{bat}" >nul\n@cl /Od /nologo /EHsc /utf-8 /std:c++latest /Zc:preprocessor /I. /I"{N}" overlay-test.cpp /Fe:test.exe && test.exe\n')
for f in (d/'player.inc',d/'overlay.inc',r/'lab/current/overlay-test.cpp'):
 text=f.read_text('utf8')
 if f.suffix=='.cpp':
  text=text[:text.index('struct Task {')]+"""struct Task {
 int result;
 Task(int n):result(n){}
 operator int() const{return result;}
 int await_resume()const{return result;}
};
"""+text[text.index('struct Value{'):]
 (d/f.name).write_text(text.replace('co_await ','').replace('co_return ','return '),'utf8')
subprocess.run(['cmd','/d','/c','run.cmd'],cwd=d,check=True)



