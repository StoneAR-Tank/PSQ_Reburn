"""Add stable empty PSQ armatures for runtime standalone-outfit components."""
from __future__ import annotations

import argparse
from hashlib import sha256
import json
from pathlib import Path
import struct
import zlib

JOB = Path(__file__).resolve().parent
FIRST_LOCAL = 0xBA00
TEMPLATE_LOCAL = 40834
CORE = "PSQ PlayerSuccubusQuest.esm"


def require(ok, message):
    if not ok:
        raise ValueError(message)


def subrecords(data):
    offset = 0
    extended = None
    while offset < len(data):
        require(offset + 6 <= len(data), "Truncated subrecord")
        tag, size = struct.unpack_from("<4sH", data, offset)
        offset += 6
        if tag == b"XXXX":
            require(size == 4 and extended is None and offset + 4 <= len(data), "Bad extended subrecord")
            extended = struct.unpack_from("<I", data, offset)[0]
            offset += 4
            continue
        length = size if extended is None else extended
        extended = None
        require(offset + length <= len(data), "Truncated subrecord contents")
        yield tag, data[offset:offset + length]
        offset += length
    require(extended is None, "Unfinished extended subrecord")


def records(blob, start=0, end=None):
    end = len(blob) if end is None else end
    offset = start
    while offset < end:
        require(offset + 24 <= end, "Truncated record")
        tag, size = struct.unpack_from("<4sI", blob, offset)
        length = size if tag == b"GRUP" else size + 24
        require(length >= 24 and offset + length <= end, "Invalid record length")
        if tag == b"GRUP":
            yield from records(blob, offset + 24, offset + length)
        else:
            head = blob[offset:offset + 24]
            raw = blob[offset + 24:offset + length]
            payload = zlib.decompress(raw[4:]) if int.from_bytes(head[8:12], "little") & 0x40000 else raw
            yield tag, int.from_bytes(head[12:16], "little"), head, payload, blob[offset:offset + length]
        offset += length
    require(offset == end, "Unfinished record group")


def sub(tag, data):
    require(len(data) < 65536, "Placeholder subrecord too large")
    return tag + struct.pack("<H", len(data)) + data


def allocations(pool):
    result = []
    for index, item in enumerate(pool):
        selection, part, component = (int(item[key]) for key in ("set", "part", "component"))
        local = int(item.get("local_id", FIRST_LOCAL + index))
        require(selection in (*range(1, 9), 100) and 0 <= part < 6 and component >= 0, "Invalid component identity")
        require(FIRST_LOCAL <= local < 0xFFFFFF, "Invalid component FormID")
        result.append(dict(set=selection, part=part, component=component, local_id=local,
                           editor_id=f"PSQSource53_{selection}_{part}_{component}"))
    require(bool(result), "Empty component pool")
    require(len({r["local_id"] for r in result}) == len(result), "Duplicate placeholder FormID")
    require(len({r["editor_id"] for r in result}) == len(result), "Duplicate component identity")
    return result


