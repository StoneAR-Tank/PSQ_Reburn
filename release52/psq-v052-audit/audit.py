import ast
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path
import re
import struct
import sys
import xml.etree.ElementTree as ET


HERE = Path(__file__).resolve().parent
WORK = HERE.parent
sys.path.insert(0, str(WORK / "psq-ostim-standalone"))
from build import MODS, OSTIM, functions, pex, read_masters
from release_v043o import records

PROFILE = MODS.parent / "profiles/TuanTuan V11 - OStim"
active_mods = [line[1:] for line in (PROFILE / "modlist.txt").read_text(encoding="utf-8-sig").splitlines()
               if line.startswith("+")]
plugins = {line.lstrip("*").lower(): "Active" if line.startswith("*") else "Inactive"
           for line in (PROFILE / "plugins.txt").read_text(encoding="utf-8-sig").splitlines()
           if line and not line.startswith("#")}
plugins.update({"skyrim.esm": "Active"})
config = ET.parse(HERE / "fomod/ModuleConfig.xml").getroot()


def archive_listing():
    archive = {}
    for item in (HERE / "archive-list.txt").read_text(encoding="utf-8-sig").split("----------", 1)[1].split("\n\n"):
        fields = dict(line.split(" = ", 1) for line in item.splitlines() if " = " in line)
        if "Path" not in fields or "Size" not in fields or fields.get("Attributes", "").startswith("D"):
            continue
        path = fields["Path"].replace("\\", "/")
        archive[path.casefold()] = path, fields.get("CRC", ""), fields["Size"]
    return archive


archive = archive_listing()


@lru_cache(None)
def state(rel):
    if rel in plugins:
        return plugins[rel]
    if "/" in rel and any((MODS / mod / rel).exists() for mod in active_mods):
        return "Active"
    return "Missing"


def simulate(language, extras=(), plugins_state=None):
    flags = {}
    destinations = {}
    warnings = []
    chosen = []

    def dependency(node):
        if node.tag in ("visible", "dependencies"):
            return (any if node.get("operator") == "Or" else all)(dependency(c) for c in node)
        if node.tag == "flagDependency":
            return flags.get(node.get("flag")) == node.get("value")
        if node.tag == "fileDependency":
            rel = node.get("file").casefold()
            return (plugins_state or {}).get(rel, state(rel)) == node.get("state")
        raise ValueError(node.tag)

    def copy(directives):
        for node in directives:
            src = node.get("source").replace("\\", "/").strip("/")
            dst = node.get("destination", "").replace("\\", "/").strip("/")
            priority = int(node.get("priority", 0))
            if node.tag == "file":
                candidates = [archive[src.casefold()]] if src.casefold() in archive else []
            else:
                candidates = [item for key, item in archive.items() if key.startswith(src.casefold() + "/")]
            if not candidates:
                warnings.append(src)
            for item in candidates:
                rel = dst if node.tag == "file" else "/".join((dst, item[0][len(src) + 1:])).strip("/")
                previous = destinations.get(rel.casefold())
                if not previous or priority >= previous[0]:
                    destinations[rel.casefold()] = priority, item

    copy(config.find("requiredInstallFiles"))
    for step in config.findall("./installSteps/installStep"):
        vis = step.find("visible")
        if vis is not None and not dependency(vis):
            continue
        for group in step.findall("./optionalFileGroups/group"):
            options = group.findall("./plugins/plugin")
            if any(p.find("conditionFlags/flag[@name='Lang']") is not None for p in options):
                selected = [p for p in options if p.findtext("conditionFlags/flag[@name='Lang']") == language]
            elif any(p.get("name") == "OStim Standalone" for p in options):
                selected = [p for p in options if p.get("name") == "OStim Standalone"]
            else:
                selected = [p for p in options if p.get("name") in extras]
                if group.get("type") == "SelectExactlyOne" and not selected:
                    selected = options[:1]
            for p in selected:
                chosen.append(p.get("name"))
                for flag in p.findall("./conditionFlags/flag"):
                    flags[flag.get("name")] = flag.text
                files = p.find("files")
                if files is not None:
                    copy(files)
    for pattern in config.findall("./conditionalFileInstalls/patterns/pattern"):
        if dependency(pattern.find("dependencies")):
            copy(pattern.find("files"))
    return destinations, warnings, chosen


@lru_cache(None)
def obj(path):
    return pex.Reader(path.read_bytes()).parse()[-1][0]


