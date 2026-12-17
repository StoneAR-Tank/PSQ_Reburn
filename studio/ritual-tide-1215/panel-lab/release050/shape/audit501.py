import sys,json
from pathlib import Path
D=Path(__file__).resolve().parent
R=D.parent
sys.path.insert(0,str(R))
import build as b
probe='\n'.join(b.read(p) for p in (b.swf.legacy/'Probe.as',b.LAB/'qa/Extras.as',R/'qa/LocaleProbe.as'))
probe=probe.replace('s+=child.text+', '''if(child.text.length>0){
             _root.qaCount501++;
             if(child.textWidth>child._width || child.textHeight>child._height)
                _root.qaLarge501+=child.text+" ["+child.textWidth+","+child.textHeight+" / "+child._width+","+child._height+"]\\t";
          }
          s+=child.text+''').replace('function qaLabels(){','function qaLabels(){_root.qaCount501=0;_root.qaLarge501="";')
probe+='''\nfunction qaBounds501(){return _root.qaCount501+"\\t"+_root.qaLarge501;}
uiApi.addCallback("qaBounds501",_root,qaBounds501);'''
hook=b.swf.one(probe)
grid=[]
for l in b.LOCALES:
 for i,(w,h) in enumerate(b.SIZES):
    src=(D/'FOMOD'/b.variant(l,i)).read_bytes()
    name=f'preview-{l}-{i}.swf'
    (D/name).write_bytes(b.qa_preview(src,hook))
    grid.append(dict(language=l,index=i,width=w,height=h,url=name,sha256=b.sha(src)))
b.dump(D/'movies.json',grid)
s=b.read(R/'qa/smoke.cjs').replace('qa/','shape/').replace('../../shape/','../../qa/').replace('["home","chest",','["picker","color","home","chest",')
s=s.replace('record.views[n]={result,','const bounds=(await api("qaBounds501")).split("\\t");record.views[n]={checked:Number(bounds.shift()),overflow:bounds.filter(Boolean),result,')
(D/'smoke.cjs').write_text(s,encoding='utf8')
print(len(grid))
