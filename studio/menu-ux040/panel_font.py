"""Embed a panel-sized subset of Noto Serif SC as a Scaleform-compatible DefineFont2."""
import sys, struct, math
from functools import lru_cache
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"g012/deps"))
import shapely
from shapely import LineString
sys.path.append("PROGRAM_FILES/FreeCAD 1.1/bin/Lib/site-packages")
from fontTools.ttLib import TTFont
from fontTools.pens.basePen import BasePen
from fontTools import subset
from fontTools.varLib.instancer import instantiateVariableFont

def bits(v,n):
    return format(v & ((1<<n)-1),'0%db'%n)

def padded(s):
    return int(s+'0'*(-len(s)%8),2).to_bytes((len(s)+7)//8,'big')

def width(vals):
    return max(1,max((v if v>=0 else ~v).bit_length()+1 for v in vals))

class Shape(BasePen):
    def __init__(self,glyphs,scale):
        super().__init__(glyphs)
        self.scale=scale
        self.x=self.y=0
        self.data=['00010000']  # One fill bit, zero line bits
        self.bounds=[]
    def coord(self,p):
        q=(round(self.scale*p[0]),round(-self.scale*p[1]))
        self.bounds.append(q)
        return q
    def _moveTo(self,p):
        self.sx,self.sy=self.coord(p)
        self.ring=[(self.sx,self.sy)]
        self.last=p
    def _lineTo(self,p):
        self.ring.append(self.coord(p))
        self.last=p
    def _qCurveToOne(self,ctrl,end):
        # Flatten to sub-EM precision before snapping the final geometry to the SWF grid.
        a=self.last
        curvature=math.hypot(a[0]-2*ctrl[0]+end[0],a[1]-2*ctrl[1]+end[1])*self.scale
        n=max(1, math.ceil(math.sqrt(curvature/1.5)))
        for i in range(1,n+1):
            t=i/n
            self._lineTo(tuple((1-t)**2*x+2*t*(1-t)*y+t*t*z for x,y,z in zip(a,ctrl,end)))
        self.last=end
    def _closePath(self):
        if self.ring[-1]!=(self.sx,self.sy):self.ring.append((self.sx,self.sy))
        if len(set(self.ring))>=3:self.contours.append(LineString(self.ring))
    _endPath=_closePath

    def encode(self):
        # PathOps has already unioned the font. Resolve contacts introduced by EM rounding.
        geom=shapely.build_area(shapely.union_all(self.contours,grid_size=1))
        geom=shapely.orient_polygons(shapely.set_precision(geom,1))
        assert geom.is_valid
        for poly in shapely.get_parts(geom):
            if poly.is_empty:continue
            for ring in (poly.exterior,*poly.interiors):
                x,y=map(int,ring.coords[0]);n=width([x,y])
                self.data+=['000101',bits(n,5),bits(x,n),bits(y,n),'1']
                for ex,ey in ring.coords[1:]:
                    ex,ey=int(ex),int(ey)
                    dx,dy=ex-x,ey-y;n=max(2,width([dx,dy]))
                    self.data+=['11',bits(n-2,4),'1',bits(dx,n),bits(dy,n)]
                    x,y=ex,ey
        return padded(''.join(self.data)+'000000')

def make_font(codes, weight=525, font_path='WINDOWS_ROOT/Fonts/NotoSerifSC-VF.ttf'):
    from fontTools.ttLib.removeOverlaps import removeOverlaps
    font=TTFont(font_path)
    codes=sorted(set(codes)&font.getBestCmap().keys())
    subsetter=subset.Subsetter();subsetter.populate(unicodes=codes);subsetter.subset(font)
    if 'fvar' in font:font=instantiateVariableFont(font,{'wght':weight},inplace=True)
    removeOverlaps(font)
    for name in font.getGlyphOrder():
        glyph=font['glyf'][name]
        if glyph.numberOfContours>0:
            glyph.flags[0] &= ~0x40  # instancer can retain advisory flag on unchanged outlines
            assert not any(f & 0x40 for f in glyph.flags)
    glyphs=font.getGlyphSet();cmap=font.getBestCmap()
    shapes=[];adv=[];bounds=[];offsets=[]
    scale=1024/font['head'].unitsPerEm;at=4*(len(codes)+1)
    for code in codes:
        pen=Shape(glyphs,scale);pen.contours=[]
        g=glyphs[cmap[code]];g.draw(pen)
        data=pen.encode()
        shapes.append(data);offsets.append(at);at+=len(data)
        adv.append(round(g.width*scale))
        coords=pen.bounds or [(0,0)];x,y=zip(*coords);values=(min(x),max(x),min(y),max(y));n=width(values)
        bounds.append(padded(bits(n,5)+''.join(bits(v,n) for v in values)))
    name=b'PSQ Engraved'
    def table(vals,fmt):return struct.pack('<'+str(len(vals))+fmt,*vals)
    return (bytes([0x8c,0,len(name)])+name+struct.pack('<H',len(codes))+table(offsets+[at],'I')+
        b''.join(shapes)+table(codes,'H')+struct.pack('<hhh',900,124,0)+table(adv,'h')+b''.join(bounds)+b'\0\0'),codes
