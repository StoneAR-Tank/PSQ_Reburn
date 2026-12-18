import sys
from pathlib import Path
d=Path(__file__).resolve().parent
sys.path.insert(0,str(d.parent/'psq-native-44-gameplay'))
from lower import *
def inspect(f,pred):
 p=parse((v.live/'scripts'/(f+'.pex')).read_bytes())
 for (st,n),fn in functions(p).items():
  if pred(st,n):
   print(st,n)
   for i,(op,args,_) in enumerate(decode(p,fn)[-1]):
    if op in ('static','method') or n=='beginstrongbodymenu':print(i,op,*[x[1] for x in args])
if __name__=='__main__':
 inspect('playersuccubusmenu',lambda st,n:n in ['panel57_other','panel47_succubuseyematerial_onmenuopenst'] or ('eye' in n and 'name' in n))
 inspect('playersuccubusquestscript',lambda st,n:n in ['beginstrongbodymenu','psqreload'] or ('eyematerial' in n and 'name' in n))
