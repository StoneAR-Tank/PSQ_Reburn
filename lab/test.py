"""Compile native tests from the indexed sources. No deployed files or local presets."""
from pathlib import Path
import os,shutil,subprocess as sp,sys
source=Path(__file__).resolve().parent.parent
deps=Path(os.environ.get('PSQ_DEPS',source.parent/'deps')).resolve()
base=source/'lab/current'
d=Path(sys.argv[1]).resolve()
if not __debug__ or any(d.is_relative_to(q) for q in (source,deps,deps.parent/'assets')):
    raise SystemExit('Use checked Python and a separate empty output directory')
d.mkdir(parents=True,exist_ok=False)
v=d/'validation'
n=d/'main/native'
for src,dst in [(deps/'fixtures',v/'fixtures'),(source/'main/native',n),(deps/'vendor',d/'vendor'),(source/'flight',d/'flight')]:
    shutil.copytree(src,dst)
for p in base.iterdir():
    if p.suffix in {'.inc','.hpp','.cpp'}:shutil.copyfile(p,d/p.name)
shutil.copyfile(base/'shapes.tsv',v/'shapes.tsv')
def run(*a):
    sp.run(a,cwd=d,check=True)
run(sys.executable,'-B',base/'extract.py')
tests={'overlay-test':'overlay-test','queue':'queue','tide':'native_lab','director':'tests','morph':'morph_tests'}
flags='/nologo /std:c++latest /EHsc /permissive- /utf-8 /W3 /Zc:preprocessor /bigobj'.split()
for folder in (v,n,d/'vendor',v/'fixtures'):flags.append('/I'+str(folder))
for name,unit in tests.items():
    print('Checking',name,flush=True)
    options=['/O2'] if name not in ('queue','overlay-test') else ['/Zi','/MD','/fsanitize=address','/O1']
    args=[unit+'.cpp']
    if name=='morph':args.append('vendor/pugixml.cpp')
    run('cl',*flags,*options,*args,'/Fe'+name+'.exe')
    run(d/(name+'.exe'))
    print('PASS',name,flush=True)


for layer in (['/O2'],['/Zi','/MD','/fsanitize=address','/O1']):
    run('cl',*flags,*layer,'visible18.cpp','vendor/pugixml.cpp','/Fevisible18.exe')
    run(d/'visible18.exe')
if 'PSQ_ASSETS' in os.environ:
    run('cl',*flags,'/O2','nif18.cpp','/Fenif18.exe')
    run(d/'nif18.exe',Path(os.environ['PSQ_ASSETS']).resolve(strict=True))
# All the generated includes stay in the test directory.
aura=d/'aura51'
aura.mkdir()
for name in ['probe.py','probe.cpp','policy.cpp','daily.cpp']:
    shutil.copyfile(source/'aura51'/name,aura/name)
sp.run([sys.executable,'-X','utf8','-B','probe.py'],cwd=aura,check=True)
for name in ['policy','daily','probe']:
    run('cl',*flags,'/O2',aura/(name+'.cpp'),'/Feaura-'+name+'.exe')
    run(d/('aura-'+name+'.exe'))
    print('PASS Aura51',name,flush=True)
pair=[]
q=source/'lab/h1auto'
shutil.copyfile(v/'fixtures/graph/live-vars.txt',d/'live-vars.txt')
if 'PSQ_TEST_OAR' in os.environ or 'PSQ_TEST_BDI' in os.environ:
    pair=[Path(os.environ['PSQ_TEST_'+k]).resolve(strict=True) for k in ['OAR','BDI']]
    # Read the two exact reference images as offline data. Never load the modules.
    import re,pefile
    config=(q/'guard/VerifiedChain.h').read_text('utf8')
    for tag,path in zip(['oar','bdi'],pair):
        entry=int(re.search(r'Build '+tag+r'[{][^,]+,[^,]+,(0x[a-f0-9]+),',config).group(1),16)
        with pefile.PE(str(path),fast_load=True)as image:
            page=image.get_data(entry,16)
        with path.open('rb')as h:header=h.read(4096)
        assert len(page)==16 and len(header)==4096
        (d/(tag+'.fixture')).write_bytes(header+page)
else:
    print('Optional exact OAR and BDI fixtures not supplied, identity and chain tests not run')
for opt in (['/O2'],['/Zi','/MD','/fsanitize=address','/O1']):
    run('cl','/nologo','/utf-8','/EHsc','/W4','/WX','/std:c++20',*opt,
        q/'test.cpp',q/'guard/Identity.cpp','bcrypt.lib','/Fegraph.exe')
    run(d/'graph.exe',*pair)
    if pair:print('PASS graph identity and dispatch',flush=True)
run(sys.executable,'-X','utf8','-B',source/'lab/atelier/run.py',d/'atelier')
