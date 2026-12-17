"""Audit final Scaleform bytes; run standalone against a staging root or unpacked installer."""
from build_movies import W,ROOT,DEV,inventory,spellnames,font_table,engraved,tags,unpack
from pathlib import Path
import sys,re,json,math,hashlib,struct,zlib
from functools import lru_cache
import shapely
from shapely.geometry import Polygon,LinearRing
from PIL import Image,ImageDraw

def contours(data,reference=False):
    pos=0
    def take(n,signed=False):
        nonlocal pos
        if pos+n>8*len(data):raise ValueError('truncated shape')
        end=pos+n;v=(int.from_bytes(data[pos//8:(end+7)//8],'big')>>(-end%8))&((1<<n)-1)
        pos=end
        return v-(1<<n) if signed and n and v>>(n-1) else v
    nf,nl=take(4),take(4);x=y=left=right=0;ring=[];rings=[]
    def close():
        if ring:
            assert ring[-1]==ring[0],('open contour',ring[:1],ring[-1:])
            rings.append((left,right,ring))
    while True:
        if take(1):
            straight=take(1);n=take(4)+2
            if straight:
                if take(1):x+=take(n,True);y+=take(n,True)
                elif take(1):y+=take(n,True)
                else:x+=take(n,True)
            else:
                cx=x+take(n,True);cy=y+take(n,True)
                ex=cx+take(n,True);ey=cy+take(n,True)
                for i in range(1,8):
                    t=i/8;ring.append(((1-t)**2*x+2*(1-t)*t*cx+t*t*ex,(1-t)**2*y+2*(1-t)*t*cy+t*t*ey))
                x,y=ex,ey
            ring.append((x,y));continue
        f=take(5)
        if f==0:close();break
        assert not f&16
        if f&1:
            close();n=take(5);x=take(n,True);y=take(n,True);ring=[(x,y)]
        if f&2:left=take(nf)
        if f&4:right=take(nf)
        if f&8:take(nl)
    return rings

def reference_fill():
    f=Path('MO2_ROOT/mods/字体美化-霞鹜文楷/Interface/FuturaBookBT.swf')
    for _,k,b in tags(unpack(f.read_bytes())):
        if k!=75 or b'wqy-microhei' not in b[:40]:continue
        pos=5+b[4];count=struct.unpack_from('<H',b,pos)[0];pos+=2
        offsets=struct.unpack_from('<'+str(count+1)+'I',b,pos)
        codes=struct.unpack_from('<'+str(count)+'H',b,pos+offsets[-1])
        i=codes.index(ord('魅'))
        rings=contours(b[pos+offsets[i]:pos+offsets[i+1]],True)
        largest=max(rings,key=lambda r:Polygon(r[2]).area)
        return largest[:2],LinearRing(largest[2]).is_ccw
    raise ValueError('missing reference font')

@lru_cache(maxsize=2)
def audit_font(font):
    t=font_table(font);out={}
    for c,(data,advance,_) in t.items():
        rings=contours(data);polys=[]
        for l,r,coords in rings:
            assert (l,r)==(0,1)
            poly=Polygon(coords)
            assert poly.is_valid and poly.area>0 and poly.exterior.is_simple,(hex(c),shapely.is_valid_reason(poly))
            polys.append((poly,poly.exterior.is_ccw))
        # Nested rings alternate winding; independent rings have no overlapping interiors.
        for i,(poly,positive) in enumerate(polys):
            depth=0
            for j,(other,_) in enumerate(polys):
                if i==j or other.disjoint(poly):continue
                if other.covers(poly):depth+=1
                else:assert poly.covers(other) or other.touches(poly),hex(c)
            assert positive==(depth%2==0),hex(c)
        out[c]=([list(p.exterior.coords) for p,_ in sorted(polys,key=lambda v:-v[0].area)],advance)
    return out

def check_action(b):
    assert b[0]==0x88
    pool=b[5:3+int.from_bytes(b[1:3],'little')].split(b'\0')
    idx=pool.index(b'embedFonts')
    operand=b'\x08'+bytes([idx]) if idx<256 else b'\x09'+struct.pack('<H',idx)
    # FFDec emits a Push ending with the property name and Boolean true, followed by SetMember.
    i=b.index(b'uxText\0',3+int.from_bytes(b[1:3],'little'))
    start=i-3;assert b[start]==0x8e
    body=start+3+int.from_bytes(b[start+1:start+3],'little')
    fn=b[body:body+int.from_bytes(b[body-2:body],'little')]
    assert operand+b'\x96\x02\x00\x05\x01\x4f' in fn,(idx,fn[fn.find(operand)-10:fn.find(operand)+16].hex())

def sheet(table,names,size):
    import numpy as np
    # Sample the SWF contours on a 3x grid. Off-centre samples avoid tie-breaking on shared edges.
    supersample=3
    scale=size*supersample/1024
    cell=15*size;row=math.ceil(size*1.45)
    im=Image.new('RGB',(cell*2*supersample,row*17*supersample),(30,23,36))
    @lru_cache
    def glyph(code):
        rings,advance=table[code]
        if not rings:return None,0,0
        xs,ys=zip(*(v for ring in rings for v in ring))
        x0,y0=math.floor(min(xs)*scale),math.floor(min(ys)*scale)
        x1,y1=math.ceil(max(xs)*scale),math.ceil(max(ys)*scale)
        y,x=np.ogrid[y0:y1,x0:x1]
        signed=np.zeros((y1-y0,x1-x0),dtype=np.int16)
        parity=np.zeros_like(signed,dtype=bool)
        for ring in rings:
            poly=Polygon(ring)
            inside=shapely.contains_xy(poly,(x+0.4789)/scale,(y+0.5131)/scale)
            parity ^= inside
            signed += inside if poly.exterior.is_ccw else -inside.astype(np.int16)
        assert np.array_equal(parity,signed!=0),(code,size)
        mask=Image.fromarray(parity.astype(np.uint8)*255)
        return mask,x0,y0
    for i,name in enumerate(names):
        x=((i//17)*cell+8)*supersample;y=((i%17)*row+size)*supersample
        for c in name:
            mask,dx,dy=glyph(ord(c))
            if mask is not None:
                left,top=round(x)+dx,y+dy
                im.paste((247,230,226),(left,top,left+mask.width,top+mask.height),mask)
            x+=table[ord(c)][1]*scale
    im.resize((im.width//supersample,im.height//supersample),Image.Resampling.LANCZOS).save(W/f'spells-{size}px.png')

def verify(root):
    files=sorted(root.rglob('PSQGrowthOverview.swf'));assert len(files)==20
    required=inventory();ids,names=spellnames()
    names=[names[('PSQSuccuRoseStorm' if i=='RoseStorm' else i).lower()] for i in ids];assert len(names)==34
    assert reference_fill()==((0,1),True)
    assert '/utf-8' in (W.parent/'release047/build.py').read_text('utf8')
    for fw in ('sexlab','ostim'):
        inc=(W.parent/'release047'/fw/'native/PanelSpellTree.inc').read_text('utf8')
        assert all('"'+prefix+'"' in inc for prefix in ('魅魔之术:','魅魔之術:','魅魔之术：','魅魔之術：'))
    from build_movies import compile_
    canonical=compile_((DEV/'Panel.as').read_text('utf8'))
    seen={}
    for f in files:
        rows=list(tags(unpack(f.read_bytes())))
        font,=[b for _,k,b in rows if k==48 and engraved(b)]
        table=audit_font(font)
        renderer,=[b for _,k,b in rows if k==12 and b'uxReplaceText\0' in b and b'embedFonts\0' in b]
        assert renderer==canonical, f
        check_action(renderer)
        idx=next(i for i,(_,k,b) in enumerate(rows) if k==12 and b==renderer)
        _,k,init=rows[idx-1];assert k==12 and init.startswith(b'\x96') and init[3:].startswith(b'\0uxChars\0\0') and init.endswith(b'\0\x1d\0')
        chars=list(map(ord,init[13:-3].decode()))
        assert chars==sorted(table) and required<=table.keys() and set(map(ord,'幸遮顺序裡耻'))<=table.keys()
        for _,k,b in rows:
            if k==12:
                for n in re.findall(rb'\0_(\d+)\0\x07\x01\0\0\0',b):assert int(n) in table
        seen[str(f.relative_to(root))]=hashlib.sha256(f.read_bytes()).hexdigest()
    for size in [15,27,54,58]:sheet(table,names,size)
    short=[re.sub(r'^(?:魅魔之[术術][:：]|魅魔·|Succubus Art: )','',n) for n in names]
    assert all(short) and sum(n.startswith(('魅魔之术:','魅魔之術:')) for n in names)==22
    sheet(table,short,36)
    result=dict(overlap_simple=0,files=seen,glyphs=len(table),spells=len(names),open_contours=0,self_intersections=0,missing=0)
    (W/'verification.json').write_text(json.dumps(result,indent=2),'utf8')
    print('Verified',len(files),'movies,',len(table),'glyphs and',len(names),'spell names.')
if __name__=='__main__':verify(Path(sys.argv[1]) if len(sys.argv)>1 else ROOT)


