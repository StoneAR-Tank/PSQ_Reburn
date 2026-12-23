import sys,json,re
from pathlib import Path
sys.path.insert(0,'../fix52')
from make import *
mods=[b.pex.MODS/x/'scripts' for x in ['PSQ-Reburn-v0.52-OStim-Fix1','PSQ-Reburn-v0.52-PPlus']]
pkg=PK
qn='playersuccubusquestscript.pex'
hn='succubusheshinnscript.pex'
fast=pkg/'10_SexLab_Shared/Group002/scripts'/qn
fx=pkg/'10_SexLab_Shared/Group003/scripts'/hn
ward=set(json.load(open('src52/ward.json')))|{'applyoriginalequipmentvisibility','endappearanceedit','applysuccubusoutfitselectioncorecompat39'}
def fs(p):return {n:f for (state,n),f in methods(p).items() if not state}
def code(f):return [(i['opcode'],[str(x['value']).lower() for x in i['args']]) for i in f['instructions']]
if __name__=='__main__':
 a,c,d=[fs(p) for p in (mods[0]/qn,mods[1]/qn,fast)]
 print('diff std from fast',[n for n in c.keys()&d.keys() if code(c[n])!=code(d[n])])
 for n in sorted(ward):
  print(n,len(code(a[n])),len(code(c[n])),len(code(d[n])),code(a[n])==code(c[n]),[l for l in code(d[n]) if re.search('sexlab|ssl|pplus|ostim',str(l))][:2])
 print('fx',[(n,len(code(f))) for n,f in fs(fx).items() if code(f)!=code(fs(mods[0]/hn)[n])])
