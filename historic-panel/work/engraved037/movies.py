from pathlib import Path
import sys,zipfile
from concurrent.futures import ThreadPoolExecutor
w=Path(__file__).resolve().parent
sys.path.insert(0,str(w.parent/'psq-panel-resolutions/layout'))
from build import unpack,pack,records,ff,BASE,MOVIE,tag
o=w.parents[1]/'outputs'
def paths(n):
 parts=n.split('/');return (parts[2] if '91-Languages' in parts else 'sc'),parts[-3]
def one(pair):
 n,original,s=pair;lang,size=paths(n);folder=w/lang/size;src=folder/'compile/scripts/frame_1/DoAction.as'
 a=s.index('function sigil(');b=s.index('function purchaseSheet(',a)
 s=s[:a]+(w/'engraving.as').read_text('utf-8-sig')+s[b:]
 # Confirmation uses a double rule and an inset seal. Keep click bounds full width.
 a=s.index('    if(id==73){slot.beginFill');b=s.index('    else{',a)
 s=s[:a]+'''    if(id==73){box(slot,0,0,w,h,0x292E2C,100);line(slot,0,0,w,0,0xB7AE99,100);line(slot,0,h-1,w,h-1,0x817C6E,100);line(slot,0,3,w,3,0x494E49,90);diamond(slot,18,h/2,5,0xB8AB8C);diamond(slot,18,h/2,2,0x303631);}
'''+s[b:]
 s=s.replace('0x30212B,"center"','ivory,"center"')
 marker='    if(k=="option")box(slot,0,h-1,w,1,0xB28C9C,26);'
 assert marker in s
 s=s.replace(marker,marker+'''
    if(id==81){line(slot,0,0,w,0,0xB7AE99,100);line(slot,0,h-1,w,h-1,0x817C6E,100);line(slot,0,3,w,3,0x494E49,90);}
''')
 s=s.replace('if(k=="tab" && b=="active")box(slot,0,h-3,w,3,0xDFB8A7,100);','if(k=="tab" && b=="active"){line(slot,5,h-2,w/2-6,h-2,0xBAAC92,90);line(slot,w/2+6,h-2,w-5,h-2,0xBAAC92,90);diamond(slot,w/2,h-3,3,0xDDD1B9);}')
 src.write_text(s,'utf8');ff('-importScript',BASE/'payload'/MOVIE,folder/'compiled.swf',folder/'compile')
 raw=unpack(original);main=[v for _,c,v in records(unpack((folder/'compiled.swf').read_bytes())) if c==12][-1];assert b'engravedKey' in main and b'clicked' in main
 pos,old=[(i,v) for i,c,v in records(raw) if c==12][-1];(folder/'panel.swf').write_bytes(pack(original[3],raw[:pos]+tag(12,main)+raw[pos+len(tag(12,old)):]))
 print(lang,size,flush=True)
if __name__=='__main__':
 with zipfile.ZipFile(next(o.glob('*0.37-FOMOD.zip'))) as z,zipfile.ZipFile(next(o.glob('*0.37-Developer*.zip'))) as d:
  pairs=[(n,z.read(n),d.read('Interface/'+'/'.join(paths(n))+'/DoAction.as').decode('utf8')) for n in z.namelist() if n.endswith('/PSQGrowthOverview.swf')]
 assert len(pairs)==16
 for n,_,_ in pairs:(w.joinpath(*paths(n))/'compile/scripts/frame_1').mkdir(parents=True,exist_ok=True)
 list(ThreadPoolExecutor(4).map(one,pairs))

