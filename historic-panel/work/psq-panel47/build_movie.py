"""Build a Scaleform AS2 movie with transparent PSQ emblems and legible Chinese labels."""
from pathlib import Path
import hashlib
import json
import math
import struct
import subprocess
import zlib
from PIL import Image, ImageDraw, ImageFont

HERE = Path(__file__).resolve().parent
WORKSPACE = HERE.parents[1]
ART = WORKSPACE / 'outputs/PSQ十级魅魔纹样-20261006'
JAVA = WORKSPACE.parents[1] / '2026-09-29/ch/work/ReSaver/ReSaver_Renewed/runtime/bin/java.exe'
JAR = HERE.parent / 'psq-energybar-styles-20261023/swf/ffdec/ffdec.jar'
LIVE = Path('MO2_ROOT/mods/PSQ Reburn v0.29')
U16 = lambda value: struct.pack('<H', value)

def bitstring(value, width):
    return format(value & ((1 << width)-1), '0%db' % width)

def packed(bits):
    bits += '0' * (-len(bits) % 8)
    return int(bits, 2).to_bytes(len(bits)//8, 'big')

def signed(values):
    width = max(1, max(abs(int(v)).bit_length()+1 for v in values))
    return bitstring(width,5) + ''.join(bitstring(v,width) for v in values)

def rect(w,h):
    return packed(signed([0,w*20,0,h*20]))

def tag(code,data=b''):
    if len(data)<63:
        return U16(code<<6 | len(data))+data
    return U16(code<<6 | 63)+struct.pack('<I',len(data))+data

def bitmap_symbol(base, image):
    """AS2 linkage needs a MovieClip, not a bare bitmap character."""
    w,h=image.size
    rgba=image.convert('RGBA')
    from PIL import ImageChops
    r,g,b,a=rgba.split()
    pixels=Image.merge('RGBA',(a,ImageChops.multiply(r,a),ImageChops.multiply(g,a),ImageChops.multiply(b,a))).tobytes()
    bitmap=tag(36,U16(base)+bytes([5])+U16(w)+U16(h)+zlib.compress(pixels,9))
    matrix=packed('1'+signed([20<<16,20<<16])+'0'+'00000')
    runs='000100'+'1' # Type 0, NewStyles 0, LineStyle 0, FillStyle1 1, FillStyle0 0, MoveTo 0
    for vertical,delta in [(False,w*20),(True,h*20),(False,-w*20),(True,-h*20)]:
        n=max(2,abs(delta).bit_length()+1)
        runs+='11'+bitstring(n-2,4)+'0'+str(int(vertical))+bitstring(delta,n)
    runs+='000000'
    shape=tag(32,U16(base+1)+rect(w,h)+bytes([1,0x41])+U16(base)+matrix+bytes([0,0x10])+packed(runs))
    place=tag(26,bytes([6])+U16(1)+U16(base+1)+bytes([0]))
    sprite=tag(39,U16(base+2)+U16(1)+place+tag(1)+tag(0))
    return bitmap+shape+sprite

def ff(*args):
    r=subprocess.run([JAVA,'-Dfile.encoding=UTF-8','-jar',JAR,*map(str,args)],capture_output=True)
    log=(r.stdout+r.stderr).decode('utf8',errors='replace')
    if r.returncode or 'SEVERE' in log or 'compilation error' in log.lower():raise RuntimeError(log)
    return log

def main():
    source=(HERE/'GrowthOverview.as').read_text('utf8')
    native=''.join((HERE/'native'/name).read_text('utf8') for name in ['Panel46.h','PanelRead46.inc','PanelMovie46.inc','TransformView47.inc','TransformPanel47.inc','PanelStrings47.inc'])
    text=source+native+'0123456789+- /.,‹›　←→…'
    for p in (LIVE/'SKSE/Plugins/StorageUtilData/PSQ').glob('RacialTraits*.json'):
        data=json.loads(p.read_text('utf-8-sig'))['stringList']
        text+=''.join(data['name']+data['race'])
    chars=sorted(set(c for c in text if c.isprintable() or c=='　'))
    glyphs={};symbols=[];exports=[];art_hashes={}
    def add(name,image):
        base=len(symbols)*3+1
        symbols.append(bitmap_symbol(base,image))
        exports.append(U16(base+2)+name.encode('ascii')+b'\0')
    for entry in json.loads((ART/'manifest.json').read_text('utf8')):
        path=ART/entry['file']
        art_hashes[str(entry['level'])]=hashlib.sha256(path.read_bytes()).hexdigest()
        image=Image.open(path).convert('RGBA').resize((224,224),Image.Resampling.LANCZOS)
        add('rank'+str(entry['level']),image)
    font=ImageFont.truetype('SYSTEM_DIR/Fonts/NotoSerifSC-VF.ttf',48)
    font.set_variation_by_axes([525])
    for name in ('titleCrest','nightSky'):
        add(name,Image.open(HERE/'art'/(name+'.png')))
    for char in chars:
        width=max(1,math.ceil(font.getlength(char)))
        glyphs[str(ord(char))]=width
        im=Image.new('RGBA',(width+6,64))
        ImageDraw.Draw(im).text((1,48),char,font=font,anchor='ls',fill='white')
        add('g'+str(ord(char)),im)
    # Set the frame dimensions directly so Skyrim's ShowAll scales the entire panel together.
    raw=rect(1280,720)+U16(30*256)+U16(1)+tag(9,bytes.fromhex('17171d'))+b''.join(symbols)+tag(56,U16(len(exports))+b''.join(exports))+tag(12,b'\0')+tag(1)+tag(0)
    blank=HERE/'art.swf';blank.write_bytes(b'CWS\x08'+struct.pack('<I',len(raw)+8)+zlib.compress(raw,9))
    (HERE/'movie/scripts/frame_1/DoAction.as').write_text(source.replace('__GLYPH_WIDTHS__','{};\n'+'\n'.join(f'widths[{k}]={v};' for k,v in glyphs.items())),'utf8')
    output=HERE/'payload/interface/PSQGrowthOverview.swf'
    print(ff('-importScript',blank,output,HERE/'movie'))
    print(ff('-export','script',HERE/'decoded',output))
    dec=(HERE/'decoded/scripts/frame_1/DoAction.as').read_text('utf-8-sig')
    for method in ['present','setMeters','setFocus','button','textAt']:
        assert 'function '+method+'(' in dec,method
    (HERE/'art-manifest.json').write_text(json.dumps(art_hashes,indent=2))
    print('Built',output.stat().st_size,'bytes;',len(glyphs),'glyphs and ten level emblems.')
if __name__=='__main__':main()
