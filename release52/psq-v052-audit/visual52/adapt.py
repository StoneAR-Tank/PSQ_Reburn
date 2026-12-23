from pathlib import Path
p=Path('fixink.py');s=p.read_text('utf8').replace('file.write_bytes(s.encode())',r"file.write_bytes(s.replace('\n','\r\n').encode())")
p.write_text(s,'utf8')
p=Path('tryink.py');s=p.read_text('utf8').replace('subprocess.run([', '''for f in (d/'player.inc',d/'overlay.inc',r/'lab/current/overlay-test.cpp'):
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
subprocess.run([''').replace('../src52/lab/current/overlay-test.cpp','overlay-test.cpp')
Path('syncink.py').write_text(s,'utf8')
