"""Rebuild one new PolicyBodies44.inc from plain TSV. Never parse or run a C++ expression."""
from pathlib import Path
import argparse
import re

HERE = Path(__file__).resolve().parent
SOURCE = HERE / "source"
INDEX = "id\tscript\tmethod\tsignature"
FIELDS = "pc\tentry\tbefore\tcpp\tif_true\tnext"
METHOD = "struct Method{const char* script;const char* helper;int signature;int (*run)(Context&,int);};"

def require(test, context):
    if not test:
        raise ValueError(context)

def records(file, header):
    lines = file.read_text(encoding="utf-8").splitlines()
    require(lines and lines[0] == header and len(lines) > 1, f"{file}: missing header or rows")
    width = len(header.split("\t"))
    for n, line in enumerate(lines[1:], 2):
        fields = line.split("\t")
        require(len(fields) == width, f"{file}:{n}: expected {width} columns")
        yield fields

def number(value, limit=65535):
    require(re.fullmatch("0|[1-9][0-9]*", value) and int(value) <= limit, f"invalid number {value!r}")
    return int(value)

def compile_method(symbol, rows):
    labels = set()
    entries = {}
    edges = {}
    returns = set()
    body = []
    for pc, mode, before, cpp, on_true, next_edge in rows:
        i = number(pc)
        where = f"{symbol} pc {pc}"
        require(i not in labels, f"{where}: duplicate step")
        labels.add(i)
        edges[i] = []
        if mode:
            require(mode in ("normal", "both"), f"{where}: unknown entry mode")
            entries[i] = " if(c.pure)return -1-pc;" if mode == "normal" else ""
        body.append(f"step{i}: c.pc={i};")

        def jump(text, conditional=False):
            match = re.fullmatch(r"(goto|yield|loop) ([0-9]+)", text)
            require(match, f"{where}: invalid edge {text!r}")
            kind, dest = match.groups()
            j = number(dest)
            if kind == "yield":
                require(j > i, f"{where}: non-forward VM resume")
                returns.add(j)
                return f"return {j};"
            edges[i].append(j)
            if kind == "loop":
                require(not conditional and j < i, f"{where}: invalid guarded back edge")
                return f"if(++c.backwards>64) return -{j+1}; goto step{j};"
            require(j > i, f"{where}: unguarded back edge")
            return f"goto step{j};"

        for statement in (before, "" if on_true else cpp):
            if statement:
                require(statement.endswith(";") and statement == statement.strip() and
                        not re.search(r"\b(goto|return|case|default)\b|[{}#]", statement),
                        f"{where}: use control-flow columns for transfers")
                body.append("    " + statement)
        if on_true:
            require(cpp.startswith("if(") and cpp.endswith(")") and not re.search(r"[;{}#]", cpp),
                    f"{where}: expected a C++ if condition")
            body.append(f"    {cpp} {{ {jump(on_true, True)} }}")
        body.append("    " + jump(next_edge))

    require(entries and not labels & returns, f"{symbol}: invalid entry or VM resume overlaps native step")
    reachable = set()
    pending = list(entries)
    while pending:
        i = pending.pop()
        require(i in edges, f"{symbol}: missing step {i}")
        if i not in reachable:
            reachable.add(i)
            pending.extend(edges[i])
    require(labels == reachable, f"{symbol}: unreachable steps {sorted(labels-reachable)}")
    cases = [f"    case {i}:{gate} goto step{i};" for i, gate in sorted(entries.items())]
    return [f"int {symbol}(Context& c,int pc) {{", "    switch(pc){", *cases,
            "    default: return -1-pc;", "    }", *body, "}"]

def build(source=SOURCE):
    output, methods, used = [], [], set()
    for index, (slot, script, name, signature) in enumerate(records(source/"methods.tsv", INDEX)):
        require(number(slot) == index, f"method index {slot} out of sequence")
        require(all(re.fullmatch("[a-zA-Z_][a-zA-Z_0-9]*", s) for s in (script,name)), "invalid identifier")
        require(number(signature, 2147483647) > 0, f"invalid method signature {signature}")
        symbol = f"{script}_{name}"
        require(symbol.casefold() not in used, f"duplicate method {symbol}")
        used.add(symbol.casefold())
        output.extend(compile_method(symbol, records(source/script/(name+".tsv"), FIELDS)))
        methods.append(f'    {{"{script}","PSQ44_{name}",{signature},{symbol}}},')
    tables = {file.relative_to(source).as_posix() for file in source.rglob("*.tsv")}
    expected = {f"{s}/{n}.tsv" for _,s,n,_ in records(source/"methods.tsv", INDEX)}
    require(tables == expected | {"methods.tsv"}, "orphan or missing method file")
    return ("\n".join([*output, METHOD, "constexpr Method methods[]={", *methods, "};", ""])).encode("utf-8")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", help="new output folder name within this lab")
    args = parser.parse_args()
    require(re.fullmatch(r"[A-Za-z0-9_-]+", args.directory), "one new folder name only")
    result = build()
    folder = HERE/args.directory
    folder.mkdir()
    with (folder/"PolicyBodies44.inc").open("xb") as stream:
        stream.write(result)
    print(folder/"PolicyBodies44.inc", len(result), "bytes")

