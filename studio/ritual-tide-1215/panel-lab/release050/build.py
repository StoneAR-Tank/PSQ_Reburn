"""Build Scarlet for each v0.49 language/resolution template. Never write to the input tree."""
from __future__ import annotations
import argparse, hashlib, json, re, struct, sys, zlib
from pathlib import Path
from functools import lru_cache
BASE=Path(__file__).resolve().parent
LAB=BASE.parent
STAGE=LAB.parent
WORK=STAGE.parent
sys.path.insert(0,str(LAB))
import swf
from swf import tags,tag,unpack,engraved,font_table,make_font,TTFont,verify,sha,U16,Image,bitmap_symbol
from live_chars import chars,strings
from trim_icon import exports,prune
QA=BASE/'qa'
INPUT=Path.home()/'Documents/Codex/p50pack/input/FOMOD'
OUT=BASE/'FOMOD'
ART_BASE=64700
LOCALES={'sc':1,'en':6,'ja':14,'tw':22,'ko':30}
SIZES=((1280,720),(2560,1440),(1920,1080),(3840,2160))
# The first template intentionally keeps its 1280x720 internal frame.
# 2560x1600 is the viewport selected by the user, not the SWF header RECT.
VIEWPORTS=((2560,1600),*SIZES[1:])
DICTIONARY={2,6,7,10,11,14,20,21,22,32,33,34,35,36,37,39,46,48,60,75,83,84,87,90,91}
NAME='PSQGrowthOverview.swf'
def check(ok,*what):
    if not ok:raise ValueError(what)
