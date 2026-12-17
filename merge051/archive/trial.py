from base51 import *
import tempfile
with tempfile.TemporaryDirectory(dir='merge051') as folder:
 x=Path(folder).resolve()
 (x/'test').mkdir()
 for k in ['a','b','c']:(x/'test'/k).write_text('123')
 cmd('a',x/'x.7z','test',cwd=x)
 (x/'patch/test').mkdir(parents=True)
 (x/'patch/test/b').write_text('edited')
 (x/'files').write_text('test/b\ntest/c\n')
 cmd('u','-up1q0r2x2y2z2w2',x/'x.7z','@'+str(x/'files'),cwd=x/'patch')
 cmd('x','-o'+str(x/'new'),x/'x.7z',cwd=x)
 print([(p.name,p.read_text()) for p in (x/'new/test').iterdir()])
