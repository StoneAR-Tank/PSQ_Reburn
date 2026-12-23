from relay import *
import xml.etree.ElementTree as E
x=E.parse(pkg/'fomod/ModuleConfig.xml')
parents={v:p for p in x.iter() for v in p}
for f in x.iter('folder'):
 s=f.get('source')
 if s in ['10_SexLab','11_OStim','20_Options/91-Languages/Group053','20_Options/92-OutfitMode/Group001','20_Options/OStim/Group001','10_SexLab_Shared/Group002','10_SexLab_Shared/Group004','00_Core_Shared/Group002']:
  p=parents[parents[f]]
  print(s,f.get('priority'),p.tag,p.get('name'),[(a.get('flag'),a.get('value')) for a in p.iter('flagDependency')][:6])
print('all scripts')
for f in pkg.rglob('*.pex'):
 if b'bcngpsqbridge' in f.read_bytes().lower():print(f.relative_to(pkg).as_posix())
