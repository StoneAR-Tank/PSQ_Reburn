"""Strict, opt-in stock 3BA adapter. Input is the user's *outer* DSR 1.4.1 folder.
Produce only PSQ overrides and never copy or modify any global TRI or body.
"""
from pathlib import Path
from hashlib import sha256
import json, os, struct
if not __debug__:raise RuntimeError('checks required')
here=Path(__file__).resolve().parent
folder='actors/character/daedra-seducer/character assets'
anchor='SKSE/Plugins/PSQ/DSR-BodyTRI.enabled'
def inputs(core):
    refs=json.loads((here/'stock.json').read_bytes())
    data={}
    for k,h in refs.items():
        b=(core.parent/k).read_bytes()
        assert sha256(b).hexdigest()==h,("Unexpected DSR build",k)
        data[Path(k).name]=b
    return data
def u(b,p,n=4):
    assert 0<=p<=len(b)-n
    return int.from_bytes(b[p:p+n],'little')
def uint(n):
    return int(n).to_bytes(4,'little')
def header(b):
    assert b.startswith(b'Gamebryo File Format, Version 20.2.0.7\n')
    p=b.index(b'\n')+1
    assert u(b,p)==0x14020007 and b[p+4]==1 and u(b,p+5)==12 and u(b,p+13)==100
    n=u(b,p+9);p+=17
    for _ in range(3):p+=b[p]+1
    count=u(b,p,2);p+=2
    types=[]
    for _ in range(count):
        size=u(b,p);p+=4
        types.append(b[p:p+size].decode());p+=size
    ids=struct.unpack_from('<%dH'%n,b,p);p+=2*n
    sizes=struct.unpack_from('<%dI'%n,b,p);p+=4*n
    count=u(b,p);m=p+4;p+=8
    strings=[];offsets=[]
    for _ in range(count):
        offsets.append(p);size=u(b,p);p+=4
        strings.append(b[p:p+size]);p+=size
    assert u(b,m)==max(map(len,strings))
    assert u(b,p)==0
    p+=4
    shapes={};links=[]
    start=p
    def getblock(i,kind):
        assert types[ids[i]]==kind
        return start+sum(sizes[:i])
    for idx,size in zip(ids,sizes):
        t=types[idx]
        if t=='NiStringExtraData' and strings[u(b,p)]==b'BODYTRI':links.append(u(b,p+4))
        if t=='BSTriShape':
            name=strings[u(b,p)].decode()
            nExtra=u(b,p+4)
            offset=p+12+nExtra*4+4+52+4+16+12+8
            skin=getblock(u(b,offset-20),'BSDismemberSkinInstance')
            part=getblock(u(b,skin+4),'NiSkinPartition')
            total,width=u(b,part+4),u(b,part+8)
            assert total and width and not total%width
            shapes[name]=total//width
        p+=size
    assert p+4+4*u(b,p)==len(b)
    assert len(links)==1 and shapes
    i=links[0]
    assert strings[i].lower().endswith(b'.tri')
    return m,offsets[i],strings[i],shapes,b[start:],max(len(x) for n,x in enumerate(strings) if n!=i)
def redirect(b,target):
    m,offset,path,shapes,body,other=header(b)
    t=target.replace('/','\\').encode()
    assert b'..' not in t and b':' not in t
    result=b[:m]+uint(max(other,len(t)))+b[m+4:offset]+uint(len(t))+t+b[offset+4+len(path):]
    _,_,repath,recheck,blocks,_=header(result)
    assert repath==t and shapes==recheck and blocks==body
    return result
def morphs(b):
    assert b[:4]==b'PIRT'
    p=4
    def small():
        nonlocal p
        n=u(b,p,2);p+=2
        return n
    def text():
        nonlocal p
        n=b[p];p+=1;s=b[p:p+n].decode();p+=n
        return s
    out={}
    for stride in (8,6):
        if p==len(b):break
        for _ in range(small()):
            name=text();limit=out.get(name,-1)
            for _ in range(small()):
                text();p+=4;n=small()
                if n:limit=max(limit,max(u(b,p+i*stride,2) for i in range(n)))
                p+=n*stride
            out[name]=limit
    assert p==len(b)
    return out
def build(core):
    data=inputs(core)
    result={anchor:b'PSQ 0.52 - DSR Redux 1.4.1 stock 3BA only\r\n'}
    report={}
    for k,b in data.items():
        if not k.endswith('.nif'):continue
        m,off,old,shapes,_,_=header(b)
        name=k[:-6]+'.tri'
        assert old.decode().replace('\\','/').lower()=='actors/character/character assets/'+name
        if name=='1stpersonfemalehands.tri':
            # DSR 1.4.1 shipped an artHands morph on Hands. The first/third
            # person NIFs are byte-identical except for this one string.
            assert 'artHands' in morphs(data[name]) and 'Hands' in shapes
            name='femalehands.tri'
            assert redirect(b,'actors/character/character assets/'+name)==data[k[9:]]
        rows=morphs(data[name])
        assert set(rows)==set(shapes),(k,shapes,rows)
        assert all(0<=rows[n]<shapes[n] for n in rows),(k,rows,shapes)
        target=folder+'/'+name
        patch=redirect(b,target)
        assert redirect(patch,old.decode())==b
        result['meshes/'+folder+'/'+k]=patch
        report[k]={'points':shapes,'maxTriVertex':rows,'target':target,'unchangedBlocks':True}
    assert len(report)==10 and len({x['target'] for x in report.values()})==4
    return result,report
def checks(core):
    # Fingerprint the effective files, not markers alone. A higher-priority
    # BodySlide output can replace one glove after the FOMOD has installed.
    files,report=build(core)
    data=inputs(core)
    allfiles={Path(k).name:v for k,v in files.items() if k.endswith('.nif')}
    for rec in report.values():
        name=Path(rec['target']).name
        allfiles[name]=data[name]
    lines=['// Generated by dsr52/stock.py from the outer 1.4.1 mesh option.']
    for name,b in sorted(allfiles.items()):
        h=0x811c9dc5
        for v in b:h=((h^v)*0x01000193)&0xffffffff
        lines.append('{"%s",%dU,0x%08XU},'%(name,len(b),h))
    return '\n'.join(lines)+'\n'
if __name__=='__main__':
    _,report=build(Path(os.environ['PSQ_DSR141']))
    print('10 NIF round trips, 4 TRI, 2 matched hand pairs, 0 edited geometry blocks')