def dump(file,data):
    file.parent.mkdir(parents=True,exist_ok=True)
    file.write_text(json.dumps(data,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
def read(p):return p.read_text(encoding='utf-8-sig')
def variant(l,n):return Path('20_Options')/('90-Panel' if l=='sc' else '91-Languages')/f'Group{LOCALES[l]+n:03}'/'interface'/NAME
def renderer():
    files=sorted((BASE/'as').glob('*.as'))
    check([x.name for x in files]==["Panel.as","SGArt.as","SGControls.as","SGStrings.as"],files)
    layer='\n'.join(read(p) for p in files)
    check(not re.search(r'[\u4e00-\u9fff]',read(files[2])),'unlocalized control')
    check('f.embedFonts = true;' in layer and 'sgTitle(bg);' in layer and 'sgMark19' not in layer)
    compiled=swf.one(layer)
    verify.check_action(compiled)
    for name in ('sgTitle','sgStrings','sgRangeKeys','sgGeneralKeys','sgStep','uxWheel','sgWheelMode','uxNextClick','scarletTarget','uxReplaceText','uxNativeText','uxUseClickQueue','present','setFocus','uxText','sgInscription','$EverywhereFont','PSQ Engraved','PSQ    ·    REBURN'):
        check(name.encode()+b'\0' in compiled,'AS2 contract',name)
    return layer,compiled
def glyphs(root,source):
    stats={}
    required=set(range(32,127))
    def collect(cat,s):
        check('\ufffd' not in s,'replacement character in',cat)
        required.update(chars(s))
        stats[cat]=stats.get(cat,0)+1
    for fw in ('sexlab','ostim'):
        native=STAGE/fw/'native'
        check(native.is_dir(),native)
        for f in native.rglob('*'):
            if f.is_file() and f.suffix.lower() in ('.cpp','.h','.inc','.hpp'):collect(fw,read(f))
        inc=read(native/'PanelSpellTree.inc')
        check(all('"'+word+'"' in inc for word in ('魅魔之术:','魅魔之術:','魅魔之术：','魅魔之術：')),native,'spell prefix')
    check((STAGE/'sexlab/native/ScarletLocale.inc').is_file(),'missing Scarlet locale')
    check('/utf-8' in read(STAGE/'build.py'),'native compiler flags')
    for p in root.rglob('*'):
        if not p.is_file():continue
        name=p.as_posix().lower()
        if p.name.lower()=='psq playersuccubusquest.esm':
            for *_,s in strings(p):collect('esmFields',s)
            stats['esm']=stats.get('esm',0)+1
        elif '/storageutildata/psq/' in name and p.suffix.lower()=='.json':
            collect('storage',json.dumps(json.loads(p.read_bytes()),ensure_ascii=False))
        elif '/translations/' in name and p.suffix.lower()=='.txt':
            raw=p.read_bytes()
            collect('translations',raw.decode('utf-16' if raw.startswith((b'\xff\xfe',b'\xfe\xff')) else 'utf-8-sig'))
    for key in ('esm','storage','translations'):check(stats.get(key,0)>0,root,key)
    collect('as',source)
    for f in ('auto.json','sentences.json','source.json','terms.txt','templates.txt'):
        collect('ko',read(WORK/'korean043'/f))
    for f in (LAB/'demo').glob('*.js'):collect('local',"".join(c for c in read(f) if '\u3400'<=c<='\u9fff'))
    collect('names','莱迪亚瑟拉娜猩红健在索菲亚芙瑞雅伊索尔达艾拉穆月米拉贝尔莉蒂亚密涅瓦伊莉雅卡莉娅赛琳娜露西娅')
    return required,stats
def font(root,wanted):
    original=unpack((INPUT/variant('sc',2)).read_bytes())
    ref,=[b for _,k,b in tags(original) if k==48 and engraved(b)]
    table=font_table(ref)
    used=[('v0.49',len(table))]
    remaining=wanted-table.keys()
    cache=QA/'fonts'
    cache.mkdir(parents=True,exist_ok=True)
    for f in (Path('WINDOWS_ROOT/Fonts/NotoSerifSC-VF.ttf'),WORK/'korean043/NotoSerifKR.ttf',Path('WINDOWS_ROOT/Fonts/seguisym.ttf')):
        if not remaining:break
        take=set(TTFont(f).getBestCmap())&remaining
        if not take:continue
        used.append((f.name,len(take)))
        code=sha((WORK/'menu-ux040/panel_font.py').read_bytes()+f.read_bytes()+str(sorted(take)).encode()+b'460')
        path=cache/(code+'.font')
        if not path.exists():
            extra,g=make_font(take,460,f)
            check(set(g)==take,f.name)
            path.write_bytes(b'\0\0'+extra)
        current=font_table(path.read_bytes());check(current.keys()==take,'font subset',path)
        table.update(current)
        remaining-=take
    check(not remaining,'missing characters',''.join(map(chr,sorted(remaining))))
    codes=sorted(table)
    offsets=[4*(len(codes)+1)]
    for c in codes:offsets.append(offsets[-1]+len(table[c][0]))
    blob=b'\x8c\0\x0cPSQ Engraved'+U16(len(codes))
    blob+=struct.pack('<'+str(len(offsets))+'I',*offsets)+b''.join(table[c][0] for c in codes)+struct.pack('<'+str(len(codes))+'H',*codes)
    blob+=struct.pack('<hhh',900,124,0)+struct.pack('<'+str(len(codes))+'h',*(table[c][1] for c in codes))+b''.join(table[c][2] for c in codes)+b'\0\0'
    push=b'\0uxChars\0\0'+''.join(map(chr,codes)).encode()+b'\0'
    init=b'\x96'+U16(len(push))+push+b'\x1d\0'
    check(len(push)<65536 and font_table(b'\0\0'+blob)==table,'font roundtrip')
    check(set(map(ord,'幸遮顺序裡耻'))<=table.keys())
    return table,blob,init,used,ref[2:]
def art():
    # KR artwork already uses 63200..63224, JA reaches 64682.
    blocks=[];links=[];names=[]
    for i,f in enumerate(sorted((LAB/'art').glob('sg*.png'))):
        im=Image.open(f)
        check(im.mode=='RGBA' and im.getbbox() and im.getbbox()[2]>20,f)
        base=ART_BASE+i*3
        blocks.append(bitmap_symbol(base,im))
        links.append(U16(base+2)+f.stem.encode()+b'\0')
        names.append(f.stem)
    expected={'sgMark'+str(i) for i in (*range(1,19),*range(20,24))}
    check(len(names)==28 and {x for x in names if x.startswith('sgMark')}==expected,'artwork',names)
    return b''.join(blocks)+tag(56,U16(len(links))+b''.join(links)),names
def init_only(b):return b[3:13]==b'\0uxChars\0\0' and b.endswith(b'\0\x1d\0') and len(b)==int.from_bytes(b[1:3],'little')+5
def is_renderer(b):return b'uxReplaceText\0' in b and b'embedFonts\0' in b
def ids(rows):return [int.from_bytes(b[:2],'little') for _,k,b in rows if k in DICTIONARY]
def rect(raw):
    n=raw[0]>>3
    bits=''.join(format(x,'08b') for x in raw[:(5+4*n+7)//8])[5:]
    xl,xh,yl,yh=(int(bits[i*n:(i+1)*n],2) for i in range(4))
    return (xh-xl)//20,(yh-yl)//20
def actions(rows):
    return [x for _,k,x in rows if k==12 and not init_only(x) and not is_renderer(x)]
def preserve(a,lang):
    if lang=='ko' and b'\0uxStage\0\0' in a:
        check(a.count(b'\0uxLang\0\0sc\0')==1,'KR preamble')
        # Legacy Korean registers extra heading dictionaries after the renderer.
        # Select its title/footer before the first-frame arrays are built too.
        return a.replace(b'\0uxLang\0\0sc\0',b'\0uxLang\0\0ko\0')
    return a
def compress(header,raw):
    check(header[:3]==b'CWS','CWS')
    return header[:4]+struct.pack('<I',len(raw)+8)+zlib.compress(raw,6)
def assemble(src,lang,index,blob,init,assets,renderer,reference):
    raw=unpack(src);rows=list(tags(raw))
    out=[raw[:rows[0][0]]]
    check(rect(raw)==SIZES[index],'stage',lang,index,rect(raw))
    check(max(ids(rows))<ART_BASE and len(set(ids(rows)))==len(ids(rows)),'symbol range',lang)
    nf=na=nc=0
    expected=[]
    for i,(at,k,b) in enumerate(rows):
        end=rows[i+1][0] if i+1<len(rows) else len(raw)
        old=raw[at:end]
        if k==12 and init_only(b):
            nc+=1
            continue
        if k==48 and engraved(b):
            check(b[2:]==reference,'divergent source font',lang)
            old=tag(k,b[:2]+blob);nf+=1
        if k==12 and is_renderer(b):
            out.extend([assets,tag(12,init)])
            old=tag(k,renderer);na+=1
        elif k==12:
            made=preserve(b,lang)
            if made!=b:old=tag(k,made)
        out.append(old)
        expected.append(old)
    check(nf==na==nc==1,'expected one font, old AS, index',nf,na,nc)
    return compress(src,b''.join(out)),expected
def validate(program,expected,locale,index,renderer,blob,init,artnames,source):
    data=unpack(program);rows=list(tags(data))
    check(data[:rows[0][0]]==unpack(source)[:rows[0][0]] and rect(data)==SIZES[index],'stage changed')
    check(program[:4]==source[:4] and struct.unpack_from('<I',program,4)[0]==len(data)+8,'header changed')
    check(prune(program)==program,'retired picture present')
    check(all(word.encode() not in data for word in ('sgMark19','龙裔魅魔','DragonbornSuccubus_Pink','uiProbe','dbgWheelMode','dbgNext')),'test/retired payload')
    syms=ids(rows)
    check(len(set(syms))==len(syms),'duplicate symbols')
    check(sorted(j for j in syms if j>=ART_BASE)==list(range(ART_BASE,ART_BASE+3*len(artnames))),'invalid Scarlet symbols')
    exports_all=[(symbol,word.decode('utf8')) for _,k,b in rows if k==56 for symbol,word in exports(b)]
    check(all(symbol in syms for symbol,_ in exports_all),'dangling linkage')
    check([name for _,name in exports_all if name.startswith('sg')]==artnames,'unexpected symbol names')
    check(all(sum(n==x for _,n in exports_all)==1 for x in artnames),'duplicate names')
    check(sum(n.startswith("psqKoreanHeading") for _,n in exports_all)==(13 if locale=='ko' else 0),'Korean pictograms')
    remain=[]
    for i,(a,k,b) in enumerate(rows):
        if k in DICTIONARY and int.from_bytes(b[:2],'little')>=ART_BASE:continue
        if k==56 and all(n>=ART_BASE for n,_ in exports(b)):continue
        if k==12 and init_only(b):continue
        remain.append(data[a:rows[i+1][0] if i+1<len(rows) else len(data)])
    check(remain==expected,'pre-existing bytes changed')
    f,=[x for _,k,x in rows if k==48 and engraved(x)]
    check(f[2:]==blob,'font data changed')
    i,=[i for i,(_,k,b) in enumerate(rows) if k==12 and is_renderer(b)]
    check(rows[i][2]==renderer and rows[i-1][1:]==(12,init),'renderer/index mismatch')
    verify.check_action(rows[i][2])
    pre,=[x for _,k,x in rows if k==12 and b'\0uxStage\0\0' in x]
    check(b'\0uxLang\0\0'+locale.encode()+b'\0' in pre,'language bootstrap',locale)
    check(float(pre.split(b'\0uxStage\0\0',1)[1].split(b'\0',1)[0])==SIZES[index][0]/1280,'stage scale')
    check(init[13:-3].decode('utf8')==''.join(map(chr,sorted(font_table(f)))),'font/codepoint mismatch')
    for _,k,b in rows:
        if k==12:
            for n in re.findall(rb'\0_(\d+)\0\x07\x01\0\0\0',b):
                check(chr(int(n)).encode('utf8') in init,'unknown KR glyph')
    return len(rows),len(syms)
def verify_art(blob,root):
    verify.W=QA
    check(verify.reference_fill()==((0,1),True),'FuturaBookBT winding')
    verified=verify.audit_font(b'\0\0'+blob)
    src=read(STAGE/'sexlab/native/PanelSpellTree.h')
    names={ed.lower():v for k,i,f,ed,v in strings(root/'10_SexLab/PSQ PlayerSuccubusQuest.esm') if k==b'SPEL' and f==b'FULL'}
    ids=re.findall(r'\{"(\w+)",(?:destruction|illusion|alteration|restoration),',src)
    labels=[names[('PSQSuccuRoseStorm' if i=='RoseStorm' else i).lower()] for i in ids]
    check(len(labels)==34,'spells',len(labels))
    for size in (15,27,54,58):verify.sheet(verified,labels,size)
    short=[re.sub(r'^(?:魅魔之[术術][:：]|魅魔·|Succubus Art: )','',n) for n in labels]
    check(all(short) and sum(n.startswith(('魅魔之术:','魅魔之術:')) for n in labels)==22,'half-width prefixes')
    verify.sheet(verified,short,36)
    return len(labels)
def qa_preview(data,hook):
    raw=unpack(data)
    frame,=[p for p,k,b in tags(raw) if k==1]
    return compress(data,raw[:frame]+tag(12,hook)+raw[frame:])
def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--verify',type=Path,help='verify a release tree instead of rebuilding staging files')
    parser.add_argument('--data',type=Path,help='use finalized PSQ game data to audit glyph coverage')
    parser.add_argument('--no-preview',action='store_true')
    args=parser.parse_args()
    check(__debug__,'verification must not run with -O')
    destination=args.verify.resolve() if args.verify else OUT
    root=args.data.resolve() if args.data else destination if args.verify else INPUT
    check((INPUT/variant('sc',2)).is_file(),INPUT,'Run release050/base.py first.')
    layer,code=renderer()
    needed,stats=glyphs(root,layer)
    table,blob,init,used,ref=font(root,needed)
    print('glyphs',len(table),used,stats,flush=True)
    pictures,names=art()
    lab=not args.no_preview and not args.verify
    if lab:
        qa_source='\n'.join(read(x) for x in (swf.legacy/'Probe.as',LAB/'qa/Extras.as',QA/'LocaleProbe.as'))
        hook=swf.one(qa_source)
    files=[];rows=[]
    for l in LOCALES:
        for i,dim in enumerate(SIZES):
            name=variant(l,i)
            before=(INPUT/name).read_bytes()
            path=destination/name
            result,required=assemble(before,l,i,blob,init,pictures,code,ref)
            if not args.verify:
                path.parent.mkdir(parents=True,exist_ok=True)
                path.write_bytes(result)
            final=path.read_bytes()
            check(final==result,'packaging mismatch',path)
            ntag,nsym=validate(final,required,l,i,code,blob,init,names,before)
            files.append(dict(src=(Path('FOMOD')/name).as_posix(),dst=name.as_posix(),language=l,resolution='%dx%d'%VIEWPORTS[i],stage='%dx%d'%dim,sha256=sha(final),before=sha(before),bytes=len(final),symbols=nsym,tags=ntag))
            if lab:
                preview=f'preview-{l}-{i}.swf'
                (QA/preview).write_bytes(qa_preview(final,hook))
                rows.append(dict(url=preview,sha256=sha(final),language=l,width=dim[0],height=dim[1],index=i))
            print(l,dim,path.name,len(final),sha(final)[:12],flush=True)
    check(len({f['sha256'] for f in files})==20,'unique movies')
    check({(destination/Path(x['dst'])).resolve() for x in files}=={p.resolve() for p in destination.rglob(NAME)},'package movie set')
    if lab:dump(QA/'movies.json',rows)
    spells=verify_art(blob,root)
    result={'movies':len(files),'languages':list(LOCALES),'dimensions':VIEWPORTS,'internalStage':SIZES,'renderer':sha(code),'font':sha(blob),'fontSources':used,
            'glyphs':len(table),'required':len(needed),'spells':spells,'zeroOpenContours':True,'overlap_simple':0,'selfIntersections':0,'embedding':True,
            'actualMissing':len(needed-table.keys()),'inputCounts':stats,'localizedHeadingAndHints':True,'symbolsAdded':names,'reusedBase':True,
            'retiredThumb':False,'retainedTattooIds':list(range(1,19))+list(range(20,24)),'sourceArtIdBase':ART_BASE}
    dump(QA/('verified-final.json' if args.verify else 'font-audit.json'),result)
    if not args.verify:dump(BASE/'sync.json',dict(files=files,qa=result))
    print('VERIFIED',len(files),'movies',len(table),'glyphs',spells,'spells',flush=True)
if __name__=='__main__':main()

