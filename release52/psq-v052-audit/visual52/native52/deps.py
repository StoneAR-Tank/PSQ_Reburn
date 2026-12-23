import json,hashlib,zipfile,subprocess,concurrent.futures,shutil,urllib.parse
from pathlib import Path
def fetch(task):
 name,url,sha=task
 try:
  dest=Path(name+'.zip')
  if not dest.exists():subprocess.run(['curl.exe','-fsSL','--retry','2','--max-time','160',url,'-o',str(dest)],check=True)
  if sha:assert hashlib.sha256(dest.read_bytes()).hexdigest()==sha.lower()
  with zipfile.ZipFile(dest) as z:
   for f in z.infolist():
    if f.is_dir():continue
    v=urllib.parse.unquote(f.filename).replace('\\','/').split('/')
    if sha and v[0]!='Contents':continue
    p=Path('ms' if sha else name,*v[1:])
    assert p.resolve().is_relative_to(Path.cwd())
    p.parent.mkdir(parents=True,exist_ok=True)
    p.write_bytes(z.read(f))
  print('OK',name,flush=True)
 except Exception as e:print('fail',name,str(e)[:100],flush=True)
def gh(name,repo,tag):return name,'https://codeload.github.com/'+repo+'/zip/'+tag,None
if __name__=='__main__':
 tasks=[]
 for p in json.load(open('vs.json',encoding='utf-8-sig'))['packages']:
  n=p['id'].removeprefix('Microsoft.VC.14.44.17.14.')
  if n in ['CRT.Headers.base','CRT.x64.Desktop.base','Tools.HostX64.TargetX64.base','Tools.HostX64.TargetX64.Res.base'] and p.get('language','en-US')=='en-US':
   a=p['payloads'][0];tasks.append((n,a['url'],a['sha256']))
 for row in [('clng','CharmedBaryon/CommonLibSSE-NG','main'),('clx','libxse/commonlibsse','main'),('clp','powerof3/CommonLibSSE','dev'),('hde','TsudaKageyu/minhook','v1.3.4'),('dxm','microsoft/DirectXMath','feb2024'),('dxt','microsoft/DirectXTK','feb2024'),('spd','gabime/spdlog','v1.16.0'),('xbyak','herumi/xbyak','v7.06'),('pugi','zeux/pugixml','v1.15'),('bc','iOrange/bcdec','main')]:tasks.append(gh(*row))
 with concurrent.futures.ThreadPoolExecutor(7) as t:list(t.map(fetch,tasks))
