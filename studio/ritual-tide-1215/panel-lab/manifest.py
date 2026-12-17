"""Preflight-only index. No writes outside staging."""
from pathlib import Path
import hashlib,json
p=Path(__file__).resolve().parent
root=p.parents[2]
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest() if f.is_file() else None
def read(f):return json.loads((p/f).read_text(encoding="utf-8-sig"))
def rel(x):return x.relative_to(root).as_posix()
def staged(x):return x.relative_to(p).as_posix()
live=root/"work/scarlet-live50"
demo=root/"work/scarlet-local50"
ui=root/"outputs/PSQ-Scarlet-Sigil-UI"
files=[]
remove=[]
qa={"demo":"demo/trial/offline-audit.json","parity":"demo/proof/parity.json","matrix":"demo/proof/layout.json","boundary":"demo/proof/boundary.json","preview":"qa/preview.swf","movie":"qa/movie.json","hits":[]}
def emit(src,dst,always=False):
 a,b=sha(src),sha(dst)
 assert a,src
 if always or a!=b:files.append(dict(src=staged(src),dst=rel(dst),sha256=a,before=b))
def clear(f):
 remove.append(dict(dst=rel(f),before=sha(f)))
for f in ("Data/interface/PSQGrowthOverview.swf","as/SGArt.as","as/SGControls.as","art.cjs","swf.py","record.py","qa/layout.py","qa/fixture.cpp","qa/views.tsv","qa/views.json","qa/targets.json","qa/art.json","qa/movie.json","qa/preview.swf"):
 emit(p/f,live/f)
for f in ("1920x1080","3440x1440"):
 hit="qa/hit-tests-"+f+".json"
 h=read(hit)["sum"]
 assert h["failures"]==0 and set(h["names"])==set(read("qa/views.json"))
 qa["hits"].append({"src":hit,"checked":h["checked"],"screens":len(h["names"]),"sizes":h["sizes"],"failed":h["failures"]})
 emit(p/hit,live/hit)
for x in sorted((p/"qa").iterdir()):
 if x.suffix in (".png",".inc") and ((live/"qa"/x.name).exists() or x.name in ("retired.png","chestList.png")):
  emit(x,live/"qa"/x.name)
for x in sorted((p/"demo").iterdir()):
 if x.is_file() and x.suffix in ('.js','.py','.css','.tsv','.cjs','.md'):emit(x,demo/x.name)
emit(p/"demo/assets/demo.woff",demo/"assets/demo.woff")
for x in sorted((p/"demo/proof").iterdir()):
 if x.suffix in (".png",".json") and (demo/"proof"/x.name).is_file():emit(x,demo/"proof"/x.name,x.suffix==".json")
for x in sorted((p/"demo/trial").iterdir()):
 assert x.suffix in (".webp",".html",".json",".png")
 if (demo/"trial"/x.name).is_file():emit(x,demo/"trial"/x.name)
 emit(x,ui/x.name,True)
clear(demo/"assets/dragonbornsuccubus_pink.png")
clear(live/"art/sgMark19.png")
clear(live/"qa/cache/63239_d398fc482f58f6b45ccceb8f601c6549aedd9a3bddf185f83828ce8ab6f66a26.asset")
old=live/"rollback/20261215-173217/interim-20261215-174314"
legacy={"pruner":"trim_icon.py","path":rel(old/"interface/PSQGrowthOverview.swf"),"before":"8191be4581f4d6406852e638c8fc33804487642fdfb0db102f68f84d3ca7dcbc","after":"ce1f1c860f3b62169596fb1e65edda38208c65b8a84477e903d34e220146e14d","mentions":[rel(old/"index.json"),rel(old/"winners.json"),rel(live/"qa/preflight.json")]}
assert len({x['dst'] for x in files+remove})==len(files+remove)
assert read("demo/trial/offline-audit.json")["sha256"]==sha(p/"demo/trial/PSQ-Scarlet-Sigil.html")
assert read("qa/movie.json")["sha256"]==sha(p/"Data/interface/PSQGrowthOverview.swf")
report=dict(files=files,remove=remove,qa=qa,legacy=legacy,readme="src relative to panel-lab, dst to project. Includes the old local CN demo only. C++ and the v0.5 localized releases are tracked separately. Historical REPORT.md remains untouched.")
(p/"sync.json").write_text(json.dumps(report,ensure_ascii=False,indent=2)+"\n",encoding="utf8")
print(len(files),remove,qa["hits"])

