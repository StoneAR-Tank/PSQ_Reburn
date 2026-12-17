"""Two independent x64 targets. Build outside the game, no LoadLibrary on SKSE plugins."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,concurrent.futures
here=Path(__file__).resolve().parent
root=here.parent
out=here/'runs/build'
out.mkdir(parents=True,exist_ok=True)
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def sources():
    return {p.relative_to(root).as_posix():sha(p) for p in sorted((root/'main').rglob('*')) if p.is_file() and p.suffix in ('.cpp','.inc','.inl','.h','.rc','.hpp','.json','.psc','.tsv','.py')}
def sync(mode):subprocess.run([sys.executable,'-B','main/sync.py',mode],check=True,cwd=root)
def build(variant):
    results={}
    for dll in ('PSQSceneQueue','PSQAppearance'):
        for phase in ('--compile','--link'):
            args=['cmd.exe','/d','/c','build.cmd']
            if dll=='PSQSceneQueue':args+=['--queue']
            args.extend([phase,variant])
            log=out/(variant+'-'+dll+phase+'.txt')
            with log.open('wb') as f:
                run=subprocess.run(args,stdout=f,stderr=subprocess.STDOUT,cwd=root,timeout=1300)
            if run.returncode:
                print(log.read_bytes()[:1400].decode('utf8','replace'),flush=True)
                run.check_returncode()
        name=root/variant/(dll+'.dll')
        results[name.relative_to(root).as_posix()]=sha(name)
        print(variant,dll,name.stat().st_size,sha(name),flush=True)
    return results
def main():
    if '--sync' in sys.argv:sync('--sync')
    sync('--check')
    index=sources()
    result={}
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(build,('sexlab','ostim')):result.update(row)
    assert len(result)==4 and len(set(result.values()))==4
    sync('--check')
    assert index==sources(),'source drift since build start'
    (out/'receipt.json').write_text(json.dumps(dict(version='0.5',internalBuild='B04',gameLaunched=False,flags=['/utf-8','/O2'],binaries=result,source=index),indent=2),'utf8')
if __name__=='__main__':main()
