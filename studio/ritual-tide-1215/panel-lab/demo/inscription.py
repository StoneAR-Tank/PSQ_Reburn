"""Generate the four-character inscription using the licensed panel font family."""
from fontTools.ttLib import TTFont
from fontTools.pens.svgPathPen import SVGPathPen
from fontTools import subset
from fontTools.varLib.instancer import instantiateVariableFont

def title():
    text='魅魔面板'
    font=TTFont('WINDOWS_ROOT/Fonts/NotoSerifSC-VF.ttf')
    keep=subset.Subsetter()
    keep.populate(text=text)
    keep.subset(font)
    font=instantiateVariableFont(font,{'wght':520},inplace=True)
    glyphs=font.getGlyphSet()
    words=[]
    for x,char in zip([0,1120,2250,3360],text):
        pen=SVGPathPen(glyphs)
        glyphs[font.getBestCmap()[ord(char)]].draw(pen)
        words.append(f'<path transform="translate({x} 0)" d="{pen.getCommands()}"/>')
    return """<linearGradient id="petalInk" x2="0" y2="1">
    <stop stop-color="#ffb6d4"/><stop offset=".32" stop-color="#fff6ff"/>
    <stop offset=".63" stop-color="#ffe1ee"/><stop offset="1" stop-color="#eb80ac"/></linearGradient>
    <linearGradient id="vineInk"><stop stop-color="#ce2267" stop-opacity=".04"/><stop offset=".5" stop-color="#ff7cae"/><stop offset="1" stop-color="#ce2267" stop-opacity=".04"/></linearGradient>
    <symbol id="sigil" viewBox="0 0 4360 1220">
    <g transform="translate(0 870) scale(1 -1)" fill="url(#petalInk)">""" + ''.join(words)+"""</g>
    <path fill="url(#vineInk)" d="M0 1130Q1280 1020 1810 1070Q2000 1090 2050 1040Q1970 1140 1730 1104T0 1130
    M4360 1130Q3080 1020 2550 1070Q2360 1090 2310 1040Q2390 1140 2630 1104T4360 1130
    M1570 1030Q1770 960 1930 1050Q1810 1000 1570 1030M2790 1030Q2590 960 2430 1050Q2550 1000 2790 1030
    M1980 1000Q2120 984 2180 1100Q2240 984 2380 1000Q2210 1014 2180 1216Q2150 1014 1980 1000"/>
    <path fill="#ffadd0" d="M2180 951L2212 1005L2180 1058L2148 1005Z"/></symbol>"""
