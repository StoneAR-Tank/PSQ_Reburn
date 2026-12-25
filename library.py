"""Check all package inputs and their consumers. No scanning of snapshots or local mods."""
import os,json,hashlib
from pathlib import Path,PurePosixPath
def load(p):return json.loads(p.read_bytes())
def need(b,*why):
    if not b:raise ValueError(why)
def check_key(name):
    p=PurePosixPath(name)
    need(name not in ('','.','..') and p.parts and all(
        not s.endswith((' ','.')) and s.split('.')[0].casefold() not in
        {'con','prn','aux','nul',*(f'com{i}' for i in range(1,10)),*(f'lpt{i}' for i in range(1,10))}
        and all(ord(c)>=32 and c not in '<>"|?*' for c in s) for s in p.parts),'invalid Windows name',name)
    need(name and p.as_posix()==name and '\\' not in name and ':' not in name and not p.is_absolute() and '..' not in p.parts,'unsafe key',name)
def compare(base,ref):
    seen=set()
    for key,h in ref.items():
        check_key(key)
        need(key.casefold() not in seen,'case alias',key)
        seen.add(key.casefold())
        f=base/key
        need(f.is_file() and not f.is_symlink() and f.resolve()==f and f.is_relative_to(base),'missing or escaped',key)
        with f.open('rb') as fd:need(hashlib.file_digest(fd,'sha256').hexdigest()==h,'changed',key)
    actual=set()
    for p in base.rglob('*'):
        need(not p.is_symlink() and not p.is_junction(),'linked input',p)
        if p.is_file():actual.add(p.relative_to(base).as_posix())
    need(actual==set(ref),'unassigned inputs',sorted(actual-set(ref))[:8])
def sources(root):
    expected=load(root/'SOURCE-SHA256.json')
    actual=set()
    for now,folders,names in os.walk(root):
        directory=Path(now)
        if directory==root and '.git' in folders:folders.remove('.git')
        for name in folders+names:
            f=directory/name
            need(not f.is_symlink() and not f.is_junction(),'linked source',f)
        for name in names:
            f=directory/name
            k=f.relative_to(root).as_posix()
            if k=='SOURCE-SHA256.json' or k=='.git' or ('__pycache__' in f.parts and f.suffix=='.pyc'):continue
            check_key(k)
            actual.add(k)
    need(actual==expected.keys(),'untracked or missing source',sorted(actual^expected.keys())[:6])
    need(len({k.casefold() for k in expected})==len(expected),'case alias in sources')
    for k,h in expected.items():
        check_key(k)
        need(hashlib.sha256((root/k).read_bytes()).hexdigest()==h,'source changed',k)
    return expected
def inventory(root,deps):
    from ui.panel import inputs
    assets=Path(os.environ.get('PSQ_ASSETS',root.parent/'assets')).resolve()
    ref=load(root/'assets.json')
    recipe=load(root/'recipe.json')
    used={**{k:h for h,k in recipe['files'].items()}}
    need(len(used)==len(recipe['files']),'one path maps to multiple resources')
    for k,h in used.items():need(ref.get(k)==h,'asset mapping',k)
    requested={'ui/panel/'+k for k in inputs(load(root/'ui/layout.json'))}
    sound={'atelier/'+k:h for k,h in load(root/'aura51/files.json').items() if k.endswith('.wav')}
    need(len(sound)==8 and all(ref.get(k)==h for k,h in sound.items()),'fixed sound inputs')
    need(ref.keys()==requested|used.keys()|sound.keys(),'orphaned artwork or asset pointer')
    from atelier.artwork import inputs as v5_inputs
    v5_inputs()
    check=set()
    for name in ['FOMOD','Complete']:
        layout=load(root/(name+'.json'))
        for k in layout:check_key(k)
        check.update(layout.values())
    for k in recipe['masters']:check_key(k)
    need(set(recipe['files'])<=check|set(recipe['masters'].values()),'unreferenced asset')
    need(set(recipe['masters'].values())<=set(recipe['files']),'missing merge input')
    compare(assets,ref)
    compare(deps,load(root/'dependencies.json'))
    print('Validated',len(ref),'named inputs, including',len(requested),'UI files. No orphan assets.',flush=True)
    return assets
if __name__=='__main__':
    source=Path(__file__).resolve().parent
    print('Source files',len(sources(source))+1)
    inventory(source,Path(os.environ.get('PSQ_DEPS',source.parent/'deps')).resolve())
