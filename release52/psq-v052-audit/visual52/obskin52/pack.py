from verify import *
dest=root.parents[3]/'outputs'/'PSQ-Reburn-v0.52-BodyProviders-FOMOD.zip'
with zipfile.ZipFile(dest,'w',zipfile.ZIP_DEFLATED,compresslevel=1) as z:
 for k,p in sorted(files.items(),key=lambda t:(t[0].startswith('30_OSuite/'),t[0])):
  assert p.suffix.lower() not in ('.psc','.cpp','.py','.bak','.ps1','.obj')
  z.write(p,k)
with zipfile.ZipFile(dest) as z:
 assert len(z.namelist())==len(set(k.lower() for k in files))
 assert z.testzip() is None
 for k,p in files.items():
  if k.startswith(('30_OSuite/','fomod/')):assert z.read(k)==p.read_bytes()
print(dest,dest.stat().st_size,len(files))
