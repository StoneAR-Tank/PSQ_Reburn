"""Build the twenty Scaleform movies from one current art library, without a template SWF."""
from pathlib import Path
from functools import lru_cache
from PIL import Image,ImageChops
import hashlib,json,os,struct,subprocess,tempfile,zlib
here=Path(__file__).resolve().parent
if not __debug__: raise RuntimeError("Use a checked Python interpreter")
def digest(b):return hashlib.sha256(b).hexdigest()
def u16(x):return struct.pack('<H',x)
def tag(k,b=b'',short=False):
    if short and len(b)<63:return u16(k*64+len(b))+b
    return struct.pack('<HI',k*64+63,len(b))+b
def movie(raw):
    return b'CWS\x08'+struct.pack('<I',len(raw)+8)+zlib.compress(raw,6)
def scan(b):
    assert b[:3] in (b'CWS',b'FWS')
    d=zlib.decompress(b[8:]) if b[:3]==b'CWS' else b[8:]
    assert len(d)+8==int.from_bytes(b[4:8],'little')
    pos=(5+4*(d[0]>>3)+7)//8+4
    while pos<len(d):
        k,n=divmod(struct.unpack_from('<H',d,pos)[0],64)
        pos+=2
        if n==63:n=struct.unpack_from('<I',d,pos)[0];pos+=4
        assert pos+n<=len(d)
        yield k,d[pos:pos+n]
        pos+=n
    assert pos==len(d) and k==0
def compile_as(tools,source):
    # A synthetic one-frame movie is enough for FFDec's AS2 compiler.
    with tempfile.TemporaryDirectory(prefix='psq-as2-') as d:
        tmp=Path(d)
        p=tmp/'scripts/frame_1/DoAction.as'
        p.parent.mkdir(parents=True)
        p.write_bytes(source.encode('utf8'))
        stub=tmp/'input.swf'
        out=tmp/'compiled.swf'
        stub.write_bytes(movie(b'\x08\x00\x00\x1e\x01\x00'+tag(12,b'\0')+b'\x40\0\0\0'))
        run=subprocess.run([tools/'java/bin/java.exe','-Djava.awt.headless=true','-Dfile.encoding=UTF-8',
                  '-jar',tools/'ffdec/ffdec.jar','-importScript',stub,out,tmp],
                  cwd=tmp,env={**os.environ,'APPDATA':str(tmp)},capture_output=True)
        if run.returncode or not out.is_file():
            raise RuntimeError((run.stdout+run.stderr).decode('utf8','replace')[-1800:])
        action,=[unit for k,unit in scan(out.read_bytes()) if k==12]
        assert action and action[-1]==0
        return action
def bits(n,w):return format(n&((1<<w)-1),'0%db'%w)
def signed(values):
    width=max(abs(v).bit_length()+1 for v in values)
    return bits(width,5)+''.join(bits(v,width) for v in values)
