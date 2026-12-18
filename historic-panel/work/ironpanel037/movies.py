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
 n,b,s=pair;lang,size=paths(n);folder=w/lang/size;src=folder/'compile/scripts/frame_1/DoAction.as'
 colors=dict(zip("F1E5CF C1B7AC E2B2BA 1A151D 241A25 2F2231 2B202D B18095 987482 83677A EFACC2 846F80 785265 624554 55404E 9F677D FFD3DC 58404F B18A93 BF7C98 48303F 553849 C29792 D299AA ECC4B1 AD7889 D58B9F AA83C4 FFCDDA E8B7ED 4D3846 B98894".split(),"EEECE5 B5B5AE D2C6B4 131617 191C1D 2C3232 222729 8E918B 6A706E 69716F C4C1AF 727671 555C59 515852 414948 75817C E9E6D9 3E4645 92968C A8AFA2 262C2C 333A39 A0A396 ABB3AA E1DFD0 6A746C 9A8771 837283 D7C7AE B9A5B7 373D3C 929788".split()))
 for a,c in colors.items():s=s.replace('0x'+a,'0x'+c)
 a=s.index(' oct(s,cx,cy,r,');end=s.index(' if(id<0){s._alpha=42',a)
 s=s[:a]+""" if(id==77){
 var d=clip(s,"dragonSoul",cx,cy);d._xscale=d._yscale=r*4.45;
 // A long, incised winged wyrm. The open silhouette keeps it legible at HUD size.
 d.lineStyle(1,0xDADBCD,100);d.beginFill(0x8F998F,100);
 d.moveTo(-18,-14);d.lineTo(-11,-11);d.lineTo(-5,-4);d.lineTo(-6,-11);
 d.lineTo(0,-4);d.lineTo(5,-10);d.lineTo(5,-5);d.lineTo(17,-15);
 d.lineTo(14,-6);d.lineTo(9,1);d.lineTo(10,-5);d.lineTo(3,2);
 d.lineTo(1,7);d.lineTo(5,10);d.lineTo(-3,18);d.lineTo(0,11);
 d.lineTo(-4,8);d.lineTo(-2,2);d.lineTo(-10,-5);d.lineTo(-8,2);
 d.lineTo(-15,-6);d.lineTo(-18,-14);d.endFill();
 line(d,-15,-11,-5,-1,0x4B554F,100);line(d,13,-10,5,-2,0x565E56,100);
 line(d,0,4,-2,8,0xEEEBDD,90);
 line(s,cx-r,cy-5,cx-r,cy+5,0x686F6A,80);line(s,cx+r,cy-5,cx+r,cy+5,0x686F6A,80);
 }else{
 oct(s,cx,cy,r,0x82877F);oct(s,cx,cy,r-1.1,0x262B2B);sigil(s,n,cx,cy,r/20);
 }
 """+s[end:]
 s=s.replace('oct(g,w/2,h/2,r+1,0xABB3AA);','oct(g,w/2,h/2,r+1,0x707972);')
 s=s.replace('box(bg,0,0,1280*layoutX,720*layoutY,0x131617,100);','box(bg,0,0,1280*layoutX,720*layoutY,0x131617,94);')
 s=s.replace('line(c,x,y+32,x+25*layoutX,y+32,0xC4C1AF,100);','line(c,x,y+32,x+32*layoutX,y+32,0xC4C1AF,96);diamond(c,x+36*layoutX,y+32,2*layoutX,0xA5A798);')
 src.write_text(s,'utf8');ff('-importScript',BASE/'payload'/MOVIE,folder/'compiled.swf',folder/'compile')
 raw=unpack(b);main=[v for _,c,v in records(unpack((folder/'compiled.swf').read_bytes())) if c==12][-1];assert b'dragonSoul' in main and b'clicked' in main
 pos,old=[(i,v) for i,c,v in records(raw) if c==12][-1];(folder/'panel.swf').write_bytes(pack(b[3],raw[:pos]+tag(12,main)+raw[pos+len(tag(12,old)):]))
 print(lang,size,flush=True)
if __name__=='__main__':
 with zipfile.ZipFile(next(o.glob('*0.37-FOMOD.zip'))) as z,zipfile.ZipFile(next(o.glob('*0.37-Developer*.zip'))) as d:
  pairs=[(n,z.read(n),d.read('Interface/'+'/'.join(paths(n))+'/DoAction.as').decode('utf8')) for n in z.namelist() if n.endswith('/PSQGrowthOverview.swf')]
 assert len(pairs)==16
 for n,_,_ in pairs:(w.joinpath(*paths(n))/'compile/scripts/frame_1').mkdir(parents=True,exist_ok=True)
 list(ThreadPoolExecutor(4).map(one,pairs))
