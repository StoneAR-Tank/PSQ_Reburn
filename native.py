from pathlib import Path
import os,sys,subprocess as sp,shutil
root=Path(__file__).resolve().parent
os.chdir(root)
def run(*cmd,cwd=root):
 print(cwd.name,cmd,flush=True)
 sp.run(cmd,cwd=cwd,check=True)
def compile_variant(args):
 d,fw,queue=args
 for phase in ['--compile','--link']:run(sys.executable,'-B','build.py',phase,fw,*(['--queue'] if queue else []),cwd=d)
if __name__=='__main__':
 deps=Path(os.environ['PSQ_DEPS'])
 out=root/'out'
 out.mkdir(exist_ok=True)
 if sys.argv[1:]: raise SystemExit('One native build for both frameworks')
 dst=out/'core'
 for sub in ['main','flight']:shutil.copytree(root/sub,dst/sub)
 for name in ['build.py','build.cmd']:shutil.copyfile(root/name,dst/name)
 shutil.copytree(deps/'vendor',dst/'vendor')
 run(sys.executable,'-B','main/sync.py','--sync',cwd=dst)
 run(sys.executable,'-B','main/sync.py','--check',cwd=dst)
 # Bound peak memory by compiling one appearance or queue translation unit at a time.
 for fw in ('sexlab','ostim','sexlab-obskin','ostim-obskin'):
  compile_variant((dst,fw,False))
 for fw in ('sexlab','ostim'):
  compile_variant((dst,fw,True))
