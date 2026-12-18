"""Adapt the installed PSQ transform page to a second renderer while keeping its save and provider handlers."""
from pathlib import Path
from functools import lru_cache
import struct,sys,json
d=Path(__file__).resolve().parent
sys.path.insert(0,str(d.parent/'psq-native-44-gameplay'))
from lower import v,functions,parse,decode,Symbols,U,N
blob=(v.live/'scripts/playersuccubusmenu.pex').read_bytes()
p=parse(blob);fs=functions(p);sym=Symbols(p['strings'])
# All cloned presentation calls carry the request ticket; gameplay calls still target their original owner.
@lru_cache(None)
def body(key):return decode(p,fs[key])
draw=('', 'onpagereset')
ops=body(draw)[-1]
start=next(i for i,(k,a,_) in enumerate(ops) if k=='eq' and a[-1]==(2,'$PSQ_Page5'))
end=start+1+ops[start+1][1][-1][1]-1
page=ops[start+2:end]
assert page[-1][1][0]==(1,'AddSliderOptionST')
def keyfor(st,n):return (st,n) if (st,n) in fs else ('',n)
entries={}
for op,a,_ in page:
 if not op=='method' or not a[0][1].startswith('Add'):continue
 name=a[0][1]
 if name.endswith('ST'):
  key=a[3][1]
  kind=name[3:-8].lower()
  kind={'':'text'}.get(kind,kind)
  entries[key]=kind
 elif name=='AddMenuOption':
  entries['BodySelection' if 'BodySelection' in a[3][1] else 'TransformBuffMode']='menu'
# Two existing optional controls are exposed by the live menu helper.
entries.update(BCNGTransformSkin='menu',HideOriginalAccessories='toggle')
events={'menu':['OnMenuOpenST','OnMenuAcceptST'],'toggle':['OnSelectST'],'text':['OnSelectST'],'color':['OnColorOpenST','OnColorAcceptST'],'slider':['OnSliderOpenST','OnSliderAcceptST']}
roots={draw,('','addtransformskincontrols')}
bindings={}
for key,kind in entries.items():
 actions={}
 if key in ('TransformBuffMode','BodySelection'):
  actions={'open':('','onoptionmenuopen'),'commit':('','onoptionmenuaccept')}
 else:
  methods=events[kind]
  for i,n in enumerate(methods):
   f=keyfor(key.lower(),n.lower())
   if f in fs:actions['commit' if len(methods)==1 or i else 'open']=f
 info=('', 'onoptionhighlight') if key in ('TransformBuffMode','BodySelection') else keyfor(key.lower(),'onhighlightst')
 if info in fs:actions['info']=info
 roots.update(actions.values());bindings[key]=actions
known={'getstate','forcepagereset','showmessage','setinfotext'}
def tap(name):
 return name in known or name.startswith(('setmenu','setslider','setcolor','settoggleoptionvalue','settextoptionvalue','addmenuoption','addslideroption','addcoloroption','addtoggleoption','addtextoption','addemptyoption','setcursor'))
nodes={};taps=set()
def visit(key):
 if key in nodes:return
 nodes[key]=set()
 for kind,a,_ in (page if key==draw else body(key)[-1]):
  if kind!='method' or a[1]!=(1,'self'):continue
  n=a[0][1].lower()
  if tap(n):taps.add(n);nodes[key].add(n);continue
  fk=keyfor('',n)
  if fk in fs:nodes[key].add(fk);visit(fk)
for key in roots:visit(key)
clones=set(roots)
while True:
 old=len(clones)
 clones.update(k for k,outs in nodes.items() if any(isinstance(t,str) or t in clones for t in outs))
 if len(clones)==old:break
def cname(k):return 'Panel47_'+(k[0]+'_' if k[0] else '')+k[1]
if __name__=='__main__':
 print(entries);print('taps',sorted(taps));print('clones',len(clones),sum(len(body(k)[-1]) for k in clones))
 print('static UI',set((a[0][1],a[1][1]) for k in clones for op,a,_ in body(k)[-1] if op=='static' and a[0][1].lower() in ('ui','uimenubase','debug')))
