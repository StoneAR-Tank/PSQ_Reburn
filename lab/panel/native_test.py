"""Compile isolated production fragments, without a Skyrim runtime or a mod manager."""
from pathlib import Path
import hashlib, json, os, subprocess
D=Path(__file__).resolve().parent
N=D.parents[1]/"sexlab/native"
OUT=D/("qa-check" if os.getenv("PSQ_PANEL_CANDIDATE")=="1" else "qa")/"native"
def main():
    OUT.mkdir(parents=True,exist_ok=True)
    source=(N/"TransformView47.inc").read_text("utf8")
    def part(a,b):
        pos=source.index(a)
        return source[pos:source.index(b,pos+len(a))]
    assert 'memberPage.reset()' not in next(l for l in source.splitlines() if 'void leave()' in l)
    assert 'otherPage.reset();memberPage.reset()' in source
    assert 'memberPage.reset();notice.clear();rows.clear();request' in source
    assert 'stopRoster()' in source and 'if(!rosterTicket)' in source
    out=part("    bool rosterDetail()","    std::vector<const Row*> filtered()")
    out+="    void enter(Task t=Task::draw){\n"
    out+=part("        if(t==Task::draw && tab==4 && otherPage)","        if(t==Task::draw && tab==1)")
    out+=part("            if(tab==3 && !rosterDetail()){","            sheet=std::clamp(sheet,0,(std::max)(0,tab==1?")
    out+="\n    }\n"
    baseline=N.parents[1]/"before501/sexlab/TransformView47.inc"
    if baseline.is_file():
        before=baseline.read_text("utf8")
        begin=before.index("            if(tab==3 && rosterSummary && memberSlot<0){")
        end=before.index("            sheet=std::clamp(sheet,0,(std::max)(0,tab==1?",begin)
        assert "memberPage.reset()" in next(l for l in before.splitlines() if "void leave()" in l)
        out+="#define PSQ_HAS_ROSTER_BEFORE\n    void before(){\n"+before[begin:end]+"\n    }\n"
    (OUT/"poll.inc").write_text(out,"utf8")
    body=(N/"TransformLayout04.inc").read_text("utf8")
    begin=body.index("    bool bodyProportionPage()")
    end=body.index("    static const char* tattooTitle()",begin)
    (OUT/"body.inc").write_text(body[begin:end],"utf8")
    (OUT/"test.cmd").write_text(r'''@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cl /nologo /std:c++latest /utf-8 /EHsc /I..\..\..\..\sexlab\native /I. ..\..\test\native.cpp /Fenative.exe || exit /b 1
native.exe || exit /b 1
''',"utf8")
    run=subprocess.run(["cmd.exe","/d","/c","test.cmd"],cwd=OUT,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    lines=run.stdout.decode("utf8",errors="replace").splitlines()
    print("\n".join(lines),flush=True)
    run.check_returncode()
    evidence=[v for v in lines if v.startswith("PASS ")]
    assert len(evidence)==5+int(baseline.is_file())
    inputs=[OUT/"poll.inc",OUT/"body.inc",D/"test/native.cpp"]
    inputs.extend(N/p for p in ("Panel46.h","PanelSpellTree.h","PanelRoster50.inc","ScarletPolicy.h","PotionReserve.h"))
    report=dict(passed=evidence,sha256={p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in inputs})
    dest=D/("movies-check" if os.getenv("PSQ_PANEL_CANDIDATE")=="1" else "movies")
    dest.mkdir(exist_ok=True)
    (dest/"native-audit.json").write_text(json.dumps(report,indent=2)+"\n","utf8")
if __name__=="__main__":main()
