from env52 import *
for f in ['pugixml.cpp','pugixml.hpp','pugiconfig.hpp']:
 for rev in ['v1.16','v1.15']+subprocess.check_output(['git','-C','pugihist','log','--format=%H','--','src/'+f]).decode().splitlines():
  try:raw=Path('pugi16/src' if rev=='v1.16' else 'pugi/src',f).read_bytes() if rev.startswith('v') else subprocess.check_output(['git','-C','pugihist','show',rev+':src/'+f])
  except:continue
  if install('vendor/'+f,raw):
   print(f,rev);break
 else:print('No match',f)
