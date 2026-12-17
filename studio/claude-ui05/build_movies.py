from live_chars import *
import hashlib,sys,struct
sys.path[:0]=[str(W.parent/'g012'/'deps'),str(W.parent/'menu-ux040'),str(W.parent/'panel-refit046')]
from movies import compile_,records as tags,tag,unpack
from panel_font import make_font,TTFont
def font_table(data):
    npos=5+data[4];n=struct.unpack_from('<H',data,npos)[0];base=npos+2
    off=struct.unpack_from('<'+str(n+1)+'I',data,base)
    codes=struct.unpack_from('<'+str(n)+'H',data,base+off[-1])
    loc=base+off[-1]+2*n
    adv=struct.unpack_from('<'+str(n)+'h',data,loc+6)
    pos=loc+6+n*2;table={}
    for i,c in enumerate(codes):
        end=pos+(5+4*(data[pos]>>3)+7)//8
        table[c]=(data[base+off[i]:base+off[i+1]],adv[i],data[pos:end]);pos=end
    assert pos+2==len(data)
    return table
def engraved(b):return b[5:5+b[4]]==b'PSQ Engraved'
def build():
    paths=sorted(ROOT.rglob('PSQGrowthOverview.swf'));assert len(paths)==20
    codes=inventory().copy()
    for p in paths:
        for _,k,b in tags(unpack(p.read_bytes())):
            if k==48 and engraved(b):codes.update(font_table(b))
    table={}
    for path in ['WINDOWS_ROOT/Fonts/NotoSerifSC-VF.ttf',W.parent/'korean043/NotoSerifKR.ttf','WINDOWS_ROOT/Fonts/seguisym.ttf']:
        available=set(TTFont(path).getBestCmap())
        chosen=(codes-table.keys())&available
        if not chosen:continue
        print(path,len(chosen),flush=True)
        font,_=make_font(chosen,460,path)
        table.update(font_table(b'\0\0'+font))
    assert codes==table.keys(),''.join(map(chr,sorted(codes-table.keys())))
    codes=sorted(codes);off=[4*(len(codes)+1)]
    for c in codes:off.append(off[-1]+len(table[c][0]))
    head=b'\x8c\0\x0cPSQ Engraved'+struct.pack('<H',len(codes))
    blob=head+struct.pack('<'+str(len(off))+'I',*off)+b''.join(table[c][0] for c in codes)+struct.pack('<'+str(len(codes))+'H',*codes)
    blob+=struct.pack('<hhh',900,124,0)+struct.pack('<'+str(len(codes))+'h',*(table[c][1] for c in codes))+b''.join(table[c][2] for c in codes)+b'\0\0'
    renderer=compile_((DEV/'Panel.as').read_text('utf8'))
    (W/'renderer.bin').write_bytes(renderer)
    lookup=''.join(map(chr,codes)).encode()
    push=b'\0uxChars\0\0'+lookup+b'\0'
    init=b'\x96'+struct.pack('<H',len(push))+push+b'\x1d\0'
    for p in paths:
        orig=p.read_bytes();raw=unpack(orig);rows=list(tags(raw));out=[raw[:rows[0][0]]];nf=na=0
        for _,k,b in rows:
            if k==12 and b[3:13]==b'\0uxChars\0\0' and b.endswith(b'\0\x1d\0') and len(b)==int.from_bytes(b[1:3],'little')+5:continue
            if k==48 and engraved(b):b=b[:2]+blob;nf+=1
            if k==12 and b'uxReplaceText\0' in b and b'embedFonts\0' in b:
                out.append(tag(12,init));b=renderer;na+=1
            out.append(tag(k,b))
        assert nf==na==1
        data=b''.join(out);dest=W/'movies'/p.relative_to(ROOT);dest.parent.mkdir(parents=True,exist_ok=True)
        dest.write_bytes(orig[:4]+struct.pack('<I',len(data)+8)+zlib.compress(data,6))
    print('Built',len(paths),len(codes),flush=True)
if __name__=='__main__':
    build()
    from verify_panel_font import verify
    verify(W/'movies')
