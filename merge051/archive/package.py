from merge import *
import sys,concurrent.futures
sys.path.insert(0,str(W.parent/'ritual-tide-1215/release050'))
import pack50 as p
p.t=p.w=D
p.selection.active=set()
def index(k):return read(W/f'release051/{k}-index.json')
base=index('FOMOD')
dlls={base[n]:W/('ostim' if '11_OStim' in n else 'sexlab')/'PSQAppearance.dll' for n in base if n.endswith('PSQAppearance.dll')}
def revise(b):
 s=b.decode('utf8')
 for old,new in [
 ('启用 PSQ Rose Coronation.esp 和 PSQ Menu Sounds.esp。','音效和外部形态恢复已并入主文件。升级前请在正常人形下另存，旧档可能提示缺少三个旧插件。'),
 ('Enable PSQ Rose Coronation.esp and PSQ Menu Sounds.esp.','Audio and form recovery are built into the master. Save separately in human form before upgrading. Old saves may report three missing plugins.'),
 ('PSQ Rose Coronation.esp と PSQ Menu Sounds.esp を有効にしてください。','音声と形態復元は本体に統合済みです。人間の姿で別途保存してください。旧セーブではプラグイン3件の不足が表示される場合があります。'),
 ('請啟用 PSQ Rose Coronation.esp 與 PSQ Menu Sounds.esp。','音效與形態恢復已整合至主檔。升級前請在人形下另存，舊檔可能提示缺少三個外掛。'),
 ('PSQ Rose Coronation.esp 및 PSQ Menu Sounds.esp를 활성화하세요.','음향과 변신 복구 기능을 본체에 통합했습니다. 인간 상태로 별도 저장하세요. 기존 저장에서 플러그인 3개 누락 경고가 나올 수 있습니다.'),
 ('启用随本体安装的 `PSQ External Resume.esp`','启用 `PSQ PlayerSuccubusQuest.esm`'),
 ('（包括 `PSQ External Resume.esp`、`PSQ Rose Coronation.esp` 和 `PSQ Menu Sounds.esp`）','（本体必选，UBE 与 Strange Runes 按需启用）'),
 ('请启用轻量插件 PSQ Menu Sounds.esp，并保留 sound/fx/psq/velvet 下的 7 个 WAV','请保留 sound/fx/psq/velvet 下的 11 个 WAV'),
 ('请启用 PSQ Menu Sounds.esp，使用','主文件提供'),
 ('Enable PSQ Menu Sounds.esp','Enable PSQ PlayerSuccubusQuest.esm')]:s=s.replace(old,new)
 assert not any(n.lower() in s.lower() for n in retired),[line for line in s.splitlines() if any(n in line for n in retired)]
 return s.encode()
def stage(k):
 folder=D/k
 idx=index(k);mapping={};delta={}
 for n,h in list(idx.items()):
  f=folder/n
  if f.name in retired:
   del idx[n];continue
  if f.name==core:
   b=(W/'merge051'/h).read_bytes()
   assert b==merge(f.read_bytes())
  elif h in dlls:
   b=dlls[h].read_bytes()
   assert not any(n.encode() in b for n in retired) and core.encode() in b
  elif f.name=='VERSION.json':
   j=read(f);j['rose_coronation']['plugin']=core;j['integratedRecords']=['menu_audio','coronation_audio','external_resume']
   b=json.dumps(j,indent=2,ensure_ascii=False).encode()
  elif f.suffix=='.md' or n.startswith('fomod/') and n.endswith('.xml'):b=revise(f.read_bytes())
  else:continue
  if hashlib.sha256(b).hexdigest()!=h:
   delta[n]=b;idx[n]=hashlib.sha256(b).hexdigest();assert mapping.setdefault(h,idx[n])==idx[n]
 for n,h in list(idx.items()):
  if n.endswith('PACKAGE-MANIFEST.json') or '/Manifests/' in n:
   j=read(folder/n)
   if 'files' in j:continue
   new={a:mapping.get(v,v) for a,v in j.items() if a.lower() not in [x.lower() for x in retired]}
   if new!=j:
    delta[n]=json.dumps(new,indent=1,ensure_ascii=False).encode()
    idx[n]=hashlib.sha256(delta[n]).hexdigest()
 assert len(idx)==len(index(k))-(3 if k=='FOMOD' else 6)
 for n,h in idx.items():
  if n.endswith(('.pex','.swf','.wav','.hkx','.esp','.esm','.json','.dll','.md','.xml')):
   b=delta.get(n) or (folder/n).read_bytes()
   assert not any(x.lower().encode() in b.lower() for x in retired),n
 p.exclude_development_gaits(idx)
 save(D/(k+'-index.json'),idx)
 return delta
def pack(k,delta):
 folder=D/k
 for n,b in delta.items():(folder/n).write_bytes(b)
 removed=D/('removed'+k);removed.mkdir()
 for n in retired:
  f=folder/('00_Core' if k=='FOMOD' else '')/n
  f.rename(removed/n)
  if k=='Complete':(folder/'框架/OStim'/n).rename(removed/('OStim-'+n))
 arc=D/(k+'.7z')
 shutil.copyfile(D/'prior'/f'PSQ-Reburn-v0.51-{k}.7z',arc)
 print(k,len(delta),'changed',flush=True)
 cmd('u','-up1q0r2x1y2z1w2','-mx=5','-md=96m','-ms=1g','-mmt=2',arc,'.',cwd=folder)
 p.verify(k)
if __name__=='__main__':
 jobs={k:stage(k) for k in ['FOMOD','Complete']}
 if '--run' in sys.argv:
  with concurrent.futures.ThreadPoolExecutor(2) as ex:
   for job in [ex.submit(pack,k,v) for k,v in jobs.items()]:job.result()
