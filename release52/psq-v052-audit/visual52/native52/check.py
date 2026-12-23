from pathlib import Path
import json,hashlib
d=json.load(open('../src52/dependencies.json'))
h=lambda b:hashlib.sha256(b).hexdigest()
def check(name,prefix):
 root=Path(name);match=[0,0,0];bad=[]
 for k,v in d.items():
  if not k.startswith(prefix):continue
  f=root/k[len(prefix):]
  if not f.exists():bad.append(f.name);continue
  b=f.read_bytes()
  for i,t in enumerate([b,b.replace(b'\r\n',b'\n').replace(b'\n',b'\r\n'),b.replace(b'\r\n',b'\n')]):
   if h(t)==v:match[i]+=1;break
  else:bad.append(f.name)
 print(name,match,len(bad),bad[:3],len(list((root.parent/'src').rglob('*.cpp'))))
if __name__=='__main__':
 for p in Path('.').glob('cl*/include'):check(p,'common/source/third_party/CommonLibSSE-NG/include/')
 check('hde/src/hde','hde/')
 for f in ['pugi/src/pugixml.cpp','bc/bcdec.h','json.hpp']:
  if Path(f).is_file():print(f,h(Path(f).read_bytes())==d['vendor/'+Path(f).name])
