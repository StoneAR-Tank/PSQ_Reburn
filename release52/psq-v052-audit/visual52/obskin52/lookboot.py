from lookfit import *
import xml.etree.ElementTree as E
d=md/'八套独立服装与身形补丁'
for f in d.glob('CalienteTools/BodySlide/SliderSets/*Helena*.osp'):
 for e in E.parse(f).getroot():
  if 'Stocking' not in e.get('name',''):continue
  print(e.get('name'),e.findtext('OutputPath'),e.findtext('OutputFile'),e.findtext('SourceFile'))
  print([(k.get('name'),len([s for s in e.findall('Slider') if any(g.get('target')==k.get('target',k.get('name')) for g in s.findall('Data'))])) for k in e.findall('Shape')][:6])
boots=dict(readtri(d/'meshes/Putra/Helena Succubus/StockingsandHeels.tri'))
other=dict(readtri(md/name/'meshes/PSQ/ExternalOutfits/Helena/boots.tri'))
for k in ('Boots','Stocking'):print(k,sorted(set(other[k])-set(boots[k])))
