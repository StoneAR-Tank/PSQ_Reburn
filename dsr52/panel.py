"""Read DefineFont2/3 code tables directly from the shipped files, without a Flash VM."""
import re,zlib,struct
from pathlib import Path
def tables(blob):
    assert blob[:3] in (b'CWS',b'FWS')
    data=zlib.decompress(blob[8:]) if blob[:3]==b'CWS' else blob[8:]
    assert len(data)+8==int.from_bytes(blob[4:8],'little')
    pos=(5+4*(data[0]>>3)+7)//8+4
    while pos<len(data):
        title=struct.unpack_from('<H',data,pos)[0];pos+=2
        n=title&63
        if n==63:n=struct.unpack_from('<I',data,pos)[0];pos+=4
        body=data[pos:pos+n];pos+=n
        if title>>6 in (48,75):
            flags=body[2];nlen=body[4];name=body[5:5+nlen].rstrip(b'\0')
            size=struct.unpack_from('<H',body,5+nlen)[0];base=7+nlen
            if not size:continue
            fmt='<I' if flags&8 else '<H'
            codes=base+struct.unpack_from(fmt,body,base+struct.calcsize(fmt)*size)[0]
            values=struct.unpack_from('<'+str(size)+('H' if flags&4 else 'B'),body,codes)
            yield name.decode('utf8','replace'),set(map(chr,values))
def messages(src):
    code=(src/'main/native/TransformLayout04.inc').read_text('utf8')
    block=code.split('using psq::localization::Display;')[-1]
    lines=[re.findall('"(.*?)"',v) for v in re.findall(r'Display\((.*?)\)',block)]
    assert len(lines)==12 and all(len(r)==5 for r in lines),len(lines)
    return dict(zip(['CN','EN','JP','TW','KR'],zip(*lines)))
def audit(src,panels,read):
    words=messages(src)
    checked=set()
    for name,(lang,res) in panels.items():
        fonts=dict(tables(read(name)))
        glyph=fonts['PSQ Engraved']
        missing=set(''.join(words[lang])+'DSRPSQ')-glyph
        if missing:raise ValueError((lang,res,''.join(sorted(missing))))
        assert (lang,res) not in checked
        checked.add((lang,res))
    assert len(checked)==20
    return len(checked)