def pack(s):
    s+='0'*(-len(s)%8)
    return int(s,2).to_bytes(len(s)//8,'big')
def bitmap(path):
    with Image.open(path) as im:
        assert im.mode=='RGBA' and im.getbbox(),path
        w,h=im.size
        r,g,b,a=im.split()
        # SWF Lossless2 stores premultiplied ARGB, source PNGs are straight RGBA.
        pixels=Image.merge('RGBA',(a,*(ImageChops.multiply(c,a) for c in (r,g,b)))).tobytes()
    return w,h,b'\x05'+u16(w)+u16(h)+zlib.compress(pixels,9)
def sprite(i,image,short):
    w,h,rgba=image
    rect=pack(signed([0,w*20,0,h*20]))
    transform=pack('1'+signed([20<<16,20<<16])+'000000')
    edges='0001001'
    for vertical,delta in [(0,w*20),(1,h*20),(0,-w*20),(1,-h*20)]:
        n=max(2,abs(delta).bit_length()+1)
        edges+='11'+bits(n-2,4)+'0'+str(vertical)+bits(delta,n)
    shape=u16(i+1)+rect+b'\x01\x41'+u16(i)+transform+b'\0\x10'+pack(edges+'000000')
    place=tag(26,b'\x06'+u16(1)+u16(i+1)+b'\0',True)
    clip=u16(i+2)+u16(1)+place+tag(1,short=True)+tag(0,short=True)
    return tag(36,u16(i)+rgba)+tag(32,shape,short)+tag(39,clip,short)
def sprites(group,images):
    entries=group['members']
    names={name:num+2 for num,name,width in entries}
    assert len(names)==len(entries)==len(group['order']) and set(names)==set(group['order'])
    data=b''.join(sprite(num,images[name],width==2) for num,name,width in entries)
    exports=u16(len(names))+b''.join(u16(names[n])+n.encode()+b'\0' for n in group['order'])
    return data+tag(56,exports)
def glyphs(font):
    assert font[3:15]==b'PSQ Engraved'
    count=int.from_bytes(font[15:17],'little')
    start=17+struct.unpack_from('<I',font,17+count*4)[0]
    chars=struct.unpack_from(f'<{count}H',font,start)
    assert list(chars)==sorted(set(chars)) and set(map(ord,'幸遮顺序裡耻'))<=set(chars)
    s=b'\0uxChars\0\0'+''.join(map(chr,chars)).encode()+b'\0'
    return b'\x96'+u16(len(s))+s+b'\x1d\0'
def inputs(layout):
    return [*layout['bitmaps'].values(),*layout['fonts'].values(),
            *sorted({q for entry in layout['movies'].values() for q in entry['runtime'].values()})]
def build(assets,deps,target,expected):
    layout=json.loads((here/'layout.json').read_bytes())
    byname=json.loads((here.parent/'panels.json').read_bytes())
    reviewed=json.loads((here/'panels52.json').read_bytes())
    assert len(byname)==20 and len(layout['movies'])==20
    assert set(layout['movies'])=={lang+str(i) for lang in ('CN','EN','JP','TW','KR') for i in range(4)}
    root=assets/'ui/panel'
    used=inputs(layout)
    assert len(set(used))==len(used) and set(used)=={p.relative_to(root).as_posix() for p in root.rglob('*') if p.is_file()}
    images={k:bitmap(root/name) for k,name in layout['bitmaps'].items()}
    fonts=layout['fonts']
    font=(root/fonts['PSQ Engraved']).read_bytes()
    assert set(images)=={n for group in layout['groups'].values() for _,n,_ in group['members']}
    assert len(images)==152 and 'sgMark19' not in images
    groups={k:sprites(group,images) for k,group in layout['groups'].items()}
    read=lambda name:(here/'as'/name).read_text('utf-8-sig')
    layer='\n'.join(read(p+'.as') for p in ('Panel','SGArt','SGControls','SGStrings'))
    assert 'f.embedFonts = true;' in layer and 'sgTitle(bg);' in layer
    scripts={'renderer':compile_as(deps,layer),'glyphs':glyphs(font)}
    for unit in ('growth','spells','telemetry'):
        scripts[unit]=compile_as(deps,read(unit+'.as'))
    for k,v in scripts.items():
        assert digest(v)==layout['scripts'][k],('unreviewed AS change',k,digest(v))
    assert not any(s in scripts['renderer'] for s in (b'uiProbe\0',b'sgMark19\0'))
    assert b'F1\x00' not in scripts['renderer'] and set(reviewed)==set(layout['movies'])
    result={}
    for path,(lang,res) in byname.items():
        key=lang+str(res)
        config=layout['movies'][key]
        chunks=[bytes.fromhex(config['header'])]
        runtime=config['runtime'].copy()
        for step in layout['sequences'][lang]:
            kind,_,ref=step.partition(':')
            if kind=='background':b=tag(9,bytes.fromhex(ref))
            elif kind=='sprites':b=groups[ref]
            elif kind=='action':b=tag(12,scripts[ref])
            elif kind=='font':b=tag(48,u16(int(ref))+font)
            elif kind=='runtime':b=tag(12,(root/runtime.pop(ref)).read_bytes())
            elif kind=='show':b=tag(1)
            elif kind=='end':b=tag(0)
            else:raise ValueError(step)
            chunks.append(b)
        assert not runtime
        packed=movie(b''.join(chunks))
        sig=digest(packed)
        assert sig==reviewed[key],(path,sig,reviewed[key])
        assert sum(1 for kind,data in scan(packed) if kind==36)==(152 if lang=='KR' else 139)
        dest=target/key/'PSQGrowthOverview.swf'
        dest.parent.mkdir(exist_ok=True,parents=True)
        with dest.open('xb') as f:f.write(packed)
        result[expected[path]]=dest
    assert len(result)==20
    print('UI OK: 152 shared editable sprites, 20 exact panels from 5 locales and 4 sizes',flush=True)
    return result
if __name__=='__main__':
    import sys
    build(*(Path(p).resolve() for p in sys.argv[1:4]),json.loads((here.parent/'FOMOD.json').read_bytes()))
