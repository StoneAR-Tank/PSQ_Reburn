import sys,json
from pathlib import Path
D=Path(__file__).resolve().parent
sys.path.insert(0,str(D.parent))
import build as b
b.STAGE=D.parents[3]/'shape-speed050'
root=Path.home()/'Documents/Codex/psq501/build/FOMOD'
b.QA=D/'glyph501';b.QA.mkdir(exist_ok=True)
layer,code=b.renderer()
needed,stats=b.glyphs(root,layer)
print(stats,flush=True)
smoke=json.loads((D/'smoke.json').read_bytes())
blob=None
loc=['zh-CN','en-US','ja-JP','zh-TW','ko-KR']
for l in b.LOCALES:
 for i,size in enumerate(b.SIZES):
    data=(root/b.variant(l,i)).read_bytes()
    record,=[row for row in smoke['rows'] if row['language']==l and tuple(row['stage'])==tuple(size)]
    assert record['sha256']==b.sha(data) and record['meta'][0]==l
    raw=b.unpack(data)
    rows=list(b.tags(raw))
    f,=[x for _,k,x in rows if k==48 and b.engraved(x)]
    if blob is None:blob=f[2:]
    assert f[2:]==blob
    idx,=[i for i,(_,k,x) in enumerate(rows) if k==12 and b.is_renderer(x)]
    init=rows[idx-1][2]
    assert rows[idx][2]==code and b'uiProbe' not in raw
    table=b.font_table(f)
    assert init[13:-3].decode('utf8')==''.join(map(chr,sorted(table)))
    missing=needed-set(table)
    assert not missing,''.join(map(chr,sorted(missing)))[:100]
    pre,=[x for _,k,x in rows if k==12 and b'\0uxStage\0\0' in x]
    assert b'\0uxLang\0\0'+l.encode()+b'\0' in pre
    assert float(pre.split(b'\0uxStage\0\0',1)[1].split(b'\0',1)[0])==size[0]/1280
assert len(smoke['rows'])==20
print(len(needed),len(table),'glyph coverage OK',flush=True)
spells=b.verify_art(blob,root)
proof=dict(languages=loc,**{k:smoke[k] for k in ['movies','screens','clicks','wheelTicks']},font=b.sha(blob),required=len(needed),embedded=len(table),spells=spells,sources=stats)
b.dump(D/'font501.json',proof)
print(proof)
