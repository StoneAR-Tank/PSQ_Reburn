from env52 import *
out=base/'lib52'
units=(out/'sdk.rsp').read_text().splitlines()
keep=[u for u in units if u.lower()!='"hkstringptr.obj"']
assert len(keep)==516
(out/'exact.rsp').write_text('\n'.join(keep))
run('lib','/nologo','/out:exact.lib','@exact.rsp',cwd=out)
assert b'hkstringptr.obj' not in (out/'exact.lib').read_bytes().lower()
for k,v in d.items():
 if k.startswith('common/source/') and not k.endswith('/hkStringPtr.cpp'):
  assert h((sdk/k[7:]).read_bytes())==v,k
print('All retained SDK source files match.')
