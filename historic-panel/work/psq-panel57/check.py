import sys
from pathlib import Path
d=Path(__file__).resolve().parent
sys.path.insert(0,str(d.parent/'psq-native-44-gameplay'))
from lower import parse,decode,functions,v,reachable
p=parse((d/'payload/scripts/playersuccubusmenu.pex').read_bytes());fs=functions(p)
base=parse((d.parent/'psq-gameplay54/payload/scripts/playersuccubusmenu.pex').read_bytes()) if (d.parent/'psq-gameplay54/payload/scripts/playersuccubusmenu.pex').exists() else parse((v.live/'scripts/playersuccubusmenu.pex').read_bytes())
assert v.schema(base)[0]==v.schema(p)[0] and v.schema(base)[1].items()<=v.schema(p)[1].items()
def ops(name):return decode(p,fs['',name])[-1]
pages=[a[-1][1] for op,a,_ in ops('onconfiginit') if op=='set']
assert pages==['$PSQ_Page9','$PSQ_Page4','$PSQ_CompatibilityPage','$PSQ_Page10']
assert ops('getversion')[0][1][0]==(3,155)
import json
routes=[json.loads('['+line.strip().strip(',')[1:-1]+']') for line in (d/'native/PanelRoutes57.inc').read_text().splitlines()]
assert len(routes)==54 and len({r[0] for r in routes})==54
for row in routes:
 for cb in filter(None,row[1:]):
  f=ops(cb.lower());reachable(f)
  for op,a,_ in f:
   if op=='method' and a[0][1].lower().startswith('panel'):assert ('',a[0][1].lower()) in fs
for name in ['panel57_other','panel57_shape']:
 f=ops(name);assert f[-1][0]=='ret'
 keys={a[4][1] for op,a,_ in f if op=='static' and a[1][1].lower() in ('textrow','sliderrow','togglerow','colorrow') and a[4][0]==2 and a[4][1] not in ('Header','Read') and not a[4][1].startswith('Hotkey')}
 assert keys<={r[0] for r in routes}
 if name.endswith('shape'):assert {'PlayerHumanSchlong','PlayerSuccubusSchlong','SuccubusHeight','SuccubusGenitals','SuccubusScrotum','SuccubusButt'}<=keys
print('Verified save layout, MCM upgrade, four remaining pages, and 54 control routes.')
