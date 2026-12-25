"""Materialize an indexed clean checkout into a new output directory. Nothing writes back."""
from pathlib import Path
from library import compare,load,check_key,need
import os,sys,argparse,hashlib,shutil,subprocess as sp
def main():
    root=Path(__file__).resolve().parent
    cli=argparse.ArgumentParser()
    cli.add_argument('output',type=Path)
    cli.add_argument('--sdk',type=Path,help='Optional previously validated CommonLib release library')
    cli.add_argument('--prepare',action='store_true',help='Export the checked source tree only')
    args=cli.parse_args()
    work=args.output.resolve()
    deps=Path(os.environ.get('PSQ_DEPS',root.parent/'deps')).resolve()
    assets=Path(os.environ.get('PSQ_ASSETS',root.parent/'assets')).resolve()
    for d in [deps,assets,root]:need(not work.is_relative_to(d),'keep output separate',d)
    need(not any(d.is_relative_to(work) for d in [root,assets,deps]),'output would contain build inputs')
    work.mkdir(parents=True,exist_ok=False)
    target=work/'src'
    from library import sources
    index=sources(root)
    index['SOURCE-SHA256.json']=hashlib.sha256((root/'SOURCE-SHA256.json').read_bytes()).hexdigest()
    for k in index:
        check_key(k)
        need((root/k).resolve().is_relative_to(root),'external source',k)
        dest=target/k
        dest.parent.mkdir(parents=True,exist_ok=True)
        shutil.copyfile(root/k,dest)
    compare(target,index)
    if args.prepare:return
    env=os.environ.copy()
    spec=dict(PSQ_INKV5=Path(os.environ.get("PSQ_INKV5",root.parent/"InkV5")).resolve(),PSQ_DEPS=deps,PSQ_ASSETS=assets,COMMONLIB_ROOT=deps/'common',OSTIM_ROOT=deps/'ostim',
              CAPRICA=deps/'Caprica.exe',PSQ_PAPYRUS_SDK=deps/'papyrus-sdk',PSQ_DSR141=deps/'dsr141/00 Core',
              PSQ_COMMON_SRC=deps/'common/source/third_party/CommonLibSSE-NG/src',PSQ_HDE_SRC=deps/'hde',
              PSQ_COMMONLIB52=args.sdk.resolve(strict=True) if args.sdk else work/'sdk/commonlibsse-ng.lib',
              PYTHONUTF8='1',PYTHONDONTWRITEBYTECODE='1',PYTHONHASHSEED='0')
    env.update({k:str(v)for k,v in spec.items()})
    # Prefer caller-selected tools. Never search a game directory or an old PSQ checkout.
    pf=Path(os.environ.get('ProgramFiles',''))
    z=[pf/'7-Zip/7z.exe',pf/'NVIDIA Corporation/NVIDIA app/7z.exe']
    env.setdefault('SEVENZIP',next((str(f) for f in z if f.is_file()),shutil.which('7z') or ''))
    if 'PSQ_NUMPY' not in env:
        from importlib.util import find_spec
        if not find_spec('numpy'):
            np=pf/'Blender Foundation/Blender 5.2/5.2/python/lib/site-packages'
            if (np/'numpy').is_dir():env['PSQ_NUMPY']=str(np)
    if env.get('PSQ_NUMPY'):
        env['PSQ_NUMPY']=str(Path(env['PSQ_NUMPY']).resolve(strict=True))
    need(Path(env['SEVENZIP']).is_file(),'SEVENZIP must point to 7z.exe')
    def run(*a):sp.run([sys.executable,'-u','-B',*a],env=env,cwd=target,check=True)
    # An early dependency failure must not cost a native rebuild.
    run('-c',"import os,sys;sys.path.append(os.getenv('PSQ_NUMPY',''));import PIL,numpy;print('Pillow',PIL.__version__,'NumPy',numpy.__version__)")
    if not args.sdk:run('sdk.py',work/'sdk')
    run('rebuild.py')
    print('Verified archives:',target/'out',flush=True)
if __name__=='__main__':main()
