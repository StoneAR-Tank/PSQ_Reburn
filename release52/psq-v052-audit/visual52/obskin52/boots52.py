import sys
sys.path.insert(0,'../../../psq-body')
from audit_meshes import *
md=MO/'mods'
a=md/'八套独立服装与身形补丁'
ps=md/'PSQ-Reburn-v0.52-OStim-OBody-OSkin'/'meshes/psq/ExternalOutfits/Helena'
s=a/'meshes/Putra/Helena Succubus'
b=s/'stockingsandheels'
c=ps/'cuirass'
def mesh(f):return {d['name']:d['vertices'] for d in nif(f)['shapes']}
def model(f,i):return mesh(Path(str(f)+'_'+str(i)+'.nif'))
if __name__=='__main__':
 for f in [b,c,s/'corsetnowings',ps.parent.parent/'Outfits/Set08/boots']:
  x,y=model(f,0),model(f,1)
  print(f.name,[(k,len(v),round(max(map(math.dist,v,y[k])),4),[round(min(q),1) for q in zip(*v)],[round(max(q),1) for q in zip(*v)])for k,v in x.items()])
 for f in [b,ps/'boots']:
  print([(k,max(j['max_vertex']for j in v.values()))for k,v in tri(f.with_suffix('.tri')).items()])
 for p in a.rglob('*Heels*3BA*.nif'):
  if 'helena' in str(p).lower():print(p.name,[(k,len(v),max(map(math.dist,v,model(b,0)[k]))) for k,v in mesh(p).items() if k in model(b,0)])
