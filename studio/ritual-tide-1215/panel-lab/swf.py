"""Build the Chinese Group003 SWF using the active Scaleform code, original font table
and G-012 outline gate. Preview hooks are appended to a separate QA movie only."""
from kit import *
import hashlib,sys,struct,zlib
legacy=demo.parent/'claude-ui05'
sys.path[:0]=[str(legacy),str(demo.parent/'psq-panel48')]
from build_movies import tags,tag,unpack,engraved,font_table,compile_,TTFont,make_font
from build_movie import bitmap_symbol, U16,Image
import verify_panel_font as verify
from functools import lru_cache
sha=lambda b:hashlib.sha256(b).hexdigest()
area=w/'qa'
cache=area/'cache'
cache.mkdir(parents=True,exist_ok=True)
origin=Path('MO2_ROOT/mods/PSQ Reburn v0.48 - SexLab/interface/PSQGrowthOverview.swf')
target=w/'Data/interface'/origin.name
target.parent.mkdir(parents=True,exist_ok=True)
def one(s):
    f=cache/(sha(s.encode())+'.action')
    if not f.exists():
        raw=compile_(s)
        if not raw:raise ValueError('empty AS')
        f.write_bytes(raw)
    return f.read_bytes()
def source():
    return '\n'.join(read(f) for f in [w/'as/Panel.as',*sorted((w/'as').glob('SG*.as'))])
def art():
    blocks=[];exports=[];report={}
    for i,p in enumerate(sorted((w/'art').glob('sg*.png'))):
        key=p.stem
        im=Image.open(p)
        assert im.mode=='RGBA' and im.getbbox() and im.getbbox()[2]>20,(key,im.mode,im.size,im.getbbox())
        base=63200+i*3
        f=cache/f'{base}_{sha(p.read_bytes())}.asset'
        if not f.exists():f.write_bytes(bitmap_symbol(base,im))
        blocks.append(f.read_bytes())
        exports.append(U16(base+2)+key.encode()+b'\0')
        report[key]=im.size
    # Skin overlays use stable sprite IDs 20..23. Do not shift saved links.
    expected={'sgMark'+str(i) for i in (*range(1,19),*range(20,24))}
    assert len(exports)==28 and {k for k in report if k.startswith('sgMark')}==expected,report
    put(area/'art.json',json.dumps(report))
    return b''.join(blocks)+tag(56,U16(len(exports))+b''.join(exports))
def font(table,s):
    # Keep all embedded glyphs, including translations, add only characters the active
    # panel didn't already have. Cover all new native literals, not just UI titles.
    for f in n.iterdir():
        if f.name.startswith(('Scarlet','Panel','Transform','PotionView','OtherSettings','WeiLong','Menu40')) and f.suffix in ('.h','.inc'):
            s+='\n'+read(f)
    # Include all SC strings from the approved catalogue. Keep game-supplied
    # translations and dynamically named NPCs on the normal fallback path.
    for js in demo.glob("*.js"):
        s+="".join(c for c in read(js) if '\u3400'<=c<='\u9fff')
    s+="莱迪亚瑟拉娜猩红健在索菲亚芙瑞雅伊索尔达艾拉穆月米拉贝尔莉蒂亚密涅瓦伊莉雅卡莉娅赛琳娜露西娅"
    desired=set(ord(c) for c in s if c.isprintable() and ord(c)<65536)
    new=desired-set(table)
    for path in ['WINDOWS_ROOT/Fonts/NotoSerifSC-VF.ttf','WINDOWS_ROOT/Fonts/seguisym.ttf','WINDOWS_ROOT/Fonts/malgun.ttf']:
        if not new or not Path(path).is_file():continue
        take=set(TTFont(path).getBestCmap()) & new
        if not take:continue
        cachefile=cache/(sha((path+str(sorted(take))).encode())+'.font')
        if not cachefile.exists():cachefile.write_bytes(b'\0\0'+make_font(take,460,path)[0])
        table.update(font_table(cachefile.read_bytes()))
        new-=take
    assert not new,''.join(map(chr,new))
    codes=sorted(table);off=[4*(len(codes)+1)]
    for c in codes:off.append(off[-1]+len(table[c][0]))
    head=b'\x8c\0\x0cPSQ Engraved'+U16(len(codes))
    blob=head+struct.pack('<'+str(len(off))+'I',*off)+b''.join(table[c][0] for c in codes)+struct.pack('<'+str(len(codes))+'H',*codes)
    blob+=struct.pack('<hhh',900,124,0)+struct.pack('<'+str(len(codes))+'h',*(table[c][1] for c in codes))+b''.join(table[c][2] for c in codes)+b'\0\0'
    push=b'\0uxChars\0\0'+''.join(map(chr,codes)).encode()+b'\0'
    return blob,b'\x96'+U16(len(push))+push+b'\x1d\0'
def build():
    orig=origin.read_bytes();raw=unpack(orig);rows=list(tags(raw))
    assert sha(orig)=='6a1dbe9cfeea428a530d6273c3bb4ac3ec338ef229b192c22e2848ca53836542'
    assert max(int.from_bytes(b[:2],'little') for _,k,b in rows if k in (2,6,10,11,14,20,21,22,32,33,34,35,36,37,39,46,48))<63200
    table=next(font_table(b) for _,k,b in rows if k==48 and engraved(b))
    oldCount=len(table)
    layer=source()
    render=one(layer)
    verify.check_action(render)
    print('AS2',len(render),flush=True)
    blob,init=font(table,layer)
    print('Glyphs',oldCount,len(table),flush=True)
    assets=art()
    def bake(hook=None):
        out=[raw[:rows[0][0]]];nf=na=0
        for _,k,b in rows:
            if k==12 and b[3:13]==b'\0uxChars\0\0' and b.endswith(b'\0\x1d\0') and len(b)==int.from_bytes(b[1:3],'little')+5:continue
            if k==48 and engraved(b):b=b[:2]+blob;nf+=1
            if k==12 and b'uxReplaceText\0' in b and b'embedFonts\0' in b:
                out.extend([assets,tag(12,init)]);b=render;na+=1
            if k==1 and hook:out.append(tag(12,hook))
            out.append(tag(k,b))
        assert nf==na==1
        data=b''.join(out)
        return orig[:4]+struct.pack('<I',len(data)+8)+zlib.compress(data,6)
    prod=bake()
    b=unpack(prod);movies=list(tags(b))
    assert all(b'uiProbe\0' not in data for _,k,data in movies if k==12)
    assert b'sgMark19\0' not in b
    final=next(data for _,k,data in movies if k==48 and engraved(data))
    assert font_table(final)==table and sum(1 for _,k,val in movies if k==12 and val==init)==1
    if '--audit' in sys.argv:
        audited=verify.audit_font(final)
        assert len(audited)==len(table)
        print('Audited all SWF contours',len(audited))
    target.write_bytes(prod)
    probe=read(legacy/'Probe.as')
    if (area/'Extras.as').is_file():probe+='\n'+read(area/'Extras.as')
    (area/'preview.swf').write_bytes(bake(one(probe)))
    put(area/'movie.json',json.dumps(dict(sha256=sha(prod),bytes=len(prod),input=sha(orig),glyphs=len(table),new=len(table)-oldCount,renderer=sha(render),audit='--audit' in sys.argv),indent=2))
    print(read(area/'movie.json'))
if __name__=='__main__':build()
