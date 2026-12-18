"""Replace only frame actions. Keep every existing glyph, rank emblem, and art symbol."""
from pathlib import Path
import re
import sys
import struct
import zlib
import hashlib

here=Path(__file__).resolve().parent
prior=here.parents[1]/'psq-panel48'
sys.path.insert(0,str(prior))
from build_movie import ff,tag

def tags(path):
    b=path.read_bytes()
    raw=zlib.decompress(b[8:])
    pos=(5+4*(raw[0]>>3)+7)//8+4
    while pos<len(raw):
        value=struct.unpack_from('<H',raw,pos)[0]
        size=value&63;pos+=2
        if size==63:
            size=struct.unpack_from('<I',raw,pos)[0];pos+=4
        yield value>>6,raw[pos:pos+size]
        pos+=size

def build():
    old=prior/'payload/interface/PSQGrowthOverview.swf'
    assert hashlib.sha256(old.read_bytes()).hexdigest()=='27a2af4666b0d9e30fddc8263cd7c30924f16e6c78627dc3a864a5c44b879095'
    widths=re.search(r'var widths = (\{\};\s*(?:widths\[\d+\]=\d+;\s*)+);',(prior/'movie/scripts/frame_1/DoAction.as').read_text('utf8'))
    assert widths
    source=(here/'GrowthOverview.as').read_text('utf8')
    target=here/'movie/scripts/frame_1/DoAction.as'
    target.parent.mkdir(parents=True,exist_ok=True)
    target.write_text(source.replace('__GLYPH_WIDTHS__',widths[1]),'utf8')
    out=here/'payload/interface/PSQGrowthOverview.swf';out.parent.mkdir(parents=True,exist_ok=True)
    ff('-importScript',old,out,here/'movie')
    assert [(code,data) for code,data in tags(out) if code!=12]==[(code,data) for code,data in tags(old) if code!=12]
    ff('-export','script',here/'decoded',out)
    decoded=(here/'decoded/scripts/frame_1/DoAction.as').read_text('utf-8-sig')
    for symbol in ('layoutAspect','layoutX','setMeters','setFocus','onRelease','present'):
        assert symbol in decoded,symbol
    assert 'contentScale' not in decoded
    print(f'SWF {out.stat().st_size} bytes, original assets verified, sha256 {hashlib.sha256(out.read_bytes()).hexdigest()}')

if __name__=='__main__':
    build()
