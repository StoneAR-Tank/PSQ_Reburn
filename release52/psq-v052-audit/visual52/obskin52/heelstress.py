from makeheel import *
import makeheel
makeheel.debug=True
new=read(out/'boots.tri')
def morph(v,d,case):return v+sum(dense(v,d,k)*a for k,a in case.items())
for i in [0,1]:
 V,T,*_=g(c,i,'3BA')
 for k in ['Stocking','Boots','Lace','Feet']:
  v,t,*_=g(b,i,k);r,u,*_=g(out/'boots',i,k)
  assert np.array_equal(t,u) and np.allclose(v[v[:,2]<=11.6],r[v[:,2]<=11.6])
  assert set(orig[k])<=set(new[k]) and all(min(j)>=0 and max(j)<len(v) for j,x in new[k].values())
  if k=='Feet':continue
  for case in [{k:1} for k in sorted(set(alt["Boots"])-set(orig["Boots"]))]+[{},{'Thighs':1},{'CalfFBThicc_v2':1},{'ThighFBThicc_v2':1},{'LegSpread_v2':1},{'ChubbyLegs':.5,'CalfSize':.6,'Thighs':.5,'ThighInsideThicc_v2':.4,'KneeTogether_v2':.3}]:
   makeheel.baseV=V;makeheel.basev=v;W=morph(V,body,case)
   print(i,k,next(iter(case),'base'),check(W,T,morph(v,orig[k],case),t),check(W,T,morph(r,new[k],case),u),flush=True)
