"""Use the API 51 pointer regression suite on each shipped movie at its target resolution."""
from pathlib import Path
import json
import subprocess
import tempfile
from build import BASE, HERE, WORK, MOVIE, PROFILES, ff, pack, records, replace_once, tag, unpack


def main():
    old_test = BASE / "test"
    fixture = (old_test / "scripts/frame_1/DoAction.as").read_text("utf8")
    fixture += """
function standardLabelScale(){
    var layer=clip(panel,"scaleCheck",-500,-500);
    var expected="text"+layer.getNextHighestDepth();
    textAt(layer,"血",0,0,100,17,0xffffff);
    var scale=layer[expected]._xscale;
    layer.removeMovieClip();
    return scale;
}
api.addCallback("labelScale",_root,standardLabelScale);
"""
    with tempfile.TemporaryDirectory(dir=HERE) as tmp:
        scratch = Path(tmp)
        script = scratch / "import/scripts/frame_1/DoAction.as"
        script.parent.mkdir(parents=True)
        script.write_text(fixture, "utf8")
        aux = scratch / "callback.swf"
        ff("-importScript", WORK / "psq-panel48/art.swf", aux, scratch / "import")
        extra, = [data for _, code, data in records(unpack(aux.read_bytes())) if code == 12]
        qa = scratch / "test"
        qa.mkdir()
        for file in ("views.json", "settings.json"):
            (qa / file).write_bytes((old_test / file).read_bytes())
        for profile in PROFILES:
            movie = (HERE / "variants" / profile.size / MOVIE).read_bytes()
            body = unpack(movie)
            offset, = [pos for pos, code, _ in records(body) if code == 1]
            (qa / "fixture.swf").write_bytes(pack(movie[3], body[:offset] + tag(12, extra) + body[offset:]))
            width, height = map(int, profile.size.split("x"))
            stage_w, stage_h = profile.stage
            runner = (BASE / "test_movie.cjs").read_text("utf8")
            runner = replace_once(runner, "path.resolve(__dirname,'../../psq-energybar-styles-20261023/swf/ruffle/package')",
                                  json.dumps(str(WORK / "psq-energybar-styles-20261023/swf/ruffle/package")))
            runner = replace_once(runner, "[[1280,720],[2560,1600],[2560,1080],[1024,768]]",
                                  f"[[{width},{height}]]")
            runner = replace_once(runner, "Number(parts[10])/100*width/1280",
                                  f"Number(parts[10])/100*width/{stage_w}")
            runner = replace_once(runner, "Number(parts[11])/100*height/720",
                                  f"Number(parts[11])/100*height/{stage_h}")
            runner = replace_once(runner, "+parts[12]>=1279 && +parts[13]>=719",
                                  f"+parts[12]>={stage_w - 1} && +parts[13]>={stage_h - 1}")
            runner = replace_once(runner, "await click(1);await render(views.acquired,2)",
                                  f"""const glyphPixels=48*Number(await js('api("labelScale")'))/100*
                Number(parts[10])/100*width/{stage_w};
   assert(Math.abs(glyphPixels-{profile.label_pixels}) < 0.2,'nominal label pixels '+glyphPixels);
   await click(1);await render(views.acquired,2)""")
            runner = replace_once(runner, "if(width===2560 && height===1600){", "{")
            # Keep Chrome's throwaway profile under this uniquely scoped temp directory.
            runner = replace_once(runner, "path.join(os.tmpdir(),'psq-growth-cdp-')",
                                  "path.join(__dirname,'chrome-')")
            runner = replace_once(runner, "chrome.kill();server.close();",
                                  "chrome.kill();if(chrome.exitCode===null&&chrome.signalCode===null)await "
                                  "new Promise(r=>chrome.once('exit',r));server.close();")
            test = scratch / "verify.cjs"
            test.write_text(runner, "utf8")
            subprocess.run(["node", str(test)], cwd=scratch, check=True, timeout=160)
            out = HERE / "verification" / (profile.size + ".png")
            out.parent.mkdir(exist_ok=True)
            out.write_bytes((qa / "growth-overview-2560x1600.png").read_bytes())
            print(f"PASS {profile.size}: standard label {profile.label_pixels} physical pixels.", flush=True)


if __name__ == "__main__":
    main()
