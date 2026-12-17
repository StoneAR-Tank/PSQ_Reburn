from pathlib import Path
import os,sys,subprocess as sp,shutil
root=Path(__file__).resolve().parent
os.chdir(root)
def run(*cmd,cwd=root):
 print(cwd.name,cmd,flush=True)
 sp.run(cmd,cwd=cwd,check=True)
def compile_variant(args):
 d,fw,queue=args
 for phase in ['--compile','--link']:run('cmd','/d','/c','build.cmd',phase,fw,*(['--queue'] if queue else []),cwd=d)
if __name__=='__main__':
 deps=Path(os.environ['PSQ_DEPS'])
 out=root/'out'
 out.mkdir(exist_ok=True)
 for build in ('core','aura'):
  dst=out/build
  for sub in ['main','flight']:shutil.copytree(root/sub,dst/sub)
  for name in ['build.py','build.cmd']:shutil.copyfile(root/name,dst/name)
  shutil.copytree(deps/'vendor',dst/'vendor')
  if build=='core':
   for f in (root/'aura51/base').iterdir():shutil.copyfile(f,dst/'main/native'/f.name)
  run(sys.executable,'-B','main/sync.py','--sync',cwd=dst)
 # Compiling the two large appearance units together can exhaust the MSVC heap.
 for build,queue in [('core',False),('aura',False),('core',True)]:
  for fw in ('sexlab','ostim'):
   compile_variant((out/build,fw,queue))
