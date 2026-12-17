"""Build from v0.5 movie templates. Only the renderer, font and character table may change.
All preview-only hooks remain outside movies/FOMOD. No game, mod manager or web service is used.
"""
from pathlib import Path
import argparse, json, os, shutil, subprocess, sys

D = Path(__file__).resolve().parent
W = D.parents[1]
R = W.parent / "ritual-tide-1215/panel-lab/release050"
BASELINE = Path.home() / "Documents/Codex/psq501/FOMOD"
QA = D / ("qa-check" if os.getenv("PSQ_PANEL_CANDIDATE")=="1" else "qa")
MOVIES = D / ("movies-check" if os.getenv("PSQ_PANEL_CANDIDATE")=="1" else "movies")
sys.path.insert(0, str(R))
import build as b

def native_stage():
    """Copy just the live, two-branch source projections for the full glyph gate."""
    subprocess.run([sys.executable,"-B",W/"main/sync.py","--check"],cwd=W,check=True)
    for language in ("sexlab", "ostim"):
        base = W / language / "native"
        files = {p.relative_to(base): p for p in base.rglob("*") if p.is_file()}
        to = QA / "live" / language / "native"
        for name, path in files.items():
            (to/name).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(path, to/name)
        b.check({p.relative_to(to) for p in to.rglob("*") if p.is_file()} == files.keys(), "stale audit source")
    shutil.copyfile(W/"build.py", QA/"live/build.py")

def probe():
    text = "\n".join(b.read(p) for p in (b.swf.legacy/"Probe.as", b.LAB/"qa/Extras.as", R/"qa/LocaleProbe.as"))
    text = text.replace("s+=child.text+", r'''if(child.text.length>0){
             _root.qaCount501++;
             if(child.textWidth>child._width || child.textHeight>child._height)
                _root.qaLarge501+=child.text+" ["+child.textWidth+","+child.textHeight+" / "+child._width+","+child._height+"]\t";
          }
          s+=child.text+''').replace("function qaLabels(){",'function qaLabels(){_root.qaCount501=0;_root.qaLarge501="";')
    text += r'''
function qaBounds501(){return _root.qaCount501+"\t"+_root.qaLarge501;}
uiApi.addCallback("qaBounds501",_root,qaBounds501);
function qaLiveWheel(enabled){_root.sgWheelNative=enabled;return _root.sgWheelNative;}
uiApi.addCallback("qaLiveWheel",_root,qaLiveWheel);
function qaRail(id){
   var f=uxFocusRects[id];
   var r=f.range;
   if(r==undefined)return "missing";
   return [r.saved,r.travel,r.originX,r.tip._x,f.w,f.h,scarletTarget(),r.uxTip].join("|");
}
uiApi.addCallback("qaRail",_root,qaRail);
function qaLiveHeight(){
   var range=uxFocusRects[41].bodyRail;
   return [range.down,range.valueText.text,range.heightField.text].join("|");
}
uiApi.addCallback("qaLiveHeight",_root,qaLiveHeight);
function qaBrew(){
   for(var k in uxRowCells){
      var m=uxRowCells[k].mc.cauldronMist;
      if(m!=undefined)return [m.power,m.speed,m.burst,m.rim._alpha,_root.sgLastReceipt].join("|");
   }
   return "none";
}
uiApi.addCallback("qaBrew",_root,qaBrew);
'''
    return b.swf.one(text)

