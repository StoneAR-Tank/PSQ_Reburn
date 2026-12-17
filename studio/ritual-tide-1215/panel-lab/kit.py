from pathlib import Path
import re,json,shutil
w=Path(__file__).resolve().parent
n=w.parent/'sexlab/native'
demo=w.parent.parent/'scarlet-local50'
base=w.parent.parent/'ritual-r2/sexlab/native'
catalog=json.loads((demo/'catalog.js').read_text('utf8').split('=',1)[1].strip().rstrip(';'))
def put(file,s):file.write_text(s,encoding='utf-8',newline='\n')
def read(file):return file.read_text(encoding='utf-8-sig')
def replace(file,a,b,num=1):
 f=file if isinstance(file,Path) else n/file
 s=read(f)
 if num is not None: assert s.count(a)==num,(f.name,a[:90],s.count(a))
 put(f,s.replace(a,b))
def cut(file,a,b,ins):
 f=file if isinstance(file,Path) else n/file
 s=read(f); i=s.index(a);j=s.index(b,i+1)
 put(f,s[:i]+ins+s[j:])
def before(file,marker,x):replace(file,marker,x+'\n'+marker)
def after(file,marker,x):replace(file,marker,marker+'\n'+x)