def scripts_and_plugins(dests):
    return {dest: HERE / entry[0] for dest, (_, entry) in dests.items()
            if dest.endswith((".esp", ".esm", ".esl", ".dll", ".seq", ".pex"))}


def verify_seq_path(master, seq):
    enabled = set()
    for tag, fid, payload in records(master.read_bytes()):
        if tag != b"QUST":
            continue
        offset = 0
        while offset < len(payload):
            sub, size = struct.unpack_from("<4sH", payload, offset)
            offset += 6
            if sub == b"DNAM" and struct.unpack_from("<H", payload, offset)[0] & 1:
                enabled.add(fid)
            offset += size
    entries = {i[0] for i in struct.iter_unpack("<I", seq.read_bytes())}
    return sorted(hex(x) for x in enabled - entries), sorted(hex(x) for x in entries - enabled)


def native_plugins():
    source = ast.parse((WORK / "psq-v043-install/audit.py").read_text(encoding="utf-8"))
    node = next(n for n in source.body if isinstance(n, ast.FunctionDef) and n.name == "pe")
    ns = {"struct": struct}
    exec(compile(ast.Module(body=[node], type_ignores=[]), "pe", "exec"), ns)
    return ns["pe"]


def report():
    for lang in ("CN", "EN", "JP", "TC", "KO"):
        dests, warnings, picked = simulate(lang)
        files = scripts_and_plugins(dests)
        print(lang, len(dests), Counter(p.suffix.lower() for p in files.values()), "missing", len(warnings))
        for target, p in files.items():
            if p.suffix.lower() in (".esp", ".esm", ".esl", ".dll", ".seq"):
                print(target, p.relative_to(HERE).as_posix(),
                      read_masters(p.read_bytes()) if p.suffix.lower() in (".esp", ".esm", ".esl") else "")
        if warnings:
            print("missing sample", ascii(warnings[:5]))
    dests, _, _ = simulate("CN")
    files = scripts_and_plugins(dests)
    master = files["psq playersuccubusquest.esm"]
    for target, p in files.items():
        if target.endswith(".seq"):
            print("SEQ", target, verify_seq_path(master, p))
    pe = native_plugins()
    for target, p in files.items():
        if target.endswith(".dll"):
            print("PE", target, pe(p))
    installed_scripts = {p.stem.casefold(): p for p in (OSTIM / "scripts").glob("*.pex")}
    active = {Path(k).stem: p for k, p in files.items() if k.endswith(".pex")}
    unexpected = defaultdict(set)
    needs = defaultdict(set)
    api = {}
    bad = []
    for script, path in active.items():
        try:
            info = obj(path)
        except Exception as ex:
            bad.append((script, repr(ex)))
            continue
        refs = {info["parent"]} | {p["type"] for p in info["properties"] + info["variables"]}
        for fn in functions(info):
            refs.update([fn["return_type"], *(x["type"] for x in fn["params"] + fn["locals"])])
            for op in fn["instructions"]:
                if op["opcode"] != 25:
                    continue
                args = op["args"]
                owner, name = (str(x["value"]).casefold() for x in args[:2])
                refs.add(owner)
                needs[owner].add(name)
                if owner in installed_scripts or owner in active:
                    if owner not in api:
                        api[owner] = {(f["name"].lower(), len(f["params"]))
                                      for f in functions(obj((active | installed_scripts)[owner])) if f["flags"] & 1}
                    if (name, len(args) - 3) not in api[owner]:
                        bad.append((script, fn["name"], owner, name, len(args) - 3))
        for ref in refs:
            if re.match(r"^(sexlab|ssl|os[a-z]?sex|osl?aroused|slanative|ostim)", ref, re.I):
                unexpected[ref.lower()].add(script)
    print("legacy/optional refs", dict(unexpected))
    print("API mismatches", bad)
    print("EXT OStim API", {k: sorted(v) for k, v in needs.items() if k in installed_scripts or k in {"othread", "oactor", "ometadata", "ojson", "olibrary"}})
    print("LOCAL missing external owners", sorted(k for k in needs if k not in api))
    old = [mod for mod in active_mods if re.search(r"PSQ.*0\.44", mod)]
    for mod in old:
        shared = [p for p in (MODS / mod).rglob("*") if p.is_file() and p.suffix.casefold() in
                  (".pex", ".dll", ".esp", ".esm", ".swf") and p.relative_to(MODS / mod).as_posix().casefold() in dests]
        print("OVERRIDE", mod, len(shared), [p.name for p in shared] if len(shared) < 12 else "")


if __name__ == "__main__":
    report()
