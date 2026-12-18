"""Add the shared AS2 performance probe to each installer movie, preserving its assets and language."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import tempfile
import zlib


MOVIE = "PSQGrowthOverview.swf"
BASE_RENDERER = (
    "924dc1c7e1ed6c42b87c5ee69fb0344540a5bfb9aca7f34166dd278388bc6a57",
    "3d80585e69288fae75ac5edf4a82cbaf657379b752ab81fc3f46c210464989e5",
)


def unpack(data):
    if data[:3] != b"CWS":
        raise ValueError("Expected an AVM1 CWS movie")
    body = zlib.decompress(data[8:])
    if len(body) + 8 != struct.unpack_from("<I", data, 4)[0]:
        raise ValueError("Invalid movie length")
    return body


def records(body):
    pos = (5 + 4 * (body[0] >> 3) + 7) // 8 + 4
    while pos < len(body):
        start = pos
        code, size = divmod(struct.unpack_from("<H", body, pos)[0], 64)
        pos += 2
        if size == 63:
            size = struct.unpack_from("<I", body, pos)[0]
            pos += 4
        end = pos + size
        if end > len(body):
            raise ValueError("Truncated movie tag")
        yield start, code, body[pos:end]
        pos = end


def tag(code, payload):
    return struct.pack("<HI", code * 64 + 63, len(payload)) + payload


def install_actions(data, actions):
    body = unpack(data)
    frame, = (start for start, code, _ in records(body) if code == 1)
    body = body[:frame] + tag(12, actions) + body[frame:]
    return data[:4] + struct.pack("<I", len(body) + 8) + zlib.compress(body, 9)


def replace_renderer(data, renderer):
    body = unpack(data)
    tags = list(records(body))
    edits = [(start, tags[i + 1][0], hashlib.sha256(payload).hexdigest())
             for i, (start, code, payload) in enumerate(tags)
             if code == 12 and hashlib.sha256(payload).hexdigest() in BASE_RENDERER]
    if tuple(digest for _, _, digest in edits) != BASE_RENDERER:
        raise ValueError("The installer movie did not contain the two expected v0.46 renderer actions")
    first, first_end, _ = edits[0]
    last, end, _ = edits[1]
    body = body[:first] + body[first_end:last] + tag(12, renderer) + body[end:]
    return data[:4] + struct.pack("<I", len(body) + 8) + zlib.compress(body, 9)


def compile_actions(java, ffdec, stub, source):
    with tempfile.TemporaryDirectory(prefix="psq-profile-") as directory:
        directory = Path(directory)
        script = directory / "scripts/frame_1/DoAction.as"
        script.parent.mkdir(parents=True)
        script.write_text(source, encoding="utf-8")
        compiled = directory / "probe.swf"
        result = subprocess.run([str(java), "-Dfile.encoding=UTF-8", "-jar", str(ffdec),
                                 "-importScript", str(stub), str(compiled), str(directory)],
                                capture_output=True)
        if result.returncode or not compiled.exists():
            raise RuntimeError((result.stdout + result.stderr).decode("utf-8", errors="replace"))
        result, = (payload for _, code, payload in records(unpack(compiled.read_bytes()))
                   if code == 12)
        return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for argument in ("input", "output", "java", "ffdec", "stub"):
        parser.add_argument(f"--{argument}", required=True, type=Path)
    parser.add_argument("--debug", action="store_true", help="count AS2 MovieClip allocations during each present")
    parser.add_argument("--renderer", type=Path, help="use the shared Panel.as renderer")
    parser.add_argument("--fixture", type=Path, help="append explicit emulator-only diagnostic callbacks")
    parser.add_argument("--group", action="append", type=Path,
                        help="select a subset relative to the installer input directory")
    args = parser.parse_args()
    inputs = sorted(args.input.rglob(MOVIE))
    if args.group:
        inputs = [path for path in inputs if path.parent.parent.relative_to(args.input) in args.group]
    if not inputs or args.input.resolve() == args.output.resolve():
        parser.error("provide unpacked installer movies and a separate output directory")
    source = Path(__file__).with_name("PresentPerf.as").read_text(encoding="utf-8")
    actions = compile_actions(args.java, args.ffdec, args.stub,
                              f"_root.psqProfileClips = {str(args.debug).lower()};\n" + source)
    renderer = None
    renderer_hash = None
    if args.renderer:
        renderer_source = args.renderer.read_text(encoding="utf-8")
        renderer = compile_actions(args.java, args.ffdec, args.stub, renderer_source)
        renderer_hash = hashlib.sha256(renderer).hexdigest()
    if args.fixture:
        probe = args.fixture.read_text(encoding="utf-8")
        fixture = compile_actions(args.java, args.ffdec, args.stub, probe)
    output = {}
    for path in inputs:
        relative = path.relative_to(args.input)
        target = args.output / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        original = path.read_bytes()
        result = replace_renderer(original, renderer) if renderer is not None else original
        result = install_actions(result, actions)
        if args.fixture:
            result = install_actions(result, fixture)
        target.write_bytes(result)
        output[relative.as_posix()] = {
            "inputSha256": hashlib.sha256(original).hexdigest(),
            "movieSha256": hashlib.sha256(result).hexdigest(),
        }
    (args.output / "PANEL-MOVIES.json").write_text(
        json.dumps({"debugClipCount": args.debug, "rendererActionSha256": renderer_hash, "movies": output}, indent=2) + "\n",
        encoding="utf-8")
    print(f"Profiled {len(output)} installer movies")


if __name__ == "__main__":
    main()