def replace(source, raw, code, blob, init, reference):
    rows = list(b.tags(raw))
    font, = [x for _,k,x in rows if k==48 and b.engraved(x)]
    old, = [x for _,k,x in rows if k==12 and b.is_renderer(x)]
    chars, = [x for _,k,x in rows if k==12 and b.init_only(x)]
    b.check(font[2:]==reference, "divergent legacy font")
    pairs = [(b.tag(k,x),b.tag(k,y)) for k,x,y in ((12,old,code),(48,font,font[:2]+blob),(12,chars,init))]
    data=raw
    for a,z in pairs:
        b.check(data.count(a)==1, "ambiguous SWF tag")
        data=data.replace(a,z)
    back=data
    for a,z in reversed(pairs):
        b.check(back.count(z)==1, "ambiguous new SWF tag")
        back=back.replace(z,a)
    b.check(back==raw, "unexpected bytes")
    art=[name.decode("utf8") for _,k,v in rows if k==56 for _,name in b.exports(v) if name.startswith(b"sg")]
    remain=[]
    for j,(start,k,v) in enumerate(rows):
        if k in b.DICTIONARY and int.from_bytes(v[:2],"little")>=b.ART_BASE:continue
        if k==56 and all(i>=b.ART_BASE for i,_ in b.exports(v)):continue
        if k==12 and b.init_only(v):continue
        tag=raw[start:rows[j+1][0] if j+1<len(rows) else len(raw)]
        remain.append(dict(pairs).get(tag,tag))
    return b.compress(source,data), remain, art

def build(path, verify_only, no_preview):
    b.BASE, b.INPUT, b.STAGE, b.QA = D, path.resolve(), QA/"live", QA
    b.swf.cache=QA/"cache"
    b.swf.cache.mkdir(parents=True,exist_ok=True)
    os.environ["APPDATA"]=str(b.swf.cache)
    native_stage()
    layer, code=b.renderer()
    for name in (b"sgBrew",b"sgRailHint",b"sgWheelNative",b"scarletTarget",b"uxReplaceText"):
        b.check(name+b"\0" in code,"missing AS2 contract",name)
    wanted, stats=b.glyphs(b.INPUT,layer)
    table, blob, init, used, ref=b.font(b.INPUT,wanted)
    used[0]=("v0.5",used[0][1])
    b.check(wanted<=table.keys(),"glyphs")
    print(f"{len(code)} bytes renderer, {len(wanted)} source characters, {len(table)} embedded.",flush=True)
    spells=b.verify_art(blob,b.INPUT)
    hook=probe() if not no_preview else None
    if hook:shutil.copyfile(R/"shape/movie.html",QA/"movie.html")
    films, previews=[], []
    for language in b.LOCALES:
        for index,(width,height) in enumerate(b.SIZES):
            name=b.variant(language,index)
            source=(b.INPUT/name).read_bytes()
            program, expected, art=replace(source,b.unpack(source),code,blob,init,ref)
            b.validate(program,expected,language,index,code,blob,init,art,source)
            filename=Path("FOMOD")/name
            new=MOVIES/filename
            if not verify_only:
                new.parent.mkdir(parents=True, exist_ok=True)
                new.write_bytes(program)
            b.check(new.read_bytes()==program, "staged SWF changed",name)
            films.append(dict(src=filename.as_posix(),original=b.sha(source),sha256=b.sha(program)))
            if hook:
                url=f"preview-{language}-{index}.swf"
                (QA/url).write_bytes(b.qa_preview(program,hook))
                previews.append(dict(language=language,index=index,width=width,height=height,url=url,sha256=b.sha(program)))
        print(language,"ok",flush=True)
    films.sort(key=lambda v:"90-Panel/Group003/" not in v["src"])
    if verify_only:b.check(films==json.loads((MOVIES/"verified.json").read_bytes()),"hash index drift")
    else:b.dump(MOVIES/"verified.json",films)
    if previews:b.dump(QA/"movies.json",previews)
    b.dump(MOVIES/"font-report.json",dict(inputs=stats,source=len(wanted),embedded=len(table),missing=0,
           provider=used,spells=spells,renderer=b.sha(code),font=b.sha(blob),movies=len(films),probesIncluded=False))
    print("Verified",len(films),"movies,",spells,"spell names.",flush=True)

if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input",type=Path,default=BASELINE)
    parser.add_argument("--verify",action="store_true")
    parser.add_argument("--no-preview",action="store_true")
    args=parser.parse_args()
    if not __debug__:raise RuntimeError("verification cannot use -O")
    build(args.input,args.verify,args.no_preview)
