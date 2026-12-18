"""Create reproducible resolution-specific SWFs from the verified API 51 fullscreen movie."""
from dataclasses import dataclass
from hashlib import sha256
from pathlib import Path
import json
import struct
import sys
import tempfile
import zlib

HERE = Path(__file__).resolve().parent
WORK = HERE.parents[1]
BASE = WORK / "psq-panel51/layout"
MOVIE = Path("interface/PSQGrowthOverview.swf")
BASE_HASH = "500895257c82dcc569ac693ba879fbda413a25b207ba0aa869311e75acea77ea"
sys.path.insert(0, str(WORK / "psq-panel48"))
from build_movie import ff, rect, tag


@dataclass(frozen=True)
class Profile:
    size: str
    stage: tuple[int, int]
    # Reference size of the standard black-card option label, in design pixels.
    label_pixels: int


PROFILES = (
    Profile("2560x1600", (1280, 720), 34),
    Profile("2560x1440", (2560, 1440), 31),
    Profile("1920x1080", (1920, 1080), 24),
)


def unpack(movie):
    assert movie[:3] == b"CWS"
    raw = zlib.decompress(movie[8:])
    assert len(raw) + 8 == struct.unpack_from("<I", movie, 4)[0]
    return raw


def pack(version, body):
    return b"CWS" + bytes([version]) + struct.pack("<I", len(body) + 8) + zlib.compress(body, 9)


def rect_len(body):
    return (5 + 4 * (body[0] >> 3) + 7) // 8


def records(body):
    offset = rect_len(body) + 4
    while offset < len(body):
        start = offset
        header = struct.unpack_from("<H", body, offset)[0]
        length = header & 63
        offset += 2
        if length == 63:
            length = struct.unpack_from("<I", body, offset)[0]
            offset += 4
        yield start, header >> 6, body[offset:offset + length]
        offset += length
    assert offset == len(body)


def replace_once(source, old, new):
    assert source.count(old) == 1, old
    return source.replace(old, new)


def profile_source(original, profile):
    units = profile.stage[0] / 1280
    assert units == profile.stage[1] / 720
    # The DLL still sends positions and button IDs in the common 1280x720
    # coordinate space. Map both the backdrop and the interaction layer to the
    # authored stage exactly once, including when the actual viewport changes.
    source = replace_once(original, "var layoutX=1;var layoutY=1;",
                          f"var layoutX=1;var layoutY=1;var stageUnits={units:g};")
    for layer in ("bg", "c"):
        for axis in ("x", "y"):
            expression = f"{layer}._{axis}scale=100/layout{axis.upper()}"
            source = replace_once(source, expression, expression.replace("100/", "100*stageUnits/"))
    # Round the nominal glyph size to a whole output pixel on the chosen display.
    # The existing maximum-width fit still applies to long CJK names.
    return replace_once(source, "var scale=Math.min(size/48,w/Math.max(1,advance));",
                        f"var pixels=Math.round(size*{profile.label_pixels}/17);\n"
                        "    var scale=Math.min(pixels/(stageUnits*48),w/Math.max(1,advance));")


def build():
    original = (BASE / "payload" / MOVIE).read_bytes()
    assert sha256(original).hexdigest() == BASE_HASH
    original_body = unpack(original)
    original_art = [(code, data) for _, code, data in records(original_body) if code != 12]
    source = (BASE / "movie/scripts/frame_1/DoAction.as").read_text("utf8")
    assert "__GLYPH_WIDTHS__" not in source
    manifest = []
    for profile in PROFILES:
        published = HERE / "variants" / profile.size / MOVIE
        published.parent.mkdir(parents=True, exist_ok=True)
        if profile == PROFILES[0]:
            result = original
        else:
            with tempfile.TemporaryDirectory(dir=HERE) as tmp:
                scratch = Path(tmp)
                action = scratch / "scripts/frame_1/DoAction.as"
                action.parent.mkdir(parents=True)
                action.write_text(profile_source(source, profile), "utf8")
                compiled = scratch / "compiled.swf"
                ff("-importScript", BASE / "payload" / MOVIE, compiled, scratch)
                movie = compiled.read_bytes()
                body = unpack(movie)
                result = pack(movie[3], rect(*profile.stage) + body[rect_len(body):])
        final = unpack(result)
        assert final.startswith(rect(*profile.stage))
        assert [(code, data) for _, code, data in records(final) if code != 12] == original_art
        assert sum(code == 12 for _, code, _ in records(final)) == 1
        if published.is_file():
            assert published.read_bytes() == result, f"Existing backup differs: {published}"
        else:
            published.write_bytes(result)
        manifest.append({"resolution": profile.size, "stage": list(profile.stage),
                         "option_label_px": profile.label_pixels,
                         "path": published.relative_to(HERE).as_posix(),
                         "sha256": sha256(result).hexdigest()})
    assert len({item["sha256"] for item in manifest}) == 3
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", "utf8")
    for item in manifest:
        print(item["resolution"], item["sha256"])


if __name__ == "__main__":
    build()
