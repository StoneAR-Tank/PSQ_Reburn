"""Repack PSQ's closed polygon DefineFont2 glyphs as a web font, plus extra demo copy."""
import sys,struct,ast,io
from pathlib import Path
W=Path(__file__).resolve().parent
WORK=next(p for p in W.parents if p.name=='work')
sys.path.insert(0,str(WORK/'g012/deps'))
from fontTools.fontBuilder import FontBuilder
from fontTools.pens.ttGlyphPen import TTGlyphPen
from fontTools.pens.transformPen import TransformPen
from fontTools import subset
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont
from fontTools.ttLib.removeOverlaps import removeOverlaps
def read_functions(file,name):
    tree=ast.parse((WORK/'claude-ui05'/file).read_text('utf-8-sig'))
    tree.body=[n for n in tree.body if isinstance(n,ast.FunctionDef) and n.name==name]
    namespace={'struct':struct}
    exec(compile(tree,str(file),'exec'),namespace)
    return namespace[name]
def build():
    font_table=read_functions('build_movies.py','font_table')
    contours=read_functions('verify_panel_font.py','contours')
    data=font_table((W/'assets/engraved.bin').read_bytes())
    chars=set(''.join(p.read_text('utf8') for p in W.iterdir() if p.suffix in ['.js','.css','.tsv','.tpl']))
    use={ord(c) for c in chars if 32<=ord(c)<65535}|set(range(32,127))
    glyphs={'.notdef':TTGlyphPen(None).glyph()}
    widths={'.notdef':(512,0)};mapping={}
    def new(code,pen,advance):
        key='uni%04X'%code
        mapping[code]=key
        g=pen.glyph()
        widths[key]=(advance,min((p[0] for p in g.coordinates),default=0))
        glyphs[key]=g
    for code in sorted(use&data.keys()):
        raw,adv,_=data[code];pen=TTGlyphPen(None)
        for left,right,ring in contours(raw):
            assert ring[0]==ring[-1] and (left,right)==(0,1)
            pen.moveTo((ring[0][0],-ring[0][1]))
            for x,y in ring[1:-1]:pen.lineTo((x,-y))
            pen.closePath()
        new(code,pen,adv)
    count=len(mapping)
    for path in ['WINDOWS_ROOT/Fonts/NotoSerifSC-VF.ttf',WORK/'korean043/NotoSerifKR.ttf']:
        font=TTFont(path)
        missing=(use-mapping.keys())&font.getBestCmap().keys()
        if not missing:continue
        st=subset.Subsetter();st.populate(unicodes=missing);st.subset(font)
        if 'fvar' in font:font=instantiateVariableFont(font,{'wght':460},inplace=True)
        removeOverlaps(font)
        scale=1024/font['head'].unitsPerEm
        gs=font.getGlyphSet(); cm=font.getBestCmap()
        from fontTools.pens.recordingPen import DecomposingRecordingPen
        for code in sorted(missing):
            pen=TTGlyphPen(None)
            g=gs[cm[code]]; recorder=DecomposingRecordingPen(gs)
            g.draw(recorder)
            recorder.replay(TransformPen(pen,(scale,0,0,scale,0,0)))
            new(code,pen,round(g.width*scale))
    fb=FontBuilder(1024,isTTF=True)
    fb.setupGlyphOrder(list(glyphs))
    fb.setupCharacterMap(mapping)
    fb.setupGlyf(glyphs)
    fb.setupHorizontalMetrics(widths)
    fb.setupHorizontalHeader(ascent=900,descent=-124)
    fb.setupNameTable({'familyName':'PSQ Engraved Demo','styleName':'Regular','fullName':'PSQ Engraved Demo Regular','psName':'PSQEngravedDemo-Regular','uniqueFontIdentifier':'PSQ-ScarletSigil-Demo-01','copyright':'Derived from Noto Serif SC / KR. © 2017–2023 Adobe.','licenseDescription':'SIL Open Font License 1.1'})
    fb.setupOS2(sTypoAscender=900,sTypoDescender=-124,usWinAscent=1200,usWinDescent=360)
    fb.setupPost()
    fb.font.flavor='woff'
    fb.save(W/'assets/demo.woff')
    print('SWF glyphs',count,'extra',len(mapping)-count,'OS fallback',repr(''.join(map(chr,sorted(use-mapping.keys())))))
if __name__=='__main__':build()

