"""Offline PSQ v0.5 panel checks. No Skyrim, MO2, DLL loading or deployment.

From the project root:
  python work/shape-speed050/lab/panel/run_all.py
  python work/shape-speed050/lab/panel/run_all.py --rebuild
"""
import argparse
import hashlib
import itertools
import json
import os
from pathlib import Path
import subprocess
import sys

D = Path(__file__).resolve().parent
M = D / ("movies-check" if os.getenv("PSQ_PANEL_CANDIDATE")=="1" else "movies")
Q = D / ("qa-check" if os.getenv("PSQ_PANEL_CANDIDATE")=="1" else "qa")
F = Q / "fixtures"
LOCALES = dict(sc="zh-CN", en="en-US", ja="ja-JP", tw="zh-TW", ko="ko-KR")

def read(path):
    return json.loads(path.read_bytes())

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def hit_test(rows):
    samples=0
    for screen,(_,ops,_,roles) in rows.items():
        targets={}
        for j in range(0,len(ops),8):
            kind,x,y,w,h,key,_,_=ops[j:j+8]
            if key<0 or kind in ("meter","emblem"):
                continue
            assert key not in targets, (screen,key)
            assert w>0 and h>0 and x>=0 and y>=0 and x+w<=1280 and y+h<=720,(screen,key,x,y,w,h)
            if roles[j//8].startswith("sgTrx|"):
                # The range uses its lower part for dragging. The top-left toggle
                # and the higher-z numeric editor are clicked separately in Ruffle.
                assert key in (260,261) and kind=="range" and h>=95
                y+=h*.37
                h*=.63
            targets[key]=(x,y,x+w,y+h)
        for (i,(ax,ay,bx,by)),(j,(cx,cy,dx,dy)) in itertools.combinations(targets.items(),2):
            assert min(bx,dx)<=max(ax,cx) or min(by,dy)<=max(ay,cy), (screen,i,j)
        samples+=len(targets)
    return samples

def audit():
    main=D.parents[1]/"main"
    subprocess.run([sys.executable,"-B",main/"sync.py","--check"],check=True)
    sources={}
    for route in ("sexlab","ostim"):
        projection=Q/"live"/route/"native"
        for path in (main/"native").iterdir():
            if not path.is_file() or not path.name.startswith(("Panel","Scarlet","TransformLayout","TransformPanel","TransformView","GrowthMenu","Potion")):
                continue
            effective=main.parent/route/"native"/path.name
            proof=digest(projection/path.name)
            assert digest(effective)==proof, ("layout source changed",route,path.name)
            sources[route+"/"+path.name]=proof
    native=read(M/"native-audit.json")
    for name,expected in native["sha256"].items():
        base=D/"test" if name=="native.cpp" else Q/"native" if name in ("poll.inc","body.inc") else D.parents[1]/"sexlab/native"
        assert digest(base/name)==expected, name
    fonts = read(M/"font-report.json")
    assert fonts["missing"] == 0 and fonts["spells"] == 34 and not fonts["probesIncluded"]
    movies = read(M/"verified.json")
    manifest = read(Q/"movies.json")
    render = read(M/"smoke.json")
    assert fonts["movies"] == len(movies) == len(manifest) == len(render["rows"]) == render["movies"] == 20
    assert not render["overflow"]
    indexes = {(v["language"],v["index"]) for v in manifest}
    assert indexes == {(l,i) for l in LOCALES for i in range(4)}
    layouts = {}
    hit_boxes = 0
    spell_sources = read(Q/"spell-names.json")
    assert len(spell_sources)==len(LOCALES)
    for source in movies:
        assert digest(M/source["src"]) == source["sha256"]
    actual = {r["sha256"]:r for r in render["rows"]}
    assert len(actual) == 20 and set(actual) == {v["sha256"] for v in movies}
    for folder,name in ((F,"SexLab"), (F/"ostim","OStim")):
        checks = read(folder/"verification.json")
        assert checks.keys() == LOCALES.keys()
        assert sorted(checks["en"]["sourceValues"]) == sorted(("伊莉雅","瑟拉娜","索菲亚","莱迪亚"))
        for code,locale in LOCALES.items():
            file = folder/("views-"+code+".json")
            rows = read(file)
            info = checks[code]
            assert digest(file) == info["sha256"]
            assert len(rows) == info["views"] and len(rows) >= 57
            assert sum(len(o[1])//8 for o in rows.values()) == info["ops"]
            assert {"allEyesMiddle", "allEyesLast", "shape", "TRX", "roster", "brewReceipt", "galleryAuto", "spell3", "soulsEmpty"} <= rows.keys()
            hit_boxes+=hit_test(rows)
            names=spell_sources[list(LOCALES).index(code)]
            nodes={}
            for page in ("spell0","spell1","spell2","spell3"):
                ops=rows[page][1]
                for j in range(0,len(ops),8):
                    if ops[j]=="spellNode":
                        index=ops[j+5]-320
                        assert index not in nodes and 0<=index<34
                        nodes[index]=ops[j+7]
            assert len(nodes)==34 and [nodes[i] for i in range(34)]==names
            for page,expect in (("shape","110"),("shapeMin","1"),("shapeMax","600")):
                ops=rows[page][1]
                labels={ops[j+5]:ops[j+7] for j in range(0,len(ops),8)}
                assert labels[178].split("|")[-1]==expect+"%" and labels[41].split("|")[0]==expect
            if name == "OStim":
                common = read(F/file.name)
                del common["sexlab"]
                assert rows == common, "OStim differs outside the SexLab-only panel"
            layouts.setdefault(locale,{})[name] = info
    clips = []
    for v in manifest:
        r = actual[v["sha256"]]
        assert r["language"] == v["language"] and r["stage"] == [v["width"], v["height"]]
        assert r["fixture"] == layouts[LOCALES[r["language"]]]["SexLab"]["sha256"]
        assert r["drags"]==3 and r["clicks"]>=15
        assert not any(x["overflow"] for x in r["views"].values())
        assert len(r["views"]) >= 31 and r["rails"] >= 18 and r["clicks"] >= 5
        if v["index"] == 2:
            assert r["wheel"] >= 108 and len(r["views"]) == layouts[LOCALES[r["language"]]]["SexLab"]["views"]
        for screen,data in r["views"].items():
            for label in data["ellipsis"]:
                if label != "…":
                    clips.append([LOCALES[r["language"]],r["stage"],screen,label])
    report = dict(version="v0.5", runtime="offline Ruffle with QA-only probes", fonts=fonts, native=native,
                  spellNames=digest(Q/"spell-names.json"),
                  layouts=layouts, hitBoxes=hit_boxes, sources=sources, manifest=digest(M/"verified.json"), render=digest(M/"smoke.json"),
                  metrics={k:v for k,v in render.items() if k!="rows"}, clipped=clips)
    (M/"layout-audit.json").write_text(json.dumps(report,ensure_ascii=False,indent=2)+"\n","utf8")
    print("Verified both panel layouts and matching SWF hashes",report["metrics"], flush=True)
    print("Non-overlapping targets",hit_boxes,flush=True)
    assert not clips, ("unexpected truncation outside loading placeholders",clips[:10])

def main():
    if not __debug__:
        raise RuntimeError("Use Python without -O")
    os.environ.update(PYTHONUTF8="1",PYTHONIOENCODING="utf-8")
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--audit",action="store_true",help="Recheck existing reports without recompiling or rendering")
    mode.add_argument("--rebuild",action="store_true",help="Rebuild all 20 staging movies before checking")
    parser.add_argument("--input",type=Path,help="Existing raw v0.5 FOMOD source folder")
    args = parser.parse_args()
    if not args.audit:
        build = [sys.executable,"build_panel.py"]
        if not args.rebuild:
            build.append("--verify")
        if args.input:
            build.extend(["--input",args.input.resolve()])
            os.environ["PSQ_PANEL_INPUT"]=str(args.input.resolve())
        for cmd in ([sys.executable,"native_test.py"], build, [sys.executable,"fixtures.py"], ["node","smoke.cjs"]):
            subprocess.run(cmd,cwd=D,check=True)
    audit()

if __name__=="__main__":
    main()
