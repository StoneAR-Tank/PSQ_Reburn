from check import *
import subprocess as sp,zipfile,io,sys
def test(rev,write=False):
 z=zipfile.ZipFile(io.BytesIO(sp.check_output(['git','-C','history','archive','--format=zip',rev,'include','src'])))
 bad=[];prefix='common/source/third_party/CommonLibSSE-NG/'
 for k,v in d.items():
  if not k.startswith(prefix):continue
  f=k[len(prefix):]
  if f not in z.namelist():bad.append(f);continue
  raw=z.read(f)
  cr=raw.replace(b'\r\n',b'\n').replace(b'\n',b'\r\n')
  if h(raw)!=v:
   raw=cr
   if h(raw)!=v:bad.append(f)
  if write:
   p=Path('sdk/source/third_party/CommonLibSSE-NG')/f
   p.parent.mkdir(exist_ok=True,parents=True);p.write_bytes(raw)
 print(rev,len(bad),bad[:5])
 return bad
for arg in sys.argv[1:]:test(arg.strip('+'),arg.startswith('+'))
