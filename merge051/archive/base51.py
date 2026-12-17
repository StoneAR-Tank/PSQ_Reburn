from records import *
import hashlib,subprocess,shutil
W=Path.cwd()
D=Path('stage')
out=W.parents[1]/'outputs/PSQ-v0.51'
seven=Path('7z.exe')
def sha(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def read(p):return json.loads(p.read_bytes())
def save(p,v):p.write_text(json.dumps(v,ensure_ascii=False,indent=2),'utf8')
def cmd(*args,cwd=D):subprocess.run([seven,'-bso0',*args],cwd=cwd,check=True)
if __name__=='__main__':
 D.mkdir()
 shutil.copytree(out,D/'prior')
 for k in ['FOMOD','Complete']:
  arc=out/f'PSQ-Reburn-v0.51-{k}.7z'
  assert sha(arc)==sha(D/'prior'/arc.name)==read(out/'audit.json')['archives'][arc.name]['sha256']
  cmd('x','-o'+str(D/k),arc)
  old=read(W/f'release051/{k}-index.json')
  assert {f.relative_to(D/k).as_posix():sha(f) for f in (D/k).rglob('*') if f.is_file()}==old
  print(k,'ok',flush=True)
