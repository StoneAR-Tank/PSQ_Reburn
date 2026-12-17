from pathlib import Path
import hashlib,json,subprocess,sys
W=Path.cwd()
D=W/'release051'
src=W.parents[1]/'outputs/PSQ-v0.5-B04-G017'
dest=src.parent/'PSQ-v0.51'
seven=Path('C:/Program Files/NVIDIA Corporation/NVIDIA app/7z.exe')
def read(p):return json.loads(p.read_bytes())
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def cmd(*args,cwd=D):subprocess.run([seven,'-bso0',*args],check=True,cwd=cwd)
def old(k):return read(W/f'releaseB04/g017/{k}-index.json')
def original(k):return src/f'PSQ-Reburn-v0.5-{k}.7z'
if __name__=='__main__':
 for k in ['FOMOD','Complete']:
  a=original(k);assert sha(a)==read(src/'audit.json')['archives'][a.name]['sha256']
  stage=D/('base'+k)
  paths=[p for p in old(k) if p.lower().endswith(('.pex','.xml','.json','.md','.txt','.dll','.psc'))]
  listing=D/(k+'-read.txt');listing.write_text('\n'.join(paths),'utf8')
  cmd('x','-scsUTF-8','-o'+str(stage),a,'@'+str(listing))
  assert all(sha(stage/p)==old(k)[p] for p in paths)
  print(k,len(paths),flush=True)