def patch(blob, pool):
    allocation = allocations(pool)
    before = list(records(blob))
    require(before[0][0] == b"TES4", "Expected TES4 header")
    fields = list(subrecords(before[0][3]))
    masters = [value.rstrip(b"\0").decode("utf8") for tag, value in fields if tag == b"MAST"]
    require(masters == ["Skyrim.esm", "Heels Sound.esm", "SexLab.esm"], "Unexpected PSQ master order")
    owner = len(masters) << 24
    original = {(tag, form): raw for tag, form, _, _, raw in before}
    require(len(original) == len(before), "Duplicate existing record")
    occupied = {form for _, form in original}
    wanted = {owner | row["local_id"] for row in allocation}
    require(not (occupied & wanted), "Placeholder FormID already occupied")
    existing_names = {value.rstrip(b"\0") for tag, _, _, body, _ in before for kind, value in subrecords(body) if kind == b"EDID"}
    require(not any(row["editor_id"].encode() in existing_names for row in allocation), "Placeholder editor ID already exists")

    template, = [row for row in before if row[0] == b"ARMA" and row[1] == owner | TEMPLATE_LOCAL]
    source = dict(subrecords(template[3]))
    require(len(source[b"BOD2"]) == 8 and len(source[b"DNAM"]) == 12 and source[b"RNAM"] == b"\x19\0\0\0", "Unexpected armature template")
    generated = bytearray()
    for row in allocation:
        data = sub(b"EDID", row["editor_id"].encode() + b"\0")
        data += sub(b"BOD2", bytes(4) + source[b"BOD2"][4:])
        data += sub(b"RNAM", source[b"RNAM"])
        dnam = bytearray(source[b"DNAM"])
        dnam[2:4] = bytes(2)
        data += sub(b"DNAM", bytes(dnam))
        for tag in (b"MOD2", b"MOD3", b"MOD4", b"MOD5"):
            data += sub(tag, b"\0")
        header = bytearray(template[2])
        struct.pack_into("<II", header, 4, len(data), int.from_bytes(header[8:12], "little") & ~0x40000)
        struct.pack_into("<I", header, 12, owner | row["local_id"])
        generated += header + data

    top = bytearray()
    offset = 0
    added = False
    while offset < len(blob):
        tag, size = struct.unpack_from("<4sI", blob, offset)
        length = size if tag == b"GRUP" else size + 24
        header = bytearray(blob[offset:offset + 24])
        body = blob[offset + 24:offset + length]
        if tag == b"TES4":
            updated = bytearray()
            for kind, value in subrecords(body):
                if kind == b"HEDR":
                    version, count, next_id = struct.unpack("<fII", value)
                    value = struct.pack("<fII", version, count + len(allocation),
                                        max(next_id, max(row["local_id"] for row in allocation) + 1))
                updated += sub(kind, value)
            body = bytes(updated)
            struct.pack_into("<I", header, 4, len(body))
        elif tag == b"GRUP" and header[8:12] == b"ARMA" and int.from_bytes(header[12:16], "little") == 0:
            require(not added, "Duplicate ARMA group")
            body += generated
            struct.pack_into("<I", header, 4, len(body) + 24)
            added = True
        top += header + body
        offset += length
    require(added, "Missing ARMA group")
    result = bytes(top)
    validate(blob, result, allocation)
    return result


def validate(before, after, pool):
    allocation = allocations(pool)
    old, new = list(records(before)), list(records(after))
    old_map = {(t, f): raw for t, f, _, _, raw in old}
    new_map = {(t, f): raw for t, f, _, _, raw in new}
    require(len(new) == len(old) + len(allocation) and len(new_map) == len(new), "Unexpected record count")
    for key, raw in old_map.items():
        require(key in new_map, f"Lost record {key}")
        if key[0] != b"TES4":
            require(new_map[key] == raw, f"Changed existing record {key}")
    old_fields, new_fields = list(subrecords(old[0][3])), list(subrecords(new[0][3]))
    require(len(old_fields) == len(new_fields), "Changed header fields")
    for (kind, old_value), (new_kind, new_value) in zip(old_fields, new_fields):
        require(kind == new_kind and (kind == b"HEDR" or old_value == new_value), "Changed header metadata")
        if kind == b"HEDR":
            a, b = struct.unpack("<fII", old_value), struct.unpack("<fII", new_value)
            require(a[0] == b[0] and b[1] == a[1] + len(allocation), "Incorrect header record count")
            require(b[2] == max(a[2], max(r["local_id"] for r in allocation) + 1), "Incorrect next FormID")
    owner = len([1 for kind, _ in old_fields if kind == b"MAST"]) << 24
    expected = {(b"ARMA", owner | row["local_id"]): row for row in allocation}
    require(new_map.keys() - old_map.keys() == expected.keys(), "Unexpected additions")
    for tag, form, _, body, _ in new:
        if (tag, form) not in expected:
            continue
        fields = dict(subrecords(body))
        require(fields[b"EDID"] == expected[tag, form]["editor_id"].encode() + b"\0", "Wrong editor ID")
        require(fields[b"BOD2"][:4] == bytes(4), "Nonempty placeholder slot mask")
        require(all(fields[t] == b"\0" for t in (b"MOD2", b"MOD3", b"MOD4", b"MOD5")), "Placeholder borrows a model")
        require(set(fields) == {b"EDID", b"BOD2", b"RNAM", b"DNAM", b"MOD2", b"MOD3", b"MOD4", b"MOD5"}, "Unexpected armature field")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pool-plan", type=Path, required=True)
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    require(not args.output.exists() and args.output.resolve() != args.source.resolve(), "Use a new staging path")
    rows = allocations(json.loads(args.pool_plan.read_bytes()))
    old = args.source.read_bytes()
    new = patch(old, rows)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(new)
    report = dict(source_sha256=sha256(old).hexdigest(), sha256=sha256(new).hexdigest(), records=rows)
    (args.output.parent / "armature-records.json").write_text(json.dumps(report, indent=2) + "\n", "utf8")
    print(f"Added {len(rows)} stable empty ARMA records; existing records and master dependencies verified.")


if __name__ == "__main__":
    main()
